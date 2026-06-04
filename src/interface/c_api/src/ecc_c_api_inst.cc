#include <cstdint>
#include <string>

#include "ecc_c_api_internal.hh"
#include "ecc_tools_c_api.h"
#include "idm.h"

namespace {

auto require_string(const char* value, const char* argument_name) -> bool
{
  if (value == nullptr) {
    ecc::c_api::set_error(std::string(argument_name) + " must not be null");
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

ecc_ffi_status_t ecc_ffi_inst_place_instance(const char* inst_name,
                                             int32_t llx,
                                             int32_t lly,
                                             const char* orient,
                                             const char* cell_master,
                                             const char* source)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(inst_name, "inst_name")
      || !ecc::c_api::validate_non_empty_string(orient, "orient") || !require_string(cell_master, "cell_master")
      || !require_string(source, "source")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_inst_place_instance", [&]() {
    return dmInst->placeInst(inst_name, llx, lly, orient, cell_master, source);
  });
}

}  // extern "C"
