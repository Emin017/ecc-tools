#include <assert.h>
#include <string.h>

#include "ecc_tools_c_api.h"

int main(void)
{
  ecc_ffi_version_t version = ecc_ffi_version();
  assert(version.abi_major == 1);
  assert(version.abi_minor == 0);
  assert(version.abi_patch == 0);
  assert(version.library_version != 0);
  assert(strlen(version.library_version) > 0);

  assert(ecc_ffi_has_module("rcx") == 1);
  assert(ecc_ffi_has_module("unknown") == 0);
  assert(ecc_ffi_has_module(0) == 0);

  assert(ecc_ffi_rcx_init(0) == ECC_FFI_INVALID_ARGUMENT);
  const char* error = ecc_ffi_last_error();
  assert(error != 0);
  assert(strlen(error) > 0);

  ecc_ffi_clear_error();
  error = ecc_ffi_last_error();
  assert(error != 0);
  assert(strlen(error) == 0);

  assert(ecc_ffi_rcx_init("") == ECC_FFI_INVALID_ARGUMENT);
  error = ecc_ffi_last_error();
  assert(error != 0);
  assert(strlen(error) > 0);

  return 0;
}
