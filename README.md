# BLE beacon with blinky (nRF54L15)

A small nRF Connect SDK application for the nRF54L15 DK. It sends a non-connectable
Eddystone-URL beacon (`https://www.nordicsemi.com`, device name "nRF54L15 beacon")
and blinks LED0 at the same time.

LED0 switches on or off every 1 s (`BLINK_INTERVAL_MS` in `src/main.c`), so one full
blink takes 2 s. Bluetooth runs in its own threads, so advertising keeps going while
`main()` blinks the LED.

## Build and flash

Tested with NCS v3.4.x.

```
west build -b nrf54l15dk/nrf54l15/cpuapp
west flash
```

To check that it works, scan with nRF Connect for Mobile and look for the beacon.
