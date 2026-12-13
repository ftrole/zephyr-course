#define DT_DRV_COMPAT ftrol99_led_sensor

#include <errno.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/sys/util.h>

#include "led_sensor.h"

struct led_sensor_config {
  struct gpio_dt_spec led;
};

struct led_sensor_data {
  bool led_on;
};

static int led_sensor_set_output(const struct device *dev, bool on) {
  const struct led_sensor_config *config = dev->config;
  struct led_sensor_data *data = dev->data;
  int ret = gpio_pin_set_dt(&config->led, on);

  if (ret == 0) {
    data->led_on = on;
  }

  return ret;
}

static int led_sensor_sample_fetch(const struct device *dev,
                                   enum sensor_channel chan) {
  ARG_UNUSED(chan);

  return led_sensor_set_output(dev, true);
}

static int led_sensor_channel_get(const struct device *dev,
                                  enum sensor_channel chan,
                                  struct sensor_value *val) {
  int ret;

  if (chan != SENSOR_CHAN_ALL) {
    return -ENOTSUP;
  }

  ret = led_sensor_set_output(dev, false);
  if (ret < 0) {
    return ret;
  }

  val->val1 = 0;
  val->val2 = 0;

  return 0;
}

static int led_sensor_init(const struct device *dev) {
  const struct led_sensor_config *config = dev->config;

  if (!gpio_is_ready_dt(&config->led)) {
    return -ENODEV;
  }

  return gpio_pin_configure_dt(&config->led, GPIO_OUTPUT_INACTIVE);
}

static int led_sensor_api_set_led_state(const struct device *dev, bool on) {
  return led_sensor_set_output(dev, on);
}

static STRUCT_SECTION_ITERABLE_ALTERNATE(sensor_driver_api,
                                         led_sensor_driver_api,
                                         led_sensor_api) = {
    .sensor_api = {
        .sample_fetch = led_sensor_sample_fetch,
        .channel_get = led_sensor_channel_get,
    },
    .set_led_state = led_sensor_api_set_led_state,
};

#define LED_SENSOR_DEFINE(inst)                                                \
  static const struct led_sensor_config led_sensor_config_##inst = {          \
      .led = GPIO_DT_SPEC_INST_GET(inst, gpios),                               \
  };                                                                           \
  static struct led_sensor_data led_sensor_data_##inst;                       \
                                                                               \
  SENSOR_DEVICE_DT_INST_DEFINE(inst, led_sensor_init, NULL,                     \
                               &led_sensor_data_##inst,                        \
                               &led_sensor_config_##inst, POST_KERNEL,         \
                               CONFIG_SENSOR_INIT_PRIORITY, &led_sensor_api);

DT_INST_FOREACH_STATUS_OKAY(LED_SENSOR_DEFINE)