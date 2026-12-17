// SPDX-License-Identifier: AGPL-3.0-only
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "../src/fido/cbor_get_assertion.c"

// Device state and U2F lookup seen by the PIN gate; the rest of the FIDO stack is stubbed in
// support/get_assertion_stubs.c.
static bool pin_set = true;
static int u2f_lookups = 0;
bool file_has_data(const file_t *file) {
    (void)file;
    return pin_set;
}
uint8_t get_opts(void) {
    return 0;
}
int u2f_load_key(const uint8_t app[32], const uint8_t *handle, size_t len, mbedtls_ecp_keypair *key) {
    (void)app;
    (void)handle;
    (void)len;
    (void)key;
    u2f_lookups++;
    return PICOKEYS_OK;
}

// Request: rpId, clientDataHash, and an allowList with one public-key entry when with_handle is set.
static size_t build_request(uint8_t *buf, size_t cap, bool with_handle) {
    static const uint8_t handle[KEY_HANDLE_LEN] = { 0x42 };
    static const uint8_t hash[32] = { 0 };
    CborEncoder enc, map, list, item;
    cbor_encoder_init(&enc, buf, cap, 0);
    assert(cbor_encoder_create_map(&enc, &map, 3) == CborNoError);
    assert(cbor_encode_uint(&map, 1) == CborNoError);
    assert(cbor_encode_text_string(&map, "example.com", 11) == CborNoError);
    assert(cbor_encode_uint(&map, 2) == CborNoError);
    assert(cbor_encode_byte_string(&map, hash, sizeof(hash)) == CborNoError);
    assert(cbor_encode_uint(&map, 3) == CborNoError);
    assert(cbor_encoder_create_array(&map, &list, with_handle ? 1 : 0) == CborNoError);
    if (with_handle) {
        assert(cbor_encoder_create_map(&list, &item, 2) == CborNoError);
        assert(cbor_encode_text_string(&item, "type", 4) == CborNoError);
        assert(cbor_encode_text_string(&item, "public-key", 10) == CborNoError);
        assert(cbor_encode_text_string(&item, "id", 2) == CborNoError);
        assert(cbor_encode_byte_string(&item, handle, sizeof(handle)) == CborNoError);
        assert(cbor_encoder_close_container(&list, &item) == CborNoError);
    }
    assert(cbor_encoder_close_container(&map, &list) == CborNoError);
    assert(cbor_encoder_close_container(&enc, &map) == CborNoError);
    return cbor_encoder_get_buffer_size(&enc, buf);
}

int main(void) {
    uint8_t with_handle[256], without_handle[256];
    size_t n_handle = build_request(with_handle, sizeof(with_handle), true);
    size_t n_empty = build_request(without_handle, sizeof(without_handle), false);

    // PIN set, device locked, no pinUvAuthParam: a valid U2F handle in allowList must not bypass the PIN.
    pin_set = true;
    keydev_unlocked = false;
    assert(cbor_get_assertion(with_handle, n_handle, false) == CTAP2_ERR_PUAT_REQUIRED);
    assert(u2f_lookups == 0);
    assert(cbor_get_assertion(without_handle, n_empty, false) == CTAP2_ERR_PUAT_REQUIRED);

    puts("PASS: getAssertion with PIN set and locked returns PUAT_REQUIRED even with a U2F handle in allowList");
    return 0;
}
