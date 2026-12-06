set(DOTNET_SUPPORTED_MAJOR_VERSION 10)

# Validate arguments
if(NOT DEFINED OUTPUT_DIRECTORY OR "${OUTPUT_DIRECTORY}" STREQUAL "")
    message(FATAL_ERROR "OUTPUT_DIRECTORY must be provided")
endif()

# Discover installed runtimes
find_program(DOTNET_EXECUTABLE NAMES dotnet)

if(NOT DOTNET_EXECUTABLE)
    message(FATAL_ERROR "dotnet CLI not found")
endif()

execute_process(
    COMMAND "${DOTNET_EXECUTABLE}" --list-runtimes
    OUTPUT_VARIABLE DOTNET_RUNTIMES
    RESULT_VARIABLE DOTNET_RESULT
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

if(NOT "${DOTNET_RESULT}" STREQUAL "0")
    message(FATAL_ERROR "Failed to discover .NET runtimes")
endif()

string(REPLACE "\r" "" DOTNET_RUNTIMES "${DOTNET_RUNTIMES}")
string(REPLACE "\n" ";" DOTNET_RUNTIMES "${DOTNET_RUNTIMES}")

set(SELECTED_VERSION "")
set(SELECTED_RUNTIME "")

# Select the latest compatible runtime
foreach(RUNTIME IN LISTS DOTNET_RUNTIMES)
    if(RUNTIME MATCHES
        "^Microsoft\\.NETCore\\.App (${DOTNET_SUPPORTED_MAJOR_VERSION}\\.[0-9]+\\.[0-9]+) \\[(.+)\\]$")

        set(VERSION "${CMAKE_MATCH_1}")
        set(RUNTIME_PATH "${CMAKE_MATCH_2}/${VERSION}")

        if(EXISTS "${RUNTIME_PATH}/coreclr.dll"
            AND EXISTS "${RUNTIME_PATH}/clrjit.dll"
            AND EXISTS "${RUNTIME_PATH}/System.Private.CoreLib.dll")

            if("${SELECTED_VERSION}" STREQUAL ""
                OR "${VERSION}" VERSION_GREATER "${SELECTED_VERSION}")

                set(SELECTED_VERSION "${VERSION}")
                set(SELECTED_RUNTIME "${RUNTIME_PATH}")
            endif()
        endif()
    endif()
endforeach()

# Validate the selected runtime before modifying any files
if("${SELECTED_VERSION}" STREQUAL ""
    OR "${SELECTED_RUNTIME}" STREQUAL ""
    OR NOT IS_DIRECTORY "${SELECTED_RUNTIME}")

    message(FATAL_ERROR
        "No compatible .NET ${DOTNET_SUPPORTED_MAJOR_VERSION} runtime found")
endif()

# Prepare destination
set(DESTINATION "${OUTPUT_DIRECTORY}/Runtime/DotNet")
set(VERSION_FILE "${DESTINATION}/.runtime-version")

# Check whether the runtime is already prepared
if(EXISTS "${VERSION_FILE}"
    AND EXISTS "${DESTINATION}/coreclr.dll"
    AND EXISTS "${DESTINATION}/clrjit.dll"
    AND EXISTS "${DESTINATION}/System.Private.CoreLib.dll")

    file(READ "${VERSION_FILE}" CURRENT_VERSION)
    string(STRIP "${CURRENT_VERSION}" CURRENT_VERSION)

    if("${CURRENT_VERSION}" STREQUAL "${SELECTED_VERSION}")
        message(STATUS
            ".NET runtime ${SELECTED_VERSION} is already prepared")

        return()
    endif()
endif()

message(STATUS "Selected .NET runtime: ${SELECTED_VERSION}")
message(STATUS "Runtime source: ${SELECTED_RUNTIME}")
message(STATUS "Runtime destination: ${DESTINATION}")

# Replace the previous runtime
file(REMOVE_RECURSE "${DESTINATION}")
file(MAKE_DIRECTORY "${DESTINATION}")

file(COPY "${SELECTED_RUNTIME}/"
    DESTINATION "${DESTINATION}")

# Validate copied files
if(NOT EXISTS "${DESTINATION}/coreclr.dll"
    OR NOT EXISTS "${DESTINATION}/clrjit.dll"
    OR NOT EXISTS "${DESTINATION}/System.Private.CoreLib.dll")

    message(FATAL_ERROR "Failed to prepare app-local .NET runtime")
endif()

# Record the version only after successful preparation
file(WRITE "${VERSION_FILE}" "${SELECTED_VERSION}")

message(STATUS ".NET runtime copied successfully")