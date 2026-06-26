cmake_minimum_required(VERSION 3.16)

project(AryanCasino VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 COMPONENTS Widgets QUIET)

if (Qt6_FOUND)
    set(QT_PACKAGE Qt6)
else()
    find_package(Qt5 COMPONENTS Widgets REQUIRED)
    set(QT_PACKAGE Qt5)
endif()

add_executable(AryanCasino
    src/main.cpp
    src/AppStyles.h
    src/AuthManager.cpp
    src/AuthManager.h
    src/BlackjackGame.cpp
    src/BlackjackGame.h
    src/BalanceManager.cpp
    src/BalanceManager.h
    src/CasinoApp.cpp
    src/CasinoApp.h
    src/GameScreen.h
    src/LoginScreen.cpp
    src/LoginScreen.h
    src/MainMenu.cpp
    src/MainMenu.h
    src/SettingsScreen.cpp
    src/SettingsScreen.h
    src/SlotMachine.cpp
    src/SlotMachine.h
    src/User.cpp
    src/User.h
)

target_link_libraries(AryanCasino PRIVATE ${QT_PACKAGE}::Widgets)
