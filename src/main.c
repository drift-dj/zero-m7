/*
 * Copyright (c) 2015, Freescale Semiconductor, Inc.
 * Copyright 2016-2020 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>

#include "fsl_debug_console.h"
#include "nxp/core/boards/evkmimx8mn/board.h"
#include "pin_mux.h"
#include "fsl_rdc.h"

#include "shared_mem.h"

#include "rsc_table.h"

#include "audio_type.h"
#include "clock_type.h"
#include "display_type.h"
#include "hmi_type.h"
#include "i2c_type.h"

void init_memory( void );
void init_rdc( void );
void init_debug_console ( void );

zdj_shared_audio_state_t * shared_audio_state;
zdj_domain_boot_state_t * shared_domain_boot_state_model;
zdj_shared_msg_buffer_t * shared_msg_buffer;

int prev_miss_count;
bool miss_needs_mute;

int main ( void )
{
    init_memory( );
    init_rdc( );
    init_pinmux ( );
    init_clock( );
    init_debug_console( );
    
    // Emplace resource table for remoteproc
    copyResourceTable ( );

    shared_domain_boot_state_model = ( zdj_domain_boot_state_t * ) ZDJ_SHARED_DOMAIN_BOOT_STATE_ADDR;

    // boot_state->fac_reset is set by u-boot if user commands a factory reset.
    // We need to display the factory reset screen in that case.
    PRINTF( "factory_reset command: %d\n\r", shared_domain_boot_state_model->fac_reset );
    // memset( shared_domain_boot_state_model, 0, sizeof( zdj_domain_boot_state_t ) );
    // shared_domain_boot_state_model->m_avail = 1;
    // shared_domain_boot_state_model->m_flags |= ZDJ_DOMAIN_BOOT_M_POWER_ON_MASK;

    // Bring up subsystems
    init_i2c( );
    // shared_domain_boot_state_model->m_flags |= ZDJ_DOMAIN_BOOT_M_I2C_AVAIL_MASK;
    
    init_audio ( );
    // shared_domain_boot_state_model->m_flags |= ZDJ_DOMAIN_BOOT_M_AUDIO_AVAIL_MASK;

    init_hmi ( );
    // shared_domain_boot_state_model->m_flags |= ZDJ_DOMAIN_BOOT_M_HMI_AVAIL_MASK;

    init_display ( );
    if( shared_domain_boot_state_model->fac_reset ) {
        SDK_DelayAtLeastUs ( 200000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY );
        draw_boot_screen ( 0, 0, 0, 0, 0, 0 );
        SDK_DelayAtLeastUs ( 200000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY );
        draw_fac_reset_screen ( );
        SDK_DelayAtLeastUs ( 200000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY );
        draw_fac_reset_screen ( );
        SDK_DelayAtLeastUs ( 200000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY );
    } else {
        draw_boot_screen ( 
            shared_domain_boot_state_model->build_major,
            shared_domain_boot_state_model->build_minor,
            shared_domain_boot_state_model->build_hotfix,
            shared_domain_boot_state_model->build_build,
            shared_domain_boot_state_model->bootloader_major,
            shared_domain_boot_state_model->bootloader_minor
        );

        // Show bootloader.bin version - set by u-boot script
        PRINTF( "bootloader v: %d.%d.%d.r%d\n\r", 
            shared_domain_boot_state_model->build_major,
            shared_domain_boot_state_model->build_minor,
            shared_domain_boot_state_model->build_hotfix,
            shared_domain_boot_state_model->build_build 
        );
    }

    // shared_domain_boot_state_model->m_flags |= ZDJ_DOMAIN_BOOT_M_DISPLAY_AVAIL_MASK;

    // Set M-Core's boot state

    // Once Linux has finished booting and starts executing inittab, it will
    // launch boot_util which will check-in over rpmsg with "bs\0" - boot sentinel.
    // This is super-async, so loop for 10 seconds before timing out.
    int a_avail_counter = 0;
    int a_avail_timeout = 50; // .2 * 50 = 10 sec.
    while ( !shared_domain_boot_state_model->a_avail ) {
        // Pause before next check or timeout
        if ( a_avail_counter++ < a_avail_timeout ) {
            // Wait .2 sec then check again.
            SDK_DelayAtLeastUs ( 200000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY );
        } else {
            // Boot sentinel wait has timed out - show sad face and hang
            PRINTF ( "M7 timed-out waiting for boot sentinel\n\r" );
            draw_error_screen ( );
            while ( 1 ) { SDK_DelayAtLeastUs ( 10000000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY ); } // Make this more power efficient (processor sleep state?)
        }
    }

    shared_msg_buffer = ( zdj_shared_msg_buffer_t * )ZDJ_SHARED_MSG_BUF_ADDR;
    memset( shared_msg_buffer, 0, sizeof( zdj_shared_msg_buffer_t ) );

    shared_audio_state = ( zdj_shared_audio_state_t * )ZDJ_SHARED_AUDIO_STATE_ADDR;
    memset( shared_audio_state, 0, sizeof( zdj_shared_audio_state_t ) );

    // boot_util has checked in - Linux has booted and inittab is executing.
    // Assume Linux on A-Core is high-functioning - go operational.
    PRINTF ( "Zero M7 Core going active\n\r" );

    prev_miss_count = 0;
    miss_needs_mute = false;
    ////////////////////////////
    // Enter operational mode //
    ////////////////////////////
    //  - re-fill used audio I/O buffers
    //  - process requested display update
    // The above are totally async - this system relies
    // on being able to serve the audio/display requests in a timely
    // manner based on a fast loop here.
    while ( 1 ) {

        if( shared_audio_state->dac_needs_samples &&
            shared_audio_state->adc_has_samples ) {
        // if( shared_audio_state->dac_needs_samples ) {
            // PRINTF( "n\n\r" );
            shared_audio_state->dac_needs_samples = false;
            shared_audio_state->adc_has_samples = false;

            // // Check for any misses
            // if( shared_audio_state->miss_count > prev_miss_count ) {
            //     // prev_miss_count = shared_audio_state->miss_count;
            //     miss_needs_mute = true;
            // } else {
            //     miss_needs_mute = false;
            // }

            // Update cycle count info for A53 cores
            shared_audio_state->cycle_count++;
            shared_audio_state->miss_count++;
            shared_audio_state->audio_watchdog++;

            // Copy ADC samples to shared audio state
            volatile int32_t * adc_buffer = (shared_audio_state->adc_back_buf == 0) ? adc_buf_0 : adc_buf_1;
            memcpy( ZDJ_SHARED_ADC_BUF, (volatile int32_t *)adc_buffer, shared_audio_state->buffer_len * 8 * sizeof(int32_t) );

            // // Copy DAC samples from shared audio state
            int32_t * dac_buffer = (shared_audio_state->dac_back_buf == 0) ? dac_buf_0 : dac_buf_1;
            if( shared_audio_state->audio_watchdog > 5 ) {
                // PRINTF( "m: %d %d\n\r", shared_audio_state->miss_count, prev_miss_count );
                // PRINTF( "MUTING BASED ON WATCHDOG MISS\n\r" );
            //     prev_miss_count = shared_audio_state->miss_count;
            //     miss_needs_mute = false;
                memset( dac_buf_0, 0, shared_audio_state->buffer_len * 4 * sizeof(int32_t) );
                memset( dac_buf_1, 0, shared_audio_state->buffer_len * 4 * sizeof(int32_t) );
            } else {
                memcpy( dac_buffer, ZDJ_SHARED_DAC_BUF, shared_audio_state->buffer_len * 4 * sizeof(int32_t) );
            }
            
            // print_shared_audio_state_debug( );
            
            // // Tell the A core that there's an update
            shared_audio_state->cycle_ready = true;
        }
        if( shared_msg_buffer->update_audio_cfg_req ) { 
            shared_msg_buffer->update_audio_cfg_req = false;
            // Reset DACs + ADCs w/ settings in shared audio_buf_state
            configure_audio( shared_audio_state );
            print_shared_audio_state_debug( );
        }

        if( shared_msg_buffer->activate_audio_req ) { 
            PRINTF ( "activate audio\n\r" );
            shared_msg_buffer->activate_audio_req = false;
            shared_audio_state->cycle_count = 0;
            shared_audio_state->miss_count = 0;
            
            start_audio( );

            print_shared_audio_state_debug( );
        }

        if( shared_msg_buffer->deactivate_audio_req ) { 
            PRINTF ( "deactivate audio\n\r" );
            shared_msg_buffer->deactivate_audio_req = false;
            stop_audio( );

            print_shared_audio_state_debug( );
        }

        // Handle any direct display requests
        if ( shared_msg_buffer->show_error_screen_req ) {
            shared_msg_buffer->show_error_screen_req = false;
            draw_error_screen ( );
        }

        // If a display update has been requested from A-Cores...
        // (Note that this is async w/HMI scan cycle and will happen
        // at set display frame rate (~50-100Hz))
        if ( shared_msg_buffer->update_display_req ) {
            shared_msg_buffer->update_display_req = false;
            update_display ( );
        }

        // Handle an update to ssd1322's config
        if( shared_msg_buffer->display_cfg_req ) { 
            shared_msg_buffer->display_cfg_req = false;
            // Send cfg buf to screen
        }

        // Sample the next pot from the max11601
        update_hmi_pot_scan( );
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

    // M7/A53 share Domain 0
    // rdc_domain_assignment_t assignment = {0};
    // assignment.domainId = 0U; // M7 domain ID

    // M7 to domain id
    // RDC_SetMasterDomainAssignment(RDC, kRDC_Master_M7, &assignment);

    // SDMA3 to M7-owned
    // SDMA5 to M7-owned

    // AV Buffer memory shared between M7/A53 domains

    // AV Buffer memory r/w access to M7 + A53 domains




    // M7 = Domain 1, A53 = Domain 0


    // // /* Move M7 core to specific RDC domain 1 */
    // rdc_domain_assignment_t assignment = {0};
    // uint8_t domainId                   = 0U;

    // domainId = RDC_GetCurrentMasterDomainId(RDC);
    
    // if ((0x1U & RDC_GetPeriphAccessPolicy(RDC, kRDC_Periph_RDC, domainId)) != 0U)
    // {
        // PRINTF( "assigning domains: %d\n\r", domainId );
        // assignment.domainId = BOARD_DOMAIN_ID;
        // RDC_SetMasterDomainAssignment(RDC, kRDC_Master_M7, &assignment);
        // RDC_SetMasterDomainAssignment(RDC, kRDC_Master_SDMA1_PERIPH, &assignment);
        // RDC_SetMasterDomainAssignment(RDC, kRDC_Master_SDMA1_BURST, &assignment);
        // RDC_SetMasterDomainAssignment(RDC, kRDC_Master_SDMA1_SPBA1, &assignment);
        // RDC_SetMasterDomainAssignment(RDC, kRDC_Master_SDMA3_PERIPH, &assignment);
        // RDC_SetMasterDomainAssignment(RDC, kRDC_Master_SDMA3_BURST, &assignment);
        // RDC_SetMasterDomainAssignment(RDC, kRDC_Master_SDMA3_SPBA2, &assignment);
        // RDC_SetMasterDomainAssignment(RDC, kRDC_Master_SDMA2_PERIPH, &assignment);
        // RDC_SetMasterDomainAssignment(RDC, kRDC_Master_SDMA2_BURST, &assignment);
        // RDC_SetMasterDomainAssignment(RDC, kRDC_Master_SDMA2_SPBA2, &assignment);
    // }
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