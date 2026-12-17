// SPDX-License-Identifier: AGPL-3.0-only
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "picokeys.h"
#undef ENABLE_EMULATION
static file_t storage;
file_t *ef_phy = &storage;
static uint8_t stored[PHY_MAX_SIZE];
static uint32_t stored_size;
bool file_has_data(const file_t *file) {
    assert(file == ef_phy);
    return stored_size != 0;
}
uint8_t *file_get_data(const file_t *file) {
    assert(file == ef_phy);
    return stored;
}
uint32_t file_get_size(const file_t *file) {
    assert(file == ef_phy);
    return stored_size;
}
int file_put_data(file_t *file, const_byte_array_t data) {
    assert(file == ef_phy && data.len <= sizeof(stored));
    memcpy(stored, data.data, data.len);
    stored_size = (uint32_t)data.len;
    return PICOKEYS_OK;
}
void flash_commit(void) {
}
int phy_load(void);
#include "../pico-keys-sdk/src/fs/phy.c"

static int parse(const uint8_t *bytes, size_t len, phy_data_t *out) {
    return phy_unserialize_data(CONST_BYTE_ARRAY(bytes, len), out);
}

static void store(const uint8_t *bytes, size_t len) {
    memcpy(stored, bytes, len);
    stored_size = (uint32_t)len;
}

// The state phy_init must leave behind when nothing usable is stored.
static void expected_defaults(phy_data_t *expected) {
    memset(expected, 0, sizeof(*expected));
    expected->enabled_usb_itf = PHY_USB_ITF_ALL;
    expected->enabled_usb_itf_present = true;
    expected->led_order = PHY_LED_ORDER_RGB;
    phy_led_defaults(expected);
}

// Unknown tags (0x7E with a value, 0x7F empty) sit between known tags.
static const uint8_t with_unknown[] = {
    PHY_UP_BTN, 1, 30, 0x7E, 3, 0xAA, 0xBB, 0xCC, PHY_LED_GPIO, 1, 16, 0x7F, 0, PHY_ENABLED_USB_ITF, 1, PHY_USB_ITF_HID,
};

int main(void) {
    phy_data_t out, expected;
    expected_defaults(&expected);

    // Host writes (phy_unserialize_data) stay strict: an unknown tag is rejected, as before.
    assert(parse(with_unknown, sizeof(with_unknown), &out) == PICOKEYS_WRONG_DATA);
    const uint8_t only_unknown[] = { 0x7E, 2, 1, 2 };
    assert(parse(only_unknown, sizeof(only_unknown), &out) == PICOKEYS_WRONG_DATA);
    const uint8_t known_only[] = { PHY_UP_BTN, 1, 30, PHY_ENABLED_USB_ITF, 1, PHY_USB_ITF_HID };
    assert(parse(known_only, sizeof(known_only), &out) == PICOKEYS_OK);
    assert(out.up_btn_present && out.up_btn == 30);
    assert(out.enabled_usb_itf_present && out.enabled_usb_itf == PHY_USB_ITF_HID);

    // Truncated or overrunning TLVs fail, whether the tag is known or not.
    const uint8_t unknown_overrun[] = { PHY_UP_BTN, 1, 30, 0x7E, 5, 0xAA, 0xBB };
    assert(parse(unknown_overrun, sizeof(unknown_overrun), &out) == PICOKEYS_WRONG_DATA);
    const uint8_t known_overrun[] = { PHY_UP_BTN, 2, 30 };
    assert(parse(known_overrun, sizeof(known_overrun), &out) == PICOKEYS_WRONG_DATA);
    const uint8_t dangling_tag[] = { PHY_UP_BTN, 1, 30, 0x7E };
    assert(parse(dangling_tag, sizeof(dangling_tag), &out) == PICOKEYS_WRONG_DATA);

    // Validation of known tags is unchanged: a wrong length is still rejected.
    const uint8_t bad_known[] = { PHY_UP_BTN, 2, 30, 1 };
    assert(parse(bad_known, sizeof(bad_known), &out) == PICOKEYS_WRONG_DATA);

    // Stored config (load path): unknown tags are skipped and the known tags around them apply.
    store(with_unknown, sizeof(with_unknown));
    assert(phy_init() == PICOKEYS_OK);
    assert(phy_data.up_btn_present && phy_data.up_btn == 30);
    assert(phy_data.led_gpio_present && phy_data.led_gpio == 16);
    assert(phy_data.enabled_usb_itf_present && phy_data.enabled_usb_itf == PHY_USB_ITF_HID);
    assert(stored_size == sizeof(with_unknown) && memcmp(stored, with_unknown, sizeof(with_unknown)) == 0);

    // A stored config holding only an unknown tag loads with the normal defaults.
    store(only_unknown, sizeof(only_unknown));
    assert(phy_init() == PICOKEYS_OK);
    assert(memcmp(&phy_data, &expected, sizeof(expected)) == 0);

    // A truncated stored TLV still fails, and phy_init boots from the defaults without touching the file.
    const uint8_t stored_overrun[] = { PHY_UP_BTN, 1, 30, 0x7E, 5, 0xAA, 0xBB };
    store(stored_overrun, sizeof(stored_overrun));
    assert(phy_init() == PICOKEYS_WRONG_DATA);
    assert(memcmp(&phy_data, &expected, sizeof(expected)) == 0);
    assert(stored_size == sizeof(stored_overrun) && memcmp(stored, stored_overrun, sizeof(stored_overrun)) == 0);

    // A stored config that was half-parsed before failing (vidpid and up_btn read, led_gpio truncated).
    const uint8_t stored_partial[] = {
        PHY_VIDPID, 4, 0x50, 0x10, 0x01, 0x16, PHY_UP_BTN, 1, 30, PHY_LED_GPIO, 1,
    };
    store(stored_partial, sizeof(stored_partial));
    assert(phy_init() == PICOKEYS_WRONG_DATA);
    assert(memcmp(&phy_data, &expected, sizeof(expected)) == 0);
    assert(!phy_data.up_btn_present && !phy_data.vidpid_present);
    assert(stored_size == sizeof(stored_partial) && memcmp(stored, stored_partial, sizeof(stored_partial)) == 0);

    puts(
        "PASS: host PHY writes reject unknown tags; stored config skips them; truncated config falls back to defaults");
    return 0;
}
