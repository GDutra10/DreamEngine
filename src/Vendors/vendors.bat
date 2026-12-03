@echo off
setlocal

REM Batch script to clone exact pinned commits into src/Vendors folder

call :clone_commit glfw            https://github.com              b35641f4a3c62aa86a0b3c983d163bc0fe36026d
if errorlevel 1 exit /b 1

call :clone_commit glm             https://github.com             33b4a621a697a305bc3a7610d290677b96beb181
if errorlevel 1 exit /b 1

call :clone_commit assimp          https://github.com          f2c6aa15edd84c72e9430b46eaf7d033f056addd
if errorlevel 1 exit /b 1

call :clone_commit json            https://github.com          1809b3d800fdd235b55791f923db521f8552f54b
if errorlevel 1 exit /b 1

call :clone_commit RmlUi           https://github.com          121f1f66d2489c37e4629e88882b59f5fd21d313
if errorlevel 1 exit /b 1

call :clone_commit freetype        https://github.com      4553f1c396ddc76ab204491c394866346f3a7669
if errorlevel 1 exit /b 1

call :clone_commit miniaudio       https://github.com      9634bedb5b5a2ca38c1ee7108a9358a4e233f14d
if errorlevel 1 exit /b 1

call :clone_commit ImGuiFileDialog https://github.com c66089f509bbfbc0d8852d54106b1af88a104822
if errorlevel 1 exit /b 1

call :clone_commit ImGuizmo        https://github.com 6d588209f99b1324a608783d1f52faa518886c29
if errorlevel 1 exit /b 1

echo All repositories cloned at pinned commits successfully.
exit /b 0

:clone_commit
set DIR=%1
set URL=%2
set COMMIT=%3

if exist "%DIR%\.git" (
    echo [%DIR%] already exists, ensuring commit %COMMIT%...
    pushd "%DIR%"
    git checkout -q %COMMIT%
    if errorlevel 1 (
        popd
        exit /b 1
    )
    popd
    exit /b 0
)

if exist "%DIR%" (
    rmdir /s /q "%DIR%"
)

echo Cloning [%DIR%] at %COMMIT%...
git clone -q "%URL%" "%DIR%"
if errorlevel 1 exit /b 1

pushd "%DIR%"
git checkout -q %COMMIT%
if errorlevel 1 (
    popd
    exit /b 1
)
popd
exit /b 0