#include <errno.h>
#include <string.h>

#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/device.h>
#include <zephyr/shell/shell.h>

#include <led_sensor.h>

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

static const struct device *const led_sensor =
    DEVICE_DT_GET(DT_NODELABEL(led_sensor0));

static int cmd_sensor_fetch(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    if (!device_is_ready(led_sensor)) {
        shell_error(sh, "sensor device is not ready");
        return -ENODEV;
    }

    int ret = sensor_sample_fetch(led_sensor);
    if (ret < 0) {
        shell_error(sh, "sample fetch failed: %d", ret);
    }
    return ret;
}

static int cmd_sensor_read(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    if (!device_is_ready(led_sensor)) {
        shell_error(sh, "sensor device is not ready");
        return -ENODEV;
    }

    struct sensor_value value;
    int ret = sensor_channel_get(led_sensor, SENSOR_CHAN_ALL, &value);
    if (ret < 0) {
        shell_error(sh, "channel read failed: %d", ret);
        return ret;
    }

    shell_print(sh, "value: val1=%d val2=%d", value.val1, value.val2);
    return 0;
}

static int cmd_sensor_info(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    shell_print(sh, "device: %s", led_sensor->name);
    shell_print(sh, "ready: %s", device_is_ready(led_sensor) ? "yes" : "no");
    return 0;
}

static int cmd_sensor_set(const struct shell *sh, size_t argc, char **argv)
{
    if (argc < 2) {
        shell_error(sh, "missing LED state (use 0 or 1)");
        return -EINVAL;
    }

    if (!device_is_ready(led_sensor)) {
        shell_error(sh, "sensor device is not ready");
        return -ENODEV;
    }

    if (strcmp(argv[1], "0") != 0 && strcmp(argv[1], "1") != 0) {
        shell_error(sh, "LED state must be 0 or 1");
        return -EINVAL;
    }

    int ret = led_sensor_set_led_state(led_sensor, strcmp(argv[1], "1") == 0);
    if (ret < 0) {
        shell_error(sh, "failed to set LED state: %d", ret);
    }
    return ret;
}

SHELL_STATIC_SUBCMD_SET_CREATE(
    sub_sensor,
    SHELL_CMD(fetch, NULL, "Fetch a sensor sample", cmd_sensor_fetch),
    SHELL_CMD(read, NULL, "Read the sensor channel", cmd_sensor_read),
    SHELL_CMD(info, NULL, "Show sensor device information", cmd_sensor_info),
    SHELL_CMD_ARG(set, NULL, "Set LED state (0=off, 1=on)", cmd_sensor_set,
                  1, 1),
    SHELL_SUBCMD_SET_END
);
SHELL_CMD_REGISTER(sensor, &sub_sensor, "Sensor commands", NULL);

int main(void)
{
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
