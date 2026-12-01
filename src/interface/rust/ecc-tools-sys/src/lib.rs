#![allow(non_camel_case_types)]

use core::ffi::{c_char, c_double, c_int, c_uint};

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

#[repr(C)]
#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct ecc_ffi_rect_i32_t {
    pub llx: i32,
    pub lly: i32,
    pub urx: i32,
    pub ury: i32,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct ecc_ffi_eval_total_wirelength_t {
    pub hpwl: i64,
    pub flute: i64,
    pub htree: i64,
    pub vtree: i64,
    pub grwl: i64,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct ecc_ffi_eval_density_value_t {
    pub max_density: c_double,
    pub avg_density: c_double,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct ecc_ffi_eval_congestion_value_t {
    pub max_congestion: c_double,
    pub total_congestion: c_double,
}

#[cfg_attr(not(test), link(name = "ecc_tools_c_api"))]
extern "C" {
    pub fn ecc_ffi_version() -> ecc_ffi_version_t;
    pub fn ecc_ffi_has_module(module_name: *const c_char) -> c_int;
    pub fn ecc_ffi_last_error() -> *const c_char;
    pub fn ecc_ffi_clear_error();
    pub fn ecc_ffi_rcx_init(config_path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_rcx_run() -> ecc_ffi_status_t;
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
    pub fn ecc_ffi_ifp_add_placement_blockage(box_: *const ecc_ffi_rect_i32_t) -> ecc_ffi_status_t;
    pub fn ecc_ffi_ifp_add_routing_blockage(
        layers: *const *const c_char,
        layer_count: usize,
        box_: *const ecc_ffi_rect_i32_t,
        except_pg_net: c_int,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_inst_place_instance(
        inst_name: *const c_char,
        llx: i32,
        lly: i32,
        orient: *const c_char,
        cell_master: *const c_char,
        source: *const c_char,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_irt_init(config_path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_irt_run_ert(config_path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_irt_run() -> ecc_ffi_status_t;
    pub fn ecc_ffi_irt_destroy() -> ecc_ffi_status_t;
    pub fn ecc_ffi_idrc_init(
        temp_directory_path: *const c_char,
        thread_number: i32,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_idrc_run(
        config_path: *const c_char,
        report_path: *const c_char,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_icts_run(
        cts_config: *const c_char,
        cts_work_dir: *const c_char,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_icts_report(path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_izh_insert_filler(config_path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_report_db(path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_report_wirelength(path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_report_congestion(path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_report_dangling_net(path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_report_route(
        path: *const c_char,
        net_name: *const c_char,
        summary: c_int,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_report_place_distribution(
        prefixes: *const *const c_char,
        prefix_count: usize,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_report_prefixed_instance(
        prefix: *const c_char,
        level: i32,
        num_threshold: i32,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_report_drc(path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_feature_summary(path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_feature_tool(path: *const c_char, step: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_feature_pl_eval(json_path: *const c_char, grid_size: i32) -> ecc_ffi_status_t;
    pub fn ecc_ffi_feature_cts_eval(json_path: *const c_char, grid_size: i32) -> ecc_ffi_status_t;
    pub fn ecc_ffi_feature_eval_map(
        path: *const c_char,
        bin_count_x: i32,
        bin_count_y: i32,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_feature_route(path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_feature_route_read(path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_feature_macro_drc(
        path: *const c_char,
        drc_path: *const c_char,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_feature_eval_summary(path: *const c_char, grid_size: i32) -> ecc_ffi_status_t;
    pub fn ecc_ffi_feature_timing_eval_summary(path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_feature_net_eval(path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_feature_cong_map(step: *const c_char, dir: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_ista_init(config_path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_ista_run(config_path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_ista_release() -> ecc_ffi_status_t;
    pub fn ecc_ffi_eval_total_wirelength(
        out: *mut ecc_ffi_eval_total_wirelength_t,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_eval_cell_density(
        bin_count_x: i32,
        bin_count_y: i32,
        save_path: *const c_char,
        out: *mut ecc_ffi_eval_density_value_t,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_eval_pin_density(
        bin_count_x: i32,
        bin_count_y: i32,
        save_path: *const c_char,
        out: *mut ecc_ffi_eval_density_value_t,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_eval_net_density(
        bin_count_x: i32,
        bin_count_y: i32,
        save_path: *const c_char,
        out: *mut ecc_ffi_eval_density_value_t,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_eval_rudy_congestion(
        bin_count_x: i32,
        bin_count_y: i32,
        save_path: *const c_char,
        out: *mut ecc_ffi_eval_congestion_value_t,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_eval_lut_rudy_congestion(
        bin_count_x: i32,
        bin_count_y: i32,
        save_path: *const c_char,
        out: *mut ecc_ffi_eval_congestion_value_t,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_eval_egr_congestion(
        save_path: *const c_char,
        out: *mut ecc_ffi_eval_congestion_value_t,
    ) -> ecc_ffi_status_t;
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
        let _: unsafe extern "C" fn(*const ecc_ffi_rect_i32_t) -> ecc_ffi_status_t =
            ecc_ffi_ifp_add_placement_blockage;
        let _: unsafe extern "C" fn(
            *const *const c_char,
            usize,
            *const ecc_ffi_rect_i32_t,
            c_int,
        ) -> ecc_ffi_status_t = ecc_ffi_ifp_add_routing_blockage;
        let _: unsafe extern "C" fn(
            *const c_char,
            i32,
            i32,
            *const c_char,
            *const c_char,
            *const c_char,
        ) -> ecc_ffi_status_t = ecc_ffi_inst_place_instance;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_irt_init;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_irt_run_ert;
        let _: unsafe extern "C" fn() -> ecc_ffi_status_t = ecc_ffi_irt_run;
        let _: unsafe extern "C" fn() -> ecc_ffi_status_t = ecc_ffi_irt_destroy;
        let _: unsafe extern "C" fn(*const c_char, i32) -> ecc_ffi_status_t = ecc_ffi_idrc_init;
        let _: unsafe extern "C" fn(*const c_char, *const c_char) -> ecc_ffi_status_t =
            ecc_ffi_idrc_run;
        let _: unsafe extern "C" fn(*const c_char, *const c_char) -> ecc_ffi_status_t =
            ecc_ffi_icts_run;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_icts_report;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_izh_insert_filler;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_report_db;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_report_wirelength;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_report_congestion;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t =
            ecc_ffi_report_dangling_net;
        let _: unsafe extern "C" fn(*const c_char, *const c_char, c_int) -> ecc_ffi_status_t =
            ecc_ffi_report_route;
        let _: unsafe extern "C" fn(*const *const c_char, usize) -> ecc_ffi_status_t =
            ecc_ffi_report_place_distribution;
        let _: unsafe extern "C" fn(*const c_char, i32, i32) -> ecc_ffi_status_t =
            ecc_ffi_report_prefixed_instance;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_report_drc;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_feature_summary;
        let _: unsafe extern "C" fn(*const c_char, *const c_char) -> ecc_ffi_status_t =
            ecc_ffi_feature_tool;
        let _: unsafe extern "C" fn(*const c_char, i32) -> ecc_ffi_status_t =
            ecc_ffi_feature_pl_eval;
        let _: unsafe extern "C" fn(*const c_char, i32) -> ecc_ffi_status_t =
            ecc_ffi_feature_cts_eval;
        let _: unsafe extern "C" fn(*const c_char, i32, i32) -> ecc_ffi_status_t =
            ecc_ffi_feature_eval_map;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_feature_route;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_feature_route_read;
        let _: unsafe extern "C" fn(*const c_char, *const c_char) -> ecc_ffi_status_t =
            ecc_ffi_feature_macro_drc;
        let _: unsafe extern "C" fn(*const c_char, i32) -> ecc_ffi_status_t =
            ecc_ffi_feature_eval_summary;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t =
            ecc_ffi_feature_timing_eval_summary;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_feature_net_eval;
        let _: unsafe extern "C" fn(*const c_char, *const c_char) -> ecc_ffi_status_t =
            ecc_ffi_feature_cong_map;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_ista_init;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_ista_run;
        let _: unsafe extern "C" fn() -> ecc_ffi_status_t = ecc_ffi_ista_release;
        let _: unsafe extern "C" fn(*mut ecc_ffi_eval_total_wirelength_t) -> ecc_ffi_status_t =
            ecc_ffi_eval_total_wirelength;
        let _: unsafe extern "C" fn(
            i32,
            i32,
            *const c_char,
            *mut ecc_ffi_eval_density_value_t,
        ) -> ecc_ffi_status_t = ecc_ffi_eval_cell_density;
        let _: unsafe extern "C" fn(
            i32,
            i32,
            *const c_char,
            *mut ecc_ffi_eval_density_value_t,
        ) -> ecc_ffi_status_t = ecc_ffi_eval_pin_density;
        let _: unsafe extern "C" fn(
            i32,
            i32,
            *const c_char,
            *mut ecc_ffi_eval_density_value_t,
        ) -> ecc_ffi_status_t = ecc_ffi_eval_net_density;
        let _: unsafe extern "C" fn(
            i32,
            i32,
            *const c_char,
            *mut ecc_ffi_eval_congestion_value_t,
        ) -> ecc_ffi_status_t = ecc_ffi_eval_rudy_congestion;
        let _: unsafe extern "C" fn(
            i32,
            i32,
            *const c_char,
            *mut ecc_ffi_eval_congestion_value_t,
        ) -> ecc_ffi_status_t = ecc_ffi_eval_lut_rudy_congestion;
        let _: unsafe extern "C" fn(
            *const c_char,
            *mut ecc_ffi_eval_congestion_value_t,
        ) -> ecc_ffi_status_t = ecc_ffi_eval_egr_congestion;
    }
}
