// SPDX-License-Identifier: AGPL-3.0-only
#include <assert.h>
#include "piv.h"
#include "object_container_store.h"
#include "object_provider.h"
#include "openpgp_vault.h"

struct apdu apdu;
static file_entry_t entries[64];
file_entry_t *file_entries = entries;
const file_entry_t *file_last;
static file_t dynamic[16];
static unsigned count, dynamic_count, deleted, initialized, pgp_scans, vault_piv, vault_pgp;
static uint16_t fail_delete;
static uint8_t bytes[80][66];
bool has_pw1, has_pw2, has_pw3, has_rc, has_pwpiv;
uint8_t session_pw1[32], session_pw3[32], session_rc[32], session_pwpiv[32], dek[IV_SIZE + 32];

uint32_t file_get_size(const file_t *f) { return f && f->data ? f->data[0] : 0; }
uint8_t *file_get_data(const file_t *f) { return f && f->data ? f->data + 2 : NULL; }
bool file_has_data(const file_t *f) { return file_get_size(f) != 0; }
uint8_t file_get_type(const file_t *f) { (void)f; return FILE_DATA_FLASH; }
file_t *file_search_by_fid(uint16_t fid, const file_t *parent, uint8_t sp) {
    (void)parent; (void)sp;
    for (unsigned i = 0; i < count; i++) if (entries[i].fid == fid) return &entries[i].file;
    for (unsigned i = 0; i < dynamic_count; i++) if (dynamic[i].fid == fid) return &dynamic[i];
    return NULL;
}
file_t *file_search(uint16_t fid) { return file_search_by_fid(fid, NULL, SPECIFY_EF); }
int file_put_data(file_t *f, const_byte_array_t data) {
    assert(f && f->data && data.len <= 64);
    f->data[0] = data.len;
    memcpy(f->data + 2, data.data, data.len);
    return PICOKEYS_OK;
}
file_delete_result_t file_delete_no_commit_parts(file_t *f) {
    if (f->fid == fail_delete) return (file_delete_result_t){PICOKEYS_EXEC_ERROR, PICOKEYS_OK};
    f->data[0] = 0; deleted++;
    return (file_delete_result_t){PICOKEYS_OK, PICOKEYS_OK};
}
void file_for_each_dynamic(file_iter_cb cb, void *ctx) {
    for (unsigned i = 0; i < dynamic_count; i++) if (!cb(&dynamic[i], ctx)) break;
}
void flash_commit(void) {}
// These container write operations are outside the reset path under test.
bool flash_commit_sync(uint32_t ms) { (void)ms; assert(false); return false; }
// Object-container and policy hooks used by key_container.c. The reset path under test must not
// reach them; each stub traps so that a regression which does reach one fails loudly.
int file_object_container_load(const file_object_container_layout_t *layout, uint32_t container_id, const file_object_container_crypto_t *primary, const file_object_container_crypto_t *legacy, file_object_container_state_t *state) {
    (void)layout; (void)container_id; (void)primary; (void)legacy; (void)state;
    assert(false); return PICOKEYS_EXEC_ERROR;
}
int file_object_container_validate(const file_object_container_layout_t *layout, uint32_t container_id, const file_object_container_candidate_t *candidate, const file_object_record_protector_t *protector) {
    (void)layout; (void)container_id; (void)candidate; (void)protector;
    assert(false); return PICOKEYS_EXEC_ERROR;
}
int file_object_container_object_size(const file_object_container_layout_t *layout, uint32_t container_id, uint16_t object_type, uint16_t object_tag, const file_object_container_crypto_t *primary, const file_object_container_crypto_t *legacy, file_object_container_access_t access, void *access_ctx, uint32_t *object_size) {
    (void)layout; (void)container_id; (void)object_type; (void)object_tag; (void)primary; (void)legacy; (void)access; (void)access_ctx; (void)object_size;
    assert(false); return PICOKEYS_EXEC_ERROR;
}
int file_object_container_read(const file_object_container_layout_t *layout, uint32_t container_id, uint16_t object_type, uint16_t object_tag, const file_object_container_crypto_t *primary, const file_object_container_crypto_t *legacy, file_object_container_access_t access, void *access_ctx, byte_buffer_t *data) {
    (void)layout; (void)container_id; (void)object_type; (void)object_tag; (void)primary; (void)legacy; (void)access; (void)access_ctx; (void)data;
    assert(false); return PICOKEYS_EXEC_ERROR;
}
int file_object_container_update(const file_object_container_layout_t *layout, uint32_t container_id, const file_object_container_write_t *writes, size_t write_count, const file_object_container_crypto_t *primary, const file_object_container_crypto_t *legacy) {
    (void)layout; (void)container_id; (void)writes; (void)write_count; (void)primary; (void)legacy;
    assert(false); return PICOKEYS_EXEC_ERROR;
}
int file_object_container_delete(const file_object_container_layout_t *layout, uint32_t container_id, const file_object_container_crypto_t *primary, const file_object_container_crypto_t *legacy) {
    (void)layout; (void)container_id; (void)primary; (void)legacy;
    assert(false); return PICOKEYS_EXEC_ERROR;
}
const file_object_authenticator_t *openpgp_object_manifest_authenticator(void) { assert(false); return NULL; }
const file_object_record_protector_t *openpgp_object_record_protector(void) { assert(false); return NULL; }
const file_object_authenticator_t *openpgp_piv_object_manifest_authenticator(void) { assert(false); return NULL; }
const file_object_record_protector_t *openpgp_piv_object_record_protector(void) { assert(false); return NULL; }
bool piv_key_operation_authorized(uint16_t operation, bool internal_firmware) { (void)operation; (void)internal_firmware; assert(false); return false; }
bool openpgp_vault_backup_authorized(openpgp_vault_app_t app) { (void)app; assert(false); return false; }
int file_object_policy_hash(const_byte_array_t policy, uint8_t hash[FILE_OBJECT_POLICY_HASH_SIZE]) {
    (void)policy; (void)hash; assert(false); return PICOKEYS_EXEC_ERROR;
}
void file_initialize_flash(bool hard) { assert(!hard); }
void scan_files_openpgp(void) { pgp_scans++; }
void init_piv(void) { initialized++; }
int openpgp_vault_clear_piv(void) { vault_piv++; return PICOKEYS_OK; }
int openpgp_vault_clear_openpgp(void) { vault_pgp++; return PICOKEYS_OK; }
void mbedtls_platform_zeroize(void *buf, size_t n) { memset(buf, 0, n); }
uint16_t set_res_sw(uint8_t s1, uint8_t s2) { return apdu.sw = (s1 << 8) | s2; }

static void add(uint16_t fid, const uint8_t *data, unsigned n, bool dyn) {
    unsigned index = dyn ? 64 + dynamic_count : count;
    file_t *f;
    if (dyn) f = &dynamic[dynamic_count++];
    else { entries[count].type = FILE_DATA_FLASH; f = &entries[count++].file; }
    f->fid = fid; f->namespace_id = 2; f->data = bytes[index];
    assert(file_put_data(f, CONST_BYTE_ARRAY(data, n)) == PICOKEYS_OK);
    file_last = entries + count;
}
static const uint16_t pgp_ids[] = {EF_PW1, EF_RC, EF_PW3, EF_DEK_PW1, EF_DEK_PW3, EF_CH_NAME, EF_PK_SIG, EF_SIG_COUNT, EF_KDF};
static const uint16_t piv_ids[] = {EF_PIV_PIN, EF_PIV_PUK, EF_DEK_PWPIV, EF_PIV_KEY_SIGNATURE, EF_PIV_KEY_RETIRED18, EF_PIV_KEY_ATTESTATION, EF_PIV_SIGNATURE, EF_PIV_RETIRED20, EF_PIV_ATTESTATION, EF_PIV_DISCOVERY};
static void setup(void) {
    count = dynamic_count = deleted = initialized = pgp_scans = vault_piv = vault_pgp = 0;
    fail_delete = 0;
    memset(entries, 0, sizeof(entries)); memset(dynamic, 0, sizeof(dynamic));
    memset(&apdu, 0, sizeof(apdu));
    static uint8_t header[4] = {0, 0xfb, 0, 0}; apdu.header = header;
    const uint8_t sentinel[] = {0x31, 0x42, 0x53, 0x64};
    for (unsigned i = 0; i < sizeof(pgp_ids)/sizeof(*pgp_ids); i++) add(pgp_ids[i], sentinel, 4, false);
    for (unsigned i = 0; i < sizeof(piv_ids)/sizeof(*piv_ids); i++) add(piv_ids[i], sentinel, 4, false);
    const uint8_t status[] = {1, 127, 126, 125, 2, 1, 2, 0, 0};
    const uint8_t retries[] = {1, 7, 6, 5, 9, 8};
    add(EF_PW_PRIV, status, sizeof(status), false); add(EF_PW_RETRIES, retries, sizeof(retries), false);
    add(EF_META, sentinel, 4, false); add(EF_VAULT_KEY, sentinel, 4, false);
    // Actual key-container classifier validates physical record magic.
    add(0xd19c, (const uint8_t *)"PKOC", 4, true);
    add(0xd49c, (const uint8_t *)"PKOR", 4, true);
    add(0xd1d1, (const uint8_t *)"PKOC", 4, true);
    add(0xd4d1, (const uint8_t *)"PKOR", 4, true);
    add(0xc401, sentinel, 4, true);
    has_pw3 = true;
    memset(session_pwpiv, 0x55, sizeof(session_pwpiv));
}
static void expect_records(const uint16_t *ids, size_t n, bool present) {
    for (size_t i = 0; i < n; i++) assert(file_has_data(file_search(ids[i])) == present);
}
static void check_capability(void) {
    uint8_t header[] = {0, 0xcb, 0x3f, 0xff}, request[] = {0x5c, 3, 0x5f, 0xc1, 7}, reply[32];
    const uint8_t fallback[] = {0x53, 9, 0xf0, 0, 0xf1, 0, 0xf2, 0, 0xf5, 1, 0x10};
    const uint8_t stored[] = {0xf5, 1, 0x12};
    setup();
    apdu.header = header; apdu.data = request; apdu.nc = sizeof(request); apdu.rdata = reply;
    assert(cmd_piv_get_data() == 0x9000 && apdu.rlen == sizeof(fallback));
    assert(memcmp(reply, fallback, sizeof(fallback)) == 0);
    add(EF_PIV_CAPABILITY, stored, sizeof(stored), false);
    assert(cmd_piv_get_data() == 0x9000 && apdu.rlen == sizeof(stored) + 2);
    assert(memcmp(reply + 2, stored, sizeof(stored)) == 0);
}

int main(void) {
    check_capability();
    setup();
    assert(cmd_reset() == 0x9000);
    expect_records(piv_ids, sizeof(piv_ids)/sizeof(*piv_ids), false);
    expect_records(pgp_ids, sizeof(pgp_ids)/sizeof(*pgp_ids), true);
    assert(!file_has_data(file_search(0xd19c)) && !file_has_data(file_search(0xd49c)));
    assert(file_has_data(file_search(0xd1d1)) && file_has_data(file_search(0xd4d1)));
    assert(file_has_data(file_search(EF_META)) && file_has_data(file_search(EF_VAULT_KEY)) && file_has_data(file_search(0xc401)));
    const uint8_t status[] = {1,127,126,125,2,1,2,3,3}, retries[] = {1,7,6,5,3,3};
    assert(memcmp(file_get_data(file_search(EF_PW_PRIV)), status, sizeof(status)) == 0);
    assert(memcmp(file_get_data(file_search(EF_PW_RETRIES)), retries, sizeof(retries)) == 0);
    assert(initialized == 1 && vault_piv == 1 && vault_pgp == 0 && session_pwpiv[0] == 0);
    setup();
    file_get_data(file_search(EF_PW_PRIV))[7] = 1;
    assert(cmd_reset() != 0x9000 && deleted == 0 && vault_piv == 0);
    setup(); fail_delete = EF_PIV_SIGNATURE;
    assert(cmd_reset() != 0x9000 && initialized == 0);
    assert(file_has_data(file_search(EF_DEK_PWPIV)));
    setup();
    // Reproduce the standard reset flow: both OpenPGP PINs have been blocked.
    file_get_data(file_search(EF_PW_PRIV))[4] = 0;
    file_get_data(file_search(EF_PW_PRIV))[6] = 0;
    has_pw3 = false;
    uint8_t before_status[9], before_retries[6];
    memcpy(before_status, file_get_data(file_search(EF_PW_PRIV)), 9);
    memcpy(before_retries, file_get_data(file_search(EF_PW_RETRIES)), 6);
    assert(cmd_terminate_df() == 0x9000);
    expect_records(piv_ids, sizeof(piv_ids)/sizeof(*piv_ids), true);
    expect_records(pgp_ids, sizeof(pgp_ids)/sizeof(*pgp_ids), false);
    assert(file_has_data(file_search(0xd19c)) && file_has_data(file_search(0xd49c)));
    assert(!file_has_data(file_search(0xd1d1)) && !file_has_data(file_search(0xd4d1)));
    const uint8_t pgp_status[] = {1, 127, 127, 127, 3, 0, 3};
    assert(memcmp(file_get_data(file_search(EF_PW_PRIV)), pgp_status, 7) == 0);
    assert(memcmp(file_get_data(file_search(EF_PW_PRIV)) + 7, before_status + 7, 2) == 0);
    const uint8_t pgp_retries[] = {1, 3, 3, 3};
    assert(memcmp(file_get_data(file_search(EF_PW_RETRIES)), pgp_retries, 4) == 0);
    assert(memcmp(file_get_data(file_search(EF_PW_RETRIES)) + 4, before_retries + 4, 2) == 0);
    assert(vault_piv == 0 && vault_pgp == 1 && pgp_scans == 1);
    setup(); fail_delete = EF_CH_NAME;
    memcpy(before_status, file_get_data(file_search(EF_PW_PRIV)), 9);
    assert(cmd_terminate_df() != 0x9000);
    assert(memcmp(file_get_data(file_search(EF_PW_PRIV)), before_status, 9) == 0);
    setup(); file_search(EF_PW_PRIV)->data[0] = 6;
    assert(cmd_terminate_df() != 0x9000 && deleted == 0 && vault_pgp == 0);
    puts("PASS PIV/OpenPGP reset isolation, blocked-PIN recovery and failure handling");
}
