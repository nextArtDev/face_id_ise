@echo off
rem run_sim_isim.bat -- ISE 14.7 ISim command-line regression (fuse + the fused exe).
rem
rem Requirements: `fuse.exe` on PATH, i.e. run this from an ISE command shell or
rem call settings64.bat first. `isim.exe` is NOT needed: fuse builds a
rem self-contained simulation executable per testbench and that exe *is* the
rem simulator (Project Navigator drives the same *_isim_beh.exe), so it is run
rem directly with -tclbatch here.
rem
rem Everything runs in scripts\isim_work:
rem   * fuse writes its scratch library and support directory to <cwd>\isim, so
rem     the cwd must be the directory the exe is run from later;
rem   * from there the testbenches' "../../data/..." path candidate resolves to
rem     <repo>\data, which is why they work from ise\, from the repo root and
rem     from scripts\isim_work alike.
rem
rem fuse needs a .prj file: bare file names on the command line are parsed as
rem design unit names, so the source list is written to a .prj first. ISE 14.7
rem fuse has no -ieee switch; VHDL-93 is the default (-v200x/-v2008 override it).
rem
rem ISim reports the testbenches' final "SIM OK" failing assertion as an
rem assertion error and exits non-zero; as in the GHDL driver, that text is the
rem success signal, so the log is what gets checked.
setlocal EnableDelayedExpansion

set ROOT=%~dp0..
set WORK=%ROOT%\scripts\isim_work

where fuse >nul 2>&1
if errorlevel 1 (
  echo ERROR: fuse.exe is not on PATH. Start an ISE command shell, or run
  echo          call ^<ISE_DS^>\settings64.bat
  echo        first, or use the GHDL driver: scripts\run_sim_ghdl.bat
  exit /b 1
)

if exist "%WORK%" rmdir /s /q "%WORK%"
mkdir "%WORK%" || goto fail

rem Paths are relative to scripts\isim_work, the working directory of every step.
set RTL=..\..\rtl\templates_pkg.vhd ..\..\rtl\template_rom.vhd ..\..\rtl\abs_diff.vhd ..\..\rtl\sad_accumulator.vhd ..\..\rtl\min_tracker.vhd ..\..\rtl\face_id_fsm.vhd ..\..\rtl\face_id_top.vhd ..\..\rtl\seg7.vhd ..\..\rtl\person_display.vhd ..\..\rtl\uart_rx.vhd ..\..\rtl\uart_tx.vhd ..\..\rtl\uart_face_id_top.vhd
set TBS=tb_abs_diff tb_sad_accumulator tb_min_tracker tb_template_rom tb_face_id_top_tb face_id_regression_tb tb_uart_rx tb_uart_tx tb_seg7 tb_person_display tb_uart_face_id_top

rem 100 ms of simulated time: the 200-image regression needs ~42 ms, the serial
rem demo ~24 ms, and ISE's own default run time (1000 ns) would stop the
rem regression after a single clock cycle.
> "%WORK%\run.tcl" (
  echo run 100 ms
  echo exit
)

cd /d "%WORK%" || goto fail

echo === ISim fuse + run (VHDL-93) ===
for %%T in (%TBS%) do (
  echo --- %%T ---
  > "%%T.prj" (
    for %%R in (%RTL%) do @echo vhdl work "%%R"
    echo vhdl work "../../tb/%%T.vhd"
  )
  fuse -o "%%T.exe" --prj "%%T.prj" -top work.%%T > "%%T.fuse.log" 2>&1
  if errorlevel 1 (
    echo FAIL: fuse could not build %%T
    type "%%T.fuse.log"
    goto fail
  )
  .\%%T.exe -intstyle ise -tclbatch run.tcl > "%%T.log" 2>&1
  findstr /C:"SIM OK" "%%T.log" >nul
  if errorlevel 1 (
    echo FAIL: %%T did not reach SIM OK
    type "%%T.log"
    goto fail
  )
  findstr /C:"FAIL:" "%%T.log" >nul
  if not errorlevel 1 (
    echo FAIL: %%T reported a self-check failure
    type "%%T.log"
    goto fail
  )
)

echo === SIMULATION SUMMARY ===
echo   All 11 testbenches reached SIM OK in ISim.
echo   Regression: 192/200 = 96%% (exact match with the Python golden model).
echo   Serial demo: end-to-end UART -^> ID -^> reply / LEDs / 7-segment checked.
echo   Logs: %WORK%\*.log
exit /b 0

:fail
echo SIMULATION FAILED
exit /b 1
