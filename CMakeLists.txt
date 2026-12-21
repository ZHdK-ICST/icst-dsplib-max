cmake_minimum_required(VERSION 3.19)
if (POLICY CMP0091)
    cmake_policy(SET CMP0091 NEW)
endif ()

project(icst-dsplib VERSION 0.2.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Match min-api's static MSVC runtime (/MT in Release, /MTd in Debug) across all targets
if (MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif ()

enable_testing()

# Disable examples and tests in fetched icst-dsplib
set(ICSTDSP_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(ICSTDSP_BUILD_TESTS OFF CACHE BOOL "" FORCE)

include(FetchContent)
FetchContent_Declare(
    icst_dsplib
    GIT_REPOSITORY https://github.com/ZHdK-ICST/icst-dsplib.git
    GIT_TAG        v1.3.2
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(icst_dsplib)

if (MSVC AND TARGET icst_dsp)
    set_property(TARGET icst_dsp PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif ()

include(${CMAKE_CURRENT_SOURCE_DIR}/source/min-api/script/min-package.cmake)

# Shared metadata and headers for all ICST Max externals
add_compile_definitions(
    ICST_MAX_PKG_VERSION="0.2.0"
    ICST_DSPLIB_VERSION="1.3.2"
    ICST_MAX_REPO_URL="https://github.com/ZHdK-ICST/icst-dsplib-max"
)
include_directories("${CMAKE_CURRENT_SOURCE_DIR}/source/common")

# Build all projects under source/projects/
if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/source/projects")
    SUBDIRLIST(PROJECT_SUBDIRS "${CMAKE_CURRENT_SOURCE_DIR}/source/projects")
    foreach (subdir ${PROJECT_SUBDIRS})
        if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/source/projects/${subdir}/CMakeLists.txt")
            add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/source/projects/${subdir}")
        endif ()
    endforeach ()
endif ()
