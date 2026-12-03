@echo off
setlocal

REM Batch script to clone exact pinned commits into src/Vendors folder

call :clone_commit glfw            https://github.com              b35641f4a3c62aa86a0b3c983d163bc0fe36026d
call :clone_commit glm             https://github.com/g-truc/glm.git             33b4a621a697a305bc3a7610d290677b96beb181
call :clone_commit assimp          https://github.com          f2c6aa15edd84c72e9430b46eaf7d033f056addd
call :clone_commit json            https://github.com          1809b3d800fdd235b55791f923db521f8552f54b
call :clone_commit RmlUi           https://github.com/mikke89/RmlUi.git          121f1f66d2489c37e4629e88882b59f5fd21d313
call :clone_commit freetype        https://github.com/freetype/freetype.git      4553f1c396ddc76ab204491c394866346f3a7669
call :clone_commit miniaudio       https://github.com      9634bedb5b5a2ca38c1ee7108a9358a4e233f14d
call :clone_commit ImGuiFileDialog https://github.com c66089f509bbfbc0d8852d54106b1af88a104822
call :clone_commit ImGuizmo        https://github.com 6d588209f99b1324a608783d1f52faa518886c29

echo All repositories cloned at pinned commits successfully.
exit /b 0

:clone_commit
set DIR=%1
set URL=%2
set COMMIT=%3

if exist "%DIR%" (
    echo [%DIR%] already exists, skipping...
    exit /b 0
)

echo Cloning [%DIR%] at %COMMIT%...
mkdir "%DIR%"
pushd "%DIR%"
git init -q
git remote add origin "%URL%"
git fetch --depth 1 origin %COMMIT%
git checkout -q FETCH_HEAD
popd
exit /b 0
