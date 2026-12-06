add_executable(GameLauncher
    "main.cpp"
    
    "BootstrapScene.h"
    "BootstrapScene.cpp"  
    
    "LauncherExports.cpp")

add_dependencies(GameLauncher 
    CSharpCore
    PrepareDotNetRuntime)

target_link_libraries(GameLauncher
    PRIVATE
        Core
        glfw
        glad
)
