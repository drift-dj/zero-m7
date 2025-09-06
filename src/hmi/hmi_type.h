#pragma once
#include <stdint.h>

#include "hmi_m7_state_model.h"

// This holds the output from the encoder quadrature algorithm
// Should be updated ~1kHz
typedef struct {
    int32_t cursam;
    int32_t presam;
    // uint8_t rawsam;
    int32_t upval; // increment/decrement vals are collected here until cleared during get()
    bool pb_val;
    uint32_t counter;
    uint32_t direction;
    uint32_t lut_index;
} enco_scan_model_t;

// Map Pushbuttons on PCB to pb_scans[] slots
typedef enum {
    PB_SW_0_HOTCUE,
    PB_SW_1_PLAY,
    PB_SW_2_FN_1,
    PB_SW_3_FN_2,
    PB_SW_4_FN_3,
    PB_SW_5_NAV,
} hmi_pb_scan_t;

extern enco_scan_model_t *e_scans [ 8 ];

// HMI state model alloc'd against internal memory.
extern hmi_m7_state_model_t *local_hmi_state_model;
// HMI state model alloc'd in shared mem - updated to be consumed by A-Cores.
extern hmi_m7_state_model_t *shared_hmi_state_model;

void init_hmi ( void );
void scan_hmi ( void );
void flush_hmi ( void );
void update_hmi_pot_scan( void );