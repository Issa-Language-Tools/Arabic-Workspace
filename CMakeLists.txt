cmake_minimum_required(VERSION 3.16)
project(StartApp LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Emit build/compile_commands.json so clangd (LSP) knows the include paths.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Runs Qt's meta-object compiler automatically for any class with Q_OBJECT.
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/release")

add_executable(workspace
    vendor/sqlite3/sqlite3.c
    src/StartApp.cpp
    src/Plumbing/AppPaths.cpp
    src/Plumbing/Database/Database.cpp
    src/Plumbing/Database/Helper.cpp
    src/UI/TitleBar/TitleBar.cpp
    src/UI/Editor/Editor.cpp
    src/UI/Editor/ImportExport/ExportHelper/ExportHelper.cpp
    src/UI/Editor/ImportExport/ImportHelper/ImportHelper.cpp
    src/UI/Editor/NewEntry/NewEntry.cpp
    src/UI/Editor/NewEntry/NewEntryFilter.cpp
    src/UI/Editor/WordList/WordList.cpp
    src/UI/Editor/EditPopup/EditPopup.cpp
    src/UI/Widgets/MultiSelectComboBox/MultiSelectComboBox.cpp
    src/UI/Widgets/ArabicPlainTextEdit/ArabicPlainTextEdit.cpp
    src/UI/Keybindings/Keybindings.cpp
    src/UI/Settings/Settings.cpp
    src/UI/Theme/Theme.cpp
    src/UI/Dictionary/DictionaryPanel.cpp
    src/UI/GatewayClient/GatewayClient.cpp
)

target_include_directories(workspace PRIVATE ${CMAKE_SOURCE_DIR}/structs ${CMAKE_SOURCE_DIR}/vendor/sqlite3)

include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_STATIC OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
  qtadvanceddocking
  GIT_REPOSITORY https://github.com/githubuser0xFFFF/Qt-Advanced-Docking-System.git
  GIT_TAG v5.1.1
)
FetchContent_MakeAvailable(qtadvanceddocking)

target_link_libraries(workspace PRIVATE Qt6::Widgets Qt6::Network ads::qtadvanceddocking)

# Make the build output self-contained: copy the ADS shared library next to the
# executable and use an $ORIGIN rpath so it loads from that same directory.
set_target_properties(workspace PROPERTIES
  BUILD_RPATH "\$ORIGIN"
  INSTALL_RPATH "\$ORIGIN")

if(WIN32)
  add_custom_command(TARGET workspace POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
      "$<TARGET_FILE:qtadvanceddocking-qt6>"
      "$<TARGET_FILE_DIR:workspace>"
    VERBATIM)
else()
  add_custom_command(TARGET workspace POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
      "$<TARGET_FILE:qtadvanceddocking-qt6>"
      "$<TARGET_SONAME_FILE:qtadvanceddocking-qt6>"
      "$<TARGET_LINKER_FILE:qtadvanceddocking-qt6>"
      "$<TARGET_FILE_DIR:workspace>"
    VERBATIM)
endif()
