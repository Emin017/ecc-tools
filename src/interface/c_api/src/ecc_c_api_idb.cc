#include <string>
#include <vector>

#include "ecc_c_api_internal.hh"
#include "ecc_tools_c_api.h"
#include "idm.h"

namespace {

auto require_path(const char* value, const char* argument_name) -> bool
{
  return ecc::c_api::validate_non_empty_string(value, argument_name);
}

auto require_string(const char* value, const char* argument_name) -> bool
{
  if (value == nullptr) {
    ecc::c_api::set_error(std::string(argument_name) + " must not be null");
    return false;
  }
  return true;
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

ecc_ffi_status_t ecc_ffi_idb_init(void)
{
  return ecc::c_api::call_bool_api("ecc_ffi_idb_init", []() {
    dmInst->resetData();
    dmInst->set_idb_builder(new idb::IdbBuilder());
    return dmInst->get_idb_builder() != nullptr;
  });
}

ecc_ffi_status_t ecc_ffi_idb_tech_lef_init(void)
{
  return ecc::c_api::call_bool_api("ecc_ffi_idb_tech_lef_init", []() {
    const auto tech_lef_path = dmInst->get_config().get_tech_lef_path();
    if (tech_lef_path.empty()) {
      return false;
    }
    return dmInst->readLef(std::vector<std::string>{tech_lef_path}, true);
  });
}

ecc_ffi_status_t ecc_ffi_idb_lef_init(const char* const* lef_paths, std::size_t lef_count)
{
  ecc::c_api::clear_error();
  if (!require_non_empty_array(lef_paths, lef_count, "lef_paths")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_idb_lef_init",
                                   [&]() {
                                     return dmInst->readLef(ecc::c_api::string_array_to_vector(lef_paths, lef_count));
                                   });
}

ecc_ffi_status_t ecc_ffi_idb_def_init(const char* def_path)
{
  ecc::c_api::clear_error();
  if (!require_path(def_path, "def_path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_idb_def_init", [&]() { return dmInst->readDef(def_path); });
}

ecc_ffi_status_t ecc_ffi_idb_verilog_init(const char* verilog_path, const char* top_module)
{
  ecc::c_api::clear_error();
  if (!require_path(verilog_path, "verilog_path") || !require_string(top_module, "top_module")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_idb_verilog_init", [&]() {
    return dmInst->readVerilog(verilog_path, top_module);
  });
}

ecc_ffi_status_t ecc_ffi_idb_save_data(const char* path)
{
  ecc::c_api::clear_error();
  if (!require_path(path, "path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_idb_save_data", [&]() { return dmInst->saveData(path); });
}

ecc_ffi_status_t ecc_ffi_idb_load_data(const char* path)
{
  ecc::c_api::clear_error();
  if (!require_path(path, "path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_idb_load_data", [&]() { return dmInst->loadData(path); });
}

ecc_ffi_status_t ecc_ffi_idb_reset_data(void)
{
  return ecc::c_api::call_bool_api("ecc_ffi_idb_reset_data", []() {
    dmInst->resetData();
    return true;
  });
}

}  // extern "C"
