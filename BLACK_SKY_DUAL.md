# GDFU DUAL (Black Sky fork, unofficial)

> This is an unofficial fork of [jbrazio/gdfu-bootloader](https://github.com/jbrazio/gdfu-bootloader) by maciellePT / Black Sky, and it is **not** the official GDFU.

**GDFU DUAL** puts both update paths in one bootloader image:
- **BLE OTA** (Adafruit / OTAFIX legacy DFU, nRF Connect DFU app)
- **GFSK radio OTA** (GDFU, through the GDFU app + a proxy)

The path is chosen at runtime:
- `start ota` → BLE
- `start gdfu` (GPREGRET `0x47`) → radio
- With no firmware, it alternates radio ↔ BLE every 5 min.

To fit in 38 KB, **USB serial DFU is removed** (UF2 drag & drop is kept). The Heltec T114 also drops the bootloader screen (`heltec_t114_dual`).

## Build
```
make BOARD=heltec_t114_dual GFSK_DFU_ENABLED=1 GDFU_DUAL=1 GDFU_PROFILE=1 all   # 433.175 MHz
make BOARD=heltec_t114_dual GFSK_DFU_ENABLED=1 GDFU_DUAL=1 GDFU_PROFILE=2 all   # 864.1 MHz
make BOARD=wio_tracker_l1 GFSK_DFU_ENABLED=1 GDFU_DUAL=1 GDFU_PROFILE=2 all
make BOARD=wiscore_rak4631_board GFSK_DFU_ENABLED=1 GDFU_DUAL=1 GDFU_PROFILE=2 all
make BOARD=black_sky_bridge GFSK_DFU_ENABLED=1 GDFU_DUAL=1 GDFU_PROFILE=1 all
```

## Timeouts (r3)
| Situation | Result |
|---|---|
| `start gdfu`, no upload within 10 min (valid app) | back to the app |
| `start ota`, no phone within 5 min (valid app) | back to the app |
| No valid app | radio ↔ BLE every 5 min |
| Radio upload stalls | session reset after 30 s; with no app, BLE after 5 min of silence |

## Boards added
- `black_sky_bridge` (ID 9)
- `heltec_t114_dual` (ID 1)
- `wio_tracker_l1`: GDFU radio pins added, ID 10 (proposed; S140 7.3.0)

Board IDs 9 and 10 are pending reservation upstream.

Tested on hardware: Heltec T114 433 (BLE + radio, including a production rooftop repeater). RAK4631 DUAL: built but not yet tested.

License: MIT, as upstream.
