// SPDX-License-Identifier: AGPL-3.0-only
#include <assert.h>
#include "picokeys.h"
#include "ctap.h"
#include "ctap2_cbor.h"
#include "fido.h"
#include "mbedtls/md.h"

pinUvAuthToken_t paut;
static unsigned invalidations;
void fido_object_authorization_session_invalidate(void) { ++invalidations; }

int main(void) {
    uint8_t key[32] = {1}, msg[] = {3, 4}, mac[32];
    assert(mbedtls_md_hmac(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256),
                           key, sizeof(key), msg, sizeof(msg), mac) == 0);
    paut.data = key;
    paut.len = sizeof(key);
    assert(verify_paut(1, msg, sizeof(msg), mac, 16) != 0);
    paut.in_use = true;
    assert(verify_paut(1, msg, sizeof(msg), mac, 16) == 0);
    assert(verify_paut(2, msg, sizeof(msg), mac, 32) == 0);
    assert(verify_paut(1, msg, sizeof(msg), mac, 32) != 0);
    assert(verify_paut(2, msg, sizeof(msg), mac, 16) != 0);
    assert(verify_paut(3, msg, sizeof(msg), mac, 32) != 0);
    paut.permissions = CTAP_PERMISSION_CM;
    clearPinUvAuthTokenPermissionsExceptLbw();
    assert(paut.permissions == 0 && invalidations == 1);
    paut.permissions = CTAP_PERMISSION_LBW | CTAP_PERMISSION_CM;
    clearPinUvAuthTokenPermissionsExceptLbw();
    assert(paut.permissions == CTAP_PERMISSION_LBW && invalidations == 2);
    return 0;
}
