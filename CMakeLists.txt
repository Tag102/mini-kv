cmake_minimum_required(VERSION 3.20)
project(mini_kv VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(ENABLE_ASAN "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
option(ENABLE_TSAN "Enable ThreadSanitizer" OFF)

if(ENABLE_ASAN AND ENABLE_TSAN)
    message(FATAL_ERROR "ENABLE_ASAN and ENABLE_TSAN cannot be enabled at the same time.")
endif()

add_library(project_warnings INTERFACE)
target_compile_options(project_warnings INTERFACE
    -Wall -Wextra -Wpedantic -Wshadow -Wconversion
)

add_library(project_sanitizers INTERFACE)
if(ENABLE_ASAN)
    target_compile_options(project_sanitizers INTERFACE -fsanitize=address,undefined -fno-omit-frame-pointer -g)
    target_link_options(project_sanitizers INTERFACE -fsanitize=address,undefined)
elseif(ENABLE_TSAN)
    target_compile_options(project_sanitizers INTERFACE -fsanitize=thread -fno-omit-frame-pointer -g)
    target_link_options(project_sanitizers INTERFACE -fsanitize=thread)
endif()


add_library(kv_core
    src/storage/kv_store.cpp
)
target_include_directories(kv_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(kv_core PUBLIC project_warnings project_sanitizers)

add_executable(mini_kv src/main.cpp)
target_link_libraries(mini_kv PRIVATE kv_core)

include(CTest)
if(BUILD_TESTING)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(googletest)

    add_executable(mini_kv_tests
        tests/test_kv_store.cpp
    )
    target_link_libraries(mini_kv_tests PRIVATE kv_core GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(mini_kv_tests)
endif()