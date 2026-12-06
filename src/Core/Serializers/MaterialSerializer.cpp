#include "MaterialSerializer.h"

#include <sstream>
#include <cmath>
#include <stdexcept>
#include <utility>

#include "Vec3Serializer.h"
#include "../../Core/Resources/ResourceManager.h"
#include "../../Core/Loggers/Logger.h"

using namespace DreamEngine::Core::Serializers;
using namespace DreamEngine::Core::Loggers;

std::string MaterialSerializer::Serialize(const Material& material)
{
    std::ostringstream stringBuilder;

    stringBuilder << "Name: " << material.name << std::endl
         << "   ResourceId: " << material.resourceId << std::endl
         << "   Shader: " << material.shader->resourceId << std::endl
         << "   Ambient: " << Vec3Serializer::Serialize(material.ambient) << std::endl
         << "   Diffuse: " << Vec3Serializer::Serialize(material.diffuse) << std::endl
         << "   Specular: " << Vec3Serializer::Serialize(material.specular) << std::endl
         << "   Shininess: " << material.shininess << std::endl;

    return stringBuilder.str();
}

Material* MaterialSerializer::Deserialize(std::ifstream& stream)
{
    if (!stream.is_open())
    {
        Logger::LogError<MaterialSerializer>("Could not open file");

        return nullptr;
    }

    std::string line;
    Material* material = new Material();

    while (std::getline(stream, line))
    {
        if (line.find("Name: ") != std::string::npos)
        {
            material->name = line.substr(6);
        }
        else if (line.find("ResourceId: ") != std::string::npos)
        {
            material->resourceId = line.substr(15);
        }
        else if (line.find("Shader: ") != std::string::npos)
        {
            material->shader = ResourceManager::Instance().GetShader(line.substr(11));
        }
        else if (line.find("Ambient: ") != std::string::npos)
        {
            material->ambient = Vec3Serializer::Deserialize(line.substr(12));
        }
        else if (line.find("Diffuse: ") != std::string::npos)
        {
            material->diffuse = Vec3Serializer::Deserialize(line.substr(12));
        }
        else if (line.find("Specular: ") != std::string::npos)
        {
            material->specular = Vec3Serializer::Deserialize(line.substr(13));
        }
        else if (line.find("Shininess: ") != std::string::npos)
        {
            material->shininess = std::stof(line.substr(14));
        }
    }

    return material;
}

bool MaterialSerializer::DeserializeDefinition(std::istream& stream, MaterialDefinition& definition)
{
    if (!stream.good())
        return false;

    MaterialDefinition result;

    bool hasName = false;
    bool hasResourceId = false;
    bool hasShader = false;
    bool hasAmbient = false;
    bool hasDiffuse = false;
    bool hasSpecular = false;
    bool hasShininess = false;

    std::string line;

    try
    {
        while (std::getline(stream, line))
        {
            const auto start = line.find_first_not_of(" \t\r");

            if (start == std::string::npos)
                continue;

            line.erase(0, start);

            if (!line.empty() && line.back() == '\r')
                line.pop_back();

            const auto separator = line.find(':');

            if (separator == std::string::npos)
                continue;

            const std::string key = line.substr(0, separator);

            std::string value = line.substr(separator + 1);

            const auto valueStart = value.find_first_not_of(" \t");

            if (valueStart == std::string::npos)
                value.clear();
            else
                value.erase(0, valueStart);

            if (key == "Name")
            {
                if (hasName)
                    return false;

                result.name = value;
                hasName = true;
            }
            else if (key == "ResourceId")
            {
                if (hasResourceId)
                    return false;

                result.resourceId = value;
                hasResourceId = true;
            }
            else if (key == "Shader")
            {
                if (hasShader)
                    return false;

                result.shaderId = value;
                hasShader = true;
            }
            else if (key == "Ambient")
            {
                if (hasAmbient)
                    return false;

                result.ambient = Vec3Serializer::Deserialize(value);

                hasAmbient = true;
            }
            else if (key == "Diffuse")
            {
                if (hasDiffuse)
                    return false;

                result.diffuse = Vec3Serializer::Deserialize(value);

                hasDiffuse = true;
            }
            else if (key == "Specular")
            {
                if (hasSpecular)
                    return false;

                result.specular = Vec3Serializer::Deserialize(value);

                hasSpecular = true;
            }
            else if (key == "Shininess")
            {
                if (hasShininess)
                    return false;

                std::size_t consumed = 0;

                result.shininess = std::stof(value, &consumed);

                if (value.find_first_not_of(" \t", consumed) != std::string::npos)
                {
                    return false;
                }

                hasShininess = true;
            }
        }
    }
    catch (const std::invalid_argument&)
    {
        return false;
    }
    catch (const std::out_of_range&)
    {
        return false;
    }

    if (stream.bad() || (stream.fail() && !stream.eof()))
        return false;

    if (!hasName || !hasResourceId || !hasShader || !hasAmbient || !hasDiffuse || !hasSpecular || !hasShininess)
    {
        return false;
    }

    if (result.resourceId.empty() || result.shaderId.empty())
    {
        return false;
    }

    const auto isFinite = [](const glm::vec3& value)
    {
        return std::isfinite(value.x) && std::isfinite(value.y) && std::isfinite(value.z);
    };

    if (!isFinite(result.ambient) || !isFinite(result.diffuse) || !isFinite(result.specular) || !std::isfinite(result.shininess))
    {
        return false;
    }

    definition = std::move(result);

    return true;
}
