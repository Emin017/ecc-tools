#pragma once

// C++ entry points exported through SWIG (see ecc_tools_c_api.i) that have no
// pybind-free python_interface equivalent:
// - iCTS and iSTA, whose python_interface sources depend on pybind11;
// - the iDB, instance, blockage and evaluation calls kept from the original
//   C API (py_idb is intentionally not wrapped);
// - the py_idb calls Python ECC's steps use: the readers lib_init,
//   lvs_verilog_init, sdc_init and spef_init, the writers def_save,
//   netlist_save, gds_save, tcl_save and write_abstract_lef, and set_net.
// Errors are reported by throwing; the SWIG layer turns them into a pending
// ecc_ffi_SWIG_CException with one of the error codes below.

#include <cstdint>
#include <filesystem>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

// Codes returned by ecc_ffi_SWIG_CException_code_get.
enum error_code
{
  ERROR_RUNTIME = 1,
  ERROR_INVALID_ARGUMENT = 2,
  ERROR_NOT_INITIALIZED = 3,
  ERROR_UNKNOWN = 4
};

namespace ecc_c_api {

struct WirelengthResult
{
  int64_t hpwl = 0;
  int64_t flute = 0;
  int64_t htree = 0;
  int64_t vtree = 0;
  int64_t grwl = 0;
};

struct DensityResult
{
  double max_density = 0.0;
  double avg_density = 0.0;
};

struct CongestionResult
{
  double max_congestion = 0.0;
  double total_congestion = 0.0;
};

// Library information.
std::string library_version();
int abi_version();
bool has_module(const std::string& module_name);

// iDB (kept from the original C API).
bool idb_init();
bool tech_lef_init();
bool lef_init(const std::vector<std::string>& lef_paths);
bool def_init(const std::filesystem::path& def_path);
bool verilog_init(const std::filesystem::path& verilog_path, const std::string& top_module);
// Parses and links the Liberty files with thread_number workers, as py_idb's
// lib_init does; init_sta reads the libraries loaded here. idb_init and
// reset_data discard them, so call it after idb_init. Returns false, with the
// reason in the log, when a file fails to parse or link; the libraries loaded
// before stay active.
bool lib_init(const std::vector<std::string>& lib_paths, int32_t thread_number);
// Reads the netlist LVS compares the layout with, next to the loaded design
// (py_idb's lvs_verilog_init). Returns false when no LEF is loaded or the
// netlist cannot be read.
bool lvs_verilog_init(const std::filesystem::path& verilog_path, const std::string& top_module);
// Sets the SDC file that init_sta, run_cts and init_pw read when they start;
// the file is not read here.
bool sdc_init(const std::filesystem::path& sdc_path);
// Reads the parasitics that iSTA and iPW use. idb_init and reset_data discard
// them, so call it after idb_init.
bool spef_init(const std::filesystem::path& spef_path);
bool save_data(const std::filesystem::path& path);
bool load_data(const std::filesystem::path& path);
bool reset_data();
bool place_instance(const std::string& inst_name, int32_t llx, int32_t lly, const std::string& orient, const std::string& cell_master,
                    const std::string& source);
bool add_placement_blockage(int32_t llx, int32_t lly, int32_t urx, int32_t ury);
bool add_routing_blockage(const std::vector<std::string>& layers, int32_t llx, int32_t lly, int32_t urx, int32_t ury, bool except_pg_net);

// iDB writers, as in py_idb (py_db.cpp). A name containing ".gz" (DEF) or
// ending in ".gz" (netlist) is written gzip-compressed.
bool def_save(const std::filesystem::path& def_path);
bool netlist_save(const std::filesystem::path& netlist_path, const std::vector<std::string>& exclude_cell_names,
                  bool is_add_space_for_escape_name);
bool gds_save(const std::filesystem::path& gds_path, const std::filesystem::path& layer_map_path);
// A Tcl script that places the design's placed and fixed blocks (macros) where
// they are now.
bool tcl_save(const std::filesystem::path& tcl_path);
// The design as an abstract LEF, to use it as a macro in another design.
bool write_abstract_lef(const std::filesystem::path& lef_path);

// iDB edits, as in py_idb (py_db_op.h).
// Sets a net's connect type: SIGNAL, ANALOG, POWER, GROUND, CLOCK, TIEOFF,
// SCAN or RESET. Returns false when the design has no such net.
bool set_net(const std::string& net_name, const std::string& net_type);

// Evaluation (kept from the original C API).
WirelengthResult eval_total_wirelength();
DensityResult eval_cell_density(int32_t bin_count_x, int32_t bin_count_y, const std::filesystem::path& save_path);
DensityResult eval_pin_density(int32_t bin_count_x, int32_t bin_count_y, const std::filesystem::path& save_path);
DensityResult eval_net_density(int32_t bin_count_x, int32_t bin_count_y, const std::filesystem::path& save_path);
CongestionResult eval_rudy_congestion(int32_t bin_count_x, int32_t bin_count_y, const std::filesystem::path& save_path);
CongestionResult eval_lut_rudy_congestion(int32_t bin_count_x, int32_t bin_count_y, const std::filesystem::path& save_path);
CongestionResult eval_egr_congestion(const std::filesystem::path& save_path);

// py_icts: run_cts, cts_report, destroy_cts, cts_timing_feature, cts_clock_graph.
// Dict results are returned as JSON with the same keys as the Python dicts.
bool run_cts(const std::filesystem::path& cts_config, const std::filesystem::path& cts_work_dir);
bool cts_report(const std::filesystem::path& path);
bool destroy_cts();
std::string cts_timing_feature();
std::string cts_clock_graph();

// py_ista: init_sta, prepare_timing_model, export_timing_model, run_sta,
// extract_lib, destroy_sta, is_model_ready, is_timing_ready, sta_clock_graph.
bool init_sta(const std::optional<std::filesystem::path>& config, const std::map<std::string, std::string>& config_dict,
              const std::vector<std::string>& min_lib_paths);
bool prepare_timing_model();
bool export_timing_model();
bool run_sta();
bool extract_lib();
bool destroy_sta();
bool is_model_ready();
bool is_timing_ready();
std::string sta_clock_graph();

#ifndef SWIG

class NotInitializedError : public std::runtime_error
{
 public:
  using std::runtime_error::runtime_error;
};

// Throws NotInitializedError unless an iDB design and layout are loaded.
void require_design();

// iDRC session state, tracked so run_drc can reject calls before init_drc.
void set_drc_initialized(bool initialized);
void require_drc_initialized();

#endif

}  // namespace ecc_c_api
