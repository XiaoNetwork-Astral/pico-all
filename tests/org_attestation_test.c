// SPDX-License-Identifier: AGPL-3.0-only
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "mbedtls/constant_time.h"
#include "../src/fido/org_attestation.c"

static file_entry_t entries[4];
file_entry_t *file_entries = entries;
const file_entry_t *file_last = entries + 4;
file_t *ef_pin = &entries[0].file;
static uint8_t storage[RECORD_HEADER + CHAIN_MAX];
static size_t stored;
static bool pin_set, fail_write, fail_commit;
static int touch_result;
static unsigned writes, touches;
static uint8_t token[32];
pinUvAuthToken_t paut;
struct apdu apdu;
static uint8_t response[8192], req_frame[8192], response_frame[8192];
CTAPHID_FRAME *ctap_req = (CTAPHID_FRAME *)req_frame, *ctap_resp = (CTAPHID_FRAME *)response_frame;


static uint8_t journal_storage[2][2700];
static size_t journal_sizes[2];
static uint16_t namespace_id = 1;
static const uint8_t test_root[32] = {1,2,3};
const uint8_t *otp_key_2 = test_root;
static bool test_clock_set;
static time_t test_clock = 1780000000;
bool has_set_rtc(void) { return test_clock_set; }
time_t get_rtc_time(void) { return test_clock; }

uint8_t pico_serial_hash[32] = {4,5,6};
uint16_t file_namespace_current(void) { return namespace_id; }
void file_namespace_select(uint16_t id) { namespace_id = id; }
uint32_t file_get_size(const file_t *f) {
 if (!f) return 0;
 return f == ef_pin ? pin_set : f == &entries[1].file ? stored : journal_sizes[f == &entries[2].file ? 0 : 1];
}
bool file_has_data(const file_t *f) { return file_get_size(f) != 0; }
uint8_t *file_get_data(const file_t *f) { return f == &entries[1].file ? storage : journal_storage[f == &entries[2].file ? 0 : 1]; }
file_t *file_search_by_fid(uint16_t fid, const file_t *parent, uint8_t type) {
 (void)parent; (void)type;
 for (unsigned i=0;i<2;i++) if(entries[i].fid == fid) return &entries[i].file;
 return NULL;
}
file_t *file_search(uint16_t fid) {
 for (unsigned i=0;i<4;i++) if(entries[i].fid == fid) return &entries[i].file;
 return NULL;
}
file_t *file_new(uint16_t fid) { return file_search(fid); }
int file_put_data(file_t *f, const_byte_array_t data) {
 if (fail_write) return PICOKEYS_EXEC_ERROR;
 if (f == &entries[1].file) {
  assert(data.len <= sizeof(storage));if(data.len)memcpy(storage,data.data,data.len);stored=data.len;
 } else {
  assert(f == &entries[2].file || f == &entries[3].file);
  unsigned i=f == &entries[2].file ? 0 : 1;
  assert(data.len <= sizeof(journal_storage[i]));if(data.len)memcpy(journal_storage[i],data.data,data.len);
  journal_sizes[i]=data.len;
 }
 ++writes;return 0;
}
bool flash_commit_sync(uint32_t timeout) { (void)timeout; return !fail_commit; }
void derive_kbase(uint8_t out[32]) { memset(out, 0x29, 32); }
// Deterministic xorshift bytes; /dev/urandom does not exist on the Windows host build.
int random_fill_iterator(void *ctx, unsigned char *out, size_t n) {
    (void)ctx; static uint32_t seed = 0x2468ace1;
    for (size_t i = 0; i < n; i++) { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; out[i] = (uint8_t)seed; }
    return 0;
}
int random_fill_buffer(byte_array_t b) { return random_fill_iterator(NULL, b.data, b.len); }
bool needs_power_cycle;
uint32_t button_timeout_seconds(void) { return 0; }
int wait_button_pressed_timeout(uint32_t seconds) { assert(seconds == 60); ++touches; return touch_result; }
int verify(uint8_t protocol, const uint8_t *key, const uint8_t *data, uint16_t len, uint8_t *mac) {
    uint8_t expected[32];
    int r = mbedtls_md_hmac(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), key, 32, data, len, expected);
    return r || mbedtls_ct_memcmp(expected, mac, protocol == 1 ? 16 : 32);
}
// Keep the production top-level routing, including the legacy 0x41 fallback.
void pin_uv_auth_token_tick(void) {}
void cbor_cred_mgmt_tick(void) {}
void cbor_large_blobs_tick(void) {}
void reset_gna_state(void) {}
bool cap_supported(uint16_t cap) { (void)cap; return true; }
int cbor_cred_mgmt(const uint8_t *p, size_t n) { (void)p; (void)n; return 0x7e; }
int cbor_client_pin(const uint8_t *p, size_t n) { (void)p; (void)n; return 0x7d; }
int cbor_make_credential(const uint8_t *p, size_t n) { (void)p; (void)n; return 0x7d; }
int cbor_get_assertion(const uint8_t *p, size_t n, bool next) { (void)p; (void)n; (void)next; return 0x7d; }
int cbor_get_next_assertion(const uint8_t *p, size_t n) { (void)p; (void)n; return 0x7d; }
int cbor_selection(void) { return 0x7d; }
int cbor_config(const uint8_t *p, size_t n) { (void)p; (void)n; return 0x7d; }
int cbor_large_blobs(const uint8_t *p, size_t n) { (void)p; (void)n; return 0x7d; }
int cbor_vendor(const uint8_t *p, size_t n) { (void)p; (void)n; return 0x7d; }
int cbor_get_info(void) { return 0x7d; }
int man_get_config(void) { return 0x7d; }
int mbedtls_curve_to_fido(mbedtls_ecp_group_id id) { assert(id == MBEDTLS_ECP_DP_SECP256R1); return 1; }
// The production FIDO reset's file sweep and channel reset are exercised too.
int flash_clear_file(file_t *f) { if (f == ef_pin) pin_set = false; else stored = 0; return 0; }
void file_for_each_dynamic(file_iter_cb cb, void *ctx) { (void)cb; (void)ctx; }
file_delete_result_t file_delete_no_commit_parts(file_t *f) { (void)f; abort(); }
void flash_commit(void) {}
void init_fido(void) {}

int main(void) {
    entries[0].fid = EF_PIN; entries[1].fid = EF_ORG_ATTESTATION;
    entries[2].fid=0xc100;entries[3].fid=0xc101;
    apdu.rdata = response; ctap_req->cid = 7; memset(token, 0x42, 32);
    char line[18000];
    while (fgets(line, sizeof(line), stdin)) {
        unsigned n;
        if (sscanf(line, "pin %u", &n) == 1) {
            pin_set = n != 0; paut = (pinUvAuthToken_t){.data=token, .len=32,
                .in_use=true, .permissions=CTAP_PERMISSION_ACFG, .user_verified=true};
            puts("ok");
        } else if (sscanf(line, "touch %u", &n) == 1) { touch_result = n; puts("ok"); }
        else if (sscanf(line, "cid %u", &n) == 1) { ctap_req->cid = n; puts("ok"); }
        else if (sscanf(line, "fail %u", &n) == 1) { fail_write = n == 1; fail_commit = n == 2; puts("ok"); }
        else if (sscanf(line, "permission %u", &n) == 1) { paut.permissions = n; puts("ok"); }
        else if (strncmp(line, "expire", 6) == 0) { channel.started -= 61000; puts("ok"); }
        else if (sscanf(line,"append %u",&n)==1) {
            for(unsigned i=0;i<n;i++) { uint8_t detail[8]={0}; memcpy(detail,&i,sizeof(i));audit_append(AUDIT_MAKE_CRED,0,detail,8); } puts("ok");
        }
        else if (sscanf(line,"run %u",&n)==1) { for(unsigned i=0;i<n;i++)audit_append_run(AUDIT_GET_ASSERT,0,NULL,0);puts("ok"); }
        else if (strncmp(line,"scrub",5)==0) { printf("%d\n",audit_scrub()); }
        else if (strncmp(line, "counters", 8) == 0) { printf("%u %u\n", writes, touches); }
        else if (strncmp(line, "corrupt", 7) == 0) { assert(stored); storage[45] ^= 1; puts("ok"); }
        else if (strncmp(line, "key", 3) == 0) {
            uint8_t key[32]; int r = org_attestation_key(key);
            printf("%d ", r); for (size_t i=0;i<32;i++) printf("%02x", key[i]); puts("");
            mbedtls_platform_zeroize(key, sizeof(key));
        } else if (strncmp(line, "chain", 5) == 0) {
            CborEncoder e; cbor_encoder_init(&e, response, sizeof(response), 0);
            int r = org_attestation_chain(&e); printf("%d ", r);
            if (!r) for (size_t i=0;i<cbor_encoder_get_buffer_size(&e,response);i++) printf("%02x",response[i]);
            puts("");
        } else {
            uint8_t input[8192]; size_t len = strcspn(line, "\r\n") / 2;
            assert(len <= sizeof(input));
            for (size_t i=0;i<len;i++) { assert(sscanf(line+2*i,"%2x", &n)==1); input[i]=n; }
            apdu.rlen=0;
            int r=cbor_parse(CTAPHID_CBOR, input, len); printf("%d ",r);
            if (!r) for(size_t i=0;i<apdu.rlen;i++) printf("%02x",ctap_resp->init.data[1+i]);
            puts("");
        }
        fflush(stdout);
    }
}
