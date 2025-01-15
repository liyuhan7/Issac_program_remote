cmake_minimum_required(VERSION 3.30)
project(Isaac C)

set(CMAKE_C_STANDARD 17)

include_directories("${CMAKE_SOURCE_DIR}/external/mingw(CLion+VSC)/SDL2-2.26.0-allinone/x86_64-w64-mingw32/include")
link_directories("${CMAKE_SOURCE_DIR}/external/mingw(CLion+VSC)/SDL2-2.26.0-allinone/x86_64-w64-mingw32/lib")

add_executable(Isaac main.c
        map.c
        map.h
        draw.c
        draw.h
        structs.h
        input.c
        input.h
        common.h
        interface.h
        interface.c
        player.c
        player.h
        entity.c
        entity.h)
target_link_libraries(Isaac PRIVATE
        mingw32
        SDL2main
        SDL2
        SDL2_image
        SDL2_mixer
        SDL2_ttf
)