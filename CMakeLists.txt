cmake_minimum_required(VERSION 3.24...4.0.2)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")

project(Solution)

option(BUILD_GODOT_BINDINGS "Build Godot bindings" OFF)
option(BUILD_EXAMPLES "Build examples" ON)
option(BUILD_TESTS "Build tests" ON)
option(BUILD_TOOLKIT "Build VulcantToolkit" ON)

if(BUILD_GODOT_BINDINGS)
    include(FetchContent)
    #https://thatonegamedev.com/cpp/cmake/godot-4-gdextension-for-c-using-cmake/
    FetchContent_Declare(
            GDExtension
            GIT_REPOSITORY https://github.com/godotengine/godot-cpp.git
            GIT_TAG godot-4.5-stable # <- to change the compatible godot version just change this tag
            GIT_SHALLOW TRUE
    )

    FetchContent_MakeAvailable(GDExtension)
endif()

add_subdirectory(Vulcant)
if(BUILD_TOOLKIT)
    add_subdirectory(VulcantToolkit)
endif()
if(BUILD_EXAMPLES)
    add_subdirectory(ExampleShaderLibrary)
    add_subdirectory(ExampleBrowser)
    add_subdirectory(Examples)
endif()
if(BUILD_GODOT_BINDINGS)
    add_subdirectory(VulcantG)
endif()

set_property(GLOBAL PROPERTY USE_FOLDERS ON)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set_property(GLOBAL PROPERTY PREDEFINED_TARGETS_FOLDER "CMake")
endif()

if(NOT DEFINED VULCANT_FOLDER_PREFIX)
    set(VULCANT_FOLDER_PREFIX "")
endif()
if(NOT DEFINED VULCANT_TESTS_FOLDER)
    set(VULCANT_TESTS_FOLDER "Tests")
endif()

if(VULCANT_FOLDER_PREFIX)
    set(_VULCANT_EXAMPLES_FOLDER "${VULCANT_FOLDER_PREFIX}/Examples")
else()
    set(_VULCANT_EXAMPLES_FOLDER "Examples")
endif()

foreach(_vulcant_target Vulcant VulcantToolkit VulcantG)
    if(TARGET ${_vulcant_target} AND VULCANT_FOLDER_PREFIX)
        set_property(TARGET ${_vulcant_target} PROPERTY FOLDER "${VULCANT_FOLDER_PREFIX}")
    endif()
endforeach()

foreach(_vulcant_example_target ExampleBrowser Examples ExampleShaderLibrary)
    if(TARGET ${_vulcant_example_target})
        set_property(TARGET ${_vulcant_example_target} PROPERTY FOLDER "${_VULCANT_EXAMPLES_FOLDER}")
    endif()
endforeach()

if(TARGET VulcantTest)
    set_property(TARGET VulcantTest PROPERTY FOLDER "${VULCANT_TESTS_FOLDER}")
endif()

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    foreach(_ctest_target Continuous Experimental Nightly NightlyMemoryCheck)
        if(TARGET ${_ctest_target})
            set_property(TARGET ${_ctest_target} PROPERTY FOLDER "CMake/CTest")
        endif()
    endforeach()
    if(BUILD_EXAMPLES)
        set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT ExampleBrowser)
    endif()
endif()
