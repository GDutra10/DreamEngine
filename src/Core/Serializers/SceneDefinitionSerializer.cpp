#include "SceneDefinitionSerializer.h"

#include <nlohmann/json.hpp>
#include <fstream>

#include "../GameSystem/Definitions/SceneDefinition.h"
#include "../GameSystem/Definitions/EntityDefinition.h"
#include "../../Core/GameSystem/Camera.h"
#include "EntityDefinitionSerializer.h"


using namespace DreamEngine::Core::Serializers;
using namespace DreamEngine::Core::GameSystem;
using namespace DreamEngine::Core::GameSystem::Definitions;
using namespace DreamEngine::Core::ECS::Components;
using json = nlohmann::json;

json SceneDefinitionSerializer::Serialize(SceneDefinition& sceneDefinition)
{
    json j;

    j["background"] = {
        sceneDefinition.backgroundColor.red,
        sceneDefinition.backgroundColor.green,
        sceneDefinition.backgroundColor.blue,
        sceneDefinition.backgroundColor.alpha
    };

    j["globalLight"]["transform"]["position"] = {
        sceneDefinition.globalLight.transform.position.x,
        sceneDefinition.globalLight.transform.position.y,
        sceneDefinition.globalLight.transform.position.z,
    };

    j["globalLight"]["transform"]["rotation"] = {
        sceneDefinition.globalLight.transform.rotation.x,
        sceneDefinition.globalLight.transform.rotation.y,
        sceneDefinition.globalLight.transform.rotation.z,
    };

    j["globalLight"]["transform"]["scale"] = {
        sceneDefinition.globalLight.transform.scale.x,
        sceneDefinition.globalLight.transform.scale.y,
        sceneDefinition.globalLight.transform.scale.z,
    };

    j["globalLight"]["directionalLight"]["influence"] = sceneDefinition.globalLight.directionalLight.influence;
    j["globalLight"]["directionalLight"]["color"] = {
        sceneDefinition.globalLight.directionalLight.color.red,
        sceneDefinition.globalLight.directionalLight.color.green,
        sceneDefinition.globalLight.directionalLight.color.blue,
        sceneDefinition.globalLight.directionalLight.color.alpha,
    };

    j["globalLight"]["directionalLight"]["specular"] = {
        sceneDefinition.globalLight.directionalLight.specular.x,
        sceneDefinition.globalLight.directionalLight.specular.y,
        sceneDefinition.globalLight.directionalLight.specular.z,
    };

    j["mainCameraEntityIdentifier"] = sceneDefinition.mainCameraEntityIdentifier;

    j["entities"] = json::array();

    for (auto entity : sceneDefinition.entities)
        j["entities"].push_back(EntityDefinitionSerializer::Serialize(entity));

    return j;
}

SceneDefinition SceneDefinitionSerializer::Deserialize(const json& jsonScene)
{
    SceneDefinition sceneDefinition{};

    const auto& background = jsonScene.at("background");

    background.at(0).get_to(sceneDefinition.backgroundColor.red);
    background.at(1).get_to(sceneDefinition.backgroundColor.green);
    background.at(2).get_to(sceneDefinition.backgroundColor.blue);
    background.at(3).get_to(sceneDefinition.backgroundColor.alpha);

    if (jsonScene.contains("mainCameraEntityIdentifier"))
    {
        jsonScene.at("mainCameraEntityIdentifier").get_to(sceneDefinition.mainCameraEntityIdentifier);
    }

    const auto& globalLight = jsonScene.at("globalLight");
    const auto& transform = globalLight.at("transform");
    const auto& directionalLight = globalLight.at("directionalLight");

    const auto& position = transform.at("position");
    const auto& rotation = transform.at("rotation");
    const auto& scale = transform.at("scale");

    position.at(0).get_to(sceneDefinition.globalLight.transform.position.x);
    position.at(1).get_to(sceneDefinition.globalLight.transform.position.y);
    position.at(2).get_to(sceneDefinition.globalLight.transform.position.z);

    rotation.at(0).get_to(sceneDefinition.globalLight.transform.rotation.x);
    rotation.at(1).get_to(sceneDefinition.globalLight.transform.rotation.y);
    rotation.at(2).get_to(sceneDefinition.globalLight.transform.rotation.z);

    scale.at(0).get_to(sceneDefinition.globalLight.transform.scale.x);
    scale.at(1).get_to(sceneDefinition.globalLight.transform.scale.y);
    scale.at(2).get_to(sceneDefinition.globalLight.transform.scale.z);

    directionalLight.at("influence").get_to(sceneDefinition.globalLight.directionalLight.influence);

    const auto& specular = directionalLight.at("specular");
    const auto& color = directionalLight.at("color");

    specular.at(0).get_to(sceneDefinition.globalLight.directionalLight.specular.x);
    specular.at(1).get_to(sceneDefinition.globalLight.directionalLight.specular.y);
    specular.at(2).get_to(sceneDefinition.globalLight.directionalLight.specular.z);

    color.at(0).get_to(sceneDefinition.globalLight.directionalLight.color.red);
    color.at(1).get_to(sceneDefinition.globalLight.directionalLight.color.green);
    color.at(2).get_to(sceneDefinition.globalLight.directionalLight.color.blue);
    color.at(3).get_to(sceneDefinition.globalLight.directionalLight.color.alpha);

    if (!jsonScene.contains("entities"))
        return sceneDefinition;

    const auto& entities = jsonScene.at("entities");

    if (!entities.is_array())
        throw json::type_error::create(302, "Scene entities must be an array", &entities);

    sceneDefinition.entities.reserve(entities.size());

    for (const auto& jsonEntity : entities)
        sceneDefinition.entities.push_back(EntityDefinitionSerializer::Deserialize(jsonEntity));

    return sceneDefinition;
}

SceneDefinition SceneDefinitionSerializer::Deserialize(std::ifstream& stream)
{
    json j;
    stream >> j;

    return Deserialize(j);
}
