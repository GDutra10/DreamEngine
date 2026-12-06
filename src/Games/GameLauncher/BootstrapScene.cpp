#include "BootstrapScene.h"

using namespace DreamEngine::Games::GameLauncher;

BootstrapScene::BootstrapScene(const std::string& name) : Scene(name) {}

void BootstrapScene::Initialize()
{
    Scene::Initialize();

    m_mustRunManagedScripts = false;
}