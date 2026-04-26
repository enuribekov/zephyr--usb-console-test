#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/kernel.h>
#include <zephyr/usb/usbd.h>

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
USBD_DEVICE_DEFINE(my_usbd_ctx, DEVICE_DT_GET(DT_NODELABEL(zephyr_udc0)),
                   0x04d8, 0x0001);

USBD_CONFIGURATION_DEFINE(console_test_cnf, USB_SCD_SELF_POWERED, 100, NULL);

int main(void) {

  int err;
  if (!gpio_is_ready_dt(&led)) {
    return 0;
  }
  gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);

  err = usbd_add_configuration(&my_usbd_ctx, USBD_SPEED_FS, &console_test_cnf);
  if (err) {
    return err;
  }

  err = usbd_register_class(&my_usbd_ctx, "cdc_acm_0", USBD_SPEED_FS, 1);
  if (err) {
    return err;
  }

  err = usbd_init(&my_usbd_ctx);
  if (err) {
    return err;
  }

  err = usbd_enable(&my_usbd_ctx);
  if (err) {
    return err;
  }

  const struct device *const console_dev =
      DEVICE_DT_GET(DT_CHOSEN(zephyr_console));

  if (!device_is_ready(console_dev)) {
    return 0;
  }

  uint32_t dtr = 0;

  while (!dtr) {
    uart_line_ctrl_get(console_dev, UART_LINE_CTRL_DTR, &dtr);
    gpio_pin_toggle_dt(&led);
    k_msleep(100);
  }

  printk("USB Next Stack Active!\n");

  while (1) {
    gpio_pin_toggle_dt(&led);
    printk("Blink... time: %lld\n", k_uptime_get());
    k_msleep(2000);
  }
  return 0;
}
