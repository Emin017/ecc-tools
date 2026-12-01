#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "ecc_c_api_internal.hh"
#include "ecc_tools_c_api.h"
#include "idm.h"

namespace {

auto require_rect(const ecc_ffi_rect_i32_t* rect, const char* argument_name) -> bool
{
  if (rect == nullptr) {
    ecc::c_api::set_error(std::string(argument_name) + " must not be null");
    return false;
  }
  if (rect->llx > rect->urx || rect->lly > rect->ury) {
    ecc::c_api::set_error(std::string(argument_name) + " must be ordered as ll <= ur");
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

ecc_ffi_status_t ecc_ffi_ifp_add_placement_blockage(const ecc_ffi_rect_i32_t* box)
{
  ecc::c_api::clear_error();
  if (!require_rect(box, "box")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ifp_add_placement_blockage",
                                   [&]() { return dmInst->addPlacementBlockage(box->llx, box->lly, box->urx, box->ury) != nullptr; });
}

ecc_ffi_status_t ecc_ffi_ifp_add_routing_blockage(const char* const* layers, std::size_t layer_count, const ecc_ffi_rect_i32_t* box,
                                                  int except_pg_net)
{
  ecc::c_api::clear_error();
  if (layer_count == 0U) {
    ecc::c_api::set_error("layers must contain at least one entry");
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!ecc::c_api::validate_string_array(layers, layer_count, "layers") || !require_rect(box, "box")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ifp_add_routing_blockage", [&]() {
    dmInst->addRoutingBlockage(box->llx, box->lly, box->urx, box->ury, ecc::c_api::string_array_to_vector(layers, layer_count),
                               except_pg_net != 0);
    return true;
  });
}

}  // extern "C"
