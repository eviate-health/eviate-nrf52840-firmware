#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include "nus_service.h"
#include "sensor_sim.h"

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

/* 50 Hz — matches ESP32 pipeline sample rate */
#define SAMPLE_INTERVAL_MS  20
#define WINDOW_SIZE         100

int main(void)
{
    int err;
    struct meta_packet   meta;
    struct sample_packet pkt;
    bool meta_sent = false;

    LOG_INF("Eviate nRF52840 Sensor v1.0 starting");

    sensor_sim_init();
    sensor_meta_fill(&meta);

    err = nus_service_init();
    if (err) {
        LOG_ERR("NUS init failed (%d), halting", err);
        return err;
    }

    while (1) {
        k_msleep(SAMPLE_INTERVAL_MS);

        if (!nus_is_connected()) {
            meta_sent = false;   /* reset so metadata goes again on reconnect */
            continue;
        }

        /* Send metadata once per connection, before first sample */
        if (!meta_sent) {
            err = nus_send((const uint8_t *)&meta, sizeof(meta));
            if (err && err != -ENOTCONN) {
                LOG_WRN("meta send error %d", err);
            } else {
                meta_sent = true;
                LOG_INF("Metadata sent — starting 50 Hz stream");
            }
            continue;
        }

        sensor_sim_read(&pkt);

        err = nus_send((const uint8_t *)&pkt, sizeof(pkt));
        if (err && err != -ENOTCONN) {
            LOG_WRN("nus_send error %d", err);
        }
    }

    return 0;
}
