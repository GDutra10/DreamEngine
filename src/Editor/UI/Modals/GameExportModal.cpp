#include "GameExportModal.h"

#include <algorithm>
#include <array>
#include <utility>
#include <exception>

#include "../../AssetManagement/EditorAssetRegistry.h"
#include "../../AssetManagement/ProjectAssetScanner.h"
#include "../../Controllers/ProjectController.h"
#include "../../Vendors/imgui/imgui.h"

using namespace DreamEngine::Editor::UI::Modals;
using namespace DreamEngine::Editor::AssetManagement;
using namespace DreamEngine::Core::IO::Packaging;

namespace
{

bool DrawStringInput(const char* label, std::string& value)
{
    std::array<char, 4096> buffer{};

    const auto length = std::min(value.size(), buffer.size() - 1);

    std::copy_n(value.data(), length, buffer.data());

    if (!ImGui::InputText(label, buffer.data(), buffer.size()))
        return false;

    value = buffer.data();

    return true;
}

}  // namespace

GameExportModal::GameExportModal(std::string title, EditorContext& editorContext, Controllers::ProjectController& projectController)
    : BaseModal(std::move(title), editorContext), m_projectController(projectController)
{
    minWidth = 650.0f;
    maxWidth = 650.0f;

    minHeight = 0.0f;
    maxHeight = 800.0f;
}

void GameExportModal::Open()
{
    const auto& projectConfiguration = m_editorContext.GetProjectConfiguration();

    if (!projectConfiguration.isLoaded)
        return;

    InitializeConfiguration();

    DiscoverAvailableScenes();

    m_exportResult = {};
    m_hasExportResult = false;

    BaseModal::Open();
}

void GameExportModal::DrawContent()
{
    DrawGameConfiguration();

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    DrawWindowConfiguration();

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    DrawRenderingConfiguration();

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    DrawDistributionConfiguration();

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    if (m_hasExportResult)
    {
        DrawExportResult();

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
    }

    DrawActions();
}

void GameExportModal::InitializeConfiguration()
{
    const auto& projectConfiguration = m_editorContext.GetProjectConfiguration();

    const auto projectPath = std::filesystem::path(projectConfiguration.projectPath);

    const auto projectFile = projectPath / projectConfiguration.projectName;

    // Preserve configuration while working on the same project.
    if (m_configuredProjectPath == projectFile)
        return;

    m_configuration = {};

    const auto gameName = std::filesystem::path(projectConfiguration.projectName).stem().string();

    auto& gameConfiguration = m_configuration.gameConfiguration;

    gameConfiguration.name = gameName;
    gameConfiguration.version = "1.0.0";
    gameConfiguration.startupSceneId.clear();

    auto& options = gameConfiguration.applicationOptions;

    options.renderType = Core::RenderType::openGL;

    auto& window = options.windowConfiguration;

    window.title = gameName;
    window.width = 1280;
    window.height = 720;
    window.mode = Core::WindowMode::Windowed;

    m_configuration.outputDirectory = projectPath / "Build";

    m_configuredProjectPath = projectFile;
}

void GameExportModal::DiscoverAvailableScenes()
{
    m_availableScenes.clear();
    m_sceneDiscoveryError.clear();

    auto& startupSceneId = m_configuration.gameConfiguration.startupSceneId;

    try
    {
        const auto& projectConfiguration = m_editorContext.GetProjectConfiguration();

        EditorAssetRegistry registry;
        ProjectAssetScanner scanner;

        if (!scanner.Scan(projectConfiguration, registry))
        {
            m_sceneDiscoveryError = scanner.GetLastError();

            if (m_sceneDiscoveryError.empty())
                m_sceneDiscoveryError = "Could not discover project assets";

            startupSceneId.clear();

            return;
        }

        const auto scenes = registry.GetAssets(AssetType::Scene);

        m_availableScenes.reserve(scenes.size());

        for (const auto& scene : scenes)
        {
            m_availableScenes.push_back(scene.resourceId);
        }

        std::sort(m_availableScenes.begin(), m_availableScenes.end());

        const auto selectedScene = std::find(m_availableScenes.begin(), m_availableScenes.end(), startupSceneId);

        // Clear the selection if the scene was deleted or renamed.
        if (selectedScene == m_availableScenes.end())
        {
            startupSceneId.clear();
        }
    }
    catch (const std::exception& exception)
    {
        m_availableScenes.clear();
        startupSceneId.clear();

        m_sceneDiscoveryError = exception.what();
    }
}

bool GameExportModal::CanExport() const
{
    const auto& game = m_configuration.gameConfiguration;

    const auto& window = game.applicationOptions.windowConfiguration;

    const bool hasValidStartupScene = !game.startupSceneId.empty() && std::find(m_availableScenes.begin(), m_availableScenes.end(), game.startupSceneId) != m_availableScenes.end();

    return m_editorContext.GetProjectConfiguration().isLoaded && m_sceneDiscoveryError.empty() && !game.name.empty() && !game.version.empty() && hasValidStartupScene &&
           !window.title.empty() && window.width > 0 && window.height > 0 && !m_configuration.outputDirectory.empty();
}

void GameExportModal::DrawGameConfiguration()
{
    auto& game = m_configuration.gameConfiguration;

    ImGui::TextUnformatted("Game Configuration");

    ImGui::Spacing();

    DrawStringInput("Game Name", game.name);

    DrawStringInput("Version", game.version);

    const auto preview = game.startupSceneId.empty() ? std::string("Select a startup scene") : std::filesystem::path(game.startupSceneId).filename().string();

    ImGui::BeginDisabled(m_availableScenes.empty());

    if (ImGui::BeginCombo("Startup Scene", preview.c_str()))
    {
        for (const auto& sceneId : m_availableScenes)
        {
            const auto sceneName = std::filesystem::path(sceneId).filename().string();

            const bool isSelected = game.startupSceneId == sceneId;

            ImGui::PushID(sceneId.c_str());

            if (ImGui::Selectable(sceneName.c_str(), isSelected))
            {
                game.startupSceneId = sceneId;
            }

            if (ImGui::IsItemHovered())
            {
                ImGui::SetTooltip("%s", sceneId.c_str());
            }

            if (isSelected)
            {
                ImGui::SetItemDefaultFocus();
            }

            ImGui::PopID();
        }

        ImGui::EndCombo();
    }

    ImGui::EndDisabled();

    if (!m_sceneDiscoveryError.empty())
    {
        ImGui::TextColored(ImVec4(0.9f, 0.3f, 0.3f, 1.0f), "Scene discovery failed");

        ImGui::TextWrapped("%s", m_sceneDiscoveryError.c_str());
    }
    else if (m_availableScenes.empty())
    {
        ImGui::TextDisabled("No scenes available in the current project.");
    }
}

void GameExportModal::DrawWindowConfiguration()
{
    auto& window = m_configuration.gameConfiguration.applicationOptions.windowConfiguration;

    ImGui::TextUnformatted("Window Configuration");

    ImGui::Spacing();

    DrawStringInput("Window Title", window.title);

    ImGui::InputInt("Width", &window.width);

    ImGui::InputInt("Height", &window.height);

    const char* windowModes[] = {"Windowed", "Borderless", "Fullscreen"};

    int selectedMode = static_cast<int>(window.mode);

    if (ImGui::Combo("Window Mode", &selectedMode, windowModes, IM_ARRAYSIZE(windowModes)))
    {
        window.mode = static_cast<Core::WindowMode>(selectedMode);
    }
}

void GameExportModal::DrawRenderingConfiguration()
{
    ImGui::TextUnformatted("Rendering Configuration");

    ImGui::Spacing();

    ImGui::TextUnformatted("Graphics API");

    ImGui::SameLine(160.0f);

    ImGui::TextDisabled("OpenGL");
}

void GameExportModal::DrawDistributionConfiguration()
{
    ImGui::TextUnformatted("Distribution Configuration");

    ImGui::Spacing();

    ImGui::TextUnformatted("Platform");

    ImGui::SameLine(160.0f);

    ImGui::TextDisabled("Windows x64");

    ImGui::TextUnformatted("Configuration");

    ImGui::SameLine(160.0f);

    ImGui::TextDisabled("Release");

    auto outputDirectory = m_configuration.outputDirectory.string();

    if (DrawStringInput("Output Directory", outputDirectory))
    {
        m_configuration.outputDirectory = std::filesystem::path(outputDirectory);
    }

    ImGui::Spacing();

    ImGui::TextDisabled("Export destination:");

    const auto finalDirectory = m_configuration.outputDirectory / m_configuration.gameConfiguration.name;

    ImGui::TextWrapped("%s", finalDirectory.string().c_str());
}

void GameExportModal::DrawExportResult()
{
    if (m_exportResult.isOk)
    {
        ImGui::TextColored(ImVec4(0.3f, 0.8f, 0.3f, 1.0f), "Game exported successfully");

        ImGui::Spacing();

        ImGui::Text("Elapsed time: %.3f seconds", m_exportResult.elapsedSeconds);

        ImGui::TextUnformatted("Output directory:");

        ImGui::TextWrapped("%s", m_exportResult.outputDirectory.string().c_str());

        ImGui::TextUnformatted("Executable:");

        ImGui::TextWrapped("%s", m_exportResult.executablePath.string().c_str());
    }
    else
    {
        ImGui::TextColored(ImVec4(0.9f, 0.3f, 0.3f, 1.0f), "Game export failed");

        ImGui::Spacing();

        ImGui::TextWrapped("%s", m_exportResult.errorMessage.c_str());
    }
}

void GameExportModal::DrawActions()
{
    constexpr float buttonWidth = 120.0f;
    constexpr float buttonHeight = 30.0f;

    const float spacing = ImGui::GetStyle().ItemSpacing.x;

    const float totalWidth = buttonWidth * 2.0f + spacing;

    const float availableWidth = ImGui::GetContentRegionAvail().x;

    if (availableWidth > totalWidth)
    {
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + availableWidth - totalWidth);
    }

    if (ImGui::Button("Close", ImVec2(buttonWidth, buttonHeight)))
    {
        Close();
        return;
    }

    ImGui::SameLine();

    ImGui::BeginDisabled(!CanExport());

    if (ImGui::Button("Export Game", ImVec2(buttonWidth, buttonHeight)))
    {
        ExportGame();
    }

    ImGui::EndDisabled();
}

void GameExportModal::ExportGame()
{
    m_exportResult = m_projectController.ExportGame(m_configuration);

    m_hasExportResult = true;
}