#ifndef EDITOR_SHIPMENT_GAME_EXPORTER_H_
#define EDITOR_SHIPMENT_GAME_EXPORTER_H_

#include <filesystem>
#include <string>

#include "../Models/GameExportConfiguration.h"
#include "../Models/ProjectConfiguration.h"
#include "GameExportResult.h"

namespace DreamEngine::Editor::Shipment
{

class GameExporter final
{
   public:
    GameExporter(const std::filesystem::path& distributionTemplateDirectory, const std::filesystem::path& defaultAssetsDirectory);

    GameExportResult Export(const Models::ProjectConfiguration& projectConfiguration, const Models::GameExportConfiguration& exportConfiguration) const;

   private:
    struct ExportPaths
    {
        std::filesystem::path outputDirectory;
        std::filesystem::path finalDirectory;
        std::filesystem::path stagingDirectory;
        std::filesystem::path compilationDirectory;
        std::filesystem::path distributionDirectory;
        std::filesystem::path backupDirectory;
    };

    std::filesystem::path m_distributionTemplateDirectory;
    std::filesystem::path m_defaultAssetsDirectory;

    // Validation
    static bool ValidateExportConfiguration(const Models::GameExportConfiguration& configuration, std::string& errorMessage);

    static bool ValidateProjectConfiguration(const Models::ProjectConfiguration& configuration, std::filesystem::path& projectFile, std::string& errorMessage);

    bool ValidateDistributionTemplate(std::string& errorMessage) const;

    static bool ValidateGameplayProject(const std::filesystem::path& projectFile, std::string& errorMessage);

    // Workspace
    static ExportPaths ResolveExportPaths(const Models::GameExportConfiguration& configuration);

    bool ValidateExportPaths(const Models::ProjectConfiguration& configuration, const ExportPaths& paths, std::string& errorMessage) const;

    static bool PrepareWorkspace(const ExportPaths& paths, bool& ownsWorkspace, std::string& errorMessage);

    static void CleanupWorkspace(const ExportPaths& paths) noexcept;

    // Distribution assembly
    bool CopyDistributionTemplate(const ExportPaths& paths, std::string& errorMessage) const;

    static bool CopyGameplayAssembly(const ExportPaths& paths, const std::filesystem::path& assemblyPath, std::string& errorMessage);

    static bool RenameLauncher(const ExportPaths& paths, const std::string& gameName, std::string& errorMessage);

    // Distribution validation
    bool ValidateDistribution(const ExportPaths& paths, const Core::GameSystem::GameConfiguration& gameConfiguration, std::string& errorMessage) const;

    // Distribution ownership
    static bool ValidateDistributionOwnership(const std::filesystem::path& distributionDirectory, std::string& errorMessage);

    static bool CreateDistributionMarker(const std::filesystem::path& distributionDirectory, std::string& errorMessage);

    // Publication
    static bool PublishDistribution(const ExportPaths& paths, std::string& errorMessage);

    // Helpers
    static bool IsValidGameName(const std::string& name);

    static bool IsValidFile(const std::filesystem::path& filePath);

    static bool IsSameOrChildPath(const std::filesystem::path& parent, const std::filesystem::path& candidate);
};

}  // namespace DreamEngine::Editor::Shipment

#endif