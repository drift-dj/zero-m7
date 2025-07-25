#pragma once
#include <stdint.h>
#include <stdbool.h>

#include "shared_mem.h"

#define DAC_HP_ADDR 0x4c
#define DAC_LR_ADDR 0x4e
#define ADC_ADDR 0x4a

// This struct shadows some of the state in the shared_audio_state struct.
// We must keep an instance on the stack because the interrupt callbacks
// don't have access to the shared memory space where shared_audio_state
// is stored.
// typedef struct {
//     uint8_t running;
//     uint8_t dac_needs_samples;
//     uint8_t dac_back_buf;
//     uint8_t adc_has_samples;
//     uint8_t adc_back_buf;
//     int16_t buffer_len;
//     uint64_t cycle_count;
// } m7_audio_state_t;

// extern volatile m7_audio_state_t m7_audio_state;

// PCM1865 TDM mode sends 8 32-bit samples for each frame
#define ADC_BUFFER_TOTAL_LEN ( 1024 * 8 )
// ADC front/back buffers
extern volatile int32_t adc_buf_0[ ADC_BUFFER_TOTAL_LEN ];
extern volatile int32_t adc_buf_1[ ADC_BUFFER_TOTAL_LEN ];

// PCM5122 TDM is set up for 4 32-bit samples for each frame
#define DAC_BUFFER_TOTAL_LEN ( 1024 * 4 )
// DAC front/back buffers
extern int32_t dac_buf_0[ DAC_BUFFER_TOTAL_LEN ];
extern int32_t dac_buf_1[ DAC_BUFFER_TOTAL_LEN ];

void init_audio( void );
void configure_audio( zdj_shared_audio_state_t * shared_audio_state );
void start_audio( void );
void stop_audio( void );

void init_adc( void );
void start_adc( void );
void stop_adc( void );

void init_dac( void );
void start_dac( void );
void stop_dac( void );

void print_dac_debug( void );

void print_shared_audio_state_debug( void );
// void print_m7_audio_state_debug( void );