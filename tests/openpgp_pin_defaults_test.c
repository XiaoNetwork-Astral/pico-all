// SPDX-License-Identifier: AGPL-3.0-only
// Include the production handler and its verifier comparison; unused commands
// are removed by section GC. Storage is read-only test data, crypto is real.
#include <assert.h>
#include "../src/openpgp/openpgp.c"

int register_app_for_openpgp(int (*select)(app_t *, uint8_t), const uint8_t *aid) { (void)select; (void)aid; return 0; }
struct apdu apdu;
const uint8_t *otp_key_1 = NULL;
uint8_t pico_serial_hash[32] = {1, 2, 3};
static uint8_t user[34] = {6, 1}, admin[34] = {8, 1};
static file_t user_file = {.data = user}, admin_file = {.data = admin};
static uint32_t user_size = 34, admin_size = 34;
file_t *file_search_by_fid(uint16_t fid, const file_t *parent, uint8_t type) {
    (void)parent; (void)type;
    assert(fid == EF_PW1 || fid == EF_PW3);
    return fid == EF_PW1 ? &user_file : &admin_file;
}
uint32_t file_get_size(const file_t *f) { return f == &user_file ? user_size : admin_size; }
bool file_has_data(const file_t *f) { return file_get_size(f) != 0; }
uint8_t *file_get_data(const file_t *f) { return (uint8_t *)f->data; }
uint16_t set_res_sw(uint8_t a, uint8_t b) { return apdu.sw = (a << 8) | b; }

// The OpenPGP dispatch table in openpgp.c references every command and object module. This test
// drives only cmd_pin_defaults(), so the other handlers, file-system layers and the data tables
// they use are replaced by hooks that trap if called. Data symbols are empty placeholders.
#define TRAP_CMD(name) int name(void) { assert(false); return PICOKEYS_EXEC_ERROR; }
TRAP_CMD(cmd_activate_file) TRAP_CMD(cmd_challenge) TRAP_CMD(cmd_change_pin) TRAP_CMD(cmd_get_bulk_data)
TRAP_CMD(cmd_get_data) TRAP_CMD(cmd_get_next_data) TRAP_CMD(cmd_import_data) TRAP_CMD(cmd_internal_aut)
TRAP_CMD(cmd_keypair_gen) TRAP_CMD(cmd_mse) TRAP_CMD(cmd_openpgp_vault) TRAP_CMD(cmd_pso) TRAP_CMD(cmd_put_data)
TRAP_CMD(cmd_reset_retry) TRAP_CMD(cmd_select) TRAP_CMD(cmd_select_data) TRAP_CMD(cmd_terminate_df)
TRAP_CMD(cmd_verify) TRAP_CMD(cmd_version_openpgp) TRAP_CMD(sm_wrap) TRAP_CMD(sm_unwrap)
void file_scan_flash(void) { assert(false); }
file_t *file_search(const uint16_t fid) { (void)fid; assert(false); return NULL; }
int file_put_data(file_t *file, const_byte_array_t data) { (void)file; (void)data; assert(false); return PICOKEYS_EXEC_ERROR; }
int file_read_at(const file_t *tf, uint32_t offset, byte_array_t data) { (void)tf; (void)offset; (void)data; assert(false); return PICOKEYS_EXEC_ERROR; }
uint8_t file_get_type(const file_t *tf) { (void)tf; assert(false); return 0; }
file_t *get_parent(file_t *f) { (void)f; assert(false); return NULL; }
void file_process_fci(const file_t *pe, int fmd) { (void)pe; (void)fmd; assert(false); }
int flash_clear_file(file_t *file) { (void)file; assert(false); return PICOKEYS_EXEC_ERROR; }
void flash_commit(void) {}
int file_object_txn_open(const file_object_txn_layout_t *layout, const file_object_authenticator_t *auth, file_object_txn_handle_t *handle) { (void)layout; (void)auth; (void)handle; assert(false); return PICOKEYS_EXEC_ERROR; }
int file_object_txn_read_at(file_object_txn_handle_t handle, const file_object_authenticator_t *auth, uint32_t offset, byte_array_t data) { (void)handle; (void)auth; (void)offset; (void)data; assert(false); return PICOKEYS_EXEC_ERROR; }
int file_object_txn_put(const file_object_txn_layout_t *layout, const file_object_authenticator_t *auth, const_byte_array_t data) { (void)layout; (void)auth; (void)data; assert(false); return PICOKEYS_EXEC_ERROR; }
int file_object_txn_delete(const file_object_txn_layout_t *layout, const file_object_authenticator_t *auth) { (void)layout; (void)auth; assert(false); return PICOKEYS_EXEC_ERROR; }
int file_object_txn_close(file_object_txn_handle_t handle) { (void)handle; assert(false); return PICOKEYS_EXEC_ERROR; }
const file_object_authenticator_t *openpgp_piv_object_manifest_authenticator(void) { assert(false); return NULL; }
int openpgp_key_container_store(uint16_t fid, const uint8_t *private_data, uint32_t private_size, const uint8_t *public_data, uint32_t public_size, bool internal_firmware) {
    (void)fid; (void)private_data; (void)private_size; (void)public_data; (void)public_size; (void)internal_firmware; assert(false); return PICOKEYS_EXEC_ERROR;
}
bool openpgp_key_container_is_marker(const file_t *file) { (void)file; assert(false); return false; }
bool openpgp_key_container_supported(uint16_t fid) { (void)fid; assert(false); return false; }
int openpgp_key_container_read_private(uint16_t fid, uint16_t operation, bool internal_firmware, byte_buffer_t *data) {
    (void)fid; (void)operation; (void)internal_firmware; (void)data; assert(false); return PICOKEYS_EXEC_ERROR;
}
// Globals owned by other modules; zero values are what this test expects.
const file_t *MF, *file_openpgp;
file_t *currentEF, *currentDF;
const file_t *selected_applet;
bool isUserAuthenticated, has_pwpiv, is_gpg;
uint8_t session_pwpiv[32];
picokey_serial_t pico_serial;
const uint8_t *ccid_atr;
const uint8_t algorithm_attr_ed448[3] = {2, 0, 0}, algorithm_attr_ed25519[3] = {2, 0, 0}, algorithm_attr_x448[3] = {2, 0, 0}, algorithm_attr_cv25519[3] = {2, 0, 0};
const uint8_t algorithm_attr_bp512r1[3] = {2, 0, 0}, algorithm_attr_bp384r1[3] = {2, 0, 0}, algorithm_attr_bp256r1[3] = {2, 0, 0}, algorithm_attr_p521r1[3] = {2, 0, 0};
const uint8_t algorithm_attr_p384r1[3] = {2, 0, 0}, algorithm_attr_p256r1[3] = {2, 0, 0}, algorithm_attr_p256k1[3] = {2, 0, 0};

int main(void) {
    uint8_t command[5] = {0x80, 0xF7, 0, 0, 0}, response[8];
    apdu.header = command; apdu.rdata = response;
    pin_derive_verifier(CONST_BYTE_ARRAY((const uint8_t *)"123456", 6), user + 2);
    pin_derive_verifier(CONST_BYTE_ARRAY((const uint8_t *)"12345678", 8), admin + 2);
    has_pw1 = true; has_pw3 = false;
    assert(cmd_pin_defaults() == 0x9000 && apdu.rlen == 2 && response[0] == 1 && response[1] == 3);
    assert(has_pw1 && !has_pw3);
    user[20] ^= 1;
    assert(cmd_pin_defaults() == 0x9000 && response[1] == 2);
    admin[0] = 32; // KDF-derived PINs must not be offered as literal factory PINs.
    assert(cmd_pin_defaults() == 0x9000 && response[1] == 0);
    user_size = 33; user[0] = 6;
    double_hash_pin(CONST_BYTE_ARRAY((const uint8_t *)"123456", 6), user + 1);
    assert(cmd_pin_defaults() == 0x9000 && response[1] == 1);
    user_size = 0;
    assert(cmd_pin_defaults() == 0x9000 && response[1] == 0);
    command[2] = 1;
    assert(cmd_pin_defaults() != 0x9000);
    command[2] = 0; apdu.nc = 1;
    assert(cmd_pin_defaults() == 0x6700);
    puts("PASS OpenPGP default metadata: modern/legacy/custom/KDF/missing PINs, no authentication changes");
}
