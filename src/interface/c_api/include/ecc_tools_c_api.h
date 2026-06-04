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

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ifp_init_floorplan(const ecc_ffi_rect_f64_t* die_area,
                                                                   const ecc_ffi_rect_f64_t* core_area,
                                                                   const char* core_site,
                                                                   const char* io_site,
                                                                   const char* corner_site);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ifp_make_tracks(const char* layer,
                                                                int32_t x_start,
                                                                int32_t x_step,
                                                                int32_t y_start,
                                                                int32_t y_step);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ifp_auto_place_pins(const char* layer,
                                                                    int32_t width,
                                                                    int32_t height,
                                                                    const char* const* sides,
                                                                    size_t side_count);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ifp_place_port(const char* pin_name,
                                                               int32_t offset_x,
                                                               int32_t offset_y,
                                                               int32_t width,
                                                               int32_t height,
                                                               const char* layer);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ifp_add_placement_blockage(const ecc_ffi_rect_i32_t* box);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ifp_add_routing_blockage(const char* const* layers,
                                                                         size_t layer_count,
                                                                         const ecc_ffi_rect_i32_t* box,
                                                                         int except_pg_net);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ifp_tapcell(const char* tapcell, double distance, const char* endcap);

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_inst_place_instance(const char* inst_name,
                                                                    int32_t llx,
                                                                    int32_t lly,
                                                                    const char* orient,
                                                                    const char* cell_master,
                                                                    const char* source);

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ipdn_add_io(const char* pin_name,
                                                            const char* net_name,
                                                            const char* direction,
                                                            int is_power);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ipdn_global_connect(const char* net_name,
                                                                    const char* instance_pin_name,
                                                                    int is_power);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ipdn_create_grid(const char* layer_name,
                                                                 const char* power_net_name,
                                                                 const char* ground_net_name,
                                                                 double width,
                                                                 double offset);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_ipdn_create_stripe(const char* layer_name,
                                                                   const char* power_net_name,
                                                                   const char* ground_net_name,
                                                                   double width,
                                                                   double pitch,
                                                                   double offset);

#ifdef __cplusplus
}
#endif

#endif
