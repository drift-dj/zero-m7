/*
 * Copyright (c) 2015, Freescale Semiconductor, Inc.
 * Copyright 2016-2020 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdbool.h>
#include <stdio.h>

#include "fsl_debug_console.h"
#include "nxp/core/boards/evkmimx8mn/board.h"
#include "pin_mux.h"
#include "fsl_rdc.h"

#include "rpmsg_lite.h"
#include "rpmsg_ns.h"
#include "rpmsg_queue.h"

#include "rsc_table.h"

#include "audio_type.h"
#include "clock_type.h"
#include "display_type.h"
#include "hmi_type.h"
#include "i2c_type.h"


#define RPMSG_LITE_NS_ANNOUNCE_STRING "rpmsg-raw"
#define RPMSG_LITE_SHMEM_BASE         ( VDEV0_VRING_BASE )
#define SH_MEM_TOTAL_SIZE             ( VRING_SIZE )
#define RPMSG_LITE_LINK_ID            ( RL_PLATFORM_IMX8MN_M7_USER_LINK_ID )
#define LOCAL_EPT_ADDR                ( 30U )

void init_memory( void );
void init_rdc( void );
void init_rpmsg ( void );
void init_debug_console ( void );

// static uint32_t remote_addr     = 1U;
struct rpmsg_lite_endpoint *my_ept;
struct rpmsg_lite_instance *my_rpmsg;

volatile bool activate_hmi_req      = false;
volatile bool deactivate_hmi_req    = false;
volatile bool flush_hmi_req         = false;
volatile bool update_display_req    = false;
volatile bool show_dev_screen_req   = false;
volatile bool show_term_screen_req  = false;
volatile bool show_drive_screen_req = false;
volatile bool show_error_screen_req = false;
volatile bool boot_sentinel         = false;
volatile bool activate_audio_out_req        = false;
volatile bool deactivate_audio_out_req      = false;
volatile bool update_audio_out_settings_req = false;
volatile bool activate_audio_in_req         = false;
volatile bool deactivate_audio_in_req       = false;
volatile bool update_audio_in_settings_req  = false;

static bool hmi_is_active                   = false;

// Process messages coming in from A-Cores over rpmsg
static int32_t my_ept_read_cb ( void *payload, uint32_t payload_len, uint32_t src, void *priv )
{
    char str [ payload_len ];
    ( void )memcpy ( ( void * )&str, payload, 3 );
    str [ 2 ] = '\0';

    // PRINTF( "M7 msg: %s\n\r", &str );

    if ( !strcmp ( str, "fh" ) ) { // Flush HMI Request
        flush_hmi_req = true;
    } else if ( !strcmp ( str, "ud" ) ) { // Update Display Request
        update_display_req = true;
    } else if ( !strcmp ( str, "ah" ) ) { // Activate HMI Request
        activate_hmi_req = true;
    } else if ( !strcmp ( str, "dh" ) ) { // Deactivate HMI Request
        deactivate_hmi_req = true;
    } else if ( !strcmp ( str, "bs" ) ) { // Boot Sentinel
        boot_sentinel = true;
    } else if ( !strcmp ( str, "de" ) ) { // Show Dev Mode Boot Screen
        show_dev_screen_req = true;
    } else if ( !strcmp ( str, "tm" ) ) { // Show Term Mode Boot Screen
        show_term_screen_req = true;
    } else if ( !strcmp ( str, "dr" ) ) { // Show Drive Mode Boot Screen
        show_drive_screen_req = true;
    } else if ( !strcmp ( str, "er" ) ) { // Show Error Screen
        show_error_screen_req = true;
    } else if ( !strcmp ( str, "is" ) ) { // Start Audio Input
        activate_audio_in_req = true;
    } else if ( !strcmp ( str, "ie" ) ) { // Stop Audio Input
        deactivate_audio_in_req = true;
    } else if ( !strcmp ( str, "iu" ) ) { // Update Input Settings
        update_audio_in_settings_req = true;
    } else if ( !strcmp ( str, "os" ) ) { // Start Audio Output
        activate_audio_out_req = true;
    } else if ( !strcmp ( str, "oe" ) ) { // Stop Audio Output
        deactivate_audio_out_req = true;
    } else if ( !strcmp ( str, "ou" ) ) { // Update Output Settings
        update_audio_out_settings_req = true;
    }

    return RL_RELEASE;
}

int main ( void )
{
    init_memory( );
    init_rdc( );
    init_pinmux ( );
    init_clock( );
    init_debug_console( );
    

    // Emplace resource table for remoteproc
    copyResourceTable ( );

    // Bring up subsystems
    init_i2c( );
    init_audio ( );
    init_hmi ( );
    init_display ( );

    // Show Drift logo immediately
    draw_boot_screen ( );

    // Scan HMI and flush state to shared mem.
    // (To be read by boot_util to detect boot mode.)
    // Cycle a couple times to stabilize model states before systems need them.
    scan_hmi ( );
    scan_hmi ( );
    flush_hmi ( );
    scan_hmi ( );
    flush_hmi ( );

    // Pause for ~2.5 sec.
    // This process started running at system power-on so we need to
    // wait until Linux has finished bringing up remoteproc.
    SDK_DelayAtLeastUs ( 2500000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY );

    // Once Linux has remoteproc up, we can bring up rpmsg on M7 core which will
    // trigger the Linux rpmsg system to create the endpoint.
    init_rpmsg ( );

    // Once Linux has finished booting and starts executing inittab, it will
    // launch boot_util which will check-in over rpmsg with "bs\0" - boot sentinel.
    // This is super-async, so loop for 10 seconds before timing out.
    int boot_sentinel_counter = 0;
    while ( !boot_sentinel ) {
        PRINTF( "boot_sentinel: %d\n\r", boot_sentinel );
        if ( boot_sentinel_counter++ > 10 ) {
            // Boot sentinel wait has timed out - show sad face and hang
            PRINTF ( "M7 timed-out waiting for boot sentinel\n\r" );
            draw_error_screen ( );
            while ( 1 ) { ; } // Make this more power efficient (processor sleep state?)
        }
        // No boot sentinel yet, wait 1 sec then check again.
        SDK_DelayAtLeastUs ( 1000000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY );
    }

    // boot_util has checked in - Linux has booted and inittab is executing.
    // Assume Linux on A-Core is high-functioning - go operational.
    PRINTF ( "Zero M7 Core going active\n\r" );

    // For testing - config and activate dacs
    // update_audio_out_settings_req = true;
    // activate_audio_out_req = true;

    ////////////////////////////
    // Enter operational mode //
    ////////////////////////////

    // Every 100 microsec (1kHz),
    //  - re-fill used audio I/O buffers
    //  - sample the HMI
    //  - process requested HMI flush
    //  - process requested display update
    // The above 3 items are totally async - this system relies
    // on being able to serve the hmi/display requests in a timely
    // manner based on a fast loop here.
    while ( 1 ) {
        // Refill audio I/O buffers
        // if( audio_buffers_needed( ) ) {
        //     refill_audio_buffers( );
        // }
        if( update_audio_in_settings_req ) {
            update_audio_in_settings_req = false;
            update_adc_config( );
        }
        if( activate_audio_in_req ) {
            activate_audio_in_req = false;
            // activate_audio_in( );
        }
        if( deactivate_audio_in_req ) {
            deactivate_audio_in_req = false;
            // deactivate_audio_in( );
        }
        
        if( update_audio_out_settings_req ) {
            update_audio_out_settings_req = false;
            update_dac_config( );
        }
        if( activate_audio_out_req ) {
            activate_audio_out_req = false;
            activate_audio_out( );
        }
        if( deactivate_audio_out_req ) {
            deactivate_audio_out_req = false;
            // deactivate_audio_out( );
        }
        
        if ( activate_hmi_req ) {
            activate_hmi_req = false;
            hmi_is_active    = true;
        }
        if ( deactivate_hmi_req ) {
            deactivate_hmi_req = false;
            hmi_is_active      = false;
        }
        // If HMI is active, handle requested flush and read the muxes
        if ( hmi_is_active ) {
            // HMI Mux loop
            // This may need to be broken up into smaller pieces to avoid
            // blocking the audio buffer refill cycle
            scan_hmi ( );

            // If HMI Flush has been requested from A-Cores...
            // (Note this is async w/HMI scan cycle and will only
            // be requested by A-Cores every time an audio buffer ends)
            if ( flush_hmi_req ) {
                flush_hmi_req = false;
                // Update HMI model and write to shared mem.
                flush_hmi ( );
            }
        }

        // Handle any direct display requests
        if ( show_error_screen_req ) {
            show_error_screen_req = false;
            draw_error_screen ( );
        }
        if ( show_drive_screen_req ) {
            show_drive_screen_req = false;
            draw_drive_screen ( );
        }
        if ( show_dev_screen_req ) {
            show_dev_screen_req = false;
            draw_dev_screen ( );
        }
        if ( show_term_screen_req ) {
            show_term_screen_req = false;
            draw_term_screen ( );
        }

        // If a display update has been requested from A-Cores...
        // (Note that this is async w/HMI scan cycle and will happen
        // at set display frame rate (~50-100Hz))
        if ( update_display_req ) {
            // PRINTF ( "upd_req\n\r" );
            update_display_req = false;
            update_display ( );
        }
    }
}

void init_memory( void ) {
    /* Disable I cache and D cache */
    if (SCB_CCR_IC_Msk == (SCB_CCR_IC_Msk & SCB->CCR))
    {
        SCB_DisableICache();
    }
    if (SCB_CCR_DC_Msk == (SCB_CCR_DC_Msk & SCB->CCR))
    {
        SCB_DisableDCache();
    }

    /* Disable MPU */
    ARM_MPU_Disable();

    /* Region 0 [0x0000_0000 - 0x4000_0000] : Memory with Device type, not executable, not shareable, non-cacheable. */
    MPU->RBAR = ARM_MPU_RBAR(0, 0x00000000U);
    MPU->RASR = ARM_MPU_RASR(1, ARM_MPU_AP_FULL, 0, 0, 0, 1, 0, ARM_MPU_REGION_SIZE_1GB);

    /* Region 1 TCML[0x0000_0000 - 0x0001_FFFF]: Memory with Normal type, shareable, non-cacheable */
    MPU->RBAR = ARM_MPU_RBAR(1, 0x00000000U);
    MPU->RASR = ARM_MPU_RASR(0, ARM_MPU_AP_FULL, 1, 1, 0, 0, 0, ARM_MPU_REGION_SIZE_128KB);

    /* Region 2 QSPI[0x0800_0000 - 0x0FFF_FFFF]: Memory with Normal type, shareable, non-cacheable */
    MPU->RBAR = ARM_MPU_RBAR(2, 0x08000000U);
    MPU->RASR = ARM_MPU_RASR(0, ARM_MPU_AP_FULL, 1, 1, 0, 0, 0, ARM_MPU_REGION_SIZE_128MB);

    /* Region 3 TCMU[0x2000_0000 - 0x2002_0000]: Memory with Normal type, shareable, non-cacheable */
    MPU->RBAR = ARM_MPU_RBAR(3, 0x20000000U);
    MPU->RASR = ARM_MPU_RASR(0, ARM_MPU_AP_FULL, 1, 1, 0, 0, 0, ARM_MPU_REGION_SIZE_128KB);

    /* Region 4 DDR[0x4000_0000 - 0x8000_0000]: Memory with Normal type, shareable, non-cacheable */
    MPU->RBAR = ARM_MPU_RBAR(4, 0x40000000U);
    MPU->RASR = ARM_MPU_RASR(0, ARM_MPU_AP_FULL, 1, 1, 0, 0, 0, ARM_MPU_REGION_SIZE_1GB);

    /* Region 5 DDR[0x8000_0000 - 0xF000_0000]: Memory with Normal type, shareable, non-cacheable */
    MPU->RBAR = ARM_MPU_RBAR(5, 0x80000000U);
    MPU->RASR = ARM_MPU_RASR(0, ARM_MPU_AP_FULL, 1, 1, 0, 0, 0, ARM_MPU_REGION_SIZE_1GB);

    /*
    * Enable MPU and HFNMIENA feature
    * HFNMIENA ensures that M7 core uses MPU configuration when in hard fault, NMI, and FAULTMASK handlers,
    * otherwise all memory regions are accessed without MPU protection, which has high risks of cacheable,
    * especially for AIPS systems.
    */
    ARM_MPU_Enable(MPU_CTRL_PRIVDEFENA_Msk | MPU_CTRL_HFNMIENA_Msk);

    /* Configure the force_incr programmable bit in GPV_5 of PL301_display, which fixes partial write issue.
    * The AXI2AHB bridge is used for masters that access the TCM through system bus.
    * Please refer to errata ERR050362 for more information */
    /* Only configure the GPV5 if the M core access type is secure. */
    if ((*(uint32_t *)(CSU_SA_ADDR)&CSU_SA_NSN_M_BIT_MASK) == 0U)
    {
        *(uint32_t *)(GPV5_BASE_ADDR + FORCE_INCR_OFFSET) =
            *(uint32_t *)(GPV5_BASE_ADDR + FORCE_INCR_OFFSET) | FORCE_INCR_BIT_MASK;
    }
}

void init_rdc( void ) {
    /* Move M7 core to specific RDC domain 1 */
    rdc_domain_assignment_t assignment = {0};
    uint8_t domainId                   = 0U;

    domainId = RDC_GetCurrentMasterDomainId(RDC);
    
    if ((0x1U & RDC_GetPeriphAccessPolicy(RDC, kRDC_Periph_RDC, domainId)) != 0U)
    {
        assignment.domainId = BOARD_DOMAIN_ID;
        RDC_SetMasterDomainAssignment(RDC, kRDC_Master_M7, &assignment);
        // RDC_SetMasterDomainAssignment(RDC, kRDC_Master_SDMA1_PERIPH, &assignment);
        // RDC_SetMasterDomainAssignment(RDC, kRDC_Master_SDMA1_BURST, &assignment);
        // RDC_SetMasterDomainAssignment(RDC, kRDC_Master_SDMA1_SPBA1, &assignment);
        // RDC_SetMasterDomainAssignment(RDC, kRDC_Master_SDMA3_PERIPH, &assignment);
        // RDC_SetMasterDomainAssignment(RDC, kRDC_Master_SDMA3_BURST, &assignment);
        // RDC_SetMasterDomainAssignment(RDC, kRDC_Master_SDMA3_SPBA2, &assignment);
    }
}

void init_rpmsg ( void )
{
    PRINTF ( "run_rpmsg init\n\r" );
    my_rpmsg             = rpmsg_lite_remote_init ( ( void * )RPMSG_LITE_SHMEM_BASE, RPMSG_LITE_LINK_ID, RL_NO_FLAGS );
    my_rpmsg->link_state = RL_TRUE;

    PRINTF ( "run_rpmsg create ept\n\r" );
    my_ept = rpmsg_lite_create_ept ( my_rpmsg, LOCAL_EPT_ADDR, my_ept_read_cb,
                                     // (void *)&has_received
                                     NULL );

    PRINTF ( "run_rpmsg NS announce\n\r" );
    ( void )rpmsg_ns_announce ( my_rpmsg, my_ept, RPMSG_LITE_NS_ANNOUNCE_STRING, ( uint32_t )RL_NS_CREATE );
}

void init_debug_console ( void ) {
    CLOCK_EnableClock( kCLOCK_Uart1 );
    DbgConsole_Init( 
        1U, 
        115200u, 
        kSerialPort_Uart, 
        CLOCK_GetPllFreq(kCLOCK_SystemPll1Ctrl) / (CLOCK_GetRootPreDivider(kCLOCK_RootUart1)) / (CLOCK_GetRootPostDivider(kCLOCK_RootUart1)) / 10
    );
}