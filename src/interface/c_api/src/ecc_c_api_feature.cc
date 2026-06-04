#include <cstdint>
#include <string>

#include "ecc_c_api_internal.hh"
#include "ecc_tools_c_api.h"
#include "feature_manager.h"
#include "idm.h"

namespace {

auto require_positive(int32_t value, const char* argument_name) -> bool
{
  if (value <= 0) {
    ecc::c_api::set_error(std::string(argument_name) + " must be positive");
    return false;
  }
  return true;
}

auto require_initialized_design() -> bool
{
  if (dmInst->get_idb_design() == nullptr || dmInst->get_idb_layout() == nullptr) {
    ecc::c_api::set_error("iDB design and layout must be initialized");
    return false;
  }
  return true;
}

}  // namespace

extern "C" {

ecc_ffi_status_t ecc_ffi_feature_summary(const char* path)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(path, "path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_feature_summary", [&]() { return featureInst->save_summary(path); });
}

ecc_ffi_status_t ecc_ffi_feature_tool(const char* path, const char* step)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(path, "path") || !ecc::c_api::validate_non_empty_string(step, "step")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_feature_tool", [&]() { return featureInst->save_tools(path, step); });
}

ecc_ffi_status_t ecc_ffi_feature_pl_eval(const char* json_path, int32_t grid_size)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(json_path, "json_path") || !require_positive(grid_size, "grid_size")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_feature_pl_eval", [&]() { return featureInst->save_pl_eval(json_path, grid_size); });
}

ecc_ffi_status_t ecc_ffi_feature_cts_eval(const char* json_path, int32_t grid_size)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(json_path, "json_path") || !require_positive(grid_size, "grid_size")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_feature_cts_eval", [&]() { return featureInst->save_cts_eval(json_path, grid_size); });
}

ecc_ffi_status_t ecc_ffi_feature_eval_map(const char* path, int32_t bin_count_x, int32_t bin_count_y)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(path, "path") || !require_positive(bin_count_x, "bin_count_x")
      || !require_positive(bin_count_y, "bin_count_y")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_feature_eval_map",
                                   [&]() { return featureInst->save_eval_map(path, bin_count_x, bin_count_y); });
}

ecc_ffi_status_t ecc_ffi_feature_route(const char* path)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(path, "path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_feature_route", [&]() { return featureInst->save_route_data(path); });
}

ecc_ffi_status_t ecc_ffi_feature_route_read(const char* path)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(path, "path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_feature_route_read", [&]() { return featureInst->read_route_data(path); });
}

ecc_ffi_status_t ecc_ffi_feature_macro_drc(const char* path, const char* drc_path)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(path, "path") || !ecc::c_api::validate_non_empty_string(drc_path, "drc_path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_feature_macro_drc", [&]() { return featureInst->feature_macro_drc(path, drc_path); });
}

ecc_ffi_status_t ecc_ffi_feature_eval_summary(const char* path, int32_t grid_size)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(path, "path") || !require_positive(grid_size, "grid_size")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_feature_eval_summary", [&]() { return featureInst->save_eval_summary(path, grid_size); });
}

ecc_ffi_status_t ecc_ffi_feature_timing_eval_summary(const char* path)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(path, "path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_feature_timing_eval_summary", [&]() { return featureInst->save_timing_eval_summary(path); });
}

ecc_ffi_status_t ecc_ffi_feature_net_eval(const char* path)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(path, "path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_feature_net_eval", [&]() { return featureInst->save_net_eval(path); });
}

ecc_ffi_status_t ecc_ffi_feature_cong_map(const char* step, const char* dir)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(step, "step") || !ecc::c_api::validate_non_empty_string(dir, "dir")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_feature_cong_map", [&]() { return featureInst->save_cong_map(step, dir); });
}

}  // extern "C"
