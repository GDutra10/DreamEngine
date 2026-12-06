set(CSPROJ_FILE
    "${CMAKE_CURRENT_SOURCE_DIR}/DreamEngine/DreamEngine.csproj"
)

find_program(DOTNET_PATH NAMES dotnet)

if(NOT DOTNET_PATH)
    message(FATAL_ERROR
        "dotnet CLI not found. Please install the .NET SDK."
    )
endif()

message(STATUS "CSharpCore project: ${CSPROJ_FILE}")
message(STATUS "dotnet executable: ${DOTNET_PATH}")

add_custom_target(CSharpCore
    COMMAND "${DOTNET_PATH}" build
        "${CSPROJ_FILE}"
        --configuration $<CONFIG>
        --verbosity minimal
        --output "${CMAKE_BINARY_DIR}/bin/Managed"

    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/DreamEngine"

    BYPRODUCTS
        "${CMAKE_BINARY_DIR}/bin/Managed/DreamEngine.dll"

    COMMENT "Building DreamEngine managed framework"

    VERBATIM
    USES_TERMINAL
)

add_custom_target(PrepareDotNetRuntime
    COMMAND "${CMAKE_COMMAND}"
        "-DOUTPUT_DIRECTORY=${CMAKE_BINARY_DIR}/bin"
        -P "${CMAKE_SOURCE_DIR}/scripts/CopyDotNetRuntime.cmake"

    COMMENT "Preparing app-local .NET runtime"

    VERBATIM
    USES_TERMINAL
)