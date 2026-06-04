#include <algorithm>
#include <any>
#include <fstream>
#include <map>
#include <string>
#include <vector>

#include "CTSAPI.hh"
#include "DRCInterface.hpp"
#include "RTInterface.hpp"
#include "ZHInterface.hpp"
#include "ecc_c_api_internal.hh"
#include "ecc_tools_c_api.h"
#include "idm.h"
#include "json.hpp"
#include "tool_manager.h"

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

void set_json_value(std::map<std::string, std::any>& config_map, const std::string& key, const nlohmann::json& value)
{
  if (value.is_string()) {
    config_map[key] = value.get<std::string>();
  } else if (value.is_number_integer()) {
    config_map[key] = value.get<int>();
  } else if (value.is_number_float()) {
    config_map[key] = value.get<double>();
  } else if (value.is_boolean()) {
    config_map[key] = value.get<bool>();
  } else if (value.is_array()) {
    if (value.empty() || std::all_of(value.begin(), value.end(), [](const nlohmann::json& item) { return item.is_string(); })) {
      config_map[key] = value.get<std::vector<std::string>>();
    } else if (std::all_of(value.begin(), value.end(), [](const nlohmann::json& item) { return item.is_number_integer(); })) {
      config_map[key] = value.get<std::vector<int>>();
    } else if (std::all_of(value.begin(), value.end(), [](const nlohmann::json& item) { return item.is_number(); })) {
      config_map[key] = value.get<std::vector<double>>();
    }
  }
}

void flatten_json(std::map<std::string, std::any>& config_map, const nlohmann::json& json)
{
  for (const auto& item : json.items()) {
    if (item.value().is_object()) {
      flatten_json(config_map, item.value());
    } else {
      set_json_value(config_map, "-" + item.key(), item.value());
    }
  }
}

auto json_string(const nlohmann::json& json, const char* key, std::string& value) -> bool
{
  if (!json.contains(key)) {
    return false;
  }
  if (json[key].is_string()) {
    value = json[key].get<std::string>();
    return true;
  }
  if (json[key].is_number_integer()) {
    value = std::to_string(json[key].get<int>());
    return true;
  }
  if (json[key].is_boolean()) {
    value = json[key].get<bool>() ? "1" : "0";
    return true;
  }
  return false;
}

auto json_int(const nlohmann::json& json, const char* key, int& value) -> bool
{
  if (!json.contains(key)) {
    return false;
  }
  if (json[key].is_number_integer()) {
    value = json[key].get<int>();
    return true;
  }
  if (json[key].is_string()) {
    value = std::stoi(json[key].get<std::string>());
    return true;
  }
  return false;
}

auto load_rt_config(const char* config_path, std::map<std::string, std::any>& config_map) -> bool
{
  std::ifstream config_file(config_path);
  if (!config_file.is_open()) {
    return false;
  }

  nlohmann::json json;
  config_file >> json;
  if (!json.contains("RT") || !json["RT"].is_object()) {
    return false;
  }

  const auto& rt_json = json["RT"];
  std::string string_value;
  int int_value = 0;
  if (!json_string(rt_json, "-temp_directory_path", string_value)) {
    return false;
  }
  config_map.emplace("-temp_directory_path", string_value);
  if (!json_string(rt_json, "-bottom_routing_layer", string_value)) {
    return false;
  }
  config_map.emplace("-bottom_routing_layer", string_value);
  if (!json_string(rt_json, "-top_routing_layer", string_value)) {
    return false;
  }
  config_map.emplace("-top_routing_layer", string_value);
  if (!json_int(rt_json, "-thread_number", int_value)) {
    return false;
  }
  config_map.emplace("-thread_number", int_value);
  if (!json_int(rt_json, "-enable_timing", int_value)) {
    return false;
  }
  config_map.emplace("-enable_timing", int_value);
  if (!json_int(rt_json, "-output_inter_result", int_value)) {
    return false;
  }
  config_map.emplace("-output_inter_result", int_value);
  if (json_int(rt_json, "-enable_fast_mode", int_value)) {
    config_map.emplace("-enable_fast_mode", int_value);
  }
  for (const auto& item : rt_json.items()) {
    if (!config_map.contains(item.key())) {
      set_json_value(config_map, item.key(), item.value());
    }
  }
  return true;
}

auto load_zh_config(const char* config_path, std::map<std::string, std::any>& config_map) -> bool
{
  std::ifstream config_file(config_path);
  if (!config_file.is_open()) {
    return false;
  }

  nlohmann::json json;
  config_file >> json;
  flatten_json(config_map, json);
  if (json.contains("insert_buffer")) {
    set_json_value(config_map, "-buffer_name", json["insert_buffer"]);
  }
  return true;
}

}  // namespace

extern "C" {

ecc_ffi_status_t ecc_ffi_irt_init(const char* config_path)
{
  ecc::c_api::clear_error();
  if (!require_string(config_path, "config_path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_irt_init", [&]() {
    std::map<std::string, std::any> config_map;
    if (!load_rt_config(config_path, config_map)) {
      return false;
    }
    RTI.initRT(config_map);
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_irt_run_ert(const char* config_path)
{
  ecc::c_api::clear_error();
  if (!require_string(config_path, "config_path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_irt_run_ert", [&]() {
    std::map<std::string, std::any> config_map;
    if (!load_rt_config(config_path, config_map)) {
      return false;
    }
    RTI.runERT(config_map);
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_irt_run(void)
{
  ecc::c_api::clear_error();
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_irt_run", []() {
    RTI.runRT();
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_irt_destroy(void)
{
  return ecc::c_api::call_bool_api("ecc_ffi_irt_destroy", []() {
    RTI.destroyRT();
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_idrc_init(const char* temp_directory_path, int32_t thread_number)
{
  ecc::c_api::clear_error();
  if (!require_string(temp_directory_path, "temp_directory_path") || !require_positive(thread_number, "thread_number")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_idrc_init", [&]() {
    std::map<std::string, std::any> config_map;
    if (temp_directory_path[0] != '\0') {
      config_map.insert(std::make_pair("-temp_directory_path", std::string(temp_directory_path)));
    }
    config_map.insert(std::make_pair("-thread_number", static_cast<int>(thread_number)));
    DRCI.initDRC(config_map, false);
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_idrc_run(const char* config_path, const char* report_path)
{
  ecc::c_api::clear_error();
  if (!require_string(config_path, "config_path") || !require_string(report_path, "report_path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_idrc_run", [&]() { return iplf::tmInst->autoRunDRC(config_path, report_path, true); });
}

ecc_ffi_status_t ecc_ffi_idrc_save(const char* path)
{
  ecc::c_api::clear_error();
  if (!require_string(path, "path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_idrc_save", [&]() { return iplf::tmInst->saveDrcDetailToFile(path); });
}

ecc_ffi_status_t ecc_ffi_icts_run(const char* cts_config, const char* cts_work_dir)
{
  ecc::c_api::clear_error();
  if (!require_string(cts_config, "cts_config") || !require_string(cts_work_dir, "cts_work_dir")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_icts_run", [&]() { return iplf::tmInst->autoRunCTS(cts_config, cts_work_dir); });
}

ecc_ffi_status_t ecc_ffi_icts_report(const char* path)
{
  ecc::c_api::clear_error();
  if (!require_string(path, "path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_icts_report", [&]() {
    CTS_API_INST.report(path);
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_izh_fix_fanout(const char* config_path)
{
  ecc::c_api::clear_error();
  if (!require_string(config_path, "config_path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_izh_fix_fanout", [&]() {
    std::map<std::string, std::any> config_map;
    if (!load_zh_config(config_path, config_map)) {
      return false;
    }
    ZHI.fixFanout(config_map);
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_izh_insert_filler(const char* config_path)
{
  ecc::c_api::clear_error();
  if (!require_string(config_path, "config_path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_izh_insert_filler", [&]() {
    std::map<std::string, std::any> config_map;
    if (!load_zh_config(config_path, config_map)) {
      return false;
    }
    ZHI.insertFiller(config_map);
    return true;
  });
}

}  // extern "C"
