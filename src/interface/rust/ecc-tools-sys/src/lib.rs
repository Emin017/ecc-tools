#![allow(non_camel_case_types)]

use core::ffi::{c_char, c_int, c_uint};

#[repr(C)]
#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub enum ecc_ffi_status_t {
    ECC_FFI_OK = 0,
    ECC_FFI_INVALID_ARGUMENT = 1,
    ECC_FFI_NOT_INITIALIZED = 2,
    ECC_FFI_RUNTIME_ERROR = 3,
    ECC_FFI_UNSUPPORTED = 4,
}

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct ecc_ffi_version_t {
    pub abi_major: c_uint,
    pub abi_minor: c_uint,
    pub abi_patch: c_uint,
    pub library_version: *const c_char,
}

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct ecc_ffi_config_db_init_options_t {
    pub size: usize,
    pub config_path: *const c_char,
    pub tech_lef_path: *const c_char,
    pub lef_paths: *const *const c_char,
    pub lef_count: usize,
    pub def_path: *const c_char,
    pub verilog_path: *const c_char,
    pub output_path: *const c_char,
    pub feature_path: *const c_char,
    pub lib_paths: *const *const c_char,
    pub lib_count: usize,
    pub sdc_path: *const c_char,
}

#[cfg_attr(not(test), link(name = "ecc_tools_c_api"))]
extern "C" {
    pub fn ecc_ffi_version() -> ecc_ffi_version_t;
    pub fn ecc_ffi_has_module(module_name: *const c_char) -> c_int;
    pub fn ecc_ffi_last_error() -> *const c_char;
    pub fn ecc_ffi_clear_error();
    pub fn ecc_ffi_rcx_init(config_path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_rcx_run() -> ecc_ffi_status_t;
    pub fn ecc_ffi_rcx_report() -> ecc_ffi_status_t;
    pub fn ecc_ffi_config_flow_init(flow_config: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_config_db_init(
        options: *const ecc_ffi_config_db_init_options_t,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_flow_exit() -> ecc_ffi_status_t;
    pub fn ecc_ffi_idb_init() -> ecc_ffi_status_t;
    pub fn ecc_ffi_idb_tech_lef_init() -> ecc_ffi_status_t;
    pub fn ecc_ffi_idb_lef_init(
        lef_paths: *const *const c_char,
        lef_count: usize,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_idb_def_init(def_path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_idb_verilog_init(
        verilog_path: *const c_char,
        top_module: *const c_char,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_idb_save_data(path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_idb_load_data(path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_idb_reset_data() -> ecc_ffi_status_t;
}

#[cfg(test)]
mod tests {
    use super::*;
    use core::ffi::{c_char, c_int};

    #[test]
    fn status_values_match_c_header() {
        assert_eq!(ecc_ffi_status_t::ECC_FFI_OK as i32, 0);
        assert_eq!(ecc_ffi_status_t::ECC_FFI_INVALID_ARGUMENT as i32, 1);
        assert_eq!(ecc_ffi_status_t::ECC_FFI_NOT_INITIALIZED as i32, 2);
        assert_eq!(ecc_ffi_status_t::ECC_FFI_RUNTIME_ERROR as i32, 3);
        assert_eq!(ecc_ffi_status_t::ECC_FFI_UNSUPPORTED as i32, 4);
    }

    #[test]
    fn extern_signatures_are_declared() {
        let _: unsafe extern "C" fn() -> ecc_ffi_version_t = ecc_ffi_version;
        let _: unsafe extern "C" fn(*const c_char) -> c_int = ecc_ffi_has_module;
        let _: unsafe extern "C" fn() -> *const c_char = ecc_ffi_last_error;
        let _: unsafe extern "C" fn() = ecc_ffi_clear_error;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_rcx_init;
        let _: unsafe extern "C" fn() -> ecc_ffi_status_t = ecc_ffi_rcx_run;
        let _: unsafe extern "C" fn() -> ecc_ffi_status_t = ecc_ffi_rcx_report;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_config_flow_init;
        let _: unsafe extern "C" fn(*const ecc_ffi_config_db_init_options_t) -> ecc_ffi_status_t =
            ecc_ffi_config_db_init;
        let _: unsafe extern "C" fn() -> ecc_ffi_status_t = ecc_ffi_flow_exit;
        let _: unsafe extern "C" fn() -> ecc_ffi_status_t = ecc_ffi_idb_init;
        let _: unsafe extern "C" fn() -> ecc_ffi_status_t = ecc_ffi_idb_tech_lef_init;
        let _: unsafe extern "C" fn(*const *const c_char, usize) -> ecc_ffi_status_t =
            ecc_ffi_idb_lef_init;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_idb_def_init;
        let _: unsafe extern "C" fn(*const c_char, *const c_char) -> ecc_ffi_status_t =
            ecc_ffi_idb_verilog_init;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_idb_save_data;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_idb_load_data;
        let _: unsafe extern "C" fn() -> ecc_ffi_status_t = ecc_ffi_idb_reset_data;
    }
}
