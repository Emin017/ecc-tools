#include <cstdint>
#include <string>

#include "ecc_c_api_internal.hh"
#include "ecc_tools_c_api.h"
#include "idm.h"
#include "vec_api.h"

namespace {

auto require_string(const char* value, const char* argument_name) -> bool
{
  if (value == nullptr) {
    ecc::c_api::set_error(std::string(argument_name) + " must not be null");
    return false;
  }
  return true;
}

auto require_path(const char* value, const char* argument_name) -> bool
{
  return ecc::c_api::validate_non_empty_string(value, argument_name);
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

ecc_ffi_status_t ecc_ffi_vectorization_layout_patches(const char* path)
{
  ecc::c_api::clear_error();
  if (!require_path(path, "path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_vectorization_layout_patches", [&]() {
    ivec::VectorizationApi api;
    return api.buildVectorizationLayoutData(path);
  });
}

ecc_ffi_status_t ecc_ffi_vectorization_layout_graph(const char* path)
{
  ecc::c_api::clear_error();
  if (!require_path(path, "path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_vectorization_layout_graph", [&]() {
    ivec::VectorizationApi api;
    return api.buildVectorizationGraphData(path);
  });
}

ecc_ffi_status_t ecc_ffi_vectorization_generate_vectors(const char* dir, int32_t patch_row_step, int32_t patch_col_step, int batch_mode,
                                                        int is_placement_mode, int32_t sta_mode)
{
  ecc::c_api::clear_error();
  if (!require_string(dir, "dir") || !require_positive(patch_row_step, "patch_row_step")
      || !require_positive(patch_col_step, "patch_col_step")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_vectorization_generate_vectors", [&]() {
    ivec::VectorizationApi api;
    return api.buildVectorizationFeature(dir, patch_row_step, patch_col_step, batch_mode != 0, is_placement_mode != 0, sta_mode);
  });
}

ecc_ffi_status_t ecc_ffi_vectorization_read_vectors_nets(const char* dir)
{
  ecc::c_api::clear_error();
  if (!require_path(dir, "dir")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_vectorization_read_vectors_nets", [&]() {
    ivec::VectorizationApi api;
    return api.readVectorsNets(dir);
  });
}

ecc_ffi_status_t ecc_ffi_vectorization_read_vectors_nets_patterns(const char* path)
{
  ecc::c_api::clear_error();
  if (!require_path(path, "path")) {
    return ECC_FFI_INVALID_ARGUMENT;
  }
  if (!require_initialized_design()) {
    return ECC_FFI_NOT_INITIALIZED;
  }

  return ecc::c_api::call_bool_api("ecc_ffi_vectorization_read_vectors_nets_patterns", [&]() {
    ivec::VectorizationApi api;
    return api.readVectorsNetsPatterns(path);
  });
}

}  // extern "C"
