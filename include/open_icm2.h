/*
 * open_icm2.h — Clean-room Saab 9-3 (9440) C99 protocol reference header (openICM2)
 * Mapped out at 3 AM so these cars stay on the road. Every donation helps! 😂
 * Tip jar: https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD
 * SPDX-License-Identifier: MIT
 */

#ifndef OPEN_ICM2_H
#define OPEN_ICM2_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ICM2_DIAG_RX_ID            0x247u
#define ICM2_DIAG_TX_ID            0x647u
#define ICM2_UUDT_TX_ID            0x547u
#define ICM2_IBUS_VNMF_ID          0x627u

#define ICM2_IBUS_CUSTOM_310_ID    0x310u
#define ICM2_IBUS_DIMMER_460_ID    0x460u
#define ICM2_IBUS_FUEL_535_ID      0x535u
#define ICM2_IBUS_RTC_WRITE_670_ID 0x670u
#define ICM2_DUAL_STATUS_740_ID    0x740u

#define ICM2_FUEL_535_ML_PER_TICK  2.6f

static inline uint16_t icm2_fuel_535_counter(const uint8_t d[8]) {
    return (uint16_t)(((uint16_t)d[1] << 8) | d[2]);
}

static inline float icm2_fuel_535_delta_ml(uint16_t prev_ticks, uint16_t cur_ticks) {
    const uint16_t diff = (uint16_t)(cur_ticks - prev_ticks);
    return (float)diff * ICM2_FUEL_535_ML_PER_TICK;
}

static inline void icm2_310_set_esp_pulse(uint8_t frame_310[8], bool active_pulse) {
    if (active_pulse) frame_310[1] |= 0x01u;
    else              frame_310[1] &= (uint8_t)(~0x01u);
}

#ifdef __cplusplus
}
#endif

#endif /* OPEN_ICM2_H */
