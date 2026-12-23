@echo off
setlocal
cd /d "%~dp0" || exit /b 1

set "build=%TEMP%\huffman-unit-%RANDOM%-%RANDOM%"
mkdir "%build%" || exit /b 1
set "exe=%build%\test_huffman.exe"

gcc -std=c99 -Wall -Wextra test_huffman.c huffman.c -o "%exe%"
if errorlevel 1 (
    echo FAIL: compilation failed.
    goto failed
)

"%exe%"
if not "%errorlevel%"=="0" (
    echo FAIL: Huffman unit tests failed.
    goto failed
)
set "result=0"
goto cleanup

:failed
set "result=1"

:cleanup
if exist "%exe%" del /q "%exe%"
rmdir "%build%" || exit /b 1
exit /b %result%
