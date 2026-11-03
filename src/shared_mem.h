#pragma once

#define ZDJ_SHARED_HMI_STATE_ADDR 0x55a11000
#define ZDJ_SHARED_DOMAIN_BOOT_STATE_ADDR 0x55a71000
#define ZDJ_SHARED_MSG_BUF_ADDR 0x55a72000

#define ZDJ_DOMAIN_BOOT_M_POWER_ON 0
#define ZDJ_DOMAIN_BOOT_M_POWER_ON_MASK 1 << ZDJ_DOMAIN_BOOT_M_POWER_ON

#define ZDJ_DOMAIN_BOOT_M_I2C_AVAIL 1
#define ZDJ_DOMAIN_BOOT_M_I2C_AVAIL_MASK 1 << ZDJ_DOMAIN_BOOT_M_I2C_AVAIL 

#define ZDJ_DOMAIN_BOOT_M_AUDIO_AVAIL 2
#define ZDJ_DOMAIN_BOOT_M_AUDIO_AVAIL_MASK 1 << ZDJ_DOMAIN_BOOT_M_AUDIO_AVAIL

#define ZDJ_DOMAIN_BOOT_M_HMI_AVAIL 3
#define ZDJ_DOMAIN_BOOT_M_HMI_AVAIL_MASK 1 << ZDJ_DOMAIN_BOOT_M_HMI_AVAIL

#define ZDJ_DOMAIN_BOOT_M_DISPLAY_AVAIL 4
#define ZDJ_DOMAIN_BOOT_M_DISPLAY_AVAIL_MASK 1 << ZDJ_DOMAIN_BOOT_M_DISPLAY_AVAIL

#define ZDJ_DOMAIN_BOOT_M_RPMSG_AVAIL 5
#define ZDJ_DOMAIN_BOOT_M_RPMSG_AVAIL_MASK 1 << ZDJ_DOMAIN_BOOT_M_RPMSG_AVAIL


#define ZDJ_DOMAIN_BOOT_A_LINUX_BOOT 0
#define ZDJ_DOMAIN_BOOT_A_LINUX_BOOT_MASK 1 << ZDJ_DOMAIN_BOOT_A_LINUX_BOOT

#define ZDJ_DOMAIN_BOOT_A_RPMSG_AVAIL 1
#define ZDJ_DOMAIN_BOOT_A_RPMSG_AVAIL_MASK 1 << ZDJ_DOMAIN_BOOT_A_RPMSG_AVAIL

// Defined as shared memory region in drift-a106.dtsi device-tree.
// Can be modified (at os-build, not at runtime), but Linux device-tree, 
// the M7 firmware, and zero-sdk must agree on sizes.

// shared (A53<->M7) a/v buffer memory layout:
#define ZDJ_SHARED_VIDEO_BUF_ADDR 0x55a31000
// 0...packed pixels...8192

// audio_buf_state_t
// #define ZDJ_SHARED_AUDIO_STATE_ADDR ZDJ_SHARED_VIDEO_BUF_ADDR + 0x2000
#define ZDJ_SHARED_AUDIO_STATE_ADDR 0x55a33000

// Each buffer holds 16384 bytes total
// Up to 2048 frames of 4 stereo 32-bit samples.
#define ZDJ_SHARED_FRAME_COUNT 2048
#define ZDJ_SHARED_BUFFER_SAMPLE_COUNT ZDJ_SHARED_FRAME_COUNT * 4 * 2
#define ZDJ_SHARED_BUFFER_SIZE ZDJ_SHARED_BUFFER_SAMPLE_COUNT * 4
#define ZDJ_SHARED_DAC_BUF ZDJ_SHARED_AUDIO_STATE_ADDR + 0x1000
#define ZDJ_SHARED_ADC_BUF ZDJ_SHARED_DAC_BUF + 0x8000

// Struct in shared A/V buf for comms between M7+A53 cores.
typedef struct {
    uint8_t running;
    int16_t buffer_len; // sample count in each (DAC/ADC) buffer - 32 >= value <= 2048 
    uint8_t cycle_ready; // bool telling A53 that a new DAC buf is needed and ADC buf is available
    uint64_t cycle_count; // running tally of times M7 buffer was ready
    uint32_t miss_count; // running tally of times M7 buffer was ready but not read from A53
    uint32_t adc_error_count;
    uint32_t dac_error_count;
    uint8_t dac_needs_samples;
    uint8_t dac_back_buf;
    uint8_t adc_has_samples;
    uint8_t adc_back_buf;
    uint8_t dac_cfg_gain_boost_0; // Analog .8dB gain boost for LR DAC L
    uint8_t dac_cfg_gain_boost_1; // Analog .8dB gain boost for LR DAC R
    uint8_t dac_cfg_gain_boost_2; // Analog .8dB gain boost for HP DAC L
    uint8_t dac_cfg_gain_boost_3; // Analog .8dB gain boost for HP DAC R
    uint8_t dac_cfg_volume_0; // Pad (0=+24db/255=-∞db) for LR DAC L
    uint8_t dac_cfg_volume_1; // Pad (0=+24db/255=-∞db) for LR DAC R
    uint8_t dac_cfg_volume_2; // Pad (0=+24db/255=-∞db) for HP DAC L
    uint8_t dac_cfg_volume_3; // Pad (0=+24db/255=-∞db) for HP DAC R
    uint8_t dac_cfg_standby_0; // Power down LR DAC
    uint8_t dac_cfg_standby_1; // Pover down HP DAC
    uint8_t adc_cfg_gain_0; // PGA value for adc 0
    uint8_t adc_cfg_gain_1; // PGA value for adc 0
    uint8_t adc_cfg_gain_2; // PGA value for adc 0
    uint8_t adc_cfg_gain_3; // PGA value for adc 0
    uint8_t adc_cfg_standby; // Power down ADC
    uint16_t audio_watchdog; // Sentinel for shutting off audio output in event of a front-end crash
} zdj_shared_audio_state_t;

typedef struct {
    uint8_t fac_reset;
    uint8_t build_major;
    uint8_t build_minor;
    uint8_t build_hotfix;
    uint8_t build_build;
    uint8_t bootloader_major;
    uint8_t bootloader_minor;
    int32_t a_avail;
} zdj_domain_boot_state_t;

typedef struct {
    int32_t update_display_req;
    int32_t show_error_screen_req;
    int32_t activate_audio_req;
    int32_t deactivate_audio_req;
    int32_t update_audio_cfg_req;
    int32_t update_audio_cycle_ready_msg;
    int32_t display_cfg_req;
    char msg_buf[ 256 ];
} zdj_shared_msg_buffer_t;

extern zdj_shared_audio_state_t * shared_audio_state;
extern zdj_domain_boot_state_t * shared_domain_boot_state_model;
extern zdj_shared_msg_buffer_t * shared_msg_buffer;