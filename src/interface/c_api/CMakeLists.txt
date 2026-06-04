file(READ "${PROJECT_SOURCE_DIR}/pyproject.toml" ECC_TOOLS_PYPROJECT)
string(REGEX MATCH "version = \"([^\"]+)\"" _ "${ECC_TOOLS_PYPROJECT}")
set(ECC_TOOLS_LIBRARY_VERSION "${CMAKE_MATCH_1}")
if(NOT ECC_TOOLS_LIBRARY_VERSION)
  set(ECC_TOOLS_LIBRARY_VERSION "unknown")
endif()

add_library(ecc_tools_c_api SHARED
  src/ecc_c_api_common.cc
  src/ecc_c_api_config.cc
  src/ecc_c_api_eval.cc
  src/ecc_c_api_feature.cc
  src/ecc_c_api_ifp.cc
  src/ecc_c_api_idb.cc
  src/ecc_c_api_inst.cc
  src/ecc_c_api_ipdn.cc
  src/ecc_c_api_ista.cc
  src/ecc_c_api_rcx.cc
  src/ecc_c_api_report.cc
  src/ecc_c_api_tools.cc
  src/ecc_c_api_vectorization.cc
)

target_compile_features(ecc_tools_c_api
  PRIVATE
    cxx_std_20
)

target_compile_definitions(ecc_tools_c_api
  PRIVATE
    ECC_TOOLS_C_API_BUILD
    ECC_TOOLS_LIBRARY_VERSION="${ECC_TOOLS_LIBRARY_VERSION}"
)

target_include_directories(ecc_tools_c_api
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${HOME_EVALUATION}/database
    ${HOME_OPERATION}/iSTA
    ${HOME_OPERATION}/iSTA/source/module
    ${HOME_OPERATION}/iSTA/source/module/include
    ${HOME_OPERATION}/iRCX/api
    ${HOME_OPERATION}/iRCX/source/tool/compare_spef
    ${HOME_OPERATION}/iRCX/source/tool/plot_spef
    ${HOME_THIRDPARTY}/json
    ${HOME_UTILITY}/json
)

target_link_libraries(ecc_tools_c_api
  PRIVATE
    icts_api
    eval_congestion_api
    eval_density_api
    eval_wirelength_api
    ieda_feature
    ieda_report
    ifp_api
    idm
    idrc_interface
    ipdn_api
    irt_interface
    ircx_api
    izh_interface
    ivec_api
    sta
    tool_manager
)

add_executable(test_c_api_smoke
  test/test_c_api_smoke.c
)

target_include_directories(test_c_api_smoke
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(test_c_api_smoke
  PRIVATE
    ecc_tools_c_api
)

set_target_properties(test_c_api_smoke
  PROPERTIES
    LINKER_LANGUAGE CXX
)

add_test(NAME test_c_api_smoke COMMAND test_c_api_smoke)

install(TARGETS ecc_tools_c_api
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

install(FILES include/ecc_tools_c_api.h DESTINATION include)
