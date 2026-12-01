# The SWIG-generated C API (src/interface/c_api): libecc_tools_c_api.so, the
# in-tree shared libraries it loads, and include/ecc_tools_c_api.h.
#
# Consumers such as the ecc-tools-sys crate point ECC_TOOLS_C_API_INCLUDE_DIR at
# $out/include and ECC_TOOLS_C_API_LIB_DIR at $out/lib.
{
  lib,
  stdenv,
  rawBuildInputs,
  rawNativeBuildInputs,
}:

let
  pyproject = builtins.fromTOML (builtins.readFile ../pyproject.toml);
in
stdenv.mkDerivation {
  pname = "ecc-tools-c-api";
  inherit (pyproject.project) version;

  src = lib.fileset.toSource {
    root = ../.;
    fileset = lib.fileset.unions [
      ../src
      ../CMakeLists.txt
      ../pyproject.toml
    ];
  };

  buildInputs = rawBuildInputs;
  nativeBuildInputs = rawNativeBuildInputs;

  cmakeFlags = [
    "-GNinja"
    (lib.cmakeBool "BUILD_PYTHON" false)
    (lib.cmakeFeature "BUILD_C_API" "ON")
    # Keep executables in the build tree instead of $src/bin.
    (lib.cmakeBool "CMD_BUILD" true)
    # Do not embed build-tree paths: the in-tree shared libraries are installed
    # next to the C API library and found through $out/lib, which stdenv adds
    # to every RUNPATH.
    (lib.cmakeBool "CMAKE_SKIP_BUILD_RPATH" true)
  ];

  enableParallelBuilding = true;

  # Build only the C API library, not every ecc-tools target.
  buildPhase = ''
    runHook preBuild
    ninja -j$NIX_BUILD_CORES ecc_tools_c_api
    runHook postBuild
  '';

  # The project's install rules assume a full build and do not cover every
  # library the C API needs, so install the files directly. Only the C API
  # target and its dependencies were built, so every shared library in the
  # build tree belongs to its runtime closure.
  installPhase = ''
    runHook preInstall
    install -Dm644 -t $out/include src/interface/c_api/generated/include/ecc_tools_c_api.h
    find . -name '*.so' -type f -exec install -Dm755 -t $out/lib {} +
    runHook postInstall
  '';

  # Link the smoke test against the installed header and libraries, the way
  # consumers do, and run it. This checks that $out/lib is complete and that
  # the installed RUNPATHs resolve without the build tree.
  doInstallCheck = true;
  installCheckPhase = ''
    runHook preInstallCheck
    $CC -std=c11 -I$out/include ../src/interface/c_api/test/test_c_api_smoke.c \
      -L$out/lib -lecc_tools_c_api -o test_c_api_smoke
    ./test_c_api_smoke
    runHook postInstallCheck
  '';

  meta = {
    description = "C API of ecc-tools, generated with SWIG";
    license = lib.licenses.mulan-psl2;
    platforms = lib.platforms.linux;
  };
}
