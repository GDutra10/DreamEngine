@echo off
setlocal

set BASE=https://github.com

REM --- glfw ---
if not exist "glfw\.git" (
    if exist "glfw" rmdir /s /q "glfw"
    echo Cloning [glfw]...
    git clone -q %BASE%/glfw/glfw.git glfw || exit /b 1
)
git -C glfw checkout -q b35641f4a3c62aa86a0b3c983d163bc0fe36026d || exit /b 1

REM --- glm ---
if not exist "glm\.git" (
    if exist "glm" rmdir /s /q "glm"
    echo Cloning [glm]...
    git clone -q %BASE%/g-truc/glm.git glm || exit /b 1
)
git -C glm checkout -q 33b4a621a697a305bc3a7610d290677b96beb181 || exit /b 1

REM --- assimp ---
if not exist "assimp\.git" (
    if exist "assimp" rmdir /s /q "assimp"
    echo Cloning [assimp]...
    git clone -q %BASE%/assimp/assimp.git assimp || exit /b 1
)
git -C assimp checkout -q f2c6aa15edd84c72e9430b46eaf7d033f056addd || exit /b 1

REM --- json ---
if not exist "json\.git" (
    if exist "json" rmdir /s /q "json"
    echo Cloning [json]...
    git clone -q %BASE%/nlohmann/json.git json || exit /b 1
)
git -C json checkout -q 1809b3d800fdd235b55791f923db521f8552f54b || exit /b 1

REM --- RmlUi ---
if not exist "RmlUi\.git" (
    if exist "RmlUi" rmdir /s /q "RmlUi"
    echo Cloning [RmlUi]...
    git clone -q %BASE%/mikke89/RmlUi.git RmlUi || exit /b 1
)
git -C RmlUi checkout -q 121f1f66d2489c37e4629e88882b59f5fd21d313 || exit /b 1

REM --- freetype ---
if not exist "freetype\.git" (
    if exist "freetype" rmdir /s /q "freetype"
    echo Cloning [freetype]...
    git clone -q %BASE%/freetype/freetype.git freetype || exit /b 1
)
git -C freetype checkout -q 4553f1c396ddc76ab204491c394866346f3a7669 || exit /b 1

REM --- miniaudio ---
if not exist "miniaudio\.git" (
    if exist "miniaudio" rmdir /s /q "miniaudio"
    echo Cloning [miniaudio]...
    git clone -q %BASE%/mackron/miniaudio.git miniaudio || exit /b 1
)
git -C miniaudio checkout -q 9634bedb5b5a2ca38c1ee7108a9358a4e233f14d || exit /b 1

REM --- ImGuiFileDialog ---
if not exist "ImGuiFileDialog\.git" (
    if exist "ImGuiFileDialog" rmdir /s /q "ImGuiFileDialog"
    echo Cloning [ImGuiFileDialog]...
    git clone -q %BASE%/aiekick/ImGuiFileDialog.git ImGuiFileDialog || exit /b 1
)
git -C ImGuiFileDialog checkout -q c66089f509bbfbc0d8852d54106b1af88a104822 || exit /b 1

REM --- ImGuizmo ---
if not exist "ImGuizmo\.git" (
    if exist "ImGuizmo" rmdir /s /q "ImGuizmo"
    echo Cloning [ImGuizmo]...
    git clone -q %BASE%/CedricGuillemet/ImGuizmo.git ImGuizmo || exit /b 1
)
git -C ImGuizmo checkout -q 6d588209f99b1324a608783d1f52faa518886c29 || exit /b 1

echo All repositories cloned at pinned commits successfully.
exit /b 0
