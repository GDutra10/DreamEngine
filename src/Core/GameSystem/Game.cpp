#include "Game.h"

#include "../Audio/Backends/MiniaudioBackend.h"
#include "../Loggers/Logger.h"
#include "../Systems/AudioSystem.h"

using namespace DreamEngine::Core::GameSystem;
using namespace DreamEngine::Core::Loggers;

Game::Game(const int width, const int height, const std::string& path, std::map<std::string, Scene*> scenes) : width(width), height(height), path(path), m_scenes(std::move(scenes))
{
    auto* audioBackend = new DreamEngine::Core::Audio::Backends::MiniaudioBackend();

    if (audioBackend->Initialize())
        AudioSystem::Instance().SetBackend(audioBackend);
}

bool Game::ChangeActiveScene()
{
    if (m_scenes.empty())
    {
        Logger::LogError<Game>("Cannot initialize game without registered scenes");

        return false;
    }

    if (!m_startupSceneId.empty())
        return ChangeActiveScene(m_startupSceneId);

    return ChangeActiveScene(m_scenes.begin()->first);
}

bool Game::ChangeActiveScene(const std::string& sceneName)
{
    if (const auto it = m_scenes.find(sceneName); it != m_scenes.end())
    {
        m_pendingScene = it->second;

        return true;
    }

    Logger::LogWarning<Game>("Scene '" + sceneName + "' not found");

    return false;
}

bool Game::SetStartupScene(const std::string& sceneId)
{
    if (!m_scenes.contains(sceneId))
    {
        Logger::LogWarning<Game>("Startup scene '" + sceneId + "' not found");

        return false;
    }

    m_startupSceneId = sceneId;

    return true;
}

void Game::ProcessPendingSceneChange()
{
    if (m_pendingScene == nullptr)
        return;

    Scene* nextScene = m_pendingScene;
    m_pendingScene = nullptr;

    if (m_activeScene != nullptr)
        m_activeScene->Unload();

    m_activeScene = nextScene;
    m_activeScene->Initialize();
}