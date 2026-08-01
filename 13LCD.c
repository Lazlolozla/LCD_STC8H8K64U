/*
 * main.c
 * Control de LCD 16x2 (HD44780) en modo 4 bits
 * Microcontrolador: STC8H8K64U
 * Compilador: SDCC | Entorno: Linux
 *
 * Conexiones físicas:
 *   LCD RS  -> P3.0
 *   LCD RW  -> GND (pin P3.1 del STC queda como entrada)
 *   LCD E   -> P3.2
 *   LCD D4  -> P3.4
 *   LCD D5  -> P3.5
 *   LCD D6  -> P3.6
 *   LCD D7  -> P3.7
 */

#include "stc8h.h"

/* ============================================
 *   DEFINICIONES DE PINES DEL LCD
 * ============================================ */
#define LCD_RS      P3_0
#define LCD_E       P3_2
#define LCD_D4      P3_4
#define LCD_D5      P3_5
#define LCD_D6      P3_6
#define LCD_D7      P3_7

/* Pin físico del STC conectado al RW del LCD (va a GND) */
#define LCD_RW_PIN  1

/* Máscara para los pines usados: 0, 2, 4, 5, 6, 7 */
/* Binario: 1111 0101 = 0xF5 */
#define LCD_PINS_MASK  0xF5

/* ============================================
 *   FUNCIONES DE RETARDO
 * ============================================ */

/*
 * Retardo aproximado en microsegundos.
 * Asumiendo SYSCLK ~24MHz (ajustar según tu config).
 * Cada iteración consume ~3 ciclos de máquina.
 */
void delay_us(uint16_t us) {
    while(us--) {
        __asm__("nop");
        __asm__("nop");
        __asm__("nop");
        __asm__("nop");
    }
}

/* Retardo en milisegundos */
void delay_ms(uint16_t ms) {
    while(ms--) {
        delay_us(1000);
    }
}

/* ============================================
 *   CONFIGURACIÓN DE PINES
 * ============================================ */

/*
 * Configura los pines del LCD:
 * - Pines 0, 2, 4, 5, 6, 7 como Push-Pull (01)
 * - Pin 1 (RW) como Alta Impedancia (10) porque va a GND
 */
void lcd_pins_init(void) {
    /* Paso 1: Pines del LCD como Push-Pull (M1=0, M0=1) */
    P3M1 &= ~LCD_PINS_MASK;   /* M1 = 0 */
    P3M0 |=  LCD_PINS_MASK;   /* M0 = 1 */

    /* Paso 2: Pin RW (P3.1) como Alta Impedancia (M1=1, M0=0) */
    P3M1 |=  (1 << LCD_RW_PIN);   /* M1 = 1 */
    P3M0 &= ~(1 << LCD_RW_PIN);   /* M0 = 0 */

    /* Paso 3: Estados iniciales en bajo */
    LCD_RS = 0;
    LCD_E  = 0;
}

/* ============================================
 *   FUNCIONES DE BAJO NIVEL DEL LCD
 * ============================================ */

/*
 * Envía un nibble (4 bits) al LCD por los pines D4-D7.
 * Los 4 bits bajos del parámetro van a D4-D7.
 */
void lcd_send_nibble(uint8_t nibble) {
    /* Limpiamos D4-D7 del puerto, conservando D0-D3 */
    P3 = (P3 & 0x0F) | ((nibble & 0x0F) << 4);

    /* Generamos pulso de Enable */
    LCD_E = 1;
    delay_us(2);       /* Setup time > 40ns */
    LCD_E = 0;
    delay_us(50);      /* Enable pulse width + procesamiento */
}

/*
 * Envía un byte completo al LCD en modo 4 bits.
 * is_data: 0 = comando, 1 = dato (carácter)
 */
void lcd_send_byte(uint8_t byte, uint8_t is_data) {
    LCD_RS = is_data;

    /* Primero los 4 bits altos */
    lcd_send_nibble(byte >> 4);
    /* Luego los 4 bits bajos */
    lcd_send_nibble(byte & 0x0F);
}

/* ============================================
 *   INICIALIZACIÓN DEL LCD (según datasheet HD44780)
 * ============================================ */

/*
 * Secuencia corregida según tu archivo config_LCD.txt
 * y el datasheet real del HD44780.
 */
void lcd_init(void) {
    /* 1. Espera inicial de 15ms tras encendido */
    delay_ms(15);

    /* 2. Primer comando de sincronía: 0x3 (en modo 8 bits) */
    lcd_send_nibble(0x03);
    delay_ms(5);          /* > 4.1ms */

    /* 3. Segundo comando: 0x3 */
    lcd_send_nibble(0x03);
    delay_us(200);        /* > 100μs (tu archivo decía 100ms, es μs) */

    /* 4. Tercer comando: 0x3 */
    lcd_send_nibble(0x03);
    delay_us(200);        /* > 100μs */

    /* 5. Cambio a modo 4 bits: 0x2 */
    lcd_send_nibble(0x02);
    delay_us(100);

    /* --- A partir de aquí ya estamos en modo 4 bits --- */

    /* 6. Function Set: 0x28 (4 bits, 2 líneas, fuente 5x8) */
    lcd_send_byte(0x28, 0);
    delay_us(50);

    /* 7. Display OFF inicial: 0x08 */
    lcd_send_byte(0x08, 0);
    delay_us(50);

    /* 8. Clear Display: 0x01 */
    lcd_send_byte(0x01, 0);
    delay_ms(2);          /* Necesita ~1.5ms */

    /* 9. Entry Mode: 0x06 (incremento, sin shift) */
    lcd_send_byte(0x06, 0);
    delay_us(50);

    /* 10. Display ON: 0x0C (D=1, cursor=0, blink=0)
     *    Si quieres cursor y blink usa 0x0F (D=1, C=1, B=1)
     */
    lcd_send_byte(0x0C, 0);
    delay_us(50);
}

/* ============================================
 *   FUNCIONES DE ALTO NIVEL
 * ============================================ */

/* Escribe una cadena en la posición actual */
void lcd_print(const char *str) {
    while (*str) {
        lcd_send_byte((uint8_t)*str++, 1);
    }
}

/* Posiciona el cursor (fila 0 o 1, columna 0-15) */
void lcd_set_cursor(uint8_t fila, uint8_t columna) {
    uint8_t addr;
    if (fila == 0) {
        addr = 0x00 + columna;   /* Primera línea */
    } else {
        addr = 0x40 + columna;   /* Segunda línea */
    }
    lcd_send_byte(0x80 | addr, 0);  /* Set DDRAM address */
}

/* Limpia la pantalla */
void lcd_clear(void) {
    lcd_send_byte(0x01, 0);
    delay_ms(2);
}

/* ============================================
 *   PROGRAMA PRINCIPAL
 * ============================================ */

void main(void) {
    /* Configurar pines del LCD */
    lcd_pins_init();

    /* Inicializar LCD */
    lcd_init();

    /* Mensaje de prueba */
    lcd_print("Hola STC8H!");

    /* Saltar a la segunda línea */
    lcd_set_cursor(1, 0);
    lcd_print("LCD 16x2 OK");

    /* Loop principal */
    while (1) {
        /* Aquí tu lógica de aplicación */
    }
}
