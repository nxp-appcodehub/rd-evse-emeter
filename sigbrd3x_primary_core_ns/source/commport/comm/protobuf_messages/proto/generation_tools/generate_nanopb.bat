echo on

set SCRIPT_DIR=%~dp0
set PRIMARY_NS_PATH=%SCRIPT_DIR%..\..\data_structure
set PRIMARY_S_PATH=%SCRIPT_DIR%..\..\..\..\..\..\..\sigbrd3x_primary_core_s\source\data_structure
set SEC_S_PATH=%SCRIPT_DIR%..\..\..\..\..\..\..\sigbrd3x_secondary_core_s\source\data_structure
set FILE_LOCATION_PATH=%SCRIPT_DIR%..\
set TARGET_LOCATION_PATH=%SCRIPT_DIR%..\..\
set TARGET_LOCATION_WINDOWS=%SCRIPT_DIR%..\..\host_proto_windows


echo Script is in %SCRIPT_DIR%
echo FILE OUTPUT IS IN  %TARGET_LOCATION_PATH%
echo File source is  %FILE_LOCATION_PATH%
echo Windows is in %TARGET_LOCATION_WINDOWS%
echo PRIMARY_NS_PATH is %PRIMARY_NS_PATH%

python %SCRIPT_DIR%\nanopb_generator.py ^
  -C ^
  -D  %TARGET_LOCATION_PATH%^
  -I %FILE_LOCATION_PATH% ^
  message_descriptor.proto ^
  types.proto ^
  evse_defines.proto ^
  metrology_defines.proto


@REM Run the PowerShell Move-Item command from a batch file
if not exist "%TARGET_LOCATION_PATH%\data_structure\" (
    mkdir "%TARGET_LOCATION_PATH%\data_structure"
)

dir "%TARGET_LOCATION_PATH%\*.h"

copy /Y "%TARGET_LOCATION_PATH%\*.h" "%PRIMARY_NS_PATH%"
copy /Y "%TARGET_LOCATION_PATH%\*.h" "%PRIMARY_S_PATH%""
copy /Y "%TARGET_LOCATION_PATH%\*.h" "%SEC_S_PATH%"
del /Q "%TARGET_LOCATION_PATH%\*.h"

echo ++++++++++++++++++++++++++++++++++++++++++

@REM Run protoc from the script directory
"%SCRIPT_DIR%protoc" ^
  -I %FILE_LOCATION_PATH% ^
  --python_out=%TARGET_LOCATION_WINDOWS% ^
  message_descriptor.proto ^
  types.proto ^
  evse_defines.proto ^
  metrology_defines.proto

