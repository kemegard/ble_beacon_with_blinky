# BLE beacon with blinky (nRF54L15)

A small nRF Connect SDK application for the nRF54L15 DK. It sends a non-connectable
Eddystone-URL beacon (`https://www.nordicsemi.com`, device name "nRF54L15 beacon")
and blinks LED0 and LED1 at the same time.

The two LEDs take turns: every 1 s (`BLINK_INTERVAL_MS` in `src/main.c`) both switch
state, so while one is on the other is off. Bluetooth runs in its own threads, so
advertising keeps going while `main()` blinks the LEDs.

## Build and flash

Tested with NCS v3.4.x.

```
west build -b nrf54l15dk/nrf54l15/cpuapp
west flash
```

To check that it works, scan with nRF Connect for Mobile and look for the beacon.

## Changelog

### 1.1.0
- Blinks two LEDs (LED0 and LED1) instead of one. They take turns, switching every 1 s.
- Added this changelog.

### 1.0.0
- First version: Eddystone-URL beacon, with LED0 switching on or off every 1 s.
