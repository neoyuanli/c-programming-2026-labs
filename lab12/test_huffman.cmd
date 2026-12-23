@echo off
setlocal EnableExtensions DisableDelayedExpansion

rem Run from the lab12 directory.
set "program=.\huffman.exe"
if not "%~1"=="" set "program=%~1"
set "work=%TEMP%\lab12-huffman-%RANDOM%-%RANDOM%"
mkdir "%work%" || exit /b 1

rem Create the same four small inputs as the other test scripts.
type nul > "%work%\empty" || goto fail
>"%work%\bytes.hex" echo 4141414141414141414141
certutil.exe -decodehex "%work%\bytes.hex" "%work%\one-symbol" 12 >nul || goto fail
>"%work%\bytes.hex" echo 410042ff410d0a
certutil.exe -decodehex "%work%\bytes.hex" "%work%\mixed-bytes" 12 >nul || goto fail
>"%work%\bytes.hex" echo 000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f505152535455565758595a5b5c5d5e5f606162636465666768696a6b6c6d6e6f707172737475767778797a7b7c7d7e7f808182838485868788898a8b8c8d8e8f909192939495969798999a9b9c9d9e9fa0a1a2a3a4a5a6a7a8a9aaabacadaeafb0b1b2b3b4b5b6b7b8b9babbbcbdbebfc0c1c2c3c4c5c6c7c8c9cacbcccdcecfd0d1d2d3d4d5d6d7d8d9dadbdcdddedfe0e1e2e3e4e5e6e7e8e9eaebecedeeeff0f1f2f3f4f5f6f7f8f9fafbfcfdfeff
certutil.exe -decodehex "%work%\bytes.hex" "%work%\all-bytes" 12 >nul || goto fail

for %%F in (hamlet macbeth romeo-and-juliet) do (
    call :round_trip "texts\%%F.txt" || goto fail
    call :check_ratio "texts\%%F.txt" || goto fail
)
for %%F in (empty one-symbol mixed-bytes all-bytes) do (
    call :round_trip "%work%\%%F" || goto fail
)

rmdir /s /q "%work%"
echo PASS: all 7 files restored byte for byte, and all 3 plays meet the 70%% limit.
exit /b 0

:round_trip
echo Testing %~nx1
"%program%" -c "%~1" "%work%\packed.huf" || exit /b 1
"%program%" -d "%work%\packed.huf" "%work%\restored" || exit /b 1
fc.exe /b "%~1" "%work%\restored"
exit /b %errorlevel%

:check_ratio
set /a "limit=%~z1 * 70 / 100" >nul
for %%F in ("%work%\packed.huf") do set "compressed=%%~zF"
echo   %~z1 bytes compressed to %compressed% bytes
if %compressed% GTR %limit% (
    echo FAIL: compression ratio exceeds 70%%.
    exit /b 1
)
exit /b 0

:fail
rmdir /s /q "%work%"
exit /b 1
