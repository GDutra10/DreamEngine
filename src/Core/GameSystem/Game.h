#ifndef CORE_GAME_SYSTEM_GAME_H_
#define CORE_GAME_SYSTEM_GAME_H_

#include <string>
#include <map>
#include "Scene.h"

namespace DreamEngine::Core::GameSystem
{

class CORE_API Game
{
   public:
    int width;
    int height;
    std::string path;
    bool hasScriptEngine = true;
    Game(const int width, const int height, const std::string& path, std::map<std::string, Scene*> scenes);
    Scene* GetActiveScene() { return m_activeScene; }
    bool ChangeActiveScene();
    bool ChangeActiveScene(const std::string& sceneName);
    bool SetStartupScene(const std::string& sceneId);

   private:
    Scene* m_activeScene = nullptr;
    std::string m_startupSceneId;
    std::map<std::string, Scene*> m_scenes;
};
}  // namespace DreamEngine::Core::GameSystem
#endif