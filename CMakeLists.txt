cmake_minimum_required(VERSION 3.19)
project(ReSa LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()



qt_add_executable(ReSa
    WIN32 MACOSX_BUNDLE
    main.cpp
    widget.cpp
    widget.h
    widget.ui
    cpuload.h cpuload.cpp
    paint_event.cpp
    resources.qrc
    settings_dialog.h settings_dialog.cpp
    temperature.h temperature.cpp
)
# Ресурсы
qt_add_resources(RESOURCES resources.qrc)
target_sources(ReSa PRIVATE ${RESOURCES})
target_link_libraries(ReSa
    PRIVATE
        Qt::Core
        Qt::Widgets
        wbemuuid
)

include(GNUInstallDirs)

install(TARGETS ReSa
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET ReSa
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
