#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "ecc_tools_c_api.h"

static int expect_true(int condition)
{
  return condition ? 0 : 1;
}

static int write_text_file(const char* path, const char* content)
{
  FILE* file = fopen(path, "w");
  if (file == 0) {
    return 1;
  }
  if (fputs(content, file) < 0) {
    fclose(file);
    return 1;
  }
  return fclose(file) == 0 ? 0 : 1;
}

int main(void)
{
  ecc_ffi_version_t version = ecc_ffi_version();
  if (expect_true(version.abi_major == 1)) {
    return 1;
  }
  if (expect_true(version.abi_minor == 0)) {
    return 1;
  }
  if (expect_true(version.abi_patch == 0)) {
    return 1;
  }
  if (expect_true(version.library_version != 0)) {
    return 1;
  }
  if (expect_true(strlen(version.library_version) > 0)) {
    return 1;
  }

  if (expect_true(ecc_ffi_has_module("rcx") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("config") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("flow") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("idb") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("ifp") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("inst") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("ipdn") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("irt") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("idrc") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("icts") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("izh") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("report") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("feature") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("ista") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("eval") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("vectorization") == 1)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module("unknown") == 0)) {
    return 1;
  }
  if (expect_true(ecc_ffi_has_module(0) == 0)) {
    return 1;
  }

  if (expect_true(ecc_ffi_rcx_init(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  const char* error = ecc_ffi_last_error();
  if (expect_true(error != 0)) {
    return 1;
  }
  if (expect_true(strlen(error) > 0)) {
    return 1;
  }

  ecc_ffi_clear_error();
  error = ecc_ffi_last_error();
  if (expect_true(error != 0)) {
    return 1;
  }
  if (expect_true(strlen(error) == 0)) {
    return 1;
  }

  if (expect_true(ecc_ffi_rcx_init("") == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  error = ecc_ffi_last_error();
  if (expect_true(error != 0)) {
    return 1;
  }
  if (expect_true(strlen(error) > 0)) {
    return 1;
  }

  if (expect_true(ecc_ffi_config_flow_init(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_config_flow_init("") == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }

  ecc_ffi_config_db_init_options_t db_options;
  memset(&db_options, 0, sizeof(db_options));
  db_options.size = sizeof(db_options);
  if (expect_true(ecc_ffi_config_db_init(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_config_db_init(&db_options) == ECC_FFI_OK)) {
    return 1;
  }
  db_options.lef_paths = 0;
  db_options.lef_count = 1;
  if (expect_true(ecc_ffi_config_db_init(&db_options) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }

  if (expect_true(ecc_ffi_idb_init() == ECC_FFI_OK)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_lef_init(0, 1) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  const char* empty_lefs[] = {""};
  if (expect_true(ecc_ffi_idb_lef_init(empty_lefs, 1) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_def_init(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_verilog_init(0, "top") == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_verilog_init("design.v", 0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_verilog_init("design.v", "") == ECC_FFI_RUNTIME_ERROR)) {
    return 1;
  }
  char fixture_dir[] = "/tmp/ecc_c_api_smoke_XXXXXX";
  if (expect_true(mkdtemp(fixture_dir) != 0)) {
    return 1;
  }

  char lef_path[256];
  char def_path[256];
  char missing_lib_path[256];
  char route_data_path[256];
  char rt_config_path[256];
  char verilog_path[256];
  char zh_config_path[256];
  snprintf(lef_path, sizeof(lef_path), "%s/minimal.lef", fixture_dir);
  snprintf(def_path, sizeof(def_path), "%s/minimal.def", fixture_dir);
  snprintf(missing_lib_path, sizeof(missing_lib_path), "%s/missing.lib", fixture_dir);
  snprintf(route_data_path, sizeof(route_data_path), "%s/route_data.json", fixture_dir);
  snprintf(rt_config_path, sizeof(rt_config_path), "%s/rt.json", fixture_dir);
  snprintf(verilog_path, sizeof(verilog_path), "%s/two_modules.v", fixture_dir);
  snprintf(zh_config_path, sizeof(zh_config_path), "%s/zh.json", fixture_dir);

  if (expect_true(write_text_file(lef_path,
                                  "VERSION 5.8 ;\n"
                                  "BUSBITCHARS \"[]\" ;\n"
                                  "DIVIDERCHAR \"/\" ;\n"
                                  "UNITS\n"
                                  "  DATABASE MICRONS 1000 ;\n"
                                  "END UNITS\n"
                                  "LAYER M1\n"
                                  "  TYPE ROUTING ;\n"
                                  "  DIRECTION HORIZONTAL ;\n"
                                  "  PITCH 0.2 ;\n"
                                  "  WIDTH 0.1 ;\n"
                                  "END M1\n"
                                  "LAYER VIA1\n"
                                  "  TYPE CUT ;\n"
                                  "END VIA1\n"
                                  "SITE CORE\n"
                                  "  CLASS CORE ;\n"
                                  "  SIZE 1 BY 1 ;\n"
                                  "  SYMMETRY X Y ;\n"
                                  "END CORE\n"
                                  "MACRO BUF\n"
                                  "  CLASS CORE ;\n"
                                  "  ORIGIN 0 0 ;\n"
                                  "  SIZE 1 BY 1 ;\n"
                                  "  SYMMETRY X Y ;\n"
                                  "  SITE CORE ;\n"
                                  "END BUF\n"
                                  "END LIBRARY\n")
                  == 0)) {
    return 1;
  }
  if (expect_true(write_text_file(def_path,
                                  "VERSION 5.8 ;\n"
                                  "DIVIDERCHAR \"/\" ;\n"
                                  "BUSBITCHARS \"[]\" ;\n"
                                  "DESIGN smoke ;\n"
                                  "UNITS DISTANCE MICRONS 1000 ;\n"
                                  "DIEAREA ( 0 0 ) ( 10000 10000 ) ;\n"
                                  "COMPONENTS 0 ;\n"
                                  "END COMPONENTS\n"
                                  "PINS 0 ;\n"
                                  "END PINS\n"
                                  "NETS 0 ;\n"
                                  "END NETS\n"
                                  "END DESIGN\n")
                  == 0)) {
    return 1;
  }
  if (expect_true(write_text_file(verilog_path,
                                  "module first(input a, output y);\n"
                                  "  assign y = a;\n"
                                  "endmodule\n"
                                  "module second(input a, output y);\n"
                                  "  assign y = a;\n"
                                  "endmodule\n")
                  == 0)) {
    return 1;
  }
  if (expect_true(write_text_file(route_data_path, "{}\n") == 0)) {
    return 1;
  }
  if (expect_true(write_text_file(rt_config_path,
                                  "{\"RT\":{\"-temp_directory_path\":\"/tmp/ecc_rt\","
                                  "\"-bottom_routing_layer\":\"M1\","
                                  "\"-top_routing_layer\":\"M1\","
                                  "\"-thread_number\":1,"
                                  "\"-enable_timing\":0,"
                                  "\"-output_inter_result\":0}}\n")
                  == 0)) {
    return 1;
  }
  if (expect_true(write_text_file(zh_config_path, "{\"insert_buffer\":\"BUF\"}\n") == 0)) {
    return 1;
  }

  const char* fixture_lefs[] = {lef_path};
  if (expect_true(ecc_ffi_idb_init() == ECC_FFI_OK)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_lef_init(fixture_lefs, 1) == ECC_FFI_OK)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_verilog_init(verilog_path, "") == ECC_FFI_RUNTIME_ERROR)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_init() == ECC_FFI_OK)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_lef_init(fixture_lefs, 1) == ECC_FFI_OK)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_def_init(def_path) == ECC_FFI_OK)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ifp_auto_place_pins("UNKNOWN", 1, 1, 0, 0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ifp_auto_place_pins("VIA1", 1, 1, 0, 0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ipdn_create_grid("UNKNOWN", "VDD", "VSS", 1.0, 0.0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ipdn_create_stripe("VIA1", "VDD", "VSS", 1.0, 10.0, 0.0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  const char* plain_report_path = "ecc_c_api_smoke_report.rpt";
  unlink(plain_report_path);
  if (expect_true(ecc_ffi_report_dangling_net(plain_report_path) == ECC_FFI_OK)) {
    return 1;
  }
  unlink(plain_report_path);

  if (expect_true(ecc_ffi_idb_save_data(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_load_data(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_reset_data() == ECC_FFI_OK)) {
    return 1;
  }
  if (expect_true(ecc_ffi_irt_init(rt_config_path) == ECC_FFI_NOT_INITIALIZED)) {
    return 1;
  }
  if (expect_true(ecc_ffi_irt_run_ert(rt_config_path) == ECC_FFI_NOT_INITIALIZED)) {
    return 1;
  }
  if (expect_true(ecc_ffi_irt_run() == ECC_FFI_NOT_INITIALIZED)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idrc_init("", 128) == ECC_FFI_NOT_INITIALIZED)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idrc_run("", "") == ECC_FFI_NOT_INITIALIZED)) {
    return 1;
  }
  if (expect_true(ecc_ffi_izh_fix_fanout(zh_config_path) == ECC_FFI_NOT_INITIALIZED)) {
    return 1;
  }
  const char* missing_libs[] = {missing_lib_path};
  if (expect_true(ecc_ffi_ista_read_liberty(missing_libs, 1) == ECC_FFI_RUNTIME_ERROR)) {
    return 1;
  }
  if (expect_true(ecc_ffi_flow_exit() == ECC_FFI_UNSUPPORTED)) {
    return 1;
  }

  ecc_ffi_rect_i32_t box = {0, 0, 10, 10};
  ecc_ffi_rect_f64_t area = {0.0, 0.0, 10.0, 10.0};
  if (expect_true(ecc_ffi_ifp_init_floorplan(0, &area, "CORE", "IO", "CORNER") == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ifp_init_floorplan(&area, 0, "CORE", "IO", "CORNER") == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ifp_init_floorplan(&area, &area, 0, "IO", "CORNER") == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ifp_make_tracks(0, 0, 1, 0, 1) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ifp_auto_place_pins("M1", 1, 1, 0, 1) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ifp_place_port(0, 0, 0, 1, 1, "M1") == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ifp_add_placement_blockage(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ifp_add_routing_blockage(0, 1, &box, 0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ifp_tapcell(0, 1.0, "ENDCAP") == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_inst_place_instance(0, 0, 0, "N", "", "") == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ipdn_add_io(0, "VDD", "INPUT", 1) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ipdn_global_connect(0, "VPWR", 1) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ipdn_create_grid(0, "VDD", "VSS", 1.0, 0.0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ipdn_create_stripe(0, "VDD", "VSS", 1.0, 10.0, 0.0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_irt_init(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_irt_run_ert(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  ecc_ffi_status_t (*volatile irt_run_symbol)(void) = ecc_ffi_irt_run;
  if (expect_true(irt_run_symbol != 0)) {
    return 1;
  }
  ecc_ffi_status_t (*volatile irt_destroy_symbol)(void) = ecc_ffi_irt_destroy;
  if (expect_true(irt_destroy_symbol != 0)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idrc_init(0, 128) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idrc_init("", 0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idrc_run(0, "") == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idrc_save(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_icts_run(0, "") == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_icts_report(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_izh_fix_fanout(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_izh_insert_filler(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_report_db(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_report_wirelength(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_report_congestion(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_report_dangling_net(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_report_route("", 0, 1) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_report_place_distribution(0, 1) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_report_prefixed_instance(0, 1, 1) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_report_drc(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_report_drc("") == ECC_FFI_NOT_INITIALIZED)) {
    return 1;
  }
  if (expect_true(ecc_ffi_feature_summary(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_feature_tool("out.json", 0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_feature_pl_eval("out.json", 0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_feature_cts_eval("out.json", 0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_feature_eval_map("out.json", 0, 1) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_feature_route(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_feature_route_read(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_feature_route_read(route_data_path) == ECC_FFI_OK)) {
    return 1;
  }
  if (expect_true(ecc_ffi_feature_macro_drc("out.json", 0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_feature_eval_summary("out.json", 0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_feature_timing_eval_summary(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_feature_net_eval(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_feature_cong_map(0, "dir") == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ista_init(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ista_run(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  ecc_ffi_status_t (*volatile ista_release_symbol)(void) = ecc_ffi_ista_release;
  if (expect_true(ista_release_symbol != 0)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ista_read_netlist(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ista_read_liberty(0, 1) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ista_link_design(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ista_read_sdc(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_ista_read_spef(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  ecc_ffi_status_t (*volatile ista_update_timing_symbol)(void) = ecc_ffi_ista_update_timing;
  if (expect_true(ista_update_timing_symbol != 0)) {
    return 1;
  }
  ecc_ffi_status_t (*volatile ista_report_timing_symbol)(void) = ecc_ffi_ista_report_timing;
  if (expect_true(ista_report_timing_symbol != 0)) {
    return 1;
  }
  ecc_ffi_eval_total_wirelength_t wirelength;
  if (expect_true(ecc_ffi_eval_total_wirelength(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_eval_total_wirelength(&wirelength) == ECC_FFI_NOT_INITIALIZED)) {
    return 1;
  }
  ecc_ffi_eval_density_value_t density;
  if (expect_true(ecc_ffi_eval_cell_density(1, 1, "", 0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_eval_cell_density(0, 1, "", &density) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_eval_pin_density(1, 0, "", &density) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_eval_net_density(1, 1, 0, &density) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  ecc_ffi_eval_congestion_value_t congestion;
  if (expect_true(ecc_ffi_eval_rudy_congestion(0, 1, "", &congestion) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_eval_lut_rudy_congestion(1, 0, "", &congestion) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_eval_egr_congestion(0, &congestion) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_vectorization_layout_patches(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_vectorization_layout_graph(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_vectorization_generate_vectors(0, 9, 9, 1, 0, 0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_vectorization_generate_vectors("", 0, 9, 1, 0, 0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_vectorization_read_vectors_nets(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_vectorization_read_vectors_nets_patterns(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }

  unlink(route_data_path);
  unlink(rt_config_path);
  unlink(verilog_path);
  unlink(zh_config_path);
  unlink(def_path);
  unlink(lef_path);
  rmdir(fixture_dir);

  return 0;
}
