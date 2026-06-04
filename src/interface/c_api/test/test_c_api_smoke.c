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

  return 0;
}
