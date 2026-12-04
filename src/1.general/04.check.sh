:: Title: Differential testing
:: Task: Windows batch loop. gen.exe writes input.txt. sol.exe and NAME.exe each write output.txt for that input.

@echo off
:start
gen.exe || exit /b 1
sol.exe || exit /b 1
copy /y output.txt answer.txt >nul
NAME.exe || exit /b 1
fc output.txt answer.txt
if ERRORLEVEL 1 goto end
goto start
:end
