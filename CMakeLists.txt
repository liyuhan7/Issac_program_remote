cmake_minimum_required(VERSION 3.18)
project(Isaac C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(SDL2_VENDOR_DIR "${CMAKE_SOURCE_DIR}/external/mingw(CLion+VSC)")
set(SDL2_ROOT "${SDL2_VENDOR_DIR}/SDL2-2.26.0-allinone/x86_64-w64-mingw32")
set(SDL2_BIN_DIR "${SDL2_ROOT}/bin")

include_directories(
        "${CMAKE_SOURCE_DIR}/include"
        "${SDL2_ROOT}/include"
)
link_directories("${SDL2_ROOT}/lib")

file(GLOB SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")
file(GLOB HEADERS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h")

add_executable(Isaac main.c ${SOURCES} ${HEADERS})

target_link_libraries(Isaac PRIVATE
        mingw32
        SDL2main
        SDL2
        SDL2_image
        SDL2_mixer
        SDL2_ttf
        m
)

if (MINGW)
    target_compile_options(Isaac PRIVATE -finput-charset=UTF-8 -fexec-charset=UTF-8)
    target_link_options(Isaac PRIVATE -static-libgcc)
endif ()

set(SDL2_RUNTIME_DLLS
        "SDL2.dll|SDL2-devel-2.26.0-mingw.zip|SDL2-2.26.0/x86_64-w64-mingw32/bin/SDL2.dll"
        "SDL2_image.dll|SDL2_image-devel-2.6.2-mingw.zip|SDL2_image-2.6.2/x86_64-w64-mingw32/bin/SDL2_image.dll"
        "SDL2_mixer.dll|SDL2_mixer-devel-2.6.2-mingw.zip|SDL2_mixer-2.6.2/x86_64-w64-mingw32/bin/SDL2_mixer.dll"
        "SDL2_ttf.dll|SDL2_ttf-devel-2.20.1-mingw.zip|SDL2_ttf-2.20.1/x86_64-w64-mingw32/bin/SDL2_ttf.dll"
)

file(MAKE_DIRECTORY "${SDL2_BIN_DIR}")
foreach (entry IN LISTS SDL2_RUNTIME_DLLS)
    string(REPLACE "|" ";" parts "${entry}")
    list(GET parts 0 dll_name)
    list(GET parts 1 zip_name)
    list(GET parts 2 inner_path)

    set(dll_target "${SDL2_BIN_DIR}/${dll_name}")
    set(zip_path "${SDL2_VENDOR_DIR}/${zip_name}")
    if (NOT EXISTS "${dll_target}" AND EXISTS "${zip_path}")
        set(extract_tmp "${CMAKE_BINARY_DIR}/_sdl_extract")
        file(ARCHIVE_EXTRACT
                INPUT "${zip_path}"
                DESTINATION "${extract_tmp}"
                PATTERNS "${inner_path}"
        )
        if (EXISTS "${extract_tmp}/${inner_path}")
            file(COPY "${extract_tmp}/${inner_path}" DESTINATION "${SDL2_BIN_DIR}")
        endif ()
        file(REMOVE_RECURSE "${extract_tmp}")
    endif ()

    if (EXISTS "${dll_target}")
        add_custom_command(TARGET Isaac POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${dll_target}" "$<TARGET_FILE_DIR:Isaac>/${dll_name}"
        )
    endif ()
endforeach ()
