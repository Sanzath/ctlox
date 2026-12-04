cmake_minimum_required(VERSION 4.4)

add_executable(cpplox)
target_compile_features(cpplox PUBLIC cxx_std_23)
target_sources(cpplox
  PRIVATE
    FILE_SET SOURCES
    FILES
      main.cpp

    FILE_SET CXX_MODULES
    FILES
      chunk.cppm
      error.cppm
      io.cppm
      value.cppm
      vm.cppm
)
