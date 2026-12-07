#ifndef CORE_RESOURCES_RESOURCE_MANAGER_H_
#define CORE_RESOURCES_RESOURCE_MANAGER_H_

#include <map>
#include <string>

#include "../AssetManagement/IAssetLoader.h"
#include "../Audio/AudioClip.h"
#include "../GameSystem/Prefab.h"
#include "../Render/Material.h"
#include "../Render/Mesh.h"
#include "../Render/Texture.h"
#include "../Scripting/Script.h"
#include "../UI/UiContent.h"
#include "CoreExport.h"
#include "Font.h"

namespace DreamEngine::Core::Resources
{

using namespace DreamEngine::Core::AssetManagement;
using namespace DreamEngine::Core::IO::Packaging;
using namespace DreamEngine::Core::Audio;
using namespace DreamEngine::Core::Render;
using namespace DreamEngine::Core::Scripting;
using namespace DreamEngine::Core::UI;
using namespace DreamEngine::Core::GameSystem;

class CORE_API ResourceManager
{
   public:
    ResourceManager() = default;

    static ResourceManager& Instance();

    void SetAssetLoader(IAssetLoader* assetLoader);

    void AddShader(Shader* shader);
    void AddShader(const std::string& resourceId, Shader* shader);
    void AddMaterial(Material* material);
    void AddMaterial(const std::string& resourceId, Material* material);
    void AddTexture(Texture* texture);
    void AddTexture(const std::string& resourceId, Texture* texture);
    void AddMesh(Mesh* mesh);
    void AddMesh(const std::string& resourceId, Mesh* mesh);
    void AddScript(Script* script);
    void AddScript(const std::string& resourceId, Script* script);
    void AddUiContent(UiContent* uiContent);
    void AddUiContent(const std::string& resourceId, UiContent* uiContent);
    void AddFont(Font* font);
    void AddFont(const std::string& resourceId, Font* font);
    void AddPrefab(Prefab* prefab);
    void AddPrefab(const std::string& resourceId, Prefab* prefab);
    void AddAudio(AudioClip* audio);
    void AddAudio(const std::string& resourceId, AudioClip* audio);

    void Clear();

    void RemoveMaterial(const Material* material);
    void RemoveScript(const Script* script);
    void RemoveUiContent(const UiContent* uiContent);
    void RemovePrefab(const Prefab* prefab);
    void RemoveAudio(const AudioClip* audio);

    Shader* GetShader(const std::string& resourceId);
    Material* GetMaterial(const std::string& resourceId);
    Texture* GetTexture(const std::string& resourceId);
    Mesh* GetMesh(const std::string& resourceId);
    Script* GetScript(const std::string& resourceId);
    Script* GetScript(const std::string& className, const std::string& assemblyName);
    UiContent* GetUiContent(const std::string& resourceId);
    Font* GetFont(const std::string& resourceId);
    Prefab* GetPrefab(const std::string& resourceId);
    AudioClip* GetAudio(const std::string& resourceId);

    std::map<std::string, Shader*>& GetShaders();
    std::map<std::string, Material*>& GetMaterials();
    std::map<std::string, Texture*>& GetTextures();
    std::map<std::string, Mesh*>& GetMeshes();
    std::map<std::string, Script*>& GetScripts();
    std::map<std::string, UiContent*>& GetUiContents();
    std::map<std::string, Font*>& GetFonts();
    std::map<std::string, Prefab*>& GetPrefabs();
    std::map<std::string, AudioClip*>& GetAudios();

   protected:
    std::map<std::string, Shader*> m_shaders;
    std::map<std::string, Material*> m_materials;
    std::map<std::string, Texture*> m_textures;
    std::map<std::string, Mesh*> m_meshes;
    std::map<std::string, Script*> m_scripts;
    std::map<std::string, UiContent*> m_uiContents;
    std::map<std::string, Font*> m_fonts;
    std::map<std::string, Prefab*> m_prefabs;
    std::map<std::string, AudioClip*> m_audios;

   private:
    IAssetLoader* m_assetLoader = nullptr;

    template <typename T>
    T* GetOrLoadResource(const std::string& resourceId, AssetType type, const std::map<std::string, T*>& resources);
};

}  // namespace DreamEngine::Core::Resources
#endif