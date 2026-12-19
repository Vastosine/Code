@echo off
setlocal
cd /d "%~dp0"

rem ============================================================
rem  Quick stress test for Windows / Dev-C++
rem  Put this file next to: gen.cpp  main.cpp  brute.cpp
rem  The script compiles them with: g++ -std=c++14 -O2
rem  (no -DLOCAL, so their LOCAL freopen blocks are inactive)
rem  Then loops:
rem    gen.exe > in.in
rem    main.exe < in.in > out.out
rem    brute.exe < in.in > ans.out
rem  Usage: double-click, or: stress.bat [test_count]
rem  Default count = 1000.  On WA, in.in / out.out / ans.out remain.
rem
rem  gen.cpp must write the input to stdout (default) and MUST seed its
rem  own RNG inside main (chrono / random_device); otherwise every run
rem  produces the same test.
rem  If gen.exe writes the input file itself (freopen/open) instead:
rem  set GEN_STDOUT=0 below and set IN to that exact file.
rem  If g++ is not found, edit the GXX line below.
rem ============================================================

set "GXX="
rem e.g. set "GXX=C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\g++.exe"
if not defined GXX (
    for %%p in (
        "C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\g++.exe"
        "C:\Program Files\Dev-Cpp\MinGW64\bin\g++.exe"
        "C:\Program Files (x86)\Dev-Cpp\MinGW32\bin\g++.exe"
        "C:\Program Files\Dev-Cpp\MinGW32\bin\g++.exe"
    ) do (
        if not defined GXX if exist "%%~p" set "GXX=%%~p"
    )
)
if not defined GXX (
    for /f "delims=" %%p in ('where g++ 2^>nul') do if not defined GXX set "GXX=%%p"
)
if not defined GXX (
    echo [ERROR] g++.exe not found. Set GXX at the top of this file.
    pause
    exit /b 1
)
for %%i in ("%GXX%") do set "PATH=%%~dpi;%PATH%"

rem 1 = gen.cpp prints the input to stdout; 0 = gen.cpp writes IN itself
set "GEN_STDOUT=1"

set "CXXFLAGS=-std=c++14 -O2"
set "IN=in.in"
set "OUT=out.out"
set "ANS=ans.out"

set "tests=%~1"
if "%tests%"=="" set "tests=1000"

for %%f in (gen.cpp main.cpp brute.cpp) do (
    if not exist "%%f" (
        echo [ERROR] Missing %%f in this folder.
        pause
        exit /b 1
    )
)

echo Compiler: %GXX%
echo Compiling gen.cpp ...
"%GXX%" %CXXFLAGS% -o gen.exe gen.cpp
if errorlevel 1 goto :compilefail
echo Compiling main.cpp ...
"%GXX%" %CXXFLAGS% -o main.exe main.cpp
if errorlevel 1 goto :compilefail
echo Compiling brute.cpp ...
"%GXX%" %CXXFLAGS% -o brute.exe brute.cpp
if errorlevel 1 goto :compilefail

echo Running %tests% tests...
set /a i=0

:loop
set /a i+=1

if "%GEN_STDOUT%"=="1" (
    gen.exe > "%IN%"
) else (
    gen.exe
)
if errorlevel 1 goto :genfail

main.exe < "%IN%" > "%OUT%"
if errorlevel 1 goto :runfail

brute.exe < "%IN%" > "%ANS%"
if errorlevel 1 goto :runfail

fc "%OUT%" "%ANS%" >nul
if errorlevel 2 goto :iofail
if errorlevel 1 goto :wa

if %i% lss %tests% goto :loop

echo.
echo All %tests% tests passed.
pause
exit /b 0

:compilefail
echo.
echo [ERROR] Compilation failed.
pause
exit /b 1

:genfail
echo.
echo [ERROR] gen.exe failed at test %i%.
pause
exit /b 1

:runfail
echo.
echo [ERROR] main.exe or brute.exe returned non-zero at test %i%.
echo See %IN%, %OUT%, %ANS%.
pause
exit /b 1

:wa
echo.
echo [WA] test %i%: output differs.
echo Input: %IN%
echo Solution: %OUT%
echo Brute: %ANS%
echo --- fc output ---
fc "%OUT%" "%ANS%"
pause
exit /b 1

:iofail
echo.
echo [ERROR] cannot compare %OUT% and %ANS% at test %i%.
pause
exit /b 1
