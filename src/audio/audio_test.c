#include <stdint.h>
#include <math.h>

#include "fsl_debug_console.h"
#include "audio_type.h"



float gen_sine_float( float freq, float phase, int samples, float * buf, int stride, int offset ) {
    float p = phase;
    float inc = freq / 44100.0f;
    for( int i=0; i<samples; i++ ) {
        p += freq;
        if( p > 1.0f ) { p -= 1.0f; }
        buf[ (i*stride)+offset ] = sin( p ) * __FLT_MAX__;
    }
    return p;
}

float gen_sine_s16( float freq, float phase, int samples, int16_t * buf, int stride, int offset ) {
    float p = phase;
    float inc = freq / 44100.0f;
    for( int i=0; i<samples; i++ ) {
        p += freq;
        if( p > 1.0f ) { p -= 1.0f; }
        buf[ (i*stride)+offset ] = (int16_t)sin( p ) * INT16_MAX;
    }
    return p;
}

float gen_sine_u16( float freq, float phase, int samples, uint16_t * buf, int stride, int offset ) {
    float p = phase;
    float inc = freq / 44100.0f;
    for( int i=0; i<samples; i++ ) {
        p += freq;
        if( p > 1.0f ) { p -= 1.0f; }
        buf[ (i*stride)+offset ] = sin( p );
    }
    return p;
}

float gen_sine_s32( float freq, float phase, int samples, int32_t * buf, int stride, int offset ) {
    float p = phase;
    float inc = freq / 44100.0f;
    for( int i=0; i<samples; i++ ) {
        p += freq;
        if( p > 1.0f ) { p -= 1.0f; }
        buf[ (i*stride)+offset ] = (int32_t)sin( p ) * INT32_MAX;
    }
    return p;
}

float gen_sine_u32( float freq, float phase, int samples, uint32_t * buf, int stride, int offset ) {
    float p = phase;
    float inc = freq / 44100.0f;
    for( int i=0; i<samples; i++ ) {
        p += freq;
        if( p > 1.0f ) { p -= 1.0f; }
        buf[ (i*stride)+offset ] = sin( p );
    }
    return p;
}
