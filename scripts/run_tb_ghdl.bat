@echo off
rem run_tb_ghdl.bat -- analyse all RTL plus ONE testbench, run it, print the log.
rem
rem Usage:
rem   scripts\run_tb_ghdl.bat <testbench_name> [--wave]
rem
rem Examples:
rem   scripts\run_tb_ghdl.bat tb_face_id_top_tb
rem   scripts\run_tb_ghdl.bat face_id_regression_tb
rem   scripts\run_tb_ghdl.bat tb_face_id_top_tb --wave
rem
rem Requires GHDL on PATH. Uses VHDL-93 with --std=93c.
rem The testbench ends with "assert false report SIM OK severity failure", so a
rem non-zero simulator exit is expected; this script reports success when the
rem log contains SIM OK and no FAIL: line.
setlocal EnableDelayedExpansion

if "%~1"=="" (
  echo Usage: %~nx0 ^<testbench_name^> [--wave]
  echo Example: %~nx0 tb_face_id_top_tb
  exit /b 2
)

set TB=%~1
set WAVE=%~2
set ROOT=%~dp0..
cd /d "%ROOT%"
set WORK=%ROOT%\scripts\ghdl_work
set STD=--std=93c

set RTL=rtl\templates_pkg.vhd rtl\template_rom.vhd rtl\abs_diff.vhd rtl\sad_accumulator.vhd rtl\min_tracker.vhd rtl\face_id_fsm.vhd rtl\face_id_top.vhd rtl\seg7.vhd rtl\person_display.vhd rtl\uart_rx.vhd rtl\uart_tx.vhd rtl\uart_face_id_top.vhd

if not exist "tb\%TB%.vhd" (
  echo ERROR: tb\%TB%.vhd not found.
  exit /b 2
)

if exist "%WORK%" rmdir /s /q "%WORK%"
mkdir "%WORK%" || exit /b 1

echo === Analysing RTL and %TB% (%STD%) ===
ghdl -a %STD% --workdir="%WORK%" %RTL%
if errorlevel 1 exit /b 1
ghdl -a %STD% --workdir="%WORK%" tb\%TB%.vhd
if errorlevel 1 exit /b 1

echo === Elaborating %TB% ===
ghdl -e %STD% --workdir="%WORK%" %TB%
if errorlevel 1 exit /b 1

echo === Running %TB% ===
if /i "%WAVE%"=="--wave" (
  ghdl -r %STD% --workdir="%WORK%" %TB% --vcd="%WORK%\%TB%.vcd" > "%WORK%\%TB%.log" 2>&1
) else (
  ghdl -r %STD% --workdir="%WORK%" %TB% > "%WORK%\%TB%.log" 2>&1
)

type "%WORK%\%TB%.log"

findstr /C:"SIM OK" "%WORK%\%TB%.log" >nul
if errorlevel 1 (
  echo.
  echo FAIL: %TB% did not reach SIM OK
  exit /b 1
)
findstr /C:"FAIL:" "%WORK%\%TB%.log" >nul
if not errorlevel 1 (
  echo.
  echo FAIL: %TB% reported a self-check failure
  exit /b 1
)

echo.
echo PASS: %TB% reached SIM OK. Log: %WORK%\%TB%.log

if /i "%WAVE%"=="--wave" (
  echo Waveform: %WORK%\%TB%.vcd
  where gtkwave >nul 2>nul
  if errorlevel 1 (
    echo GTKWave is not on PATH. Open the .vcd file with any VCD viewer.
  ) else (
    start "" gtkwave "%WORK%\%TB%.vcd"
  )
)
exit /b 0
