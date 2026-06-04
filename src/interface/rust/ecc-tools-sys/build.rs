fn main() {
    println!("cargo:rerun-if-env-changed=ECC_TOOLS_C_API_LIB_DIR");

    if let Ok(lib_dir) = std::env::var("ECC_TOOLS_C_API_LIB_DIR") {
        println!("cargo:rustc-link-search=native={lib_dir}");
    }
}
