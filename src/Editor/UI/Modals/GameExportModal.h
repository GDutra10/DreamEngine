#ifndef EDITOR_UI_MODALS_GAME_EXPORT_MODAL_H_
#define EDITOR_UI_MODALS_GAME_EXPORT_MODAL_H_

#include <filesystem>
#include <string>
#include <vector>

#include "../../Models/GameExportConfiguration.h"
#include "../../Shipment/GameExportResult.h"
#include "BaseModal.h"

namespace DreamEngine::Editor::Controllers
{
class ProjectController;
}

namespace DreamEngine::Editor::UI::Modals
{

class GameExportModal final : public BaseModal
{
   public:
    GameExportModal(std::string title, EditorContext& editorContext, Controllers::ProjectController& projectController);

    void Open();

   protected:
    void DrawContent() override;

   private:
    Controllers::ProjectController& m_projectController;

    Models::GameExportConfiguration m_configuration;
    Shipment::GameExportResult m_exportResult;

    std::filesystem::path m_configuredProjectPath;

    std::vector<std::string> m_availableScenes;
    std::string m_sceneDiscoveryError;

    bool m_hasExportResult = false;

    // Configuration
    void InitializeConfiguration();

    void DiscoverAvailableScenes();

    bool CanExport() const;

    // UI
    void DrawGameConfiguration();

    void DrawWindowConfiguration();

    void DrawRenderingConfiguration();

    void DrawDistributionConfiguration();

    void DrawExportResult();

    void DrawActions();

    // Actions
    void ExportGame();
};

}  // namespace DreamEngine::Editor::UI::Modals

#endif