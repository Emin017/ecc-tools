#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "IdbLayer.h"
#include "ecc_c_api_internal.hh"
#include "ecc_tools_c_api.h"
#include "idm.h"
#include "ifp_api.h"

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

auto require_rect(const ecc_ffi_rect_f64_t* rect, const char* argument_name) -> bool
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

auto require_routing_layer(const char* layer_name) -> bool
{
  auto* layer_list = dmInst->get_idb_layout()->get_layers();
  auto* layer = layer_list != nullptr ? layer_list->find_layer(layer_name) : nullptr;
  if (dynamic_cast<idb::IdbLayerRouting*>(layer) == nullptr) {
    ecc::c_api::set_error(std::string("routing layer does not exist: ") + layer_name);
    return false;
  }
  return true;
}

}  // namespace

extern "C" {

ecc_ffi_status_t ecc_ffi_ifp_init_floorplan(const ecc_ffi_rect_f64_t* die_area, const ecc_ffi_rect_f64_t* core_area, const char* core_site,
                                            const char* io_site, const char* corner_site)
{
  ecc::c_api::clear_error();
  if (!require_rect(die_area, "die_area") || !require_rect(core_area, "core_area")
      || !ecc::c_api::validate_non_empty_string(core_site, "core_site") || !ecc::c_api::validate_non_empty_string(io_site, "io_site")
      || !ecc::c_api::validate_non_empty_string(corner_site, "corner_site")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ifp_init_floorplan", [&]() {
    return fpApiInst->initDie(die_area->llx, die_area->lly, die_area->urx, die_area->ury)
           && fpApiInst->initCore(core_area->llx, core_area->lly, core_area->urx, core_area->ury, core_site, io_site, corner_site);
  });
}

ecc_ffi_status_t ecc_ffi_ifp_make_tracks(const char* layer, int32_t x_start, int32_t x_step, int32_t y_start, int32_t y_step)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(layer, "layer") || !require_positive(x_step, "x_step")
      || !require_positive(y_step, "y_step")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ifp_make_tracks",
                                   [&]() { return fpApiInst->makeTracks(layer, x_start, x_step, y_start, y_step); });
}

ecc_ffi_status_t ecc_ffi_ifp_auto_place_pins(const char* layer, int32_t width, int32_t height, const char* const* sides,
                                             std::size_t side_count)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(layer, "layer") || !require_positive(width, "width") || !require_positive(height, "height")
      || !ecc::c_api::validate_string_array(sides, side_count, "sides")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }
  if (!require_routing_layer(layer)) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ifp_auto_place_pins", [&]() {
    return fpApiInst->autoPlacePins(layer, width, height, ecc::c_api::string_array_to_vector(sides, side_count));
  });
}

ecc_ffi_status_t ecc_ffi_ifp_place_port(const char* pin_name, int32_t offset_x, int32_t offset_y, int32_t width, int32_t height,
                                        const char* layer)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(pin_name, "pin_name") || !require_positive(width, "width")
      || !require_positive(height, "height") || !ecc::c_api::validate_non_empty_string(layer, "layer")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ifp_place_port",
                                   [&]() { return fpApiInst->placePort(pin_name, offset_x, offset_y, width, height, layer); });
}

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

ecc_ffi_status_t ecc_ffi_ifp_tapcell(const char* tapcell, double distance, const char* endcap)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(tapcell, "tapcell") || distance < 0.0
      || !ecc::c_api::validate_non_empty_string(endcap, "endcap")) {
    if (distance < 0.0) {
      ecc::c_api::set_error("distance must be non-negative");
    }
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ifp_tapcell", [&]() { return fpApiInst->tapCells(distance, tapcell, endcap); });
}

}  // extern "C"
