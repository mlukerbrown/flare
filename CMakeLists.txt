cmake_minimum_required(VERSION 3.20)

project(flare VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(FLARE_BUILD_TESTS "Build flare smoke tests" ON)

set(SLIPSTREAM_SHARED_ROOT "${CMAKE_SOURCE_DIR}/../slipstream-shared"
    CACHE PATH "Path to slipstream-shared root")
set(SLIPSTREAM_FLARE_KERNEL_ROOT "${CMAKE_SOURCE_DIR}/../flare_kernel"
    CACHE PATH "Path to flare_kernel root")
set(SLIPSTREAM_FLARE_SDK_ROOT "${CMAKE_SOURCE_DIR}/../flare_sdk"
    CACHE PATH "Path to flare_sdk root")
set(SLIPSTREAM_EXECUTION_OB_ROOT "${CMAKE_SOURCE_DIR}/../execution_ob"
    CACHE PATH "Path to execution_ob root")
set(SLIPSTREAM_RISK_CONTROL_ROOT "${CMAKE_SOURCE_DIR}/../risk_control"
    CACHE PATH "Path to risk_control root")
set(SLIPSTREAM_MARKETDATA_OB_ROOT "${CMAKE_SOURCE_DIR}/../marketdata_ob"
    CACHE PATH "Path to marketdata_ob root")

set(_slipstream_shared_cmake "${SLIPSTREAM_SHARED_ROOT}/cmake/SlipstreamShared.cmake")
if(EXISTS "${_slipstream_shared_cmake}")
    include("${_slipstream_shared_cmake}")
else()
    message(FATAL_ERROR "slipstream-shared not found at ${SLIPSTREAM_SHARED_ROOT}")
endif()
unset(_slipstream_shared_cmake)

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/CondensateVcpkg.cmake)

set(slipstream_shared_RESOLVE_ROOT "${SLIPSTREAM_SHARED_ROOT}" CACHE PATH
    "slipstream-shared source root" FORCE)
slipstream_shared_resolve(FLARE_SHARED_TARGET)

if(NOT TARGET slipstream::flare_kernel)
    if(NOT DEFINED FLARE_KERNEL_BUILD_TESTS)
        set(FLARE_KERNEL_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    endif()
    if(EXISTS "${SLIPSTREAM_FLARE_KERNEL_ROOT}/CMakeLists.txt")
        add_subdirectory("${SLIPSTREAM_FLARE_KERNEL_ROOT}"
                         "${CMAKE_BINARY_DIR}/_deps/flare_kernel"
                         EXCLUDE_FROM_ALL)
    else()
        include("${SLIPSTREAM_SHARED_ROOT}/cmake/SlipstreamFlareKernel.cmake")
        slipstream_flare_kernel_resolve(FLARE_KERNEL_TARGET)
    endif()
endif()

find_package(tomlplusplus CONFIG REQUIRED)

add_executable(flare
    src/main.cpp
    src/flare_config.cpp
    src/algos/register_algos.cpp
)
target_include_directories(flare PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(flare PRIVATE slipstream::flare_kernel tomlplusplus::tomlplusplus)
target_compile_features(flare PRIVATE cxx_std_20)

if(FLARE_BUILD_TESTS)
    enable_testing()
    include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/CondensateGTest.cmake)
    condensate_ensure_gtest()
    add_executable(flare_tests tests/test_config.cpp)
    target_include_directories(flare_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
    target_sources(flare_tests PRIVATE src/flare_config.cpp)
    target_link_libraries(flare_tests PRIVATE slipstream::flare_kernel GTest::gtest_main
                          tomlplusplus::tomlplusplus)
    target_compile_definitions(flare_tests PRIVATE
        FLARE_EXAMPLE_CONFIG="${CMAKE_CURRENT_SOURCE_DIR}/config/example_flare.toml")
    include(GoogleTest)
    gtest_discover_tests(flare_tests)
endif()
