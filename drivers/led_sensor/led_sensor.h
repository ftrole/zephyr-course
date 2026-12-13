#ifndef LED_SENSOR_H_
#define LED_SENSOR_H_

#include <stdbool.h>

#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>

__subsystem struct led_sensor_driver_api {
  struct sensor_driver_api sensor_api;
  int (*set_led_state)(const struct device *dev, bool on);
};

DEVICE_API_EXTENDS(led_sensor, sensor, sensor_api);

static inline int led_sensor_set_led_state(const struct device *dev, bool on) {
  const struct led_sensor_driver_api *api =
      CONTAINER_OF(DEVICE_API_GET(sensor, dev), struct led_sensor_driver_api,
                   sensor_api);

  return api->set_led_state(dev, on);
}

#endif
