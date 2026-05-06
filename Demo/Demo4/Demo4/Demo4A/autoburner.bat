REM Modify this variable to set default name for the HEX File
REM ================================================================================
set default=Demo1_remote_roborCar
REM ================================================================================

@echo off
color 0F
MODE 80,26
Title Autoburner
:b
cls
echo.
echo ==============================================
echo  Type in the COM number
echo.
chgport
echo.
echo ==============================================
set /p com= ]
echo.
echo ==============================================
echo.
echo  Type in the name of the HEX (NO .hex)
echo  Use [0] for default [%default%]
echo.
echo ==============================================
set /p input= ]
taskkill /f /im ttermpro.exe
if %input%==0 stm32flash -b 115200 -w %default%.hex -v -g 0x0 COM%com%
if NOT %input%==0 stm32flash -b 115200 -w %input%.hex -v -g 0x0 COM%com%
echo.
goto c
goto b

:c
echo [[Y] Repeat the arguments ]
echo [[t] Repeat, Open Teraterm]
echo [[n] Go back              ]
echo [[r] Loop the arguments   ]
set /p input2= ]
if %input2%==n goto b
if %input2%==N goto b
if %input2%==r goto d
cls
taskkill /f /im ttermpro.exe
if %input%==0 stm32flash -b 115200 -w %default%.hex -v -g 0x0 COM%com%
if NOT %input%==0 stm32flash -b 115200 -w %input%.hex -v -g 0x0 COM%com%
if %input2%==t "C:\Program Files (x86)\teraterm\ttermpro.exe"
if %input2%==T "C:\Program Files (x86)\teraterm\ttermpro.exe"
echo.
goto c

:d
cls
title Burning...
if %input%==0 stm32flash -b 115200 -w %default%.hex -v -g 0x0 COM%com%
if NOT %input%==0 stm32flash -b 115200 -w %input%.hex -v -g 0x0 COM%com%
timeout /t 1
title Done
goto d