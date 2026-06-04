fn main() {
    println!("cargo:rerun-if-env-changed=ECC_TOOLS_C_API_LIB_DIR");
    println!("cargo:rerun-if-env-changed=ECC_TOOLS_C_API_STATIC");

    if let Ok(lib_dir) = std::env::var("ECC_TOOLS_C_API_LIB_DIR") {
        println!("cargo:rustc-link-search=native={lib_dir}");

        let link_kind = if std::env::var_os("ECC_TOOLS_C_API_STATIC").is_some() {
            "static"
        } else {
            "dylib"
        };
        println!("cargo:rustc-link-lib={link_kind}=ecc_tools_c_api");
    }
}
