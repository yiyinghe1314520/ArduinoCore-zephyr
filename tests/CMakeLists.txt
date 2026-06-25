cmake_minimum_required(VERSION 3.14)
project(ArduinoCore_zephyr_tests LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_C_STANDARD 11)

# Fetch Google Test
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Include mock headers
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/mocks)

# --- itoa tests ---
add_executable(test_itoa
  ${CMAKE_CURRENT_SOURCE_DIR}/../cores/arduino/itoa.cpp
  test_itoa.cpp
)
target_include_directories(test_itoa PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/mocks
)
target_link_libraries(test_itoa GTest::gtest_main)

# --- ea_malloc tests ---
add_executable(test_ea_malloc
  ${CMAKE_CURRENT_SOURCE_DIR}/../libraries/ea_malloc/malloc_freelist.c
  test_ea_malloc.cpp
)
target_include_directories(test_ea_malloc PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/../libraries/ea_malloc
)
target_link_libraries(test_ea_malloc GTest::gtest_main)

# --- WMath tests ---
add_executable(test_wmath
  test_wmath.cpp
)
target_include_directories(test_wmath PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/mocks
)
target_link_libraries(test_wmath GTest::gtest_main)

# --- wiring_shift tests (with mocks) ---
add_executable(test_wiring_shift
  test_wiring_shift.cpp
)
target_include_directories(test_wiring_shift PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/mocks
)
target_link_libraries(test_wiring_shift GTest::gtest_main)

# --- analog map tests ---
add_executable(test_analog_map
  test_analog_map.cpp
)
target_link_libraries(test_analog_map GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(test_itoa)
gtest_discover_tests(test_ea_malloc)
gtest_discover_tests(test_wmath)
gtest_discover_tests(test_wiring_shift)
gtest_discover_tests(test_analog_map)
