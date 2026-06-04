#include <cstdint>
#include <string>

#include "congestion_api.h"
#include "density_api.h"
#include "ecc_c_api_internal.hh"
#include "ecc_tools_c_api.h"
#include "idm.h"
#include "wirelength_api.h"

namespace {

auto require_string(const char* value, const char* argument_name) -> bool
{
  if (value == nullptr) {
    ecc::c_api::set_error(std::string(argument_name) + " must not be null");
    return false;
  }
  return true;
}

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

template <typename Out>
auto require_out(Out* out, const char* argument_name) -> bool
{
  if (out == nullptr) {
    ecc::c_api::set_error(std::string(argument_name) + " must not be null");
    return false;
  }
  return true;
}

auto validate_grid(int32_t bin_count_x, int32_t bin_count_y) -> bool
{
  return require_positive(bin_count_x, "bin_count_x") && require_positive(bin_count_y, "bin_count_y");
}

}  // namespace

extern "C" {

ecc_ffi_status_t ecc_ffi_eval_total_wirelength(ecc_ffi_eval_total_wirelength_t* out)
{
  ecc::c_api::clear_error();
  if (!require_out(out, "out")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_eval_total_wirelength", [&]() {
    const auto summary = WIRELENGTH_API_INST->totalWL();
    out->hpwl = summary.HPWL;
    out->flute = summary.FLUTE;
    out->htree = summary.HTree;
    out->vtree = summary.VTree;
    out->grwl = summary.GRWL;
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_eval_cell_density(int32_t bin_count_x, int32_t bin_count_y, const char* save_path,
                                           ecc_ffi_eval_density_value_t* out)
{
  ecc::c_api::clear_error();
  if (!validate_grid(bin_count_x, bin_count_y) || !require_string(save_path, "save_path") || !require_out(out, "out")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_eval_cell_density", [&]() {
    const auto density = DENSITY_API_INST->cellDensity(bin_count_x, bin_count_y, save_path);
    out->max_density = density.max_density;
    out->avg_density = density.avg_density;
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_eval_pin_density(int32_t bin_count_x, int32_t bin_count_y, const char* save_path,
                                          ecc_ffi_eval_density_value_t* out)
{
  ecc::c_api::clear_error();
  if (!validate_grid(bin_count_x, bin_count_y) || !require_string(save_path, "save_path") || !require_out(out, "out")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_eval_pin_density", [&]() {
    const auto density = DENSITY_API_INST->pinDensity(bin_count_x, bin_count_y, save_path);
    out->max_density = density.max_density;
    out->avg_density = density.avg_density;
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_eval_net_density(int32_t bin_count_x, int32_t bin_count_y, const char* save_path,
                                          ecc_ffi_eval_density_value_t* out)
{
  ecc::c_api::clear_error();
  if (!validate_grid(bin_count_x, bin_count_y) || !require_string(save_path, "save_path") || !require_out(out, "out")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_eval_net_density", [&]() {
    const auto density = DENSITY_API_INST->netDensity(bin_count_x, bin_count_y, save_path);
    out->max_density = density.max_density;
    out->avg_density = density.avg_density;
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_eval_rudy_congestion(int32_t bin_count_x, int32_t bin_count_y, const char* save_path,
                                              ecc_ffi_eval_congestion_value_t* out)
{
  ecc::c_api::clear_error();
  if (!validate_grid(bin_count_x, bin_count_y) || !require_string(save_path, "save_path") || !require_out(out, "out")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_eval_rudy_congestion", [&]() {
    const auto congestion = CONGESTION_API_INST->rudyCongestion(bin_count_x, bin_count_y, save_path);
    out->max_congestion = congestion.max_congestion;
    out->total_congestion = congestion.total_congestion;
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_eval_lut_rudy_congestion(int32_t bin_count_x, int32_t bin_count_y, const char* save_path,
                                                  ecc_ffi_eval_congestion_value_t* out)
{
  ecc::c_api::clear_error();
  if (!validate_grid(bin_count_x, bin_count_y) || !require_string(save_path, "save_path") || !require_out(out, "out")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_eval_lut_rudy_congestion", [&]() {
    const auto congestion = CONGESTION_API_INST->lutRudyCongestion(bin_count_x, bin_count_y, save_path);
    out->max_congestion = congestion.max_congestion;
    out->total_congestion = congestion.total_congestion;
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_eval_egr_congestion(const char* save_path, ecc_ffi_eval_congestion_value_t* out)
{
  ecc::c_api::clear_error();
  if (!require_string(save_path, "save_path") || !require_out(out, "out")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_eval_egr_congestion", [&]() {
    const auto congestion = CONGESTION_API_INST->egrCongestion(save_path);
    out->max_congestion = congestion.max_congestion;
    out->total_congestion = congestion.total_congestion;
    return true;
  });
}

}  // extern "C"
