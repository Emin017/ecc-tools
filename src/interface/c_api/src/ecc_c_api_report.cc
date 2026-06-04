#include <cstddef>
#include <cstdint>
#include <string>

#include "ecc_c_api_internal.hh"
#include "ecc_tools_c_api.h"
#include "idm.h"
#include "report_manager.h"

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

}  // namespace

extern "C" {

ecc_ffi_status_t ecc_ffi_report_db(const char* path)
{
  ecc::c_api::clear_error();
  if (!require_string(path, "path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_report_db", [&]() { return rptInst->reportDBSummary(path); });
}

ecc_ffi_status_t ecc_ffi_report_wirelength(const char* path)
{
  ecc::c_api::clear_error();
  if (!require_string(path, "path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_report_wirelength", [&]() { return rptInst->reportWL(path); });
}

ecc_ffi_status_t ecc_ffi_report_congestion(const char* path)
{
  ecc::c_api::clear_error();
  if (!require_string(path, "path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_report_congestion", [&]() { return rptInst->reportCongestion(path); });
}

ecc_ffi_status_t ecc_ffi_report_dangling_net(const char* path)
{
  ecc::c_api::clear_error();
  if (!require_string(path, "path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_report_dangling_net", [&]() { return rptInst->reportDanglingNet(path); });
}

ecc_ffi_status_t ecc_ffi_report_route(const char* path, const char* net_name, int summary)
{
  ecc::c_api::clear_error();
  if (!require_string(path, "path") || !require_string(net_name, "net_name")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_report_route", [&]() { return rptInst->reportRoute(path, net_name, summary != 0); });
}

ecc_ffi_status_t ecc_ffi_report_place_distribution(const char* const* prefixes, std::size_t prefix_count)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_string_array(prefixes, prefix_count, "prefixes")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_report_place_distribution", [&]() {
    return rptInst->reportPlaceDistribution(ecc::c_api::string_array_to_vector(prefixes, prefix_count));
  });
}

ecc_ffi_status_t ecc_ffi_report_prefixed_instance(const char* prefix, int32_t level, int32_t num_threshold)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(prefix, "prefix") || !require_positive(level, "level")
      || !require_positive(num_threshold, "num_threshold")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_report_prefixed_instance",
                                   [&]() { return rptInst->reportInstLevel(prefix, level, num_threshold); });
}

ecc_ffi_status_t ecc_ffi_report_drc(const char* path)
{
  ecc::c_api::clear_error();
  if (!require_string(path, "path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_report_drc", [&]() { return rptInst->reportDRC(path); });
}

}  // extern "C"
