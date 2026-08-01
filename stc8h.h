/*
 * stc8h.h
 * Definiciones de SFRs para STC8H8K64U
 * Compilador: SDCC | Entorno: Linux
 * 
 * NOTA: Esta es una cabecera MINIMALISTA con solo los SFRs
 * necesarios para el proyecto LCD. Para un proyecto real,
 * usa la cabecera completa de SDCC o la de STC.
 */

#ifndef __STC8H_H__
#define __STC8H_H__

/* --- Tipos de datos estándar --- */
typedef unsigned char  uint8_t;
typedef unsigned int   uint16_t;
typedef unsigned long  uint32_t;

/* --- Registros de propósito especial (SFRs) --- */
/* Direcciones de memoria de los SFRs del STC8H8K64U */

/* Puertos GPIO */
__sfr __at (0x80) P0;
__sfr __at (0x90) P1;
__sfr __at (0xA0) P2;
__sfr __at (0xB0) P3;

/* Registros de modo de los puertos (PxM1, PxM0) */
/* M1 M0 | Modo
 *  0  0 | Cuasi-bidireccional (pull-up débil)
 *  0  1 | Push-Pull (fuerza alto y bajo)
 *  1  0 | Alta impedancia (entrada pura)
 *  1  1 | Drenador abierto (open-drain)
 */
__sfr __at (0x94) P0M0;
__sfr __at (0x93) P0M1;
__sfr __at (0x92) P1M0;
__sfr __at (0x91) P1M1;
__sfr __at (0x96) P2M0;
__sfr __at (0x95) P2M1;
__sfr __at (0xB2) P3M0;
__sfr __at (0xB1) P3M1;
__sfr __at (0xCA) P4M0;
__sfr __at (0xC9) P4M1;
__sfr __at (0xE4) P5M0;
__sfr __at (0xE3) P5M1;

/* --- Bits direccionables de P3 --- */
__sbit __at (0xB0) P3_0;   /* Pin P3.0 */
__sbit __at (0xB1) P3_1;   /* Pin P3.1 */
__sbit __at (0xB2) P3_2;   /* Pin P3.2 */
__sbit __at (0xB3) P3_3;   /* Pin P3.3 */
__sbit __at (0xB4) P3_4;   /* Pin P3.4 */
__sbit __at (0xB5) P3_5;   /* Pin P3.5 */
__sbit __at (0xB6) P3_6;   /* Pin P3.6 */
__sbit __at (0xB7) P3_7;   /* Pin P3.7 */

/* --- Bits direccionables de P0 (si los necesitas) --- */
__sbit __at (0x80) P0_0;
__sbit __at (0x81) P0_1;
__sbit __at (0x82) P0_2;
__sbit __at (0x83) P0_3;
__sbit __at (0x84) P0_4;
__sbit __at (0x85) P0_5;
__sbit __at (0x86) P0_6;
__sbit __at (0x87) P0_7;

#endif /* __STC8H_H__ */