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

ECC_TOOLS_C_API_EXPORT ecc_ffi_version_t ecc_ffi_version(void);
ECC_TOOLS_C_API_EXPORT int ecc_ffi_has_module(const char* module_name);
ECC_TOOLS_C_API_EXPORT const char* ecc_ffi_last_error(void);
ECC_TOOLS_C_API_EXPORT void ecc_ffi_clear_error(void);

ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_rcx_init(const char* config_path);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_rcx_run(void);
ECC_TOOLS_C_API_EXPORT ecc_ffi_status_t ecc_ffi_rcx_report(void);

#ifdef __cplusplus
}
#endif

#endif
