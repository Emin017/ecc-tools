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
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct ecc_ffi_rect_f64_t {
    pub llx: c_double,
    pub lly: c_double,
    pub urx: c_double,
    pub ury: c_double,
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
    pub fn ecc_ffi_ifp_init_floorplan(
        die_area: *const ecc_ffi_rect_f64_t,
        core_area: *const ecc_ffi_rect_f64_t,
        core_site: *const c_char,
        io_site: *const c_char,
        corner_site: *const c_char,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_ifp_make_tracks(
        layer: *const c_char,
        x_start: i32,
        x_step: i32,
        y_start: i32,
        y_step: i32,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_ifp_auto_place_pins(
        layer: *const c_char,
        width: i32,
        height: i32,
        sides: *const *const c_char,
        side_count: usize,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_ifp_place_port(
        pin_name: *const c_char,
        offset_x: i32,
        offset_y: i32,
        width: i32,
        height: i32,
        layer: *const c_char,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_ifp_add_placement_blockage(box_: *const ecc_ffi_rect_i32_t) -> ecc_ffi_status_t;
    pub fn ecc_ffi_ifp_add_routing_blockage(
        layers: *const *const c_char,
        layer_count: usize,
        box_: *const ecc_ffi_rect_i32_t,
        except_pg_net: c_int,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_ifp_tapcell(
        tapcell: *const c_char,
        distance: c_double,
        endcap: *const c_char,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_inst_place_instance(
        inst_name: *const c_char,
        llx: i32,
        lly: i32,
        orient: *const c_char,
        cell_master: *const c_char,
        source: *const c_char,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_ipdn_add_io(
        pin_name: *const c_char,
        net_name: *const c_char,
        direction: *const c_char,
        is_power: c_int,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_ipdn_global_connect(
        net_name: *const c_char,
        instance_pin_name: *const c_char,
        is_power: c_int,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_ipdn_create_grid(
        layer_name: *const c_char,
        power_net_name: *const c_char,
        ground_net_name: *const c_char,
        width: c_double,
        offset: c_double,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_ipdn_create_stripe(
        layer_name: *const c_char,
        power_net_name: *const c_char,
        ground_net_name: *const c_char,
        width: c_double,
        pitch: c_double,
        offset: c_double,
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
    pub fn ecc_ffi_idrc_save(path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_icts_run(
        cts_config: *const c_char,
        cts_work_dir: *const c_char,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_icts_report(path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_izh_fix_fanout(config_path: *const c_char) -> ecc_ffi_status_t;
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
    pub fn ecc_ffi_ista_read_netlist(file_name: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_ista_read_liberty(
        lib_files: *const *const c_char,
        lib_count: usize,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_ista_link_design(cell_name: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_ista_read_sdc(file_name: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_ista_read_spef(file_name: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_ista_update_timing() -> ecc_ffi_status_t;
    pub fn ecc_ffi_ista_report_timing() -> ecc_ffi_status_t;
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
    pub fn ecc_ffi_vectorization_layout_patches(path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_vectorization_layout_graph(path: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_vectorization_generate_vectors(
        dir: *const c_char,
        patch_row_step: i32,
        patch_col_step: i32,
        batch_mode: c_int,
        is_placement_mode: c_int,
        sta_mode: i32,
    ) -> ecc_ffi_status_t;
    pub fn ecc_ffi_vectorization_read_vectors_nets(dir: *const c_char) -> ecc_ffi_status_t;
    pub fn ecc_ffi_vectorization_read_vectors_nets_patterns(
        path: *const c_char,
    ) -> ecc_ffi_status_t;
}

#[cfg(test)]
mod tests {
    use super::*;
    use core::ffi::{c_char, c_double, c_int};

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
        let _: unsafe extern "C" fn(
            *const ecc_ffi_rect_f64_t,
            *const ecc_ffi_rect_f64_t,
            *const c_char,
            *const c_char,
            *const c_char,
        ) -> ecc_ffi_status_t = ecc_ffi_ifp_init_floorplan;
        let _: unsafe extern "C" fn(*const c_char, i32, i32, i32, i32) -> ecc_ffi_status_t =
            ecc_ffi_ifp_make_tracks;
        let _: unsafe extern "C" fn(
            *const c_char,
            i32,
            i32,
            *const *const c_char,
            usize,
        ) -> ecc_ffi_status_t = ecc_ffi_ifp_auto_place_pins;
        let _: unsafe extern "C" fn(
            *const c_char,
            i32,
            i32,
            i32,
            i32,
            *const c_char,
        ) -> ecc_ffi_status_t = ecc_ffi_ifp_place_port;
        let _: unsafe extern "C" fn(*const ecc_ffi_rect_i32_t) -> ecc_ffi_status_t =
            ecc_ffi_ifp_add_placement_blockage;
        let _: unsafe extern "C" fn(
            *const *const c_char,
            usize,
            *const ecc_ffi_rect_i32_t,
            c_int,
        ) -> ecc_ffi_status_t = ecc_ffi_ifp_add_routing_blockage;
        let _: unsafe extern "C" fn(*const c_char, c_double, *const c_char) -> ecc_ffi_status_t =
            ecc_ffi_ifp_tapcell;
        let _: unsafe extern "C" fn(
            *const c_char,
            i32,
            i32,
            *const c_char,
            *const c_char,
            *const c_char,
        ) -> ecc_ffi_status_t = ecc_ffi_inst_place_instance;
        let _: unsafe extern "C" fn(
            *const c_char,
            *const c_char,
            *const c_char,
            c_int,
        ) -> ecc_ffi_status_t = ecc_ffi_ipdn_add_io;
        let _: unsafe extern "C" fn(*const c_char, *const c_char, c_int) -> ecc_ffi_status_t =
            ecc_ffi_ipdn_global_connect;
        let _: unsafe extern "C" fn(
            *const c_char,
            *const c_char,
            *const c_char,
            c_double,
            c_double,
        ) -> ecc_ffi_status_t = ecc_ffi_ipdn_create_grid;
        let _: unsafe extern "C" fn(
            *const c_char,
            *const c_char,
            *const c_char,
            c_double,
            c_double,
            c_double,
        ) -> ecc_ffi_status_t = ecc_ffi_ipdn_create_stripe;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_irt_init;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_irt_run_ert;
        let _: unsafe extern "C" fn() -> ecc_ffi_status_t = ecc_ffi_irt_run;
        let _: unsafe extern "C" fn() -> ecc_ffi_status_t = ecc_ffi_irt_destroy;
        let _: unsafe extern "C" fn(*const c_char, i32) -> ecc_ffi_status_t = ecc_ffi_idrc_init;
        let _: unsafe extern "C" fn(*const c_char, *const c_char) -> ecc_ffi_status_t =
            ecc_ffi_idrc_run;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_idrc_save;
        let _: unsafe extern "C" fn(*const c_char, *const c_char) -> ecc_ffi_status_t =
            ecc_ffi_icts_run;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_icts_report;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_izh_fix_fanout;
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
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_ista_read_netlist;
        let _: unsafe extern "C" fn(*const *const c_char, usize) -> ecc_ffi_status_t =
            ecc_ffi_ista_read_liberty;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_ista_link_design;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_ista_read_sdc;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t = ecc_ffi_ista_read_spef;
        let _: unsafe extern "C" fn() -> ecc_ffi_status_t = ecc_ffi_ista_update_timing;
        let _: unsafe extern "C" fn() -> ecc_ffi_status_t = ecc_ffi_ista_report_timing;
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
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t =
            ecc_ffi_vectorization_layout_patches;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t =
            ecc_ffi_vectorization_layout_graph;
        let _: unsafe extern "C" fn(
            *const c_char,
            i32,
            i32,
            c_int,
            c_int,
            i32,
        ) -> ecc_ffi_status_t = ecc_ffi_vectorization_generate_vectors;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t =
            ecc_ffi_vectorization_read_vectors_nets;
        let _: unsafe extern "C" fn(*const c_char) -> ecc_ffi_status_t =
            ecc_ffi_vectorization_read_vectors_nets_patterns;
    }
}
