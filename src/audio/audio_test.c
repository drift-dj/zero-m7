#include <stdint.h>
#include <math.h>

#include "dsp/fast_math_functions.h"
#include "fsl_debug_console.h"
#include "audio_type.h"



float gen_sine_float( float freq, float phase, int samples, float * buf, int stride, int offset ) {
    float p = phase;
    float inc = freq / 44100.0f;
    for( int i=0; i<samples; i++ ) {
        p += freq;
        if( p > 1.0f ) { p -= 1.0f; }
        buf[ (i*stride)+offset ] = arm_sin_f32( p ) * __FLT_MAX__;
    }
    return p;
}

float gen_sine_s16( float freq, float phase, int samples, int16_t * buf, int stride, int offset ) {
    float p = phase;
    float inc = freq / 44100.0f;
    for( int i=0; i<samples; i++ ) {
        p += freq;
        if( p > 1.0f ) { p -= 1.0f; }
        buf[ (i*stride)+offset ] = (int16_t)arm_sin_f32( p ) * INT16_MAX;
    }
    return p;
}

float gen_sine_u16( float freq, float phase, int samples, uint16_t * buf, int stride, int offset ) {
    float p = phase;
    float inc = freq / 44100.0f;
    for( int i=0; i<samples; i++ ) {
        p += freq;
        if( p > 1.0f ) { p -= 1.0f; }
        buf[ (i*stride)+offset ] = arm_sin_f32( p );
    }
    return p;
}

float gen_sine_s32( float freq, float phase, int samples, int32_t * buf, int stride, int offset ) {
    float p = phase;
    float inc = freq / 44100.0f;
    for( int i=0; i<samples; i++ ) {
        p += freq;
        if( p > 1.0f ) { p -= 1.0f; }
        buf[ (i*stride)+offset ] = (int32_t)arm_sin_f32( p ) * INT32_MAX;
    }
    return p;
}

float gen_sine_u32( float freq, float phase, int samples, uint32_t * buf, int stride, int offset ) {
    float p = phase;
    float inc = freq / 44100.0f;
    for( int i=0; i<samples; i++ ) {
        // p += freq;
        p += inc;
        if( p > 1.0f ) { p -= 1.0f; }
        buf[ (i*stride)+offset ] = (arm_sin_f32( p ) * INT32_MAX) + INT32_MAX;
        PRINTF( "%1.1f ", p );
    }
    return p;
}
