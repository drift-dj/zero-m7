#ifndef HMI_TYPE_H
#define HMI_TYPE_H

#include <stdint.h>

#include "hmi_shared_state_model.h"

// This holds the output from the encoder quadrature algorithm
// Should be updated ~1kHz
typedef struct {
    uint16_t cursam;
    uint16_t presam;
    uint8_t rawsam;
    int16_t upval; // increment/decrement vals are collected here until cleared during get()
    bool pb_val;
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

typedef struct {
    hmi_pb_scan_t pb_name;
    bool pb_val;
} pb_scan_model_t;

extern enco_scan_model_t *e_scans [ 8 ];
extern pb_scan_model_t *pb_scans [ 6 ];

// HMI state model alloc'd against internal memory.
extern hmi_shared_state_model_t *local_hmi_state_model;
// HMI state model alloc'd in shared mem - updated to be consumed by A-Cores.
extern hmi_shared_state_model_t *shared_hmi_state_model;

void init_hmi ( void );
void scan_hmi ( void );
void flush_hmi ( void );

void update_hmi_enco_state ( enco_scan_model_t *scan_model, enco_state_model_t *state_model );
void update_hmi_pb_state ( pb_scan_model_t *pb_scan, pb_state_model_t *pb_state );
void update_hmi_pot_state ( void );

#endif
