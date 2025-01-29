#include <stdbool.h>

#include "hmi_type.h"

#include "fsl_common.h"
#include "fsl_debug_console.h"
#include "fsl_gpio.h"
#include "fsl_iomuxc.h"
#include "pin_mux.h"

typedef enum {
    GPIO_PIN_HMI_MUX_ENCO_B  = 6,
    GPIO_PIN_HMI_MUX_ADDR_1  = 8,
    GPIO_PIN_HMI_MUX_ENCO_A  = 9,
    GPIO_PIN_HMI_MUX_ADDR_2  = 10,
    GPIO_PIN_HMI_MUX_ADDR_0  = 12,
    GPIO_PIN_HMI_MUX_ENCO_SW = 15
} hmi_gpio_pin_t;

// Map encoder numbers on PCB to address slots in muxes
typedef enum {
    HMI_MUX_0_ENCO_5_T3  = 0,
    HMI_MUX_1_ENCO_2_JOG = 1,
    HMI_MUX_2_ENCO_1_VOL = 2,
    HMI_MUX_4_ENCO_3_T1  = 4,
    HMI_MUX_6_ENCO_4_T2  = 6
} hmi_mux_addr_enco_t;

enco_scan_model_t *e_scans [ 8 ];

hmi_shared_state_model_t *local_hmi_state_model;
hmi_shared_state_model_t *shared_hmi_state_model;
int hmi_model_cur_timeslice;

static int a_vals [ 8 ];
static int b_vals [ 8 ];
static int sw_vals [ 8 ];
static int quad_mat [ 16 ] = { 0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0 };

void _sample_mux_addr ( int addr );
void _update_quad_state ( hmi_mux_addr_enco_t ae_map );
void _reset_hmi_model_timeslices( void );

void init_hmi ( void )
{
    // Grab a reference to the shared (M7+A53) hmi_state_model.
    // See zero kernel 'drift-a106.dtsi' reserved-memory section.
    shared_hmi_state_model = ( hmi_shared_state_model_t * )0x55a31000;
    // shared_hmi_state_model = ( hmi_shared_state_model_t * ) 0x55a11000;

    gpio_pin_config_t addr_config = { kGPIO_DigitalOutput, 0, kGPIO_NoIntmode };
    // Mux Address 0 Output
    IOMUXC_SetPinMux ( IOMUXC_GPIO1_IO12_GPIO1_IO12, 0U );
    GPIO_PinInit ( GPIO1, GPIO_PIN_HMI_MUX_ADDR_0, &addr_config );
    // Mux Address 1 Output
    IOMUXC_SetPinMux ( IOMUXC_GPIO1_IO08_GPIO1_IO08, 0U );
    GPIO_PinInit ( GPIO1, GPIO_PIN_HMI_MUX_ADDR_1, &addr_config );
    // Mux Address 2 Output
    IOMUXC_SetPinMux ( IOMUXC_GPIO1_IO10_GPIO1_IO10, 0U );
    GPIO_PinInit ( GPIO1, GPIO_PIN_HMI_MUX_ADDR_2, &addr_config );

    gpio_pin_config_t input_config = { kGPIO_DigitalInput, 0, kGPIO_NoIntmode };
    // Encoder A Mux Input
    IOMUXC_SetPinMux ( IOMUXC_GPIO1_IO09_GPIO1_IO09, 0U );
    GPIO_PinInit ( GPIO1, GPIO_PIN_HMI_MUX_ENCO_A, &input_config );
    // Encoder B Mux Input
    IOMUXC_SetPinMux ( IOMUXC_GPIO1_IO06_GPIO1_IO06, 0U );
    GPIO_PinInit ( GPIO1, GPIO_PIN_HMI_MUX_ENCO_B, &input_config );
    // Encoder Switch Mux Input
    IOMUXC_SetPinMux ( IOMUXC_GPIO1_IO15_GPIO1_IO15, 0U );
    GPIO_PinInit ( GPIO1, GPIO_PIN_HMI_MUX_ENCO_SW, &input_config );

    // Prep state model
    local_hmi_state_model = calloc ( 1, sizeof ( hmi_shared_state_model_t ) );

    // Set state model timeslices to empty
    _reset_hmi_model_timeslices( );
}

void scan_hmi ( void )
{
    // Cycle thru mux addresses (0-7), capturing values
    for ( int i = 0; i < 8; i++ ) {
        _sample_mux_addr ( i );
    }
    // Run quadrature algorithm on encoder values
    _update_quad_state ( HMI_MUX_2_ENCO_1_VOL );
    _update_quad_state ( HMI_MUX_1_ENCO_2_JOG );
    _update_quad_state ( HMI_MUX_4_ENCO_3_T1 );
    _update_quad_state ( HMI_MUX_6_ENCO_4_T2 );
    _update_quad_state ( HMI_MUX_0_ENCO_5_T3 );

    // Update instantaneous PB states
    shared_hmi_state_model->out_pb_state    = !(sw_vals[ HMI_MUX_2_ENCO_1_VOL ]);
    shared_hmi_state_model->jog_pb_state    = !(sw_vals[ HMI_MUX_1_ENCO_2_JOG ]);
    shared_hmi_state_model->tone_1_pb_state = !(sw_vals[ HMI_MUX_4_ENCO_3_T1 ]);
    shared_hmi_state_model->tone_2_pb_state = !(sw_vals[ HMI_MUX_6_ENCO_4_T2 ]);
    shared_hmi_state_model->tone_3_pb_state = !(sw_vals[ HMI_MUX_0_ENCO_5_T3 ]);
    shared_hmi_state_model->hotcue_pb_state = !(a_vals [ 7 ]);
    shared_hmi_state_model->play_pb_state   =  !(b_vals [ 7 ]);
    shared_hmi_state_model->fn_1_pb_state   = !(a_vals [ 3 ]);
    shared_hmi_state_model->fn_2_pb_state   = !(b_vals [ 3 ]);
    shared_hmi_state_model->fn_3_pb_state   = !(sw_vals [ 3 ]);
    shared_hmi_state_model->nav_pb_state    = !(sw_vals [ 7 ]);
    
    // Capture a pot value (one at a time since it's a slow transaction)
    // This may need to move outside the scan cycle if it's too slow
    // Could become a DMA script in the DMA core
    // shared_hmi_state_model->fade_x_state    = xxx;
    // start DMA write/read cycle for next pot

    // Capture enco updates at the current timeslice
    shared_hmi_state_model->out_state[ hmi_model_cur_timeslice ] = e_scans[ HMI_MUX_2_ENCO_1_VOL ]->upval;
    e_scans[ HMI_MUX_2_ENCO_1_VOL ]->upval = 0;
    shared_hmi_state_model->jog_state[ hmi_model_cur_timeslice ] = e_scans[ HMI_MUX_1_ENCO_2_JOG ]->upval;
    e_scans[ HMI_MUX_1_ENCO_2_JOG ]->upval = 0;
    shared_hmi_state_model->tone_1_state[ hmi_model_cur_timeslice ] = e_scans[ HMI_MUX_4_ENCO_3_T1 ]->upval;
    e_scans[ HMI_MUX_4_ENCO_3_T1 ]->upval = 0;
    shared_hmi_state_model->tone_2_state[ hmi_model_cur_timeslice ] = e_scans[ HMI_MUX_6_ENCO_4_T2 ]->upval;
    e_scans[ HMI_MUX_6_ENCO_4_T2 ]->upval = 0;
    shared_hmi_state_model->tone_3_state[ hmi_model_cur_timeslice ] = e_scans[ HMI_MUX_0_ENCO_5_T3 ]->upval;
    e_scans[ HMI_MUX_0_ENCO_5_T3 ]->upval = 0;

    // Increment current timeslice, constrain to bounds of timeslice array index
    hmi_model_cur_timeslice++;
    if( hmi_model_cur_timeslice == HMI_MODEL_TIMESLICE_COUNT ) {
        hmi_model_cur_timeslice = HMI_MODEL_TIMESLICE_COUNT-1;
    }
}

void flush_hmi ( void )
{
    // PRINTF ( "flush_hmi\n\r" );
    // Copy updated state over to A-Core shared mem
    memcpy ( shared_hmi_state_model, local_hmi_state_model, sizeof ( hmi_shared_state_model_t ) );

    // Reset model timeslice values to empty, reset current timeslice
    _reset_hmi_model_timeslices( );
}

void _sample_mux_addr ( int addr )
{
    // Write address to muxes
    GPIO_PinWrite ( GPIO1, GPIO_PIN_HMI_MUX_ADDR_0, ( addr & 0x01 ) );
    GPIO_PinWrite ( GPIO1, GPIO_PIN_HMI_MUX_ADDR_1, ( addr & 0x02 ) >> 1 );
    GPIO_PinWrite ( GPIO1, GPIO_PIN_HMI_MUX_ADDR_2, ( addr & 0x04 ) >> 2 );
    // Read raw mux vals
    a_vals [ addr ]  = GPIO_PinRead ( GPIO1, GPIO_PIN_HMI_MUX_ENCO_A );
    b_vals [ addr ]  = GPIO_PinRead ( GPIO1, GPIO_PIN_HMI_MUX_ENCO_B );
    sw_vals [ addr ] = GPIO_PinRead ( GPIO1, GPIO_PIN_HMI_MUX_ENCO_SW );

    // PRINTF( "Sampling %d: a:%d, b:%d, sw:%d\n\r", addr, a_vals[ addr ], b_vals[ addr ], sw_vals[ addr ] );
}

void _update_quad_state ( hmi_mux_addr_enco_t ae_map )
{
    e_scans [ ae_map ]->cursam = a_vals [ ae_map ] * 2 + b_vals [ ae_map ];
    e_scans [ ae_map ]->upval += quad_mat [ e_scans [ ae_map ]->presam * 4 + e_scans [ ae_map ]->cursam ];
    e_scans [ ae_map ]->presam = e_scans [ ae_map ]->cursam;
}

// Reset current timeslice
// Set all timeslice values to 'no data' state (int8_max)
void _reset_hmi_model_timeslices( void ) {
    hmi_model_cur_timeslice = 0;
    int i;
    for( i=0;i<HMI_MODEL_TIMESLICE_COUNT;i++ ){ 
        local_hmi_state_model->out_state[i]=INT8_MAX;
        local_hmi_state_model->jog_state[i]=INT8_MAX;
        local_hmi_state_model->tone_1_state[i]=INT8_MAX;
        local_hmi_state_model->tone_2_state[i]=INT8_MAX;
        local_hmi_state_model->tone_3_state[i]=INT8_MAX;
    };
}