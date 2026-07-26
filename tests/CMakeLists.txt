include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v2.13.10
)
FetchContent_MakeAvailable(Catch2)

add_executable(defer_tests test_defer.cpp)
target_link_libraries(defer_tests PRIVATE defer::defer Catch2::Catch2)
target_compile_features(defer_tests PRIVATE cxx_std_11)

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/contrib)
include(CTest)
include(Catch)
catch_discover_tests(defer_tests)
