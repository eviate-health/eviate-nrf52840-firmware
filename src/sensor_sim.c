#include "sensor_sim.h"
#include <zephyr/kernel.h>
#include <string.h>

/*
 * Simulates IMU + temperature readings in physical units matching the ESP32
 * pipeline format (m/s² for accel, dps for gyro, °C for temp).
 *
 * Replace this file with real sensor drivers (e.g. ICM-42688-P for IMU,
 * nRF5 on-chip temp via CONFIG_TEMP_NRF5) when hardware is ready.
 *
 * Scaling matches sample_packet layout:
 *   accel stored as int16 = physical_value × 100  (resolution 0.01 m/s²)
 *   gyro  stored as int16 = physical_value × 10   (resolution 0.1  dps)
 *   temp  stored as int16 = physical_value × 100  (resolution 0.01 °C)
 */

#define DEVICE_ID       "NRF_EV01"
#define ACCEL_RANGE_G   4
#define GYRO_RANGE_DPS  500
#define SAMPLE_RATE_HZ  50
#define WINDOW_SIZE     100

/* Gravity constant in m/s² */
#define GRAVITY_MS2     9.81f

static uint32_t tick;

void sensor_sim_init(void)
{
    tick = 0;
}

void sensor_meta_fill(struct meta_packet *pkt)
{
    pkt->type = PKT_TYPE_META;
    memcpy(pkt->device_id, DEVICE_ID, sizeof(pkt->device_id));
    pkt->accel_range_g  = ACCEL_RANGE_G;
    pkt->gyro_range_dps = GYRO_RANGE_DPS;
    pkt->sample_rate_hz = SAMPLE_RATE_HZ;
    pkt->window_size    = WINDOW_SIZE;
}

void sensor_sim_read(struct sample_packet *pkt)
{
    /*
     * Simulate a resting wrist wearing the device:
     *   accel ≈ [0.6, 0.08, 9.76] m/s² with small noise  (~1g on Z)
     *   gyro  ≈ near zero with occasional small rotations
     *   temp  ≈ 26.6°C with tiny drift (matches ESP32 observed values)
     */

    /* Accel in m/s², stored × 100 as int16 */
    float ax = 0.62f  + 0.02f * (float)((tick % 7)  - 3);
    float ay = 0.08f  + 0.01f * (float)((tick % 5)  - 2);
    float az = 9.76f  + 0.03f * (float)((tick % 4)  - 2);

    /* Gyro in dps, stored × 10 as int16 */
    float gx = 0.5f   * (float)((tick % 11) - 5);
    float gy = -0.3f  * (float)((tick % 9)  - 4);
    float gz = 0.2f   * (float)((tick % 7)  - 3);

    /* Temperature in °C, stored × 100 as int16 */
    float temp = 26.64f + 0.01f * (float)(tick % 3);

    pkt->type = PKT_TYPE_SAMPLE;
    pkt->ax   = (int16_t)(ax   * 100.0f);
    pkt->ay   = (int16_t)(ay   * 100.0f);
    pkt->az   = (int16_t)(az   * 100.0f);
    pkt->gx   = (int16_t)(gx   * 10.0f);
    pkt->gy   = (int16_t)(gy   * 10.0f);
    pkt->gz   = (int16_t)(gz   * 10.0f);
    pkt->temp = (int16_t)(temp * 100.0f);
    pkt->t_ms = k_uptime_get_32();

    tick++;
}
