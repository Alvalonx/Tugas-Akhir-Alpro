cmake_minimum_required(VERSION 3.16)
project(AlproApp VERSION 1.0 LANGUAGES CXX)

# Standard C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt auto-tools (WAJIB)
set(CMAKE_AUTOMOC ON)   # generate moc_*.cpp untuk Q_OBJECT
set(CMAKE_AUTOUIC ON)   # generate ui_*.h dari file .ui
set(CMAKE_AUTORCC ON)   # compile file .qrc
set(CMAKE_AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/ui")

# Cari Qt6 (atau Qt5 jika pakai versi lama)
find_package(Qt6 REQUIRED COMPONENTS Core Widgets)
qt_standard_project_setup()
# Kalau butuh modul lain tambah di sini:
# find_package(Qt6 REQUIRED COMPONENTS Widgets Network Sql)

# Kumpulkan semua source files
set(SOURCES
    src/main.cpp
    src/mainWindow.cpp
    src/customWidgets.cpp
)

set(HEADERS
    src/mainWindow.h
    src/customWidgets.h
    src/BudgetService.h
    src/ExpenseRules.h
    src/ExpenseService.h
    src/IBudgetRepository.h
    src/IExpenseRepository.h
    src/JsonBudgetRepository.h
    src/JsonExpenseRepository.h
    src/JsonFileStore.h
    src/Models.h
    src/ReportService.h
    src/Result.h
)

set(UI_FILES
    ui/mainWindow.ui
    ui/homePage.ui
    ui/budgetPage.ui
    ui/expensePage.ui
    ui/newExpensePage.ui
    ui/newCategoryPage.ui
    ui/totalBudgetPage.ui
)

set(RESOURCE_FILES
    resources/resources.qrc
)

# Buat executable
add_executable(AlproApp
    WIN32 MACOSX_BUNDLE
    ${SOURCES}
    ${HEADERS}
    ${UI_FILES}
    ${RESOURCE_FILES}
)

# Link ke Qt
target_link_libraries(AlproApp 
    PRIVATE 
    Qt6::Widgets
    Qt6::Core
)

# Include path agar header bisa ditemukan
target_include_directories(AlproApp PRIVATE src)

include(GNUInstallDirs)

install(TARGETS AlproApp
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET AlproApp
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})