#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

#include "ecc_c_api_internal.hh"
#include "ecc_tools_c_api.h"

namespace ecc::c_api {
namespace {

thread_local std::string last_error_message;

// ECCLOG.error() terminates the process unless ECC_LOGGER_THROW_ON_ERROR is
// set. C API hosts expect ECC_FFI_RUNTIME_ERROR instead, so enable the throwing
// mode when the library is loaded without overriding an explicit host setting.
[[maybe_unused]] const bool logger_throw_on_error = ::setenv("ECC_LOGGER_THROW_ON_ERROR", "1", 0) == 0;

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

bool validate_non_empty_string(const char* value, const char* argument_name)
{
  if (value == nullptr) {
    set_error(std::string(argument_name) + " must not be null");
    return false;
  }
  if (value[0] == '\0') {
    set_error(std::string(argument_name) + " must not be empty");
    return false;
  }
  return true;
}

bool validate_string_array(const char* const* values, std::size_t count, const char* argument_name)
{
  if (count == 0U) {
    return true;
  }
  if (values == nullptr) {
    set_error(std::string(argument_name) + " must not be null when count is non-zero");
    return false;
  }
  for (std::size_t index = 0U; index < count; ++index) {
    if (values[index] == nullptr) {
      set_error(std::string(argument_name) + " contains a null entry");
      return false;
    }
    if (values[index][0] == '\0') {
      set_error(std::string(argument_name) + " contains an empty entry");
      return false;
    }
  }
  return true;
}

std::vector<std::string> string_array_to_vector(const char* const* values, std::size_t count)
{
  std::vector<std::string> result;
  result.reserve(count);
  for (std::size_t index = 0U; index < count; ++index) {
    result.emplace_back(values[index]);
  }
  return result;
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

  const bool known_module
      = std::strcmp(module_name, "config") == 0 || std::strcmp(module_name, "flow") == 0 || std::strcmp(module_name, "feature") == 0
        || std::strcmp(module_name, "eval") == 0 || std::strcmp(module_name, "icts") == 0 || std::strcmp(module_name, "idrc") == 0
        || std::strcmp(module_name, "idb") == 0 || std::strcmp(module_name, "ifp") == 0 || std::strcmp(module_name, "inst") == 0
        || std::strcmp(module_name, "irt") == 0 || std::strcmp(module_name, "ista") == 0 || std::strcmp(module_name, "imj") == 0
        || std::strcmp(module_name, "rcx") == 0 || std::strcmp(module_name, "report") == 0;
  return known_module ? 1 : 0;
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
