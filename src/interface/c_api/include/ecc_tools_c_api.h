#ifndef ECC_TOOLS_C_API_H
#define ECC_TOOLS_C_API_H

#if defined(_WIN32) && defined(ECC_TOOLS_C_API_BUILD)
#define ECC_TOOLS_C_API_EXPORT __declspec(dllexport)
#elif defined(_WIN32)
#define ECC_TOOLS_C_API_EXPORT __declspec(dllimport)
#elif defined(__GNUC__) || defined(__clang__)
#define ECC_TOOLS_C_API_EXPORT __attribute__((visibility("default")))
#else
#define ECC_TOOLS_C_API_EXPORT
#endif

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum ecc_ffi_status_t
{
  ECC_FFI_OK = 0,
  ECC_FFI_INVALID_ARGUMENT = 1,
  ECC_FFI_NOT_INITIALIZED = 2,
  ECC_FFI_RUNTIME_ERROR = 3,
  ECC_FFI_UNSUPPORTED = 4
} ecc_ffi_status_t;

typedef struct ecc_ffi_version_t
{
  unsigned int abi_major;
  unsigned int abi_minor;
  unsigned int abi_patch;
  const char* library_version;
} ecc_ffi_version_t;

typedef struct ecc_ffi_config_db_init_options_t
{
  size_t size;
  const char* config_path;
  const char* tech_lef_path;
  const char* const* lef_paths;
  size_t lef_count;
  const char* def_path;
  const char* verilog_path;
  const char* output_path;
  const char* feature_path;
  const char* const* lib_paths;
  size_t lib_count;
  const char* sdc_path;
} ecc_ffi_config_db_init_options_t;

typedef struct ecc_ffi_rect_i32_t
{
  int32_t llx;
  int32_t lly;
  int32_t urx;
  int32_t ury;
} ecc_ffi_rect_i32_t;

typedef struct ecc_ffi_rect_f64_t
{
  double llx;
  double lly;
  double urx;
  double ury;
} ecc_ffi_rect_f64_t;

typedef struct ecc_ffi_eval_total_wirelength_t
{
  int64_t hpwl;
  int64_t flute;
  int64_t htree;
  int64_t vtree;
  int64_t grwl;
} ecc_ffi_eval_total_wirelength_t;

typedef struct ecc_ffi_eval_density_value_t
{
  double max_density;
  double avg_density;
} ecc_ffi_eval_density_value_t;

typedef struct ecc_ffi_eval_congestion_value_t
{
  double max_congestion;
  double total_congestion;
} ecc_ffi_eval_congestion_value_t;

ECC_TOOLS_C_API_EXPORT ecc_ffi_version_t ecc_ffi_version(void);
ECC_TOOLS_C_API_EXPORT int ecc_ffi_has_module(const char* module_name);
ECC_TOOLS_C_API_EXPORT const char* ecc_ffi_last_error(void);
ECC_TOOLS_C_API_EXPORT void ecc_ffi_clear_error(void);

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_rcx_init(const char* config_path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_rcx_run(void);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_rcx_report(void);

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_config_flow_init(const char* flow_config);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_config_db_init(const ecc_ffi_config_db_init_options_t* options);

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_flow_exit(void);

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_idb_init(void);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_idb_tech_lef_init(void);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_idb_lef_init(const char* const* lef_paths, size_t lef_count);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_idb_def_init(const char* def_path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_idb_verilog_init(const char* verilog_path, const char* top_module);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_idb_save_data(const char* path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_idb_load_data(const char* path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_idb_reset_data(void);

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ifp_init_floorplan(const ecc_ffi_rect_f64_t* die_area, const ecc_ffi_rect_f64_t* core_area,
                                                                   const char* core_site, const char* io_site, const char* corner_site);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ifp_make_tracks(const char* layer, int32_t x_start, int32_t x_step, int32_t y_start,
                                                                int32_t y_step);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ifp_auto_place_pins(const char* layer, int32_t width, int32_t height,
                                                                    const char* const* sides, size_t side_count);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ifp_place_port(const char* pin_name, int32_t offset_x, int32_t offset_y, int32_t width,
                                                               int32_t height, const char* layer);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ifp_add_placement_blockage(const ecc_ffi_rect_i32_t* box);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ifp_add_routing_blockage(const char* const* layers, size_t layer_count,
                                                                         const ecc_ffi_rect_i32_t* box, int except_pg_net);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ifp_tapcell(const char* tapcell, double distance, const char* endcap);

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_inst_place_instance(const char* inst_name, int32_t llx, int32_t lly, const char* orient,
                                                                    const char* cell_master, const char* source);

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ipdn_add_io(const char* pin_name, const char* net_name, const char* direction,
                                                            int is_power);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ipdn_global_connect(const char* net_name, const char* instance_pin_name, int is_power);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ipdn_create_grid(const char* layer_name, const char* power_net_name,
                                                                 const char* ground_net_name, double width, double offset);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ipdn_create_stripe(const char* layer_name, const char* power_net_name,
                                                                   const char* ground_net_name, double width, double pitch, double offset);

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_irt_init(const char* config_path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_irt_run_ert(const char* config_path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_irt_run(void);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_irt_destroy(void);

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_idrc_init(const char* temp_directory_path, int32_t thread_number);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_idrc_run(const char* config_path, const char* report_path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_idrc_save(const char* path);

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_icts_run(const char* cts_config, const char* cts_work_dir);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_icts_report(const char* path);

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_izh_fix_fanout(const char* config_path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_izh_insert_filler(const char* config_path);

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_report_db(const char* path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_report_wirelength(const char* path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_report_congestion(const char* path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_report_dangling_net(const char* path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_report_route(const char* path, const char* net_name, int summary);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_report_place_distribution(const char* const* prefixes, size_t prefix_count);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_report_prefixed_instance(const char* prefix, int32_t level, int32_t num_threshold);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_report_drc(const char* path);

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_feature_summary(const char* path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_feature_tool(const char* path, const char* step);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_feature_pl_eval(const char* json_path, int32_t grid_size);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_feature_cts_eval(const char* json_path, int32_t grid_size);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_feature_eval_map(const char* path, int32_t bin_count_x, int32_t bin_count_y);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_feature_route(const char* path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_feature_route_read(const char* path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_feature_macro_drc(const char* path, const char* drc_path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_feature_eval_summary(const char* path, int32_t grid_size);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_feature_timing_eval_summary(const char* path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_feature_net_eval(const char* path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_feature_cong_map(const char* step, const char* dir);

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ista_init(const char* config_path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ista_run(const char* config_path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ista_release(void);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ista_read_netlist(const char* file_name);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ista_read_liberty(const char* const* lib_files, size_t lib_count);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ista_link_design(const char* cell_name);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ista_read_sdc(const char* file_name);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ista_read_spef(const char* file_name);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ista_update_timing(void);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ista_report_timing(void);

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_eval_total_wirelength(ecc_ffi_eval_total_wirelength_t* out);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_eval_cell_density(int32_t bin_count_x, int32_t bin_count_y, const char* save_path,
                                                                  ecc_ffi_eval_density_value_t* out);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_eval_pin_density(int32_t bin_count_x, int32_t bin_count_y, const char* save_path,
                                                                 ecc_ffi_eval_density_value_t* out);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_eval_net_density(int32_t bin_count_x, int32_t bin_count_y, const char* save_path,
                                                                 ecc_ffi_eval_density_value_t* out);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_eval_rudy_congestion(int32_t bin_count_x, int32_t bin_count_y, const char* save_path,
                                                                     ecc_ffi_eval_congestion_value_t* out);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_eval_lut_rudy_congestion(int32_t bin_count_x, int32_t bin_count_y, const char* save_path,
                                                                         ecc_ffi_eval_congestion_value_t* out);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_eval_egr_congestion(const char* save_path, ecc_ffi_eval_congestion_value_t* out);

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_vectorization_layout_patches(const char* path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_vectorization_layout_graph(const char* path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_vectorization_generate_vectors(const char* dir, int32_t patch_row_step,
                                                                               int32_t patch_col_step, int batch_mode,
                                                                               int is_placement_mode, int32_t sta_mode);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_vectorization_read_vectors_nets(const char* dir);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_vectorization_read_vectors_nets_patterns(const char* path);

#ifdef __cplusplus
}
#endif

#endif
