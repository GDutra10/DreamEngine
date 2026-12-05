#include "AudioClipSerializer.h"

#include <fstream>
#include <nlohmann/json.hpp>
#include <utility>

#ifndef AUDIO_PROPERTY_RESOURCE_ID
#define AUDIO_PROPERTY_RESOURCE_ID "resourceId"
#endif

#ifndef AUDIO_PROPERTY_NAME
#define AUDIO_PROPERTY_NAME "name"
#endif

#ifndef AUDIO_PROPERTY_FILE_PATH
#define AUDIO_PROPERTY_FILE_PATH "filePath"
#endif

using namespace DreamEngine::Core::Serializers;
using namespace DreamEngine::Core::Audio;

using json = nlohmann::json;

json AudioClipSerializer::Serialize(const AudioClip& audio)
{
    json audioJson;

    audioJson[AUDIO_PROPERTY_RESOURCE_ID] = audio.resourceId;
    audioJson[AUDIO_PROPERTY_NAME] = audio.name;
    audioJson[AUDIO_PROPERTY_FILE_PATH] = audio.filePath;

    return audioJson;
}

AudioClip* AudioClipSerializer::Deserialize(std::ifstream& stream)
{
    json j;
    stream >> j;

    AudioClip* clip = new AudioClip();
    clip->resourceId = j[AUDIO_PROPERTY_RESOURCE_ID];
    clip->name = j[AUDIO_PROPERTY_NAME];
    clip->filePath = j[AUDIO_PROPERTY_FILE_PATH];

    return clip;
}

bool AudioClipSerializer::DeserializeDefinition(std::istream& stream, AudioClipDefinition& definition)
{
    if (!stream.good())
        return false;

    AudioClipDefinition result;

    try
    {
        json j;

        stream >> j;

        if (!j.is_object())
            return false;

        j.at(AUDIO_PROPERTY_RESOURCE_ID).get_to(result.resourceId);
        j.at(AUDIO_PROPERTY_NAME).get_to(result.name);
        j.at(AUDIO_PROPERTY_FILE_PATH).get_to(result.filePath);
    }
    catch (const json::exception&)
    {
        return false;
    }

    if (stream.bad() || (stream.fail() && !stream.eof()))
        return false;

    if (result.resourceId.empty() || result.filePath.empty())
    {
        return false;
    }

    definition = std::move(result);

    return true;
}
