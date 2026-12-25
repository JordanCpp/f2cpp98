
cmake_minimum_required(VERSION 3.30)

project(f2cpp98 LANGUAGES C CXX)

if (MSVC)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
    add_definitions(-D_CRT_NONSTDC_NO_DEPRECATE)  
endif()

if (WIN32)
    set(SDL2_INCLUDE_DIRS "dependencies/SDL2-2.32.10/include")
    set(SDL2_LIBRARIES SDL2main SDL2)

    if(CMAKE_SIZEOF_VOID_P EQUAL 8)
        link_directories("dependencies/SDL2-2.32.10/lib/x64")
    elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
        link_directories("dependencies/SDL2-2.32.10/lib/x86")
    endif()

    set(SDL2_TTF_INCLUDE_DIRS "dependencies/SDL2_ttf-2.24.0/include")
    set(SDL2_TTF_LIBRARIES SDL2_ttf)

    if(CMAKE_SIZEOF_VOID_P EQUAL 8)
        link_directories("dependencies/SDL2_ttf-2.24.0/lib/x64")
    elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
        link_directories("dependencies/SDL2_ttf-2.24.0/lib/x86")
    endif()

    set(ZLIB_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    add_subdirectory("dependencies/zlib-1.4")
    set(ZLIB_INCLUDE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/dependencies/zlib-1.4" "${CMAKE_CURRENT_BINARY_DIR}/dependencies/zlib-1.4")
    set(ZLIB_LIBRARIES zlibstatic) 
else()
    find_package(SDL2 REQUIRED)
    find_package(SDL2_ttf REQUIRED)
    find_package(ZLIB REQUIRED)
endif()

include_directories(${SDL2_INCLUDE_DIRS})
include_directories(${SDL2_TTF_INCLUDE_DIRS})
include_directories(${ZLIB_INCLUDE_DIRS})

if (WIN32)
    if(CMAKE_SIZEOF_VOID_P EQUAL 8)
        file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/SDL2-2.32.10/lib/x64/SDL2.dll DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/)
    elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
        file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/SDL2-2.32.10/lib/x86/SDL2.dll DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/)
    endif()

    if(CMAKE_SIZEOF_VOID_P EQUAL 8)
        file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/SDL2_ttf-2.24.0/lib/x64/SDL2_ttf.dll DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/)
    elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
        file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/SDL2_ttf-2.24.0/lib/x86/SDL2_ttf.dll DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/)
    endif()
endif()

include_directories("source")

set(RENDER_BACKEND "RenderSDL" CACHE STRING "Select rendering backend (RenderSDL, RenderGL1, RenderSoft)")
set_property(CACHE RENDER_BACKEND PROPERTY STRINGS "RenderSDL" "RenderGL1" "RenderSoft")

if(NOT RENDER_BACKEND MATCHES "^(RenderSDL|RenderGL1|RenderSoft)$")
    message(FATAL_ERROR "Invalid RENDER_BACKEND='${RENDER_BACKEND}'. Allowed values: RenderSDL, RenderGL1, RenderSoft")
endif()

message(STATUS "Selected render backend: ${RENDER_BACKEND}")

include_directories("source" "source/Media/${RENDER_BACKEND}")

file(GLOB SOURCES
    "source/Media/*.cpp"
    "source/Media/${RENDER_BACKEND}/Media/*.cpp"
    "source/Fallout/*.cpp"
    "source/Gui/*.cpp"
)

add_executable(main "main.cpp" ${SOURCES})

target_link_libraries(main
    ${SDL2_LIBRARIES}
    ${SDL2_TTF_LIBRARIES}
    ${ZLIB_LIBRARIES}
)

if(RENDER_BACKEND STREQUAL "RenderGL1")
    if(WIN32)
        target_link_libraries(main opengl32)
    else()
        target_link_libraries(main GL)
    endif()
endif()

file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/data" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")
