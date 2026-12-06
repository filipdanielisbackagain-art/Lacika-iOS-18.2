#include "LacikaHanoipPlatform.h"

static const LacikaHanoipPlatformInfo hanoip_platform = {
    .gicd_base = 0x17A00000ULL,
    .gicd_size = 0x00010000ULL,

    .gicr_base = 0x17A60000ULL,
    .gicr_size = 0x00100000ULL,

    .pdc_base = 0x0B220000ULL,
    .pdc_size = 0x00000400ULL,

    .dt_timer_frequency_hz = 19200000U,
    .psci_compatible = "arm,psci-1.0"
};

const LacikaHanoipPlatformInfo *
lacika_hanoip_get_platform_info(void)
{
    return &hanoip_platform;
}

int
lacika_hanoip_validate_platform_info(
    const LacikaHanoipPlatformInfo *info)
{
    if (info == 0)
        return 0;

    if (info->gicd_base == 0 || info->gicd_size == 0)
        return 0;

    if (info->gicr_base == 0 || info->gicr_size == 0)
        return 0;

    if (info->pdc_base == 0 || info->pdc_size == 0)
        return 0;

    if (info->dt_timer_frequency_hz == 0)
        return 0;

    if (info->psci_compatible == 0)
        return 0;

    return 1;
}
