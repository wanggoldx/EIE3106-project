@echo off
:b
cls
echo ========================================
chgport
echo ========================================
echo  Type in the name of the HEX (NO .hex)
echo  Use [d] for default
echo ========================================
set /p input= ]
echo.
echo ========================================
echo  Type in the COM number
echo ========================================
set /p com= ]
taskkill /f /im ttermpro.exe
if %input%==d stm32flash -b 115200 -w Demo1_remote_roborCar.hex -v -g 0x0 COM%com%
if NOT %input%==d stm32flash -b 115200 -w %input%.hex -v -g 0x0 COM%com%
echo.
ttermpro.exe
goto c
goto b

:c
echo =] Repear the same arguments? (Y/n)
set /p input2= ]
if %input2%==n goto b
cls
taskkill /f /im ttermpro.exe
if %input%==d stm32flash -b 115200 -w Demo1_remote_roborCar.hex -v -g 0x0 COM%com%
if NOT %input%==d stm32flash -b 115200 -w %input%.hex -v -g 0x0 COM%com%
echo.
ttermpro.exe
goto c