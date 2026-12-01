add_library(ctlox_lib INTERFACE)

target_sources(ctlox_lib
        INTERFACE
        FILE_SET HEADERS
        BASE_DIRS ../include
)

target_compile_features(ctlox_lib
        INTERFACE cxx_std_23
)

if (CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    set(_clang_opt_prefix "")
    if (CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
        set(_clang_opt_prefix "/clang:")
    endif ()

    target_compile_options(ctlox_lib
            INTERFACE
            "${_clang_opt_prefix}-fconstexpr-steps=2147483647"
            "${_clang_opt_prefix}-fconstexpr-depth=256"
    )
endif ()

add_executable(ctlox
        main.cpp
        v1.cpp
        v2.cpp
)

target_link_libraries(ctlox PRIVATE ctlox_lib)

add_subdirectory(clox)
add_subdirectory(cpplox)
