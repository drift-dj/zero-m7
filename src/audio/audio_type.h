#pragma once
#include <stdint.h>
#include <stdbool.h>

// Addresses in shared A/V buf for comms between M7+A53 cores.
#define AV_BUFF_ADDR 0x55a31000
// Bufs are 2048 stereo 32-bit samples long (16384u/0x4000h bytes).
// Buffs start at mid-point of 0x20000h av buffer
#define DAC_LR_BUF_0 AV_BUFF_ADDR + 0x10000
#define DAC_LR_BUF_1 DAC_LR_BUF_0 + 0x10000
#define DAC_HP_BUF_0 DAC_LR_BUF_1 + 0x4000
#define DAC_HP_BUF_1 DAC_HP_BUF_0 + 0x4000
#define ADC_0_BUF_0 DAC_HP_BUF_1 + 0x4000
#define ADC_0_BUF_1 ADC_0_BUF_0 + 0x4000
#define ADC_1_BUF_0 ADC_0_BUF_1 + 0x4000
#define ADC_1_BUF_1 ADC_0_BUF_0 + 0x4000
// Store buf_state struct 256 bytes before start of first audio buf
#define AUDIO_BUF_STATE_ADDR DAC_LR_BUF - 0x100

// Struct in shared A/V buf for comms between M7+A53 cores.
typedef struct {
    uint8_t dac_samples_needed; // bool telling A53 that a new DAC buffer is needed
    uint8_t dac_sample_buf; // 0 or 1 depending on front/back buffer needed
    uint8_t adc_samples_available; // bool telling A53 that a new set of ADC samples is in buf
    int32_t buffer_len; // sample length of all buffers
    uint8_t activate; // bool telling M7 to start or stop audio transport
    uint8_t running; // bool telling A53 that audio transport is running
} audio_buf_state_t;

extern audio_buf_state_t * audio_buf_state;

// extern volatile bool audio_out_cycle_done;
// extern volatile bool audio_in_cycle_done;

// extern bool audio_in_is_active;
// extern bool audio_out_is_active;

void init_audio ( void );
void update_audio( void );


// bool audio_buffers_needed( void );
// void refill_audio_buffers( void );

// void activate_audio_pipeline( void );
// void deactivate_audio_pipeline( void );

// void activate_audio_in( void );
// void deactivate_audio_in( void );
void update_adc_config( void );
// void start_adc( void );
// void stop_adc( void );

void activate_audio_out( void );
// void deactivate_audio_out( void );
void init_dacs( void );
void update_dac_config( void );
void start_dacs( void );
// void stop_dacs( void );
// void refill_dac_buffers( void );

void print_dac_debug( void );
float gen_sine_float( float freq, float phase, int samples, float * buf, int stride, int offset );
float gen_sine_s16( float freq, float phase, int samples, int16_t * buf, int stride, int offset );
float gen_sine_u16( float freq, float phase, int samples, uint16_t * buf, int stride, int offset );
float gen_sine_s32( float freq, float phase, int samples, int32_t * buf, int stride, int offset );
float gen_sine_u32( float freq, float phase, int samples, uint32_t * buf, int stride, int offset );