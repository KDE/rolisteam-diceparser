cmake_minimum_required(VERSION 3.16)

project(diceparser VERSION 1.9.0 DESCRIPTION "Parser of dice command")

include(CTest)

option(NO_BUILD_CLI OFF)
option(NO_PAINTER_OPERATOR OFF)

IF(BUILD_TESTING)
  enable_testing()
ENDIF()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Code coverage (GCC/Clang). Configure with -DENABLE_COVERAGE=ON, build, run
# the tests, then generate a report, e.g.:
#   gcovr -r . --exclude '.*/tests/.*' --exclude '.*/bin/cli/.*' \
#         --exclude-regex '.*/(autogen|3rdparty).*/.*' \
#         --branches --decimals 2 -o coverage.txt
option(ENABLE_COVERAGE "Instrument the build with code coverage (fprofile-arcs/ftest-coverage)" OFF)
if(ENABLE_COVERAGE)
  if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(COVERAGE_FLAGS "-fprofile-arcs -ftest-coverage -O0 -g")
    string(APPEND CMAKE_C_FLAGS " ${COVERAGE_FLAGS}")
    string(APPEND CMAKE_CXX_FLAGS " ${COVERAGE_FLAGS}")
    string(APPEND CMAKE_EXE_LINKER_FLAGS " --coverage")
    string(APPEND CMAKE_SHARED_LINKER_FLAGS " --coverage")
    message(STATUS "Code coverage enabled")
  else()
    message(WARNING "ENABLE_COVERAGE requested but ${CMAKE_CXX_COMPILER_ID} is not supported; coverage disabled")
  endif()
endif()

add_subdirectory(src)
