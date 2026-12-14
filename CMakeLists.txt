cmake_minimum_required(VERSION 3.16)
project(PAPI LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(BUILD_EXAMPLES "build the examples" ON)

#--------------packages-----------------------
find_package(X11 QUIET)
find_package(PkgConfig QUIET)

if(PkgConfig_FOUND)
    pkg_check_modules(WAYLAND QUIET wayland-client)
endif()

if(UNIX AND NOT APPLE)
    find_package(OpenGL REQUIRED)
elseif(WIN32)
    
else()
    message(FATAL_ERROR "Pengine: you are using an unknown os")
endif()
#--------------packages-------------------------

#--------------lua-----------------------

file(GLOB_RECURSE LUA_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/lua/*.c
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/lua/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/lua/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/lua/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/lua/*.inl
)

list(FILTER LUA_SOURCES EXCLUDE REGEX "[/\\\\](lua|luac|onelua|ltests)\\.c$")
add_library(lua STATIC ${LUA_SOURCES})
target_include_directories(lua PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/lua)
if(MSVC)
    target_compile_options(lua PRIVATE /WX- /wd4100 /wd4310 /wd4324 /wd4701 /wd4702 /wd4709)
endif()

#--------------lua-----------------------

file(GLOB_RECURSE EDITOR_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp ${CMAKE_CURRENT_SOURCE_DIR}/Source/*.h)

if(WIN32 AND MSVC)
    add_library(papi ${EDITOR_SOURCES})
    set_target_properties(papi PROPERTIES
        LINK_FLAGS "/SUBSYSTEM:WINDOWS /ENTRY:WinMainCRTStartup"
    )
elseif(UNIX OR (WIN32 AND NOT MSVC))
    add_library(papi ${EDITOR_SOURCES})
else()
    message(FATAL_ERROR "this os is not supported")
endif()

target_include_directories(papi PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Include)

if(FOUND_OPENGL OR TARGET OpenGL::GL)
    if(NOT TARGET GLBox)
        add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/GLBox)
    endif()

    if(NOT TARGET glm::glm)
        add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/glm)
    endif()

    target_link_libraries(papi PUBLIC GLBox glm::glm)
    target_include_directories(papi PUBLIC thirdparty/glm)
    target_include_directories(papi PUBLIC thirdparty/GLBox/Source)

    target_compile_definitions(papi PUBLIC P_OGL)
endif()

if(X11_FOUND)
    target_link_libraries(papi PUBLIC X11::X11)
    target_compile_definitions(papi PUBLIC P_X11)
    message(STATUS "papi: X11 support is avaiable")
endif()

pkg_check_modules(
    WAYLAND
    QUIET
    IMPORTED_TARGET
    wayland-client
)

if(PkgConfig_FOUND)
    pkg_check_modules(WAYLAND QUIET wayland-client)
    
    if(TARGET PkgConfig::WAYLAND)
        target_link_libraries(papi PUBLIC PkgConfig::WAYLAND)
        target_compile_definitions(papi PUBLIC PENGINE_HAS_WAYLAND)

        message(STATUS "papi: Wayland support enabled")
    else()
        message(STATUS "papi: Wayland not found")
    endif()
endif()

if(NOT TARGET WT)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/WatchTower)
endif()

target_link_libraries(
    papi PUBLIC
    lua WT
)

target_include_directories(
    papi PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/Include
        ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/WatchTower/Source
)

target_compile_definitions(papi PRIVATE
    $<$<CONFIG:Debug>:_DEBUG>
    $<$<CONFIG:Release>:NDEBUG>
    $<$<CONFIG:RelWithDebInfo>:NDEBUG>
    $<$<CONFIG:MinSizeRel>:NDEBUG>
)

if(BUILD_EXAMPLES)
    find_package(SDL3 REQUIRED CONFIG COMPONENTS SDL3)

    #triangle
    add_executable(triangle
        ${CMAKE_CURRENT_SOURCE_DIR}/examples/Triangle/main.cpp
    )

    if(TARGET SDL3::SDL3-static)
        target_link_libraries(triangle PRIVATE SDL3::SDL3-static)
    elseif(TARGET SDL3::SDL3)
        target_link_libraries(triangle PRIVATE SDL3::SDL3)
    else()
        message(FATAL_ERROR "PAPI: SDL3 is required")
    endif()

    target_link_libraries(triangle PRIVATE papi)
endif()