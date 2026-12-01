use std::env;
use std::path::PathBuf;

// Generates the Rust declarations from the SWIG-generated C header.
//
// ECC_TOOLS_C_API_INCLUDE_DIR must point to the directory containing
// ecc_tools_c_api.h (<cmake build dir>/src/interface/c_api/generated/include).
// ECC_TOOLS_C_API_LIB_DIR optionally adds the directory of libecc_tools_c_api
// to the linker search path.
fn main() {
    println!("cargo:rerun-if-env-changed=ECC_TOOLS_C_API_LIB_DIR");
    println!("cargo:rerun-if-env-changed=ECC_TOOLS_C_API_INCLUDE_DIR");

    if let Ok(lib_dir) = env::var("ECC_TOOLS_C_API_LIB_DIR") {
        println!("cargo:rustc-link-search=native={lib_dir}");
    }

    let include_dir = env::var("ECC_TOOLS_C_API_INCLUDE_DIR").expect(
        "ECC_TOOLS_C_API_INCLUDE_DIR must point to the directory containing the generated ecc_tools_c_api.h",
    );
    let header = PathBuf::from(include_dir).join("ecc_tools_c_api.h");
    println!("cargo:rerun-if-changed={}", header.display());

    let bindings = bindgen::Builder::default()
        .header(header.to_string_lossy())
        .allowlist_function("ecc_ffi_.*")
        .allowlist_type("ecc_ffi_.*")
        .prepend_enum_name(false)
        .generate()
        .expect("failed to generate bindings for ecc_tools_c_api.h");

    let out_path =
        PathBuf::from(env::var("OUT_DIR").expect("OUT_DIR is set by cargo")).join("bindings.rs");
    bindings
        .write_to_file(out_path)
        .expect("failed to write the ecc_tools_c_api bindings");
}
