/*
 * BLE beacon (Eddystone-URL, non-connectable) + two LEDs alternating every 1 s.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/util.h>

#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/hci.h>

#define DEVICE_NAME     CONFIG_BT_DEVICE_NAME
#define DEVICE_NAME_LEN (sizeof(DEVICE_NAME) - 1)

#define BLINK_INTERVAL_MS 1000

/* LED0 and LED1 on the nRF54L15 DK (devicetree aliases "led0" and "led1") */
static const struct gpio_dt_spec leds[] = {
	GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios),
	GPIO_DT_SPEC_GET(DT_ALIAS(led1), gpios),
};

/* Advertising data: Eddystone-URL "https://www.nordicsemi.com" */
static const struct bt_data ad[] = {
	BT_DATA_BYTES(BT_DATA_FLAGS, BT_LE_AD_NO_BREDR),
	BT_DATA_BYTES(BT_DATA_UUID16_ALL, 0xaa, 0xfe),
	BT_DATA_BYTES(BT_DATA_SVC_DATA16,
		      0xaa, 0xfe, /* Eddystone UUID */
		      0x10,       /* Eddystone-URL frame type */
		      0x00,       /* Calibrated Tx power at 0 m */
		      0x01,       /* URL scheme prefix: https://www. */
		      'n', 'o', 'r', 'd', 'i', 'c', 's', 'e', 'm', 'i',
		      0x07)       /* .com */
};

/* Scan response data */
static const struct bt_data sd[] = {
	BT_DATA(BT_DATA_NAME_COMPLETE, DEVICE_NAME, DEVICE_NAME_LEN),
};

static void bt_ready(int err)
{
	bt_addr_le_t addr = {0};
	size_t count = 1;

	if (err) {
		printk("Bluetooth init failed (err %d)\n", err);
		return;
	}

	printk("Bluetooth initialized\n");

	err = bt_le_adv_start(BT_LE_ADV_NCONN_IDENTITY, ad, ARRAY_SIZE(ad),
			      sd, ARRAY_SIZE(sd));
	if (err) {
		printk("Advertising failed to start (err %d)\n", err);
		return;
	}

	bt_id_get(&addr, &count);
	printk("Beacon started, advertising as %s\n", bt_addr_le_str(&addr));
}

int main(void)
{
	int err;

	printk("Starting Beacon + Blinky\n");

	/* LED0 starts off and LED1 starts on, so the two LEDs alternate */
	for (size_t i = 0; i < ARRAY_SIZE(leds); i++) {
		if (!gpio_is_ready_dt(&leds[i])) {
			printk("LED%zuGPIO not ready\n", i);
			return 0;
		}

		err = gpio_pin_configure_dt(&leds[i],
					    i == 0 ? GPIO_OUTPUT_INACTIVE : GPIO_OUTPUT_ACTIVE);
		if (err) {
			printk("LED%zuconfigure failed (err %d)\n", i, err);
			return 0;
		}
	}

	/* Bluetooth runs in its own threads; advertising continues in the background */
	err = bt_enable(bt_ready);
	if (err) {
		printk("Bluetooth init failed (err %d)\n", err);
	}

	/* Toggle both LEDs every 1 s concurrently with advertising */
	while (1) {
		for (size_t i = 0; i < ARRAY_SIZE(leds); i++) {
			gpio_pin_toggle_dt(&leds[i]);
		}
		k_msleep(BLINK_INTERVAL_MS);
	}

	return 0;
}
