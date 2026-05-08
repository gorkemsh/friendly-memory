cmake_minimum_required(VERSION 3.14)
project(AOG_Automation_System C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Include directories
include_directories(src)

# Source files
set(SOURCES
    src/main.c
    src/parser.c
    src/dynarray.c
    src/memory.c
    src/cJSON.c
    src/indexing.c
    src/mongoose.c
    src/structures.c
    src/server.c
)


# Executable
add_executable(aog_system ${SOURCES})

# Libraries
if(WIN32)
    target_link_libraries(aog_system ws2_32)
endif()

if(UNIX)
    target_link_libraries(aog_system m)
endif()
