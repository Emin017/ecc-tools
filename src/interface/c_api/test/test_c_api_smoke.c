#define _POSIX_C_SOURCE 200809L

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "ecc_tools_c_api.h"

#define CHECK(condition)                                                            \
  do {                                                                              \
    if (!(condition)) {                                                             \
      fprintf(stderr, "%s:%d: check failed: %s\n", __FILE__, __LINE__, #condition); \
      return 1;                                                                     \
    }                                                                               \
  } while (0)

/* Returns the pending exception code (0 when none is pending) and clears it. */
static int take_error(void)
{
  ecc_ffi_SWIG_CException* exception = ecc_ffi_SWIG_CException_get_pending();
  if (exception == 0) {
    return 0;
  }
  const int code = ecc_ffi_SWIG_CException_code_get(exception);
  ecc_ffi_SWIG_CException_reset_pending();
  return code;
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

/* Whether the file starts with the gzip magic bytes 1f 8b. */
static bool is_gzip(const char* path)
{
  FILE* file = fopen(path, "rb");
  if (file == 0) {
    return false;
  }
  unsigned char magic[2] = {0, 0};
  const size_t count = fread(magic, 1, sizeof(magic), file);
  fclose(file);
  return count == sizeof(magic) && magic[0] == 0x1f && magic[1] == 0x8b;
}

int main(void)
{
  /* Library information and string ownership. */
  const char* version = ecc_ffi_library_version();
  CHECK(version != 0 && strlen(version) > 0);
  free((void*) version);
  CHECK(ecc_ffi_abi_version() == 2);
  CHECK(ecc_ffi_has_module("ircx"));
  CHECK(!ecc_ffi_has_module("unknown"));
  CHECK(take_error() == 0);
  CHECK(!ecc_ffi_has_module(0));
  CHECK(take_error() == ecc_ffi_ERROR_INVALID_ARGUMENT);

  /* Container handles. */
  ecc_ffi_string_vector* vector = ecc_ffi_string_vector_new();
  ecc_ffi_string_vector_push_back(vector, "first");
  CHECK(ecc_ffi_string_vector_size(vector) == 1);
  const char* first = ecc_ffi_string_vector_get(vector, 0);
  CHECK(first != 0 && strcmp(first, "first") == 0);
  free((void*) first);
  ecc_ffi_string_vector_delete(vector);
  ecc_ffi_string_map* map = ecc_ffi_string_map_new();
  ecc_ffi_string_map_set(map, "-filler", "BUF");
  CHECK(ecc_ffi_string_map_has_key(map, "-filler"));

  /* Argument validation is reported as ERROR_INVALID_ARGUMENT. */
  CHECK(!ecc_ffi_lef_init(0));
  CHECK(take_error() == ecc_ffi_ERROR_INVALID_ARGUMENT);
  CHECK(!ecc_ffi_def_init(0));
  CHECK(take_error() == ecc_ffi_ERROR_INVALID_ARGUMENT);
  CHECK(!ecc_ffi_verilog_init("design.v", 0));
  CHECK(take_error() == ecc_ffi_ERROR_INVALID_ARGUMENT);
  CHECK(!ecc_ffi_add_placement_blockage(10, 10, 0, 0));
  CHECK(take_error() == ecc_ffi_ERROR_INVALID_ARGUMENT);
  CHECK(!ecc_ffi_add_routing_blockage(0, 0, 0, 10, 10, false));
  CHECK(take_error() == ecc_ffi_ERROR_INVALID_ARGUMENT);

  char fixture_dir[] = "/tmp/ecc_c_api_smoke_XXXXXX";
  CHECK(mkdtemp(fixture_dir) != 0);
  char lef_path[256];
  char def_path[256];
  char verilog_path[256];
  char route_data_path[256];
  char rt_config_path[256];
  char saved_def_path[256];
  char saved_netlist_path[256];
  char gds_path[256];
  char missing_layer_map_path[256];
  snprintf(lef_path, sizeof(lef_path), "%s/minimal.lef", fixture_dir);
  snprintf(def_path, sizeof(def_path), "%s/minimal.def", fixture_dir);
  snprintf(verilog_path, sizeof(verilog_path), "%s/two_modules.v", fixture_dir);
  snprintf(route_data_path, sizeof(route_data_path), "%s/route_data.json", fixture_dir);
  snprintf(rt_config_path, sizeof(rt_config_path), "%s/rt.json", fixture_dir);
  snprintf(saved_def_path, sizeof(saved_def_path), "%s/out.def.gz", fixture_dir);
  snprintf(saved_netlist_path, sizeof(saved_netlist_path), "%s/out.v.gz", fixture_dir);
  snprintf(gds_path, sizeof(gds_path), "%s/out.gds", fixture_dir);
  snprintf(missing_layer_map_path, sizeof(missing_layer_map_path), "%s/missing.map", fixture_dir);
  CHECK(write_text_file(lef_path,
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
        == 0);
  CHECK(write_text_file(def_path,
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
        == 0);
  CHECK(write_text_file(verilog_path,
                        "module first(input a, output y);\n"
                        "  assign y = a;\n"
                        "endmodule\n"
                        "module second(input a, output y);\n"
                        "  assign y = a;\n"
                        "endmodule\n")
        == 0);
  CHECK(write_text_file(route_data_path, "{}\n") == 0);
  CHECK(write_text_file(rt_config_path, "{\"RT\":{\"-temp_directory_path\":\"/tmp/ecc_rt\",\"-thread_number\":\"1\"}}\n") == 0);

  ecc_ffi_string_vector* lefs = ecc_ffi_string_vector_new();
  ecc_ffi_string_vector_push_back(lefs, lef_path);

  /* Tool errors become ERROR_RUNTIME instead of terminating the process. */
  CHECK(ecc_ffi_idb_init());
  CHECK(ecc_ffi_lef_init(lefs));
  CHECK(!ecc_ffi_verilog_init(verilog_path, ""));
  CHECK(take_error() == ecc_ffi_ERROR_RUNTIME);

  /* A loaded design can be reported on. */
  CHECK(ecc_ffi_idb_init());
  CHECK(ecc_ffi_lef_init(lefs));
  CHECK(ecc_ffi_def_init(def_path));
  const char* plain_report_path = "ecc_c_api_smoke_report.rpt";
  unlink(plain_report_path);
  CHECK(ecc_ffi_report_dangling_net(plain_report_path));
  CHECK(take_error() == 0);
  unlink(plain_report_path);
  CHECK(!ecc_ffi_place_instance("", 0, 0, "N", "BUF", ""));
  CHECK(take_error() == ecc_ffi_ERROR_INVALID_ARGUMENT);
  CHECK(ecc_ffi_feature_route_read(route_data_path));

  /* The writers save the loaded design, gzip-compressed for ".gz" names. */
  CHECK(ecc_ffi_def_save(saved_def_path));
  CHECK(take_error() == 0);
  CHECK(ecc_ffi_netlist_save(saved_netlist_path, 0, false));
  CHECK(take_error() == 0);
  CHECK(is_gzip(saved_def_path));
  CHECK(is_gzip(saved_netlist_path));
  CHECK(!ecc_ffi_def_save(0));
  CHECK(take_error() == ecc_ffi_ERROR_INVALID_ARGUMENT);
  CHECK(!ecc_ffi_gds_save(gds_path, ""));
  CHECK(take_error() == ecc_ffi_ERROR_INVALID_ARGUMENT);
  /* saveGDSII reports a layer map it cannot load with ECCLOG.error, which throws here. */
  CHECK(!ecc_ffi_gds_save(gds_path, missing_layer_map_path));
  CHECK(take_error() == ecc_ffi_ERROR_RUNTIME);
  /* The saved DEF loads again, as the next step of a flow loads it. */
  CHECK(ecc_ffi_idb_init());
  CHECK(ecc_ffi_lef_init(lefs));
  CHECK(ecc_ffi_def_init(saved_def_path));
  CHECK(take_error() == 0);
  CHECK(ecc_ffi_reset_data());
  ecc_ffi_string_vector_delete(lefs);

  /* Without a design, tool calls report ERROR_NOT_INITIALIZED instead of crashing. */
  CHECK(!ecc_ffi_init_rt(rt_config_path, 0));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_run_ert(rt_config_path, 0));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_run_rt());
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_init_drc(0, 128));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_run_drc());
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_insert_filler(0, map));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_check_antenna(0, 0));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_repair_antenna(0, 0));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_insert_metal(0, 0));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_flatten_def(0, 0));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_cut_def(0, 0));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_analyze_driver());
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_init_pw(0, 0));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_run_pw(false, false));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_init_lvs(0, 128));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_run_lvs());
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_init_emir(0, 0, 128, 0, 0, 0, false, 0, false));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_run_emir());
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_init_fp("fp.json"));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_run_fp());
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_run_simple_fp());
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_init_rcx("rcx.json", 0));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_report_db(0));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_report_route(0, "", true));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_report_drc("drc.rpt"));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_feature_summary("summary.json"));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_run_cts("cts.json", ""));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_init_sta(0, 0, 0));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_place_instance("u1", 0, 0, "N", "BUF", ""));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_add_placement_blockage(0, 0, 10, 10));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(ecc_ffi_eval_total_wirelength() == 0);
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_def_save(saved_def_path));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  /* The design is checked before the arguments. */
  CHECK(!ecc_ffi_def_save(""));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_netlist_save(saved_netlist_path, 0, false));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);
  CHECK(!ecc_ffi_gds_save(gds_path, missing_layer_map_path));
  CHECK(take_error() == ecc_ffi_ERROR_NOT_INITIALIZED);

  /* run_rcx follows Python: it returns false until init_rcx succeeds. */
  CHECK(!ecc_ffi_run_rcx());
  CHECK(take_error() == 0);
  /* run_sta before init_sta is rejected by STAInterface. */
  CHECK(!ecc_ffi_run_sta());
  CHECK(take_error() == ecc_ffi_ERROR_RUNTIME);
  CHECK(!ecc_ffi_is_model_ready());
  CHECK(take_error() == 0);

  /* Python dict results are malloc-allocated JSON strings. */
  const char* timing_json = ecc_ffi_cts_timing_feature();
  CHECK(timing_json != 0);
  CHECK(strstr(timing_json, "\"availability\":\"unavailable\"") != 0);
  free((void*) timing_json);

  /* Lifecycle calls that need a full tool session are only checked for presence;
   * flow_exit terminates the process like Python flow_exit. */
  bool (*volatile lifecycle[])(void) = {
      ecc_ffi_flow_exit,   ecc_ffi_destroy_cts,          ecc_ffi_destroy_drc, ecc_ffi_destroy_emir,        ecc_ffi_destroy_fp,
      ecc_ffi_destroy_lvs, ecc_ffi_destroy_mj,           ecc_ffi_destroy_pw,  ecc_ffi_destroy_rcx,         ecc_ffi_destroy_rt,
      ecc_ffi_destroy_sta, ecc_ffi_prepare_timing_model, ecc_ffi_extract_lib, ecc_ffi_export_timing_model,
  };
  for (size_t index = 0; index < sizeof(lifecycle) / sizeof(lifecycle[0]); ++index) {
    CHECK(lifecycle[index] != 0);
  }

  ecc_ffi_string_map_delete(map);
  unlink(saved_netlist_path);
  unlink(saved_def_path);
  unlink(route_data_path);
  unlink(rt_config_path);
  unlink(verilog_path);
  unlink(def_path);
  unlink(lef_path);
  rmdir(fixture_dir);
  return 0;
}
