function(condensate_ensure_gtest)
    if(TARGET GTest::gtest_main)
        return()
    endif()

    find_package(GTest CONFIG QUIET)
    if(NOT TARGET GTest::gtest_main)
        find_package(GTest QUIET)
    endif()

    if(NOT TARGET GTest::gtest_main AND CONDENSATE_FETCH_GTEST)
        include(FetchContent)
        FetchContent_Declare(
            googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.17.0
        )
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(googletest)
    endif()

    if(NOT TARGET GTest::gtest_main AND NOT TARGET gtest_main)
        message(WARNING
            "GTest not found. Use the vcpkg toolchain or set -DCONDENSATE_FETCH_GTEST=ON.")
    endif()
endfunction()
