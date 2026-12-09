/*
 * BLACK SKY BRIDGE v1.0 - GDFU bootloader (OTAFIX + SX126x GFSK DFU), one image for both sides (433 A / 868 B)
 * Module: Ebyte E73-2G4M08S1CX (nRF52840) in high-voltage mode: VDDH = VSYS (battery),
 * VDD = REG0 output. REG0 must be set to 3.3 V (factory default 1.8 V is too low for the
 * E22 SPI levels). No DC/DC (DCCH not connected), LFRC (no 32k crystal).
 */
#ifndef _BLACK_SKY_BRIDGE_H
#define _BLACK_SKY_BRIDGE_H

#define UICR_REGOUT0_VALUE UICR_REGOUT0_VOUT_3V3

/*------------------------------------------------------------------*/
/* LED : D7 blue (A) / D8 yellow (B), P1.09 -> 470R -> LED -> GND
 *------------------------------------------------------------------*/
#define LEDS_NUMBER     1
#define _PINNUM(port, pin)    ((port)*32 + (pin))
#define LED_PRIMARY_PIN _PINNUM(1, 9)
#define LED_STATE_ON    1

/*------------------------------------------------------------------*/
/* BUTTON : USR A / USR B, P1.00 -> GND
 * Double-tap RST = USB UF2 drive. Hold USR while pressing RST = GFSK radio DFU (GDFU).
 *------------------------------------------------------------------*/
#define BUTTONS_NUMBER    2   // OTAFIX needs DFU + FRESET; both on USR (as promicro_nrf52840)
#define BUTTON_1          _PINNUM(1, 0)
#define BUTTON_2          _PINNUM(1, 0)
#define BUTTON_PULL     NRF_GPIO_PIN_PULLUP

//--------------------------------------------------------------------+
// BLE OTA
//--------------------------------------------------------------------+
#define BLEDIS_MANUFACTURER "MeshCore Portugal"
#define BLEDIS_MODEL        "BLACK SKY BRIDGE"

//--------------------------------------------------------------------+
// USB (same VID/PID as ProMicro/nice!nano so lusoFW tooling recognises it)
//--------------------------------------------------------------------+
#define USB_DESC_VID          0x239A
#define USB_DESC_UF2_PID      0x00B3
#define USB_DESC_CDC_ONLY_PID 0x00B3

#define UF2_PRODUCT_NAME      "BLACK SKY BRIDGE"
#define UF2_VOLUME_LABEL      "BSBRIDGE"
#define UF2_BOARD_ID          "nRF52840-BlackSkyBridge-v1"
#define UF2_INDEX_URL         "https://github.com/Meshcore-Portugal/lusofw"

//--------------------------------------------------------------------+
// Radio (Ebyte E22, SX1268 on 433 A / SX1262 on 868 B, E22-xxxM22S) GFSK DFU - same wiring as lusoFW variant
// SPI: SCK P0.05, MOSI P0.02, MISO P0.03, NSS P1.13; RST P1.10, BUSY P1.11
// E22 TXEN is tied to DIO2 on the PCB (DIO2 = RF switch, set by the HAL); RXEN = P0.30.
// TCXO on DIO3 at 1.8 V (HAL default).
//--------------------------------------------------------------------+
#define SX1262_SPI_INSTANCE   2
#define SX1262_CS_PIN         _PINNUM(1, 13)
#define SX1262_RESET_PIN      _PINNUM(1, 10)
#define SX1262_BUSY_PIN       _PINNUM(1, 11)
#define SX1262_DIO1_PIN       _PINNUM(0, 13)
#define SX1262_SCK_PIN        _PINNUM(0, 5)
#define SX1262_MOSI_PIN       _PINNUM(0, 2)
#define SX1262_MISO_PIN       _PINNUM(0, 3)
#define SX1262_RXEN_PIN       _PINNUM(0, 30)
// No PA: chip power = output power (10 dBm default, 22 dBm max).

#endif
