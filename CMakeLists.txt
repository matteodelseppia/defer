cmake_minimum_required(VERSION 3.14)

project(defer
  VERSION 1.0.0
  DESCRIPTION "A minimal C++11 header-only library for scope-based deferred execution"
  LANGUAGES CXX
)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  set(DEFER_IS_TOP_LEVEL ON)
else()
  set(DEFER_IS_TOP_LEVEL OFF)
endif()

add_library(defer INTERFACE)
add_library(defer::defer ALIAS defer)

target_include_directories(defer INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_compile_features(defer INTERFACE cxx_std_11)

option(DEFER_BUILD_EXAMPLES "Build defer examples" ${DEFER_IS_TOP_LEVEL})
option(DEFER_BUILD_TESTS "Build defer tests" ${DEFER_IS_TOP_LEVEL})

if(DEFER_BUILD_EXAMPLES)
  add_subdirectory(examples)
endif()

if(DEFER_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()

include(GNUInstallDirs)

install(TARGETS defer
  EXPORT deferTargets
  INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

if(DEFER_IS_TOP_LEVEL)
  include(CMakePackageConfigHelpers)

  write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/deferConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY AnyNewerVersion
    ARCH_INDEPENDENT
  )

  configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/deferConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/deferConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/defer
  )

  install(EXPORT deferTargets
    FILE deferTargets.cmake
    NAMESPACE defer::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/defer
  )

  install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/deferConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/deferConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/defer
  )
endif()
