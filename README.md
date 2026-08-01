# 🖥️ LCD 16x2 + ADC con STC8H8K64U

Proyecto educativo en **C** para microcontroladores de la familia **STC** (STC8H8K64U), que demuestra:

- Control de una pantalla LCD 16x2 (compatible HD44780) en **modo 4 bits**
- Lectura del **ADC de 12 bits** interno del STC8H
- Conversión de valores ADC a **porcentaje**
- Visualización en tiempo real de un potenciómetro

Todo el código está **optimizado para ser legible, eficiente y con bajo consumo de recursos**, usando operaciones bitwise y sin abstracciones pesadas. Ideal para principiantes que quieren entender cómo funciona el hardware desde el firmware.

---

## ✨ Características

- ✅ Interfaz con LCD 16x2 en modo 4 bits (ahorra 4 pines)
- ✅ Lectura del ADC de 12 bits (0-4095)
- ✅ Conversión a porcentaje (0-100%)
- ✅ Secuencia de inicialización correcta según datasheet HD44780
- ✅ Compilado con **SDCC** (compilador libre)
- ✅ Programado con **stcgal** desde Linux
- ✅ Código documentado en español
- ✅ Uso intensivo de operaciones bitwise para eficiencia

---

## 🔧 Hardware requerido

| Componente | Descripción |
|------------|-------------|
| Microcontrolador | STC8H8K64U (o compatible STC8H) |
| Pantalla | LCD 16x2 compatible con HD44780 |
| Potenciómetro | 5.1KΩ (o similar, de 10KΩ a 1KΩ) |
| Protoboard | Para montaje |
| Cables jumper | Para conexiones |
| Programador | USB-TTL (CH340, CP2102, FT232) |

---

## 🔌 Conexiones

### LCD 16x2 → STC8H8K64U

| LCD Pin | Nombre | STC Pin | Notas |
|---------|--------|---------|-------|
| 1 | VSS | GND | Tierra |
| 2 | VDD | +5V | Alimentación |
| 3 | V0 | Potenciómetro | Contraste (wiper) |
| 4 | RS | P3.0 | Registro select |
| 5 | RW | **GND** | Solo escritura |
| 6 | E | P3.2 | Enable |
| 11 | D4 | P3.4 | Datos bit 4 |
| 12 | D5 | P3.5 | Datos bit 5 |
| 13 | D6 | P3.6 | Datos bit 6 |
| 14 | D7 | P3.7 | Datos bit 7 |
| 15 | A | +5V (con R 220Ω) | Backlight ánodo |
| 16 | K | GND | Backlight cátodo |

> ⚠️ **Importante:** El pin RW del LCD va a GND. El pin P3.1 del STC se configura como entrada (alta impedancia) para evitar cortocircuitos.

### Potenciómetro → STC8H8K64U

| Potenciómetro | STC Pin |
|---------------|---------|
| Terminal 1 | +5V |
| Wiper (centro) | P1.0 (ADC canal 0) |
| Terminal 3 | GND |

---

## 💻 Software requerido

- **Sistema operativo:** Linux (probado en Ubuntu/Debian)
- **Compilador:** [SDCC](https://sdcc.sourceforge.net/) (Small Device C Compiler)
- **Programador:** [stcgal](https://github.com/grigorig/stcgal)
- **Control de versiones:** Git

### Instalación en Debian/Ubuntu

```bash
# Instalar SDCC
sudo apt update
sudo apt install sdcc

# Instalar stcgal (requiere Python y pip)
sudo apt install python3-pip
pip3 install stcgal

# Agregar usuario al grupo dialout (para acceso al puerto serial)
sudo usermod -aG dialout $USER
# Cerrar sesión y volver a entrar para aplicar

🚀 Uso
1. Clonar el repositorio

bash
1
2

2. Compilar

bash
1

3. Programar el microcontrolador
Conecta el STC por USB y ejecuta:

bash
1

    💡 Tip: Si stcgal no detecta el chip, desconecta y reconecta la alimentación del STC mientras stcgal está esperando.

4. Verificar tamaño del firmware

bash
1

Salida típica:

1
2
3

5. Limpiar archivos generados

bash
1

📁 Estructura del proyecto

1
2
3
4
5
6

🧠 Conceptos clave aprendidos

    Modos de pines GPIO en STC: Push-Pull, Cuasi-bidireccional, Alta impedancia, Open-drain
    Operaciones bitwise: &, |, <<, >> para manipular bits individuales
    Protocolo HD44780: Secuencia de inicialización en modo 4 bits
    ADC de 12 bits: Configuración y lectura en STC8H
    Makefiles: Automatización de compilación con SDCC
    Herramientas Linux: grep, awk, sed, make, git

📊 Recursos utilizados
Recurso
	
Uso
	
Total disponible
Flash (ROM)
	
~800 bytes
	
64 KB
RAM
	
~10 bytes
	
4 KB
Stack
	
~20 bytes
	
246 bytes

    El código es extremadamente eficiente, dejando más del 98% de la Flash disponible para expansiones.

🔮 Posibles extensiones

    Caracteres personalizados (CGRAM)
    Scroll automático de texto
    Barra de progreso gráfica
    Filtro de promedio para el ADC
    Mostrar voltaje real (en lugar de porcentaje)
    Integración con sensores (temperatura, humedad)
    Menú interactivo con botones
    Comunicación UART para monitoreo en PC

📜 Licencia
Este proyecto está bajo la licencia The Unlicense (dominio público).
Puedes usar, modificar, distribuir y sublicenciar el código sin ninguna restricción.
Ver LICENSE.txt
 para más detalles.
🙏 Créditos

    Desarrollado por usuario1
    Tutoría técnica: Qwen
    Compilador: SDCC
    Programador: stcgal
    Basado en el controlador LCD HD44780

📫 Contacto
Si tienes dudas, sugerencias o quieres contribuir, abre un Issue o un Pull Request en este repositorio.
¡Feliz programación! 🚀
