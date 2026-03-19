cmake_minimum_required(VERSION 3.20)

project(xsens_dot_sdk_python LANGUAGES CXX)

find_package(Python COMPONENTS Interpreter Development.Module REQUIRED)
find_package(pybind11 CONFIG REQUIRED)

pybind11_add_module(_core MODULE src/bindings.cpp)

target_compile_features(_core PRIVATE cxx_std_17)

target_include_directories(_core PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(_core PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/lib/movelladot_pc_sdk64.lib
  ${CMAKE_CURRENT_SOURCE_DIR}/lib/xstypes64.lib
)

set_target_properties(_core PROPERTIES
  OUTPUT_NAME "_core"
)

install(TARGETS _core DESTINATION xsens_dot_sdk)

file(GLOB XSENS_RUNTIME_DLLS "${CMAKE_CURRENT_SOURCE_DIR}/lib/*.dll")
if(XSENS_RUNTIME_DLLS)
  install(FILES ${XSENS_RUNTIME_DLLS} DESTINATION xsens_dot_sdk)
endif()
