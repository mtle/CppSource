@echo off

set conf=%1
shift
:: set target=%1
:: shift

cls

:: cmake.exe --build .\build --config Release --
cmake.exe --build .\build --config %conf% --target %target% %1 --

:: --preset <preset>: Uses a predefined configure preset from CMakePresets.json
:: cmake.exe --build .\build --preset %conf% %1 
goto :eof


Run the following command to generate the necessary build files before starting the build:
cmake -S . -B build

Next, you can build the project by running:
cmake --build build

You can clean the build directory by running:
cmake --build build -t clean

