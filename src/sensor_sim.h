#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/*
 * Packet type byte — first byte of every NUS TX notification.
 *
 *  0x01  metadata_packet  — sent once when phone connects
 *  0x02  sample_packet    — sent at 50 Hz during streaming
 */
#define PKT_TYPE_META   0x01
#define PKT_TYPE_SAMPLE 0x02

/*
 * Metadata packet (14 bytes)
 * Sent once on connection so the phone knows device config.
 *
 *  [0]     type            = PKT_TYPE_META
 *  [1-8]   device_id       8-char ASCII, e.g. "NRF_EV01"
 *  [9]     accel_range_g   uint8  e.g. 4
 *  [10-11] gyro_range_dps  uint16 e.g. 500
 *  [12]    sample_rate_hz  uint8  e.g. 50
 *  [13]    window_size     uint8  e.g. 100
 */
struct meta_packet {
    uint8_t  type;
    char     device_id[8];
    uint8_t  accel_range_g;
    uint16_t gyro_range_dps;
    uint8_t  sample_rate_hz;
    uint8_t  window_size;
} __attribute__((packed));

/*
 * Sample packet (19 bytes) — matches ESP32 field names on the phone side.
 * Values are scaled integers to fit within the default NUS 20-byte MTU.
 *
 *  [0]     type   = PKT_TYPE_SAMPLE
 *  [1-2]   ax     int16  m/s² × 100  (divide by 100 on phone → float m/s²)
 *  [3-4]   ay     int16  m/s² × 100
 *  [5-6]   az     int16  m/s² × 100
 *  [7-8]   gx     int16  dps  × 10   (divide by 10 on phone → float dps)
 *  [9-10]  gy     int16  dps  × 10
 *  [11-12] gz     int16  dps  × 10
 *  [13-14] temp   int16  °C   × 100  (divide by 100 on phone → float °C)
 *  [15-18] t_ms   uint32 ms since boot
 */
struct sample_packet {
    uint8_t  type;
    int16_t  ax;
    int16_t  ay;
    int16_t  az;
    int16_t  gx;
    int16_t  gy;
    int16_t  gz;
    int16_t  temp;
    uint32_t t_ms;
} __attribute__((packed));

void sensor_sim_init(void);
void sensor_sim_read(struct sample_packet *pkt);
void sensor_meta_fill(struct meta_packet *pkt);
