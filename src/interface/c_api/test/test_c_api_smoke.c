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
  char verilog_path[256];
  snprintf(lef_path, sizeof(lef_path), "%s/minimal.lef", fixture_dir);
  snprintf(def_path, sizeof(def_path), "%s/minimal.def", fixture_dir);
  snprintf(verilog_path, sizeof(verilog_path), "%s/two_modules.v", fixture_dir);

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

  unlink(verilog_path);
  unlink(def_path);
  unlink(lef_path);
  rmdir(fixture_dir);

  if (expect_true(ecc_ffi_idb_save_data(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_load_data(0) == ECC_FFI_INVALID_ARGUMENT)) {
    return 1;
  }
  if (expect_true(ecc_ffi_idb_reset_data() == ECC_FFI_OK)) {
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

  return 0;
}
