// SPDX-License-Identifier: AGPL-3.0-only
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#define _BOARD_H_
static uint32_t now;
static uint32_t board_millis(void) {
    return now;
}
#include "picokeys.h"
#undef ENABLE_EMULATION
phy_data_t phy_data;
#include "../pico-keys-sdk/src/button.c"
queue_t usb_to_card_q;
bool is_busy(void) {
    return false;
}
void led_set_mode(uint32_t m) {
    (void)m;
}
uint32_t led_get_mode(void) {
    return MODE_MOUNTED;
}
void led_notify(led_notification_t n, uint8_t c, uint32_t on, uint32_t off) {
    (void)n;
    (void)c;
    (void)on;
    (void)off;
}
int signal_emit(signal_code_t code) {
    (void)code;
    return 0;
}
int signal_emit_param(signal_code_t code, void *data) {
    (void)code;
    (void)data;
    return 0;
}

int main(void) {
    // No up_btn in the PHY: the default window applies, whatever stale value is left behind.
    phy_data.up_btn_present = false;
    phy_data.up_btn = 0;
    assert(button_timeout_seconds() == 60);
    phy_data.up_btn = 45;
    assert(button_timeout_seconds() == 60);
    assert(button_timeout_from_config(false, 45) == BUTTON_DEFAULT_TIMEOUT_SECONDS);

    // An explicitly configured up_btn is used as-is, including an explicit 0.
    phy_data.up_btn_present = true;
    phy_data.up_btn = 30;
    assert(button_timeout_seconds() == 30);
    phy_data.up_btn = 0;
    assert(button_timeout_seconds() == 0);
    assert(button_timeout_from_config(true, 0) == 0);

    puts("PASS: default 60-second button window when up_btn is absent, configured value kept");
    return 0;
}
