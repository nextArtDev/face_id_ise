@echo off


rem  PlanAhead(TM)
rem  runme.bat: a PlanAhead-generated ISim simulation Script
rem  Copyright 1986-1999, 2001-2013 Xilinx, Inc. All Rights Reserved.


set PATH=%XILINX%\lib\%PLATFORM%;%XILINX%\bin\%PLATFORM%;J:/ISE/iseinstall/14.7/ISE_DS/EDK/bin/nt64;J:/ISE/iseinstall/14.7/ISE_DS/EDK/lib/nt64;J:/ISE/iseinstall/14.7/ISE_DS/ISE/bin/nt64;J:/ISE/iseinstall/14.7/ISE_DS/ISE/lib/nt64;J:/ISE/iseinstall/14.7/ISE_DS/common/bin/nt64;J:/ISE/iseinstall/14.7/ISE_DS/common/lib/nt64;J:/ISE/iseinstall/14.7/ISE_DS/PlanAhead/bin;%PATH%

set XILINX_PLANAHEAD=J:/ISE/iseinstall/14.7/ISE_DS/PlanAhead

fuse -intstyle pa -incremental --nodebug -L work -L secureip -o face_id_regression_tb.exe --prj C:/Users/aria/Desktop/uni-codes/face_id_ise/ise/project_1/project_1.sim/sim_1/behav/face_id_regression_tb.prj -top work.face_id_regression_tb
if errorlevel 1 (
   cmd /c exit /b %errorlevel%
)
