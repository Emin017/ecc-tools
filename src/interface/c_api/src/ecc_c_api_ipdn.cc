#include <string>

#include "IdbLayer.h"
#include "ecc_c_api_internal.hh"
#include "ecc_tools_c_api.h"
#include "idm.h"
#include "ipdn_api.h"

namespace {

auto require_string(const char* value, const char* argument_name) -> bool
{
  if (value == nullptr) {
    ecc::c_api::set_error(std::string(argument_name) + " must not be null");
    return false;
  }
  return true;
}

auto require_positive(double value, const char* argument_name) -> bool
{
  if (value <= 0.0) {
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

ecc_ffi_status_t ecc_ffi_ipdn_add_io(const char* pin_name, const char* net_name, const char* direction, int is_power)
{
  ecc::c_api::clear_error();
  if (!require_string(pin_name, "pin_name") || !ecc::c_api::validate_non_empty_string(net_name, "net_name")
      || !ecc::c_api::validate_non_empty_string(direction, "direction")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ipdn_add_io", [&]() {
    const std::string pin = pin_name[0] == '\0' ? net_name : pin_name;
    pdnApiInst->addIOPin(pin, net_name, direction, is_power != 0);
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_ipdn_global_connect(const char* net_name, const char* instance_pin_name, int is_power)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(net_name, "net_name")
      || !ecc::c_api::validate_non_empty_string(instance_pin_name, "instance_pin_name")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ipdn_global_connect", [&]() {
    pdnApiInst->globalConnect(net_name, instance_pin_name, is_power != 0);
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_ipdn_create_grid(const char* layer_name, const char* power_net_name, const char* ground_net_name, double width,
                                          double offset)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(layer_name, "layer_name")
      || !ecc::c_api::validate_non_empty_string(power_net_name, "power_net_name")
      || !ecc::c_api::validate_non_empty_string(ground_net_name, "ground_net_name") || !require_positive(width, "width") || offset < 0.0) {
    if (offset < 0.0) {
      ecc::c_api::set_error("offset must be non-negative");
    }
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }
  if (!require_routing_layer(layer_name)) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ipdn_create_grid", [&]() {
    pdnApiInst->createGrid(power_net_name, ground_net_name, layer_name, width, offset);
    return true;
  });
}

ecc_ffi_status_t ecc_ffi_ipdn_create_stripe(const char* layer_name, const char* power_net_name, const char* ground_net_name, double width,
                                            double pitch, double offset)
{
  ecc::c_api::clear_error();
  if (!ecc::c_api::validate_non_empty_string(layer_name, "layer_name")
      || !ecc::c_api::validate_non_empty_string(power_net_name, "power_net_name")
      || !ecc::c_api::validate_non_empty_string(ground_net_name, "ground_net_name") || !require_positive(width, "width")
      || !require_positive(pitch, "pitch") || offset < 0.0) {
    if (offset < 0.0) {
      ecc::c_api::set_error("offset must be non-negative");
    }
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }
  if (!require_routing_layer(layer_name)) {
    return ECC_FFI_INVALID_ARGUMENT;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_ipdn_create_stripe", [&]() {
    pdnApiInst->createStripe(power_net_name, ground_net_name, layer_name, width, pitch, offset);
    return true;
  });
}

}  // extern "C"
