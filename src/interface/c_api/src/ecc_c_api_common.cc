#include <cstring>
#include <string>
#include <utility>

#include "ecc_c_api_internal.hh"
#include "ecc_tools_c_api.h"

namespace ecc::c_api {
namespace {

thread_local std::string last_error_message;

}  // namespace

void clear_error()
{
  last_error_message.clear();
}

void set_error(std::string message)
{
  last_error_message = std::move(message);
}

const char* last_error()
{
  return last_error_message.c_str();
}

}  // namespace ecc::c_api

extern "C" {

ecc_ffi_version_t ecc_ffi_version(void)
{
  ecc::c_api::clear_error();
  return ecc_ffi_version_t{
      .abi_major = 1U,
      .abi_minor = 0U,
      .abi_patch = 0U,
      .library_version = ECC_TOOLS_LIBRARY_VERSION,
  };
}

int ecc_ffi_has_module(const char* module_name)
{
  ecc::c_api::clear_error();
  if (module_name == nullptr) {
    ecc::c_api::set_error("module_name must not be null");
    return 0;
  }

  return std::strcmp(module_name, "rcx") == 0 ? 1 : 0;
}

const char* ecc_ffi_last_error(void)
{
  return ecc::c_api::last_error();
}

void ecc_ffi_clear_error(void)
{
  ecc::c_api::clear_error();
}

}  // extern "C"
