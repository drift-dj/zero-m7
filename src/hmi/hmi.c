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
pb_scan_model_t *pb_scans [ 6 ];

hmi_shared_state_model_t *local_hmi_state_model;
hmi_shared_state_model_t *shared_hmi_state_model;

static int a_vals [ 8 ];
static int b_vals [ 8 ];
static int sw_vals [ 8 ];
static int quad_mat [ 16 ] = { 0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0 };

void _sample_mux_addr ( int addr );
void _update_quad_state ( hmi_mux_addr_enco_t ae_map );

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

    // Prep model states
    for ( int i = 0; i < 8; i++ ) { e_scans [ i ] = calloc ( 1, sizeof ( enco_scan_model_t ) ); }
    for ( int i = 0; i < 6; i++ ) {
        pb_scans [ i ]          = calloc ( 1, sizeof ( pb_scan_model_t ) );
        pb_scans [ i ]->pb_name = i; // Set name to hmi_pb_scan_t enum val;
    }

    local_hmi_state_model = calloc ( 1, sizeof ( hmi_shared_state_model_t ) );
}

void scan_hmi ( void )
{
    // Cycle thru mux addresses (0-7), capturing values
    for ( int i = 0; i < 8; i++ ) {
        // Note that each execution of _sample_mux_addr() includes
        // a ~5uSec delay to let voltages settle - this is a slow loop.
        _sample_mux_addr ( i );
    }
    // Run quadrature algorithm on encoder values
    _update_quad_state ( HMI_MUX_2_ENCO_1_VOL );
    _update_quad_state ( HMI_MUX_1_ENCO_2_JOG );
    _update_quad_state ( HMI_MUX_4_ENCO_3_T1 );
    _update_quad_state ( HMI_MUX_6_ENCO_4_T2 );
    _update_quad_state ( HMI_MUX_0_ENCO_5_T3 );

    // Capture pushbutton values
    e_scans [ HMI_MUX_2_ENCO_1_VOL ]->pb_val = sw_vals [ HMI_MUX_2_ENCO_1_VOL ];
    e_scans [ HMI_MUX_1_ENCO_2_JOG ]->pb_val = sw_vals [ HMI_MUX_1_ENCO_2_JOG ];
    e_scans [ HMI_MUX_4_ENCO_3_T1 ]->pb_val  = sw_vals [ HMI_MUX_4_ENCO_3_T1 ];
    e_scans [ HMI_MUX_6_ENCO_4_T2 ]->pb_val  = sw_vals [ HMI_MUX_6_ENCO_4_T2 ];
    e_scans [ HMI_MUX_0_ENCO_5_T3 ]->pb_val  = sw_vals [ HMI_MUX_0_ENCO_5_T3 ];

    pb_scans [ PB_SW_0_HOTCUE ]->pb_val = a_vals [ 7 ];
    pb_scans [ PB_SW_1_PLAY ]->pb_val   = b_vals [ 7 ];
    pb_scans [ PB_SW_2_FN_1 ]->pb_val   = a_vals [ 3 ];
    pb_scans [ PB_SW_3_FN_2 ]->pb_val   = b_vals [ 3 ];
    pb_scans [ PB_SW_4_FN_3 ]->pb_val   = sw_vals [ 3 ];
    pb_scans [ PB_SW_5_NAV ]->pb_val    = sw_vals [ 7 ];
    // Capture a pot value (one at a time since it's a slow transaction)
    // xxx
}

void flush_hmi ( void )
{
    PRINTF ( "flush_hmi\n\r" );
    // Update state machines
    update_hmi_enco_state ( e_scans [ HMI_MUX_0_ENCO_5_T3 ], &local_hmi_state_model->tone_3_state );
    update_hmi_enco_state ( e_scans [ HMI_MUX_1_ENCO_2_JOG ], &local_hmi_state_model->jog_state );
    update_hmi_enco_state ( e_scans [ HMI_MUX_2_ENCO_1_VOL ], &local_hmi_state_model->out_state );
    update_hmi_enco_state ( e_scans [ HMI_MUX_4_ENCO_3_T1 ], &local_hmi_state_model->tone_1_state );
    update_hmi_enco_state ( e_scans [ HMI_MUX_6_ENCO_4_T2 ], &local_hmi_state_model->tone_2_state );

    update_hmi_pb_state ( pb_scans [ PB_SW_0_HOTCUE ], &local_hmi_state_model->hotcue_state );
    update_hmi_pb_state ( pb_scans [ PB_SW_1_PLAY ], &local_hmi_state_model->play_state );
    update_hmi_pb_state ( pb_scans [ PB_SW_2_FN_1 ], &local_hmi_state_model->fn_1_state );
    update_hmi_pb_state ( pb_scans [ PB_SW_3_FN_2 ], &local_hmi_state_model->fn_2_state );
    update_hmi_pb_state ( pb_scans [ PB_SW_4_FN_3 ], &local_hmi_state_model->fn_3_state );
    update_hmi_pb_state ( pb_scans [ PB_SW_5_NAV ], &local_hmi_state_model->nav_state );

    update_hmi_pot_state ( );

    // Copy updated state over to A-Core shared mem
    memcpy ( shared_hmi_state_model, local_hmi_state_model, sizeof ( hmi_shared_state_model_t ) );

    // Dump state to console
    // PRINTF( "pb:%d:%d:%d:%d:%d:%d:%d:%d:%d:%d:%d\n\r",
    //     pb_scans[ PB_SW_0_HOTCUE ]->pb_val,
    //     pb_scans[ PB_SW_1_PLAY ]->pb_val,
    //     pb_scans[ PB_SW_2_FN_1 ]->pb_val,
    //     pb_scans[ PB_SW_3_FN_2 ]->pb_val,
    //     pb_scans[ PB_SW_4_FN_3 ]->pb_val,
    //     pb_scans[ PB_SW_5_NAV ]->pb_val,
    //     e_scans[ HMI_MUX_2_ENCO_1_VOL ]->pb_val,
    //     e_scans[ HMI_MUX_1_ENCO_2_JOG ]->pb_val,
    //     e_scans[ HMI_MUX_4_ENCO_3_T1 ]->pb_val,
    //     e_scans[ HMI_MUX_6_ENCO_4_T2 ]->pb_val );

    // PRINTF( "loc_stat n:%d p:%d f1:%d f3:%d\n\r",
    //     local_hmi_state_model->out_state.current_event,
    //     local_hmi_state_model->play_state.current_event,
    //     local_hmi_state_model->fn_1_state.current_event,
    //     local_hmi_state_model->nav_state.current_event );

    // PRINTF( "shr_stat n:%d p:%d f1:%d f3:%d\n\r",
    //     shared_hmi_state_model->out_state.current_event,
    //     shared_hmi_state_model->play_state.current_event,
    //     shared_hmi_state_model->fn_1_state.current_event,
    //     shared_hmi_state_model->nav_state.current_event );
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
