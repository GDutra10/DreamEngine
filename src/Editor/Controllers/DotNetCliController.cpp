#include "DotNetCliController.h"

#include "../EditorDefine.h"

using namespace DreamEngine::Editor::Controllers;

int DotNetCliController::Build(const std::string& projectPath, const std::string& solutionName)
{
    const auto solutionFile = std::filesystem::path(projectPath) / solutionName;

    const std::string command = "dotnet build \"" + solutionFile.string() +
                                "\""
                                " --configuration Debug";

    return std::system(command.c_str());
}

int DotNetCliController::BuildForShipment(const std::filesystem::path& projectFile, const std::filesystem::path& outputDirectory, const std::filesystem::path& frameworkPath)
{
    const std::string command = "dotnet build \"" + projectFile.string() +
                                "\""
                                " --configuration Release"
                                " --output \"" +
                                outputDirectory.string() +
                                "\""
                                " \"-p:" EDITOR_DOTNET_FRAMEWORK_PATH_PROPERTY "=" +
                                frameworkPath.string() + "\"";

    return std::system(command.c_str());
}

int DotNetCliController::NewClassLib(const std::string& projectPath, const std::string& projectName)
{
    const std::string command =
        "dotnet new classlib"
        " --framework " EDITOR_DOTNET_TARGET_FRAMEWORK
        " --name \"" +
        projectName +
        "\""
        " --output \"" +
        projectPath + "\"";

    return std::system(command.c_str());
}

int DotNetCliController::NewSolution(const std::string& solutionPath, const std::string& solutionName)
{
    const std::string command =
        "dotnet new sln"
        " --format sln"
        " --name \"" +
        solutionName +
        "\""
        " --output \"" +
        solutionPath + "\"";

    return std::system(command.c_str());
}

int DotNetCliController::AddProjectToSolution(const std::string& solutionPath, const std::string& solutionName, const std::string& projectName)
{
    const auto directory = std::filesystem::path(solutionPath);
    const auto solutionFile = directory / (solutionName + ".sln");
    const auto projectFile = directory / (projectName + ".csproj");
    const std::string command = "dotnet sln \"" + solutionFile.string() +
                                "\""
                                " add \"" +
                                projectFile.string() + "\"";

    return std::system(command.c_str());
}
