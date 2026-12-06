#ifndef LACIKA_HANOIP_PLATFORM_H
#define LACIKA_HANOIP_PLATFORM_H

#include <stdint.h>

typedef struct {
    uint64_t gicd_base;
    uint64_t gicd_size;
    uint64_t gicr_base;
    uint64_t gicr_size;
    uint64_t pdc_base;
    uint64_t pdc_size;
    uint32_t dt_timer_frequency_hz;
    const char *psci_compatible;
} LacikaHanoipPlatformInfo;

const LacikaHanoipPlatformInfo *
lacika_hanoip_get_platform_info(void);

int lacika_hanoip_validate_platform_info(
    const LacikaHanoipPlatformInfo *info
);

#endif
