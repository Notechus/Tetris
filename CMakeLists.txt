cmake_minimum_required(VERSION 3.10)
project(Tetris C)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK3 REQUIRED gtk+-3.0)

# Project sources
set(SRC
        src/main.c
        src/model/tetris.c
        src/gui/gui.c
        src/file/filereader.c
        src/serializer/serializationwriter.c
        src/serializer/serializationreader.c
)

add_executable(Tetris ${SRC})

target_include_directories(Tetris PRIVATE ${GTK3_INCLUDE_DIRS} src src/model src/gui src/file src/serializer src/type)

target_compile_options(Tetris PRIVATE ${GTK3_CFLAGS} ${GTK3_CFLAGS_OTHER})

target_link_directories(Tetris PRIVATE ${GTK3_LIBRARY_DIRS})

target_link_libraries(Tetris PRIVATE ${GTK3_LIBRARIES})

message(STATUS "pkg-config GTK3 include dirs: ${GTK3_INCLUDE_DIRS}")
message(STATUS "pkg-config GTK3 cflags: ${GTK3_CFLAGS} ${GTK3_CFLAGS_OTHER}")
message(STATUS "pkg-config GTK3 library dirs: ${GTK3_LIBRARY_DIRS}")
message(STATUS "pkg-config GTK3 libraries: ${GTK3_LIBRARIES}")
