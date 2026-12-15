find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(optimizer_gui WIN32
    main.cpp
    MainWindow.cpp
    MainWindow.h
    FunctionPlotWidget.cpp
    FunctionPlotWidget.h
    ContourBuilder.cpp
    ContourBuilder.h
    OptimizationSettingsWidget.cpp
    OptimizationSettingsWidget.h
)
set_target_properties(optimizer_gui PROPERTIES AUTOMOC ON)
target_compile_features(optimizer_gui PRIVATE cxx_std_17)
target_link_libraries(optimizer_gui PRIVATE optimization_core Qt6::Widgets)
if(MSVC)
    target_compile_options(optimizer_gui PRIVATE /utf-8)
endif()

if(BUILD_TESTING)
    add_executable(plot_checks plot_checks.cpp MainWindow.cpp MainWindow.h FunctionPlotWidget.cpp FunctionPlotWidget.h ContourBuilder.cpp OptimizationSettingsWidget.cpp OptimizationSettingsWidget.h)
    set_target_properties(plot_checks PROPERTIES AUTOMOC ON)
    target_compile_features(plot_checks PRIVATE cxx_std_17)
    target_link_libraries(plot_checks PRIVATE optimization_core Qt6::Widgets)
    add_test(NAME plot_checks COMMAND plot_checks)
    set_tests_properties(plot_checks PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()
