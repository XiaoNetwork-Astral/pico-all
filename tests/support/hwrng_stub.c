// SPDX-License-Identifier: AGPL-3.0-only
// Host stand-in for the RP2350 ring-oscillator driver. random.c stays real and draws its bytes
// from here; the generator is a fixed-seed xorshift, so host runs are reproducible.
#include "hwrng.h"

static uint64_t state = 0x9e3779b97f4a7c15ull;

static uint8_t next_byte(void) {
    state ^= state << 13;
    state ^= state >> 7;
    state ^= state << 17;
    return (uint8_t)(state >> 24);
}

void hwrng_init(byte_array_t buffer) { (void)buffer; }
size_t hwrng_read(byte_array_t buffer) {
    for (size_t i = 0; i < buffer.len; i++) buffer.data[i] = next_byte();
    return buffer.len;
}
void hwrng_flush(void) {}
void hwrng_wait_full(void) {}
void *hwrng_task(void) { return NULL; }
uint32_t hwrng_get(void) {
    uint32_t v = 0;
    for (int i = 0; i < 4; i++) v = (v << 8) | next_byte();
    return v;
}
