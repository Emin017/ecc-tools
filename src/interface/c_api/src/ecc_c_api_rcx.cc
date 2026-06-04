#include <exception>
#include <string>

#include "RCXAPI.hh"
#include "ecc_c_api_internal.hh"
#include "ecc_tools_c_api.h"

namespace {

ecc_ffi_status_t runtime_failure(const char* operation)
{
  ecc::c_api::set_error(std::string(operation) + " failed in the underlying RCX API");
  return ECC_FFI_RUNTIME_ERROR;
}

template <typename Func>
ecc_ffi_status_t call_rcx(const char* operation, Func&& func)
{
  ecc::c_api::clear_error();

  try {
    if (func()) {
      return ECC_FFI_OK;
    }
    return runtime_failure(operation);
  } catch (const std::exception& error) {
    ecc::c_api::set_error(std::string(operation) + " threw exception: " + error.what());
    return ECC_FFI_RUNTIME_ERROR;
  } catch (...) {
    ecc::c_api::set_error(std::string(operation) + " threw unknown exception");
    return ECC_FFI_RUNTIME_ERROR;
  }
}

}  // namespace

extern "C" {

ecc_ffi_status_t ecc_ffi_rcx_init(const char* config_path)
{
  ecc::c_api::clear_error();
  if (config_path == nullptr) {
    ecc::c_api::set_error("ecc_ffi_rcx_init requires a non-null config_path");
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (config_path[0] == '\0') {
    ecc::c_api::set_error("ecc_ffi_rcx_init requires a non-empty config_path");
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return call_rcx("ecc_ffi_rcx_init", [&]() { return RCX_API_INST.init(config_path); });
}

ecc_ffi_status_t ecc_ffi_rcx_run(void)
{
  return call_rcx("ecc_ffi_rcx_run", []() { return RCX_API_INST.run(); });
}

ecc_ffi_status_t ecc_ffi_rcx_report(void)
{
  return call_rcx("ecc_ffi_rcx_report", []() { return RCX_API_INST.report(); });
}

}  // extern "C"
