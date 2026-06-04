#include <string.h>

#include "ecc_tools_c_api.h"

static int expect_true(int condition)
{
  return condition ? 0 : 1;
}

int main(void)
{
  ecc_ffi_version_t version = ecc_ffi_version();
  if (expect_true(version.abi_major == 1)) {
    return 1;
  }
  if (expect_true(version.abi_minor == 0)) {
    return 1;
  }
  if (expect_true(version.abi_patch == 0)) {
    return 1;
  }
  if (expect_true(version.library_version != 0)) {
    return 1;
  }
  if (expect_true(strlen(version.library_version) > 0)) {
    return 1;
  }

  if (expect_true(ecc_ffi_has_module("rcx") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("config") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("flow") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("idb") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("unknown") == 0)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module(0) == 0)) {
    return 1;
  }

  if (expect_true(ecc_ffi_rcx_init(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  const char* error = ecc_ffi_last_error();
  if (expect_true(error != 0)) {
    return 1;
  }
  if (expect_true(strlen(error) > 0)) {
    return 1;
  }

  ecc_ffi_clear_error();
  error = ecc_ffi_last_error();
  if (expect_true(error != 0)) {
    return 1;
  }
  if (expect_true(strlen(error) == 0)) {
    return 1;
  }

  if (expect_true(ecc_ffi_rcx_init("") == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  error = ecc_ffi_last_error();
  if (expect_true(error != 0)) {
    return 1;
  }
  if (expect_true(strlen(error) > 0)) {
    return 1;
  }

  if (expect_true(ecc_ffi_config_flow_init(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_config_flow_init("") == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }

  ecc_ffi_config_db_init_options_t db_options;
  memset(&db_options, 0, sizeof(db_options));
  db_options.size = sizeof(db_options);
  if (expect_true(ecc_ffi_config_db_init(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_config_db_init(&db_options) == ECC_FFI_OK)) {
    return 1;
  }
  db_options.lef_paths = 0;
  db_options.lef_count = 1;
  if (expect_true(ecc_ffi_config_db_init(&db_options) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }

  if (expect_true(ecc_ffi_idb_init() == ECC_FFI_OK)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_lef_init(0, 1) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  const char* empty_lefs[] = {""};
  if (expect_true(ecc_ffi_idb_lef_init(empty_lefs, 1) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_def_init(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_verilog_init(0, "top") == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_verilog_init("design.v", 0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_verilog_init("design.v", "") == ECC_FFI_RUNTIME_ERROR)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_save_data(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_load_data(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_reset_data() == ECC_FFI_OK)) {
    return 1;
  }
  if (expect_true(ecc_ffi_flow_exit() == ECC_FFI_UNSUPPORTED)) {
    return 1;
  }

  return 0;
}
