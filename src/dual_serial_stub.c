/* GDFU_DUAL: USB CDC serial DFU (SLIP/nrfutil) is not built, to make room for both BLE and
 * GFSK OTA transports in the 38 KB bootloader region. USB DFU stays available via UF2/MSC
 * (double-tap RESET, drag & drop); these stubs keep the USB DFU wait loop in bootloader.c. */
#include <stdint.h>
#include "nrf_error.h"

uint32_t dfu_transport_serial_update_start(void) { return NRF_SUCCESS; }
uint32_t dfu_transport_serial_close(void) { return NRF_SUCCESS; }
