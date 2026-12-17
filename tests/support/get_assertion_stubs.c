// SPDX-License-Identifier: AGPL-3.0-only
/* Generated stubs for the getAssertion host test: every application symbol that
 * cbor_get_assertion.c references but the test does not model aborts if reached. */
#include "picokeys.h"
#include "audit.h"
#include "cbor.h"
#include "ctap.h"
#include "hid/ctap_hid.h"
#include "fido.h"
#include "files.h"
#include "crypto_utils.h"
#include "apdu.h"
#include "cbor_make_credential.h"
#include "credential.h"
#include "u2f_keys.h"
#include "mbedtls/sha256.h"
#include "random.h"
#include <stdlib.h>

CborError COSE_read_key(CborValue *a0, int64_t *a1, int64_t *a2, int64_t *a3, CborByteString *a4, CborByteString *a5) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    abort();
}
const bool _btrue = true, _bfalse = false;
struct apdu apdu = { 0 };
void audit_append(uint8_t a0, uint8_t a1, const uint8_t *a2, size_t a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    abort();
}
void audit_append_run(uint8_t a0, uint8_t a1, const uint8_t *a2, size_t a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    abort();
}
int bump_sign_counter(uint32_t *a0) {
    (void)a0;
    abort();
}
_Bool check_user_presence(void) {
    abort();
}
_Bool check_user_presence_for_credential(_Bool a0) {
    (void)a0;
    abort();
}
void clearPinUvAuthTokenPermissionsExceptLbw(void) {
    abort();
}
void clearUserPresentFlag(void) {
    abort();
}
void clearUserVerifiedFlag(void) {
    abort();
}
int credential_derive_hmac_key(const uint8_t *a0, size_t a1, uint8_t *a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    abort();
}
int credential_derive_large_blob_key(const uint8_t *a0, size_t a1, uint8_t *a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    abort();
}
int credential_derive_resident(const uint8_t *a0, size_t a1, uint8_t *a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    abort();
}
void credential_free(Credential *a0) {
    (void)a0;
}
_Bool credential_is_resident(const uint8_t *a0, size_t a1) {
    (void)a0;
    (void)a1;
    abort();
}
int credential_load(const uint8_t *a0, size_t a1, const uint8_t *a2, Credential *a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    abort();
}
int credential_load_resident(const file_t *a0, const uint8_t *a1, Credential *a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    abort();
}
_Bool credential_resident_id_uses_stable_keys(const uint8_t *a0, size_t a1) {
    (void)a0;
    (void)a1;
    abort();
}
_Bool credential_resident_matches_id(const file_t *a0, const uint8_t *a1, size_t a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    abort();
}
_Bool credential_resident_matches_rp(const file_t *a0, const uint8_t a1[RP_ID_HASH_LEN]) {
    (void)a0;
    (void)a1;
    abort();
}
int credential_resident_verify(const file_t *a0, const uint8_t a1[RP_ID_HASH_LEN], _Bool a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    abort();
}
int credential_verify(uint8_t *a0, size_t a1, const uint8_t *a2, _Bool a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    abort();
}
CTAPHID_FRAME *ctap_req = NULL, *ctap_resp = NULL;
int decrypt(uint8_t a0, const uint8_t *a1, const uint8_t *a2, uint16_t a3, uint8_t *a4) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    abort();
}
int ecdh(uint8_t a0, const mbedtls_ecp_point *a1, uint8_t *a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    abort();
}
file_t *ef_pin = NULL;
int encrypt(uint8_t a0, const uint8_t *a1, const uint8_t *a2, uint16_t a3, uint8_t *a4) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    abort();
}
mbedtls_ecp_group_id fido_curve_to_mbedtls(int a0) {
    (void)a0;
    abort();
}
int fido_load_key(int a0, const uint8_t *a1, mbedtls_ecp_keypair *a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    abort();
}
file_t *file_search(const uint16_t a0) {
    (void)a0;
    abort();
}
_Bool getUserPresentFlagValue(void) {
    abort();
}
_Bool getUserVerifiedFlagValue(void) {
    abort();
}
bool keydev_unlocked = false;
pinUvAuthToken_t paut = { 0 };
int random_fill_iterator(void *a0, unsigned char *a1, size_t a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    abort();
}
char *rp_id = NULL, *user_name = NULL, *display_name = NULL;
int verify(uint8_t a0, const uint8_t *a1, const uint8_t *a2, uint16_t a3, uint8_t *a4) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    abort();
}
int verify_hmac_secret(uint8_t a0, const uint8_t *a1, const uint8_t *a2, uint16_t a3, const uint8_t *a4, uint16_t a5) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    abort();
}
