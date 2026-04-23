# Указываем минимальные требования
cmake_minimum_required(VERSION 3.19)
project(ReSa LANGUAGES CXX)

# Поиск Qt6
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

# Стандартные настройки Qt
qt_standard_project_setup()


#set(LIBCPUID_INCLUDE_DIR "C:/msys64/mingw64/include/libcpuid")
#set(LIBCPUID_LIBRARY "C:/msys64/mingw64/lib/libcpuid.a")
# Основной исполняемый файл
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

# Подключаем libcpuid
target_include_directories(ReSa PUBLIC ${LIBCPUID_INCLUDE_DIR})  # Подключаем заголовки
target_link_libraries(ReSa PRIVATE ${LIBCPUID_LIBRARY})           # Подключаем библиотеку
add_definitions(-DHAVE_CONFIG_H)
# Связываем с Qt
target_link_libraries(ReSa
    PRIVATE
        Qt::Core
        Qt::Widgets
        wbemuuid
        ole32
        oleaut32

)

# Установка
include(GNUInstallDirs)
install(TARGETS ReSa
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

# Скрипт развёртывания
qt_generate_deploy_app_script(
    TARGET ReSa
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
