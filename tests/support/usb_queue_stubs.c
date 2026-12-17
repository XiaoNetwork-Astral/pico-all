// SPDX-License-Identifier: AGPL-3.0-only
// Host test definitions of the USB-side objects that apdu.c references. The APDU transport
// test drives apdu_process()/apdu_finish() directly and never starts the core-1 loop, so the
// queues stay empty and the core-1 hook does nothing.
#include "picokeys.h"
#include "usb.h"

queue_t usb_to_card_q = {0};
queue_t card_to_usb_q = {0};
volatile uint16_t finished_data_size = 0;
void card_init_core1(void) {}
