add_executable(GameLauncher
    "main.cpp"
    
    "LauncherExports.cpp"
    "RuntimeScene.h"
    "RuntimeScene.cpp")

    if(WIN32 AND MSVC)
    set_target_properties(GameLauncher PROPERTIES
        WIN32_EXECUTABLE "$<CONFIG:Release>"
    )

    target_link_options(GameLauncher PRIVATE
        "$<$<CONFIG:Release>:/ENTRY:mainCRTStartup>"
    )
endif()

add_dependencies(GameLauncher 
    CSharpCore
    PrepareDotNetRuntime)

target_link_libraries(GameLauncher
    PRIVATE
        Core
        glfw
        glad
)
