#include <any>
#include <cstdint>
#include <fstream>
#include <map>
#include <stdexcept>
#include <string>

#include "STAInterface.hpp"
#include "ecc_c_api_internal.hh"
#include "ecc_tools_c_api.h"
#include "json.hpp"
#include "json_parser.h"

namespace {

auto require_path(const char* value, const char* argument_name) -> bool
{
  return ecc::c_api::validate_non_empty_string(value, argument_name);
}

// Reads the "STA" section with the same schema as the Python binding
// (python_interface::initStaConfigMapByJSON in py_ista_utils.cpp).
auto load_sta_config(const char* config_path, std::map<std::string, std::any>& config_map) -> bool
{
  std::ifstream config_file(config_path);
  if (!config_file.is_open()) {
    return false;
  }

  nlohmann::json json;
  config_file >> json;

  auto read = [&json](const std::string& key) -> std::string { return ecc::getJsonData(json, {"STA", key}); };

  std::string value = read("-hierarchy_verilog");
  if (!value.empty()) {
    config_map["-hierarchy_verilog"] = value;
  }
  for (const std::string key : {"-temp_directory_path", "-timing_corner"}) {
    value = read(key);
    if (!value.empty()) {
      config_map[key] = value;
    }
  }
  for (const std::string key : {"-thread_number", "-output_timing_reports", "-output_timing_features", "-timing_path_limit", "-max_paths",
                                "-nworst", "-max_path", "-path_report_number"}) {
    value = read(key);
    if (!value.empty()) {
      config_map[key] = std::stoi(value);
    }
  }
  for (const std::string key :
       {"-min_slew_degradation", "-adjust_driver_resistance", "-small_rc_fanout_reduction", "-check_constant_capacitance"}) {
    value = read(key);
    if (!value.empty()) {
      if (value != "0" && value != "1") {
        throw std::invalid_argument(key + " must be 0 or 1");
      }
      config_map[key] = static_cast<int32_t>(value == "1");
    }
  }
  for (const std::string key : {"-slack_lesser_than", "-slack_greater_than"}) {
    value = read(key);
    if (!value.empty()) {
      config_map[key] = std::stod(value);
    }
  }
  return true;
}

auto init_sta(const char* config_path) -> bool
{
  std::map<std::string, std::any> config_map;
  if (!load_sta_config(config_path, config_map)) {
    return false;
  }
  // Start every init from a fresh STA session, and release partial state on
  // failure the same way the Tcl init_sta command does.
  if (STAI.isInitialized()) {
    STAI.destroySTA();
  }
  try {
    if (STAI.initSTA(config_map)) {
      return true;
    }
  } catch (...) {
    STAI.destroySTA();
    throw;
  }
  STAI.destroySTA();
  return false;
}

}  // namespace

extern "C" {

ecc_ffi_status_t ecc_ffi_ista_init(const char* config_path)
{
  ecc::c_api::clear_error();
  if (!require_path(config_path, "config_path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ista_init", [&]() { return init_sta(config_path); });
}

ecc_ffi_status_t ecc_ffi_ista_run(const char* config_path)
{
  ecc::c_api::clear_error();
  if (!require_path(config_path, "config_path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ista_run", [&]() {
    if (!init_sta(config_path)) {
      return false;
    }
    STAI.runSTA();
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_ista_release(void)
{
  return ecc::c_api::call_bool_api("ecc_ffi_ista_release", []() {
    STAI.destroySTA();
    return true;
  });
}

}  // extern "C"
