#include <string>

#include "api/TimingEngine.hh"
#include "ecc_c_api_internal.hh"
#include "ecc_tools_c_api.h"
#include "sta/Sta.hh"
#include "tool_manager.h"

namespace {

auto require_path(const char* value, const char* argument_name) -> bool
{
  return ecc::c_api::validate_non_empty_string(value, argument_name);
}

}  // namespace

extern "C" {

ecc_ffi_status_t ecc_ffi_ista_init(const char* config_path)
{
  ecc::c_api::clear_error();
  if (!require_path(config_path, "config_path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ista_init", [&]() { return iplf::tmInst->initSTA(config_path); });
}

ecc_ffi_status_t ecc_ffi_ista_run(const char* config_path)
{
  ecc::c_api::clear_error();
  if (!require_path(config_path, "config_path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ista_run", [&]() { return iplf::tmInst->autoRunSTA(config_path); });
}

ecc_ffi_status_t ecc_ffi_ista_release(void)
{
  return ecc::c_api::call_bool_api("ecc_ffi_ista_release", []() {
    ista::TimingEngine::destroyTimingEngine();
    ista::Sta::destroySta();
    return true;
  });
}

}  // extern "C"
