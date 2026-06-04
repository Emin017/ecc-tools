#include <cstddef>
#include <string>
#include <vector>

#include "ecc_c_api_internal.hh"
#include "ecc_tools_c_api.h"
#include "flow.h"
#include "idm.h"

namespace {

auto validate_optional_string(const char* value, const char* argument_name) -> bool
{
  return value == nullptr || ecc::c_api::validate_non_empty_string(value, argument_name);
}

auto set_if_present(void (idm::DataConfig::*setter)(const std::string), const char* value) -> void
{
  if (value != nullptr) {
    (dmInst->get_config().*setter)(value);
  }
}

auto set_vector_if_present(void (idm::DataConfig::*setter)(const std::vector<std::string>), const char* const* values,
                           std::size_t count) -> void
{
  if (count > 0U) {
    (dmInst->get_config().*setter)(ecc::c_api::string_array_to_vector(values, count));
  }
}

}  // namespace

extern "C" {

ecc_ffi_status_t ecc_ffi_config_flow_init(const char* flow_config)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(flow_config, "flow_config")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_config_flow_init", [&]() {
    return iplf::plfInst->initFlow(flow_config);
  });
}

ecc_ffi_status_t ecc_ffi_config_db_init(const ecc_ffi_config_db_init_options_t* options)
{
  ecc::c_api::clear_error();
  if (options == nullptr) {
    ecc::c_api::set_error("options must not be null");
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (options->size < sizeof(ecc_ffi_config_db_init_options_t)) {
    ecc::c_api::set_error("options size is smaller than ecc_ffi_config_db_init_options_t");
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!validate_optional_string(options->config_path, "config_path")
      || !validate_optional_string(options->tech_lef_path, "tech_lef_path") || !validate_optional_string(options->def_path, "def_path")
      || !validate_optional_string(options->verilog_path, "verilog_path")
      || !validate_optional_string(options->output_path, "output_path")
      || !validate_optional_string(options->feature_path, "feature_path")
      || !validate_optional_string(options->sdc_path, "sdc_path")
      || !ecc::c_api::validate_string_array(options->lef_paths, options->lef_count, "lef_paths")
      || !ecc::c_api::validate_string_array(options->lib_paths, options->lib_count, "lib_paths")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_config_db_init", [&]() {
    auto& config = dmInst->get_config();
    if (options->config_path != nullptr && !config.initConfig(options->config_path)) {
      return false;
    }
    set_if_present(&idm::DataConfig::set_tech_lef_path, options->tech_lef_path);
    set_vector_if_present(&idm::DataConfig::set_lef_paths, options->lef_paths, options->lef_count);
    set_if_present(&idm::DataConfig::set_def_path, options->def_path);
    set_if_present(&idm::DataConfig::set_verilog_path, options->verilog_path);
    set_if_present(&idm::DataConfig::set_output_path, options->output_path);
    set_if_present(&idm::DataConfig::set_feature_path, options->feature_path);
    set_vector_if_present(&idm::DataConfig::set_lib_paths, options->lib_paths, options->lib_count);
    set_if_present(&idm::DataConfig::set_sdc_path, options->sdc_path);
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_flow_exit(void)
{
  ecc::c_api::clear_error();
  ecc::c_api::set_error("ecc_ffi_flow_exit is not supported by the underlying flow API");
  return ECC_FFI_UNSUPPORTED;
}

}  // extern "C"
