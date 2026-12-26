cmake_minimum_required(VERSION 3.10)

project(BugMe VERSION 2.0 LANGUAGES C CXX)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin")

find_package(PkgConfig)
pkg_check_modules(LIBELF REQUIRED libelf)
pkg_check_modules(CAPSTONE REQUIRED capstone)

add_executable(
  bugme
  "./src/ptraceWrappers.c"
  "./src/brkPoint.cpp"
  "./src/debugger.cpp"
  "./src/disassembler.cpp"
  "./src/elfParser.cpp"
  "./src/main.cpp"
  "./src/registers.cpp"
)

target_include_directories(
  bugme PRIVATE
  include
  ${LIBELF_INCLUDE_DIRS}
  ${CAPSTONE_INCLUDE_DIRS}
)
target_link_libraries(
  bugme PRIVATE
  ${LIBELF_LIBRARIES}
  ${CAPSTONE_LIBRARIES}
)
