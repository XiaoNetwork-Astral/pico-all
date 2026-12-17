// SPDX-License-Identifier: AGPL-3.0-only
// Host test stubs for USB-side modules that usb.c calls but the USB reboot test does not exercise.
// The CCID driver, ATR table and emulation task are replaced; usb.c itself is compiled from source.
#include <stdint.h>
#include <pthread.h>
#include "picokeys.h"

pthread_t hcore0, hcore1; // Owned by emulation.c in the full emulation build.

void ccid_init(void) {}
int set_atr(void) { return PICOKEYS_OK; }
void emul_task(void) {}
