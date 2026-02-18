@echo off
echo [ZJSON] Starting Manual ARM64 Build Rescue...

:: 1. Initialize Visual Studio Environment for ARM64
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" arm64

:: 2. Create build directory
if not exist build\Release mkdir build\Release

:: 3. Compile the C source into a .node (DLL) binary
:: We include the Node.js headers and link against the node.lib
cl /O2 /LD /I"C:\Users\guyid\AppData\Local\node-gyp\Cache\22.22.0\include\node" ^
   src\addon.c ^
   /link /OUT:build\Release\zjson.node ^
   "C:\Users\guyid\AppData\Local\node-gyp\Cache\22.22.0\arm64\node.lib"

if %ERRORLEVEL% EQU 0 (
    echo [SUCCESS] zjson.node built manually!
) else (
    echo [FAIL] Manual build failed. Check errors above.
    exit /b %ERRORLEVEL%
)
