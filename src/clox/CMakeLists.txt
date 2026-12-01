cmake_minimum_required(VERSION 4.4)

add_executable(clox)
target_sources(clox
  PRIVATE
    FILE_SET SOURCES
    FILES
      main.c

      chunk.c
      debug.c
      memory.c
      value.c
      vm.c

    FILE_SET HEADERS
    FILES
      common.h

      chunk.h
      debug.h
      memory.h
      value.h
      vm.h
)
