# Validate build configuration
if(NOT "${BUILD_CONFIGURATION}" STREQUAL "Debug"
    AND NOT "${BUILD_CONFIGURATION}" STREQUAL "Release")

    message(FATAL_ERROR
        "Unsupported distribution build configuration: ${BUILD_CONFIGURATION}")
endif()

# Validate required arguments
foreach(ARGUMENT IN ITEMS
    OUTPUT_DIRECTORY
    GAME_LAUNCHER_FILE
    CORE_FILE
    GLFW_FILE
    ASSIMP_FILE
    MANAGED_FRAMEWORK_FILE
    DOTNET_RUNTIME_DIRECTORY
)
    if(NOT DEFINED ${ARGUMENT}
        OR "${${ARGUMENT}}" STREQUAL "")

        message(FATAL_ERROR
            "${ARGUMENT} must be provided")
    endif()
endforeach()

# Validate required distribution files
set(DISTRIBUTION_FILES
    "${GAME_LAUNCHER_FILE}"
    "${CORE_FILE}"
    "${GLFW_FILE}"
    "${ASSIMP_FILE}"
    "${MANAGED_FRAMEWORK_FILE}"
)

foreach(DISTRIBUTION_FILE IN LISTS DISTRIBUTION_FILES)
    if(NOT EXISTS "${DISTRIBUTION_FILE}"
        OR IS_DIRECTORY "${DISTRIBUTION_FILE}")

        message(FATAL_ERROR
            "Required distribution file not found: ${DISTRIBUTION_FILE}")
    endif()
endforeach()

# Validate Visual C++ redistributable runtime
if("${BUILD_CONFIGURATION}" STREQUAL "Release")
    if(NOT MSVC_RUNTIME_FILES)
        message(FATAL_ERROR
            "Visual C++ redistributable runtime files were not found")
    endif()

    foreach(RUNTIME_FILE IN LISTS MSVC_RUNTIME_FILES)
        if(NOT EXISTS "${RUNTIME_FILE}"
            OR IS_DIRECTORY "${RUNTIME_FILE}")

            message(FATAL_ERROR
                "Visual C++ runtime file not found: ${RUNTIME_FILE}")
        endif()
    endforeach()
endif()

# Validate app-local .NET runtime
if(NOT IS_DIRECTORY "${DOTNET_RUNTIME_DIRECTORY}")
    message(FATAL_ERROR
        ".NET runtime directory not found: ${DOTNET_RUNTIME_DIRECTORY}")
endif()

set(REQUIRED_RUNTIME_FILES
    coreclr.dll
    clrjit.dll
    System.Private.CoreLib.dll
)

foreach(RUNTIME_FILE IN LISTS REQUIRED_RUNTIME_FILES)
    if(NOT EXISTS "${DOTNET_RUNTIME_DIRECTORY}/${RUNTIME_FILE}"
        OR IS_DIRECTORY "${DOTNET_RUNTIME_DIRECTORY}/${RUNTIME_FILE}")

        message(FATAL_ERROR
            "Required .NET runtime file not found: ${RUNTIME_FILE}")
    endif()
endforeach()

# Prepare template paths
set(TEMPLATE_DIRECTORY
    "${OUTPUT_DIRECTORY}/Templates/Windows-x64")

set(STAGING_DIRECTORY
    "${TEMPLATE_DIRECTORY}.tmp")

set(BACKUP_DIRECTORY
    "${TEMPLATE_DIRECTORY}.backup")

message(STATUS
    "Preparing Windows-x64 distribution template (${BUILD_CONFIGURATION})")

message(STATUS
    "Template destination: ${TEMPLATE_DIRECTORY}")

# Do not overwrite a backup from an interrupted publication
if(EXISTS "${BACKUP_DIRECTORY}")
    message(FATAL_ERROR
        "Previous template backup exists: ${BACKUP_DIRECTORY}. "
        "Resolve it before preparing a new template.")
endif()

# Prepare staging directory
file(REMOVE_RECURSE "${STAGING_DIRECTORY}")

file(MAKE_DIRECTORY
    "${STAGING_DIRECTORY}"
    "${STAGING_DIRECTORY}/Managed"
    "${STAGING_DIRECTORY}/Runtime/DotNet"
)

# Copy native distribution files
file(COPY
    "${GAME_LAUNCHER_FILE}"
    "${CORE_FILE}"
    "${GLFW_FILE}"
    "${ASSIMP_FILE}"
    DESTINATION "${STAGING_DIRECTORY}"
)

# Copy Visual C++ redistributable runtime
if("${BUILD_CONFIGURATION}" STREQUAL "Release")
    file(COPY
        ${MSVC_RUNTIME_FILES}
        DESTINATION "${STAGING_DIRECTORY}"
    )
endif()

# Copy managed engine framework
file(COPY
    "${MANAGED_FRAMEWORK_FILE}"
    DESTINATION "${STAGING_DIRECTORY}/Managed"
)

# Copy app-local .NET runtime
file(COPY
    "${DOTNET_RUNTIME_DIRECTORY}/"
    DESTINATION "${STAGING_DIRECTORY}/Runtime/DotNet"
)

# Validate staged native files
foreach(DISTRIBUTION_FILE IN ITEMS
    "${GAME_LAUNCHER_FILE}"
    "${CORE_FILE}"
    "${GLFW_FILE}"
    "${ASSIMP_FILE}"
)
    get_filename_component(
        FILE_NAME "${DISTRIBUTION_FILE}" NAME)

    if(NOT EXISTS "${STAGING_DIRECTORY}/${FILE_NAME}")
        message(FATAL_ERROR
            "Failed to stage distribution file: ${FILE_NAME}")
    endif()
endforeach()

# Validate staged Visual C++ redistributable runtime
if("${BUILD_CONFIGURATION}" STREQUAL "Release")
    foreach(RUNTIME_FILE IN LISTS MSVC_RUNTIME_FILES)
        get_filename_component(
            FILE_NAME "${RUNTIME_FILE}" NAME)

        if(NOT EXISTS "${STAGING_DIRECTORY}/${FILE_NAME}")
            message(FATAL_ERROR
                "Failed to stage Visual C++ runtime file: ${FILE_NAME}")
        endif()
    endforeach()

    foreach(RUNTIME_FILE IN ITEMS
        msvcp140.dll
        vcruntime140.dll
        vcruntime140_1.dll
    )
        if(NOT EXISTS "${STAGING_DIRECTORY}/${RUNTIME_FILE}")
            message(FATAL_ERROR
                "Required Visual C++ runtime file was not staged: ${RUNTIME_FILE}")
        endif()
    endforeach()

    message(STATUS
        "Visual C++ redistributable runtime staged successfully")
endif()

# Validate staged managed framework
if(NOT EXISTS "${STAGING_DIRECTORY}/Managed/DreamEngine.dll")
    message(FATAL_ERROR
        "Failed to stage DreamEngine managed framework")
endif()

# Validate staged .NET runtime
foreach(RUNTIME_FILE IN LISTS REQUIRED_RUNTIME_FILES)
    if(NOT EXISTS
        "${STAGING_DIRECTORY}/Runtime/DotNet/${RUNTIME_FILE}")

        message(FATAL_ERROR
            "Failed to stage .NET runtime file: ${RUNTIME_FILE}")
    endif()
endforeach()

# Preserve the previous template before publication
if(EXISTS "${TEMPLATE_DIRECTORY}")
    execute_process(
        COMMAND "${CMAKE_COMMAND}" -E rename
            "${TEMPLATE_DIRECTORY}"
            "${BACKUP_DIRECTORY}"

        RESULT_VARIABLE BACKUP_RESULT
    )

    if(NOT "${BACKUP_RESULT}" STREQUAL "0")
        message(FATAL_ERROR
            "Failed to preserve previous distribution template")
    endif()
endif()

# Publish the prepared template
execute_process(
    COMMAND "${CMAKE_COMMAND}" -E rename
        "${STAGING_DIRECTORY}"
        "${TEMPLATE_DIRECTORY}"

    RESULT_VARIABLE PUBLISH_RESULT
)

if(NOT "${PUBLISH_RESULT}" STREQUAL "0")
    # Attempt to restore the previous template
    if(EXISTS "${BACKUP_DIRECTORY}")
        execute_process(
            COMMAND "${CMAKE_COMMAND}" -E rename
                "${BACKUP_DIRECTORY}"
                "${TEMPLATE_DIRECTORY}"

            RESULT_VARIABLE RESTORE_RESULT
        )

        if(NOT "${RESTORE_RESULT}" STREQUAL "0")
            message(FATAL_ERROR
                "Template publication and restoration failed. "
                "Previous template preserved at: ${BACKUP_DIRECTORY}")
        endif()
    endif()

    message(FATAL_ERROR
        "Failed to publish distribution template")
endif()

# Remove previous template after successful publication
if(EXISTS "${BACKUP_DIRECTORY}")
    file(REMOVE_RECURSE "${BACKUP_DIRECTORY}")
endif()

message(STATUS
    "Windows-x64 distribution template (${BUILD_CONFIGURATION}) prepared successfully")