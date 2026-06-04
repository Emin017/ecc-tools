#pragma once

#include <cstddef>
#include <exception>
#include <string>
#include <utility>
#include <vector>

#include "ecc_tools_c_api.h"

namespace ecc::c_api {

void clear_error();
void set_error(std::string message);
const char* last_error();

bool validate_non_empty_string(const char* value, const char* argument_name);
bool validate_string_array(const char* const* values, std::size_t count, const char* argument_name);
std::vector<std::string> string_array_to_vector(const char* const* values, std::size_t count);

template <typename Func>
ecc_ffi_status_t call_bool_api(const char* operation, Func&& func)
{
  clear_error();

  try {
    if (func()) {
      return ECC_FFI_OK;
    }
    set_error(std::string(operation) + " failed in the underlying API");
    return ECC_FFI_RUNTIME_ERROR;
  } catch (const std::exception& error) {
    set_error(std::string(operation) + " threw exception: " + error.what());
    return ECC_FFI_RUNTIME_ERROR;
  } catch (...) {
    set_error(std::string(operation) + " threw unknown exception");
    return ECC_FFI_RUNTIME_ERROR;
  }
}

}  // namespace ecc::c_api
