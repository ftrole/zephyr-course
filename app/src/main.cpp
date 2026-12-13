#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/device.h>

#include <led_sensor.h>

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

int main(void)
{
    const struct device *led_sensor =
        DEVICE_DT_GET(DT_NODELABEL(led_sensor0));
    struct sensor_value value;

     if (!device_is_ready(led_sensor)) {
        LOG_INF("LED sensor device is not ready\\n");
        return 0;
    }

    if (led_sensor_set_led_state(led_sensor, true) < 0) {
        LOG_ERR("Failed to set LED state");
        return 0;
    }

    while (1) {
        if (sensor_sample_fetch(led_sensor) < 0) {
            LOG_INF("Failed to fetch sensor sample\\n");
            return 0;
        }

        k_msleep(CONFIG_APP_HEARTBEAT_PERIOD_MS);

        if (sensor_channel_get(led_sensor, SENSOR_CHAN_ALL, &value) < 0) {
            LOG_INF("Failed to get sensor channel data\\n");
            return 0;
        }
        
        k_msleep(CONFIG_APP_HEARTBEAT_PERIOD_MS);
    }
    return 0;
}
