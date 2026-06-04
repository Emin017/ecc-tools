#include <fstream>
#include <string>
#include <vector>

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

auto require_non_empty_array(const char* const* values, std::size_t count, const char* argument_name) -> bool
{
  if (count == 0U) {
    ecc::c_api::set_error(std::string(argument_name) + " must contain at least one entry");
    return false;
  }
  return ecc::c_api::validate_string_array(values, count, argument_name);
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

ecc_ffi_status_t ecc_ffi_ista_read_netlist(const char* file_name)
{
  ecc::c_api::clear_error();
  if (!require_path(file_name, "file_name")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ista_read_netlist", [&]() {
    auto* ista = ista::Sta::getOrCreateSta();
    return ista->readVerilogWithRustParser(file_name) != 0U;
  });
}

ecc_ffi_status_t ecc_ffi_ista_read_liberty(const char* const* lib_files, std::size_t lib_count)
{
  ecc::c_api::clear_error();
  if (!require_non_empty_array(lib_files, lib_count, "lib_files")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ista_read_liberty", [&]() {
    auto* ista = ista::Sta::getOrCreateSta();
    std::vector<std::string> lib_paths;
    lib_paths.reserve(lib_count);
    for (std::size_t index = 0U; index < lib_count; ++index) {
      std::ifstream lib_file(lib_files[index]);
      if (!lib_file.good()) {
        return false;
      }
      lib_paths.emplace_back(lib_files[index]);
    }
    return ista->readLiberty(lib_paths) != 0U;
  });
}

ecc_ffi_status_t ecc_ffi_ista_link_design(const char* cell_name)
{
  ecc::c_api::clear_error();
  if (!require_path(cell_name, "cell_name")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ista_link_design", [&]() {
    auto* ista = ista::Sta::getOrCreateSta();
    ista->set_top_module_name(cell_name);
    ista->linkDesignWithRustParser(cell_name);
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_ista_read_sdc(const char* file_name)
{
  ecc::c_api::clear_error();
  if (!require_path(file_name, "file_name")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ista_read_sdc", [&]() {
    auto* ista = ista::Sta::getOrCreateSta();
    return ista->readSdc(file_name) != 0U;
  });
}

ecc_ffi_status_t ecc_ffi_ista_read_spef(const char* file_name)
{
  ecc::c_api::clear_error();
  if (!require_path(file_name, "file_name")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ista_read_spef", [&]() {
    auto* ista = ista::Sta::getOrCreateSta();
    return ista->readSpef(file_name) != 0U;
  });
}

ecc_ffi_status_t ecc_ffi_ista_update_timing(void)
{
  return ecc::c_api::call_bool_api("ecc_ffi_ista_update_timing", []() {
    auto* ista = ista::Sta::getOrCreateSta();
    ista->buildGraph();
    ista->updateTiming();
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_ista_report_timing(void)
{
  return ecc::c_api::call_bool_api("ecc_ffi_ista_report_timing", []() {
    auto* ista = ista::Sta::getOrCreateSta();
    ista->reportTiming();
    return true;
  });
}

}  // extern "C"
