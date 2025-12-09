cmake_minimum_required(VERSION 3.28)
project(main_exec)

# Verwende C++20 ohne Compiler-Erweiterungen
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS OFF)

# Aktiviere Modul-Scan (neu in CMake 3.28+)
set(CMAKE_EXPERIMENTAL_CXX_MODULE_DYNDEP 1)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)

# Erstelle Bibliothek mit Modulen
add_library(employee_modules)

# Module, die eingebunden werden müssen
target_sources(employee_modules
  PUBLIC
    FILE_SET CXX_MODULES FILES
      Manager.ixx
      Employee.ixx
      Worker.ixx
)

# Executable, das die Module importiert
add_executable(main_exec main.cpp)

# Verknüpfe die Executable mit der Modul-Bibliothek
target_link_libraries(main_exec PRIVATE employee_modules)