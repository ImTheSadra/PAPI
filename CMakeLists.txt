cmake_minimum_required(VERSION 3.16)
project(PAPI LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(USE_GL "Use OpenGL backend" OFF)
option(USE_DX "Use DirectX backend" OFF)

if(NOT USE_DX AND NOT USE_GL)
    if(WIN32 AND MSVC)
        set(PENGINE_BACKEND "DX11")
        set(USE_DX ON)
    else()
        set(PENGINE_BACKEND "OPENGL")
        set(USE_GL ON)
    endif()
    message(STATUS "Pengine detected best backend : ${PENGINE_BACKEND}")
endif()

if(USE_DX)
    file(GLOB SDK_VERSIONS "C:/Program Files (x86)/Windows Kits/10/Include/*")
    list(SORT SDK_VERSIONS ORDER DESCENDING)
    list(GET SDK_VERSIONS 0 LATEST_SDK)
    get_filename_component(SDK_VERSION ${LATEST_SDK} NAME)
    message(STATUS "Using Windows SDK: ${SDK_VERSION}")

    find_path(D3D11_INCLUDE_DIR d3d11.h
        PATHS "C:/Program Files (x86)/Windows Kits/10/Include/${SDK_VERSION}/um"
              "C:/Program Files (x86)/Windows Kits/10/Include/${SDK_VERSION}/shared"
        PATH_SUFFIXES um shared
        REQUIRED
    )
    find_library(D3D11_LIBRARY d3d11.lib
        PATHS "C:/Program Files (x86)/Windows Kits/10/Lib/${SDK_VERSION}/um/x64"
        REQUIRED
    )
    find_library(DXGI_LIBRARY dxgi.lib
        PATHS "C:/Program Files (x86)/Windows Kits/10/Lib/${SDK_VERSION}/um/x64"
        REQUIRED
    )

    set(PLATFORM_LIBS ${D3D11_LIBRARY} ${DXGI_LIBRARY} d3dcompiler dxguid)
elseif(USE_GL)
    if(WIN32)
        set(PLATFORM_LIBS opengl32 gdi32 user32 kernel32)
    elseif(UNIX AND NOT APPLE)
        find_package(OpenGL REQUIRED)
        set(PLATFORM_LIBS ${OPENGL_LIBRARIES} pthread dl)
    endif()
endif()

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

file(GLOB_RECURSE EDITOR_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp ${CMAKE_CURRENT_SOURCE_DIR}/Source/*.h)

if(WIN32)
    if(MSVC)
        add_library(papi ${EDITOR_SOURCES})
        set_target_properties(papi PROPERTIES
            LINK_FLAGS "/SUBSYSTEM:WINDOWS /ENTRY:WinMainCRTStartup"
        )
    else()
        add_library(papi ${EDITOR_SOURCES})
    endif()
elseif(UNIX)
    add_library(papi ${EDITOR_SOURCES})
else()
    message(FATAL_ERROR "this os is not supported")
endif()

if(NOT TARGET nlohmann_json::nlohmann_json)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/json)
endif()

if(USE_GL)
    if(NOT TARGET GLBox)
        add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/GLBox)
    endif()

    if(NOT TARGET glm::glm)
        add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/glm)
    endif()
endif()

if(NOT TARGET RCM)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/rcm)
endif()

if(NOT TARGET WT)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/WatchTower)
endif()

if(USE_GL)
    add_normal_resources(
        TARGET papi
        FILES
            ${CMAKE_CURRENT_SOURCE_DIR}/Shaders/P3.px.glsl
            ${CMAKE_CURRENT_SOURCE_DIR}/Shaders/P3.vx.glsl
    )
elseif(USE_DX)
    add_normal_resources(
        TARGET papi
        FILES
            ${CMAKE_CURRENT_SOURCE_DIR}/Shaders/P3.px.hlsl
            ${CMAKE_CURRENT_SOURCE_DIR}/Shaders/P3.vx.hlsl
    )
endif()

if(TARGET RCM)
    set_property(TARGET RCM PROPERTY RCM_FILES "${RCM_FILES}")
endif()

target_link_libraries(
    papi PUBLIC
    lua nlohmann_json::nlohmann_json WT
)

target_include_directories(
    papi PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/Source
        ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/WatchTower/Source
        ${CMAKE_CURRENT_BINARY_DIR}/EmbeddedResources/papi_embedded
)

if(USE_GL)
    target_link_libraries(papi PUBLIC GLBox glm::glm)
    target_include_directories(papi PUBLIC thirdparty/glm)
    target_include_directories(papi PUBLIC thirdparty/GLBox/Source)
    target_compile_definitions(papi PUBLIC _GL)
elseif(USE_DX)
    target_link_libraries(papi PUBLIC dxgi.lib d3d11.lib d3dcompiler.lib)
endif()

if(USE_DX AND D3D11_INCLUDE_DIR)
    target_include_directories(papi PUBLIC ${D3D11_INCLUDE_DIR})
    target_compile_definitions(papi PUBLIC _DX)
endif()

target_compile_definitions(papi PRIVATE
    $<$<CONFIG:Debug>:_DEBUG>
    $<$<CONFIG:Release>:NDEBUG>
    $<$<CONFIG:RelWithDebInfo>:NDEBUG>
    $<$<CONFIG:MinSizeRel>:NDEBUG>
)