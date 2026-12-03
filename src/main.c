/*
 * BLE beacon (Eddystone-URL, non-connectable) + LED blinking every 1 s.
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

/* LED0 on the nRF54L15 DK (devicetree alias "led0") */
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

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

	if (!gpio_is_ready_dt(&led)) {
		printk("LED GPIO not ready\n");
		return 0;
	}

	err = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
	if (err) {
		printk("LED configure failed (err %d)\n", err);
		return 0;
	}

	/* Bluetooth runs in its own threads; advertising continues in the background */
	err = bt_enable(bt_ready);
	if (err) {
		printk("Bluetooth init failed (err %d)\n", err);
	}

	/* Blink LED every 1 s concurrently with advertising */
	while (1) {
		gpio_pin_toggle_dt(&led);
		k_msleep(BLINK_INTERVAL_MS);
	}

	return 0;
}
