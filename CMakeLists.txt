cmake_minimum_required(VERSION 3.16)
project(CPPOpt LANGUAGES CXX)

find_package(Doxygen QUIET)
if(DOXYGEN_FOUND)
    add_custom_target(docs
        COMMAND "${DOXYGEN_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        COMMENT "Generating CPPOpt API documentation"
        VERBATIM
    )
endif()

add_library(optimization_core
    src/Point.cpp
    src/Matrix.cpp
    src/RectArea.cpp
    src/BallArea.cpp
    src/QuadraticFunction.cpp
    src/HimmelblauFunction.cpp
    src/OptimizationCatalog.cpp
    src/AbstractOptimizer.cpp
    src/NesterovAG.cpp
    src/StochasticOptimizer.cpp
    src/GradientNormCriterion.cpp
    src/FunctionChangeCriterion.cpp
    src/NoImprovementCriterion.cpp
)
target_include_directories(optimization_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(optimization_core PUBLIC cxx_std_11)
set_target_properties(optimization_core PROPERTIES CXX_EXTENSIONS OFF)
if(MSVC)
    target_compile_options(optimization_core PRIVATE /W4 /utf-8)
else()
    target_compile_options(optimization_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
option(CPPOPT_BUILD_CONSOLE "Build the console application" ON)
option(CPPOPT_BUILD_GUI "Build the Qt Widgets application" OFF)
if(CPPOPT_BUILD_CONSOLE)
    add_subdirectory(apps/console)
endif()
if(CPPOPT_BUILD_GUI)
    add_subdirectory(apps/gui)
endif()

if(BUILD_TESTING)
    add_executable(optimizer_checks optimizer_checks.cpp)
    target_link_libraries(optimizer_checks PRIVATE optimization_core)
    # Checks use assert, including in Release builds.
    if(MSVC)
        target_compile_options(optimizer_checks PRIVATE /UNDEBUG)
    else()
        target_compile_options(optimizer_checks PRIVATE -UNDEBUG)
    endif()
    add_test(NAME optimizer_checks COMMAND optimizer_checks)
endif()
