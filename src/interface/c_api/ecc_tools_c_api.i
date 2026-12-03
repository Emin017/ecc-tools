// SWIG interface for the ecc-tools C API.
//
// `swig -c++ -c -nocxx -namespace ecc_ffi` turns this file into
// ecc_tools_c_api.h and its wrapper source (see CMakeLists.txt):
// - every function registered with pybind (py_register_*.h) in the modules
//   listed in CMakeLists.txt is exported as ecc_ffi_<python name>;
// - ecc_c_api_native.hh adds iCTS/iSTA (whose Python bindings need pybind11)
//   and the iDB/evaluation calls kept from the original C API.
//
// C conventions:
// - Functions return the C++ result. Failures raise a pending exception:
//   check ecc_ffi_SWIG_CException_get_pending(), read code/msg, then call
//   ecc_ffi_SWIG_CException_reset_pending(). Codes are listed in error_code.
// - Optional Python arguments (None) are NULL pointers; required strings and
//   paths must not be NULL.
// - Lists and dicts are ecc_ffi_string_vector / ecc_ffi_string_map handles;
//   NULL means an empty container.
// - Returned strings (JSON for Python dict results) are malloc-allocated and
//   must be released with free().

%module ecc_tools_c_api

%{
#include <filesystem>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include "ecc_c_api_native.hh"
#include "py_config.h"
#include "py_feature.h"
#include "py_flow.h"
#include "py_idrc.h"
#include "py_iemir.h"
#include "py_ifp.h"
#include "py_ilvs.h"
#include "py_imj.h"
#include "py_ipw.h"
#include "py_ircx.h"
#include "py_irt.h"
#include "py_report.h"

// Converts the in-flight C++ exception into the pending SWIG exception.
static void ecc_ffi_raise_current_exception()
{
  try {
    throw;
  } catch (const ecc_c_api::NotInitializedError& error) {
    SWIG_CException_Raise(ERROR_NOT_INITIALIZED, error.what());
  } catch (const std::invalid_argument& error) {
    SWIG_CException_Raise(ERROR_INVALID_ARGUMENT, error.what());
  } catch (const std::exception& error) {
    SWIG_CException_Raise(ERROR_RUNTIME, error.what());
  } catch (...) {
    SWIG_CException_Raise(ERROR_UNKNOWN, "unknown C++ exception");
  }
}
%}

%include <stdint.i>
%include <std_string.i>
%include <std_vector.i>
%include <std_map.i>

// C has no default arguments: export one function taking every argument.
%feature("compactdefaultargs");

// ---------------------------------------------------------------------------
// Argument conversions
// ---------------------------------------------------------------------------

// Required strings and paths: NULL is an invalid argument.
%typemap(in) const std::string& (std::string temp) %{
  if (!$input) {
    SWIG_CException_Raise(ERROR_INVALID_ARGUMENT, "string argument must not be NULL");
    return $null;
  }
  temp = $input;
  $1 = &temp;
%}

%typemap(ctype) const std::filesystem::path& "const char *"
%typemap(in) const std::filesystem::path& (std::filesystem::path temp) %{
  if (!$input) {
    SWIG_CException_Raise(ERROR_INVALID_ARGUMENT, "path argument must not be NULL");
    return $null;
  }
  temp = std::filesystem::path($input);
  $1 = &temp;
%}

// Optional arguments (Python None): NULL, and for paths also "", mean "not given".
%typemap(ctype) const std::optional<std::filesystem::path>& "const char *"
%typemap(in) const std::optional<std::filesystem::path>& (std::optional<std::filesystem::path> temp) %{
  if ($input && *$input) {
    temp = std::filesystem::path($input);
  }
  $1 = &temp;
%}

%typemap(ctype) const std::optional<std::string>& "const char *"
%typemap(in) const std::optional<std::string>& (std::optional<std::string> temp) %{
  if ($input) {
    temp = std::string($input);
  }
  $1 = &temp;
%}

// Containers are passed as handles; NULL means an empty container.
%typemap(in) const std::vector<std::string>& (std::vector<std::string> temp) %{
  $1 = $input ? (std::vector<std::string>*) $input : &temp;
%}

%typemap(ctype) const std::vector<std::filesystem::path>& "$typemap(ctype, std::vector<std::string>*)"
%typemap(in) const std::vector<std::filesystem::path>& (std::vector<std::filesystem::path> temp) %{
  if ($input) {
    for (const std::string& value : *(std::vector<std::string>*) $input) {
      temp.emplace_back(value);
    }
  }
  $1 = &temp;
%}

%typemap(in) std::map<std::string, std::string>& (std::map<std::string, std::string> temp) %{
  $1 = $input ? (std::map<std::string, std::string>*) $input : &temp;
%}
%typemap(in) const std::map<std::string, std::string>& (std::map<std::string, std::string> temp) %{
  $1 = $input ? (std::map<std::string, std::string>*) $input : &temp;
%}

%template(string_vector) std::vector<std::string>;
%template(string_map) std::map<std::string, std::string>;

// ---------------------------------------------------------------------------
// Error handling
// ---------------------------------------------------------------------------

%exception {
  try {
    $action
  } catch (...) {
    ecc_ffi_raise_current_exception();
    return $null;
  }
}

// Python dereferences the loaded design without checking it; report
// ERROR_NOT_INITIALIZED instead of crashing.
%define ECC_FFI_REQUIRES_DESIGN(FUNC)
%exception FUNC {
  try {
    ecc_c_api::require_design();
    $action
  } catch (...) {
    ecc_ffi_raise_current_exception();
    return $null;
  }
}
%enddef

// ---------------------------------------------------------------------------
// Native entry points (ecc_c_api_native.hh)
// ---------------------------------------------------------------------------

%rename(wirelength_result) ecc_c_api::WirelengthResult;
%rename(density_result) ecc_c_api::DensityResult;
%rename(congestion_result) ecc_c_api::CongestionResult;

%include "ecc_c_api_native.hh"

// ---------------------------------------------------------------------------
// Python bindings: export exactly the functions registered with pybind, under
// their Python names (generated from py_register_*.h).
// ---------------------------------------------------------------------------

%rename("$ignore", %$isfunction) "";
%include "ecc_ffi_python_names.i"

ECC_FFI_REQUIRES_DESIGN(python_interface::feature_summary)
ECC_FFI_REQUIRES_DESIGN(python_interface::feature_tool)
ECC_FFI_REQUIRES_DESIGN(python_interface::feature_pl_eval)
ECC_FFI_REQUIRES_DESIGN(python_interface::feature_cts_eval)
ECC_FFI_REQUIRES_DESIGN(python_interface::feature_eval_map)
ECC_FFI_REQUIRES_DESIGN(python_interface::feature_route)
ECC_FFI_REQUIRES_DESIGN(python_interface::feature_macro_drc)
ECC_FFI_REQUIRES_DESIGN(python_interface::feature_eval_summary)
ECC_FFI_REQUIRES_DESIGN(python_interface::feature_timing_eval_summary)
ECC_FFI_REQUIRES_DESIGN(python_interface::feature_net_eval)
ECC_FFI_REQUIRES_DESIGN(python_interface::feature_cong_map)
ECC_FFI_REQUIRES_DESIGN(python_interface::init_emir)
ECC_FFI_REQUIRES_DESIGN(python_interface::run_emir)
ECC_FFI_REQUIRES_DESIGN(python_interface::init_fp)
ECC_FFI_REQUIRES_DESIGN(python_interface::run_simple_fp)
ECC_FFI_REQUIRES_DESIGN(python_interface::run_fp)
ECC_FFI_REQUIRES_DESIGN(python_interface::init_lvs)
ECC_FFI_REQUIRES_DESIGN(python_interface::run_lvs)
ECC_FFI_REQUIRES_DESIGN(python_interface::insertFiller)
ECC_FFI_REQUIRES_DESIGN(python_interface::checkAntenna)
ECC_FFI_REQUIRES_DESIGN(python_interface::repairAntenna)
ECC_FFI_REQUIRES_DESIGN(python_interface::insertMetal)
ECC_FFI_REQUIRES_DESIGN(python_interface::defFlatten)
ECC_FFI_REQUIRES_DESIGN(python_interface::analyzeDriver)
ECC_FFI_REQUIRES_DESIGN(python_interface::cutDEF)
ECC_FFI_REQUIRES_DESIGN(python_interface::initPW)
ECC_FFI_REQUIRES_DESIGN(python_interface::runPW)
ECC_FFI_REQUIRES_DESIGN(python_interface::init_rcx)
ECC_FFI_REQUIRES_DESIGN(python_interface::initRT)
ECC_FFI_REQUIRES_DESIGN(python_interface::runERT)
ECC_FFI_REQUIRES_DESIGN(python_interface::runRT)
ECC_FFI_REQUIRES_DESIGN(python_interface::reportDbSummary)
ECC_FFI_REQUIRES_DESIGN(python_interface::reportWireLength)
ECC_FFI_REQUIRES_DESIGN(python_interface::reportCong)
ECC_FFI_REQUIRES_DESIGN(python_interface::reportDanglingNet)
ECC_FFI_REQUIRES_DESIGN(python_interface::reportRoute)
ECC_FFI_REQUIRES_DESIGN(python_interface::reportPlaceDistribution)
ECC_FFI_REQUIRES_DESIGN(python_interface::reportPrefixedInst)
ECC_FFI_REQUIRES_DESIGN(python_interface::reportDRC)

// iDRC keeps session state: run_drc is rejected until init_drc succeeds.
%exception python_interface::init_drc {
  try {
    ecc_c_api::require_design();
    $action
    ecc_c_api::set_drc_initialized(true);
  } catch (...) {
    ecc_ffi_raise_current_exception();
    return $null;
  }
}
%exception python_interface::run_drc {
  try {
    ecc_c_api::require_design();
    ecc_c_api::require_drc_initialized();
    $action
  } catch (...) {
    ecc_ffi_raise_current_exception();
    return $null;
  }
}
%exception python_interface::destroy_drc {
  try {
    ecc_c_api::set_drc_initialized(false);
    $action
  } catch (...) {
    ecc_ffi_raise_current_exception();
    return $null;
  }
}

%include "py_config.h"
%include "py_feature.h"
%include "py_flow.h"
%include "py_idrc.h"
%include "py_iemir.h"
%include "py_ifp.h"
%include "py_ilvs.h"
%include "py_imj.h"
%include "py_ipw.h"
%include "py_ircx.h"
%include "py_irt.h"
%include "py_report.h"
