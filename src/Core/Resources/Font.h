#ifndef CORE_RESOURCES_FONT_H_
#define CORE_RESOURCES_FONT_H_

#include <string>
#include <utility>
#include <vector>

#include "../CoreExport.h"
#include "Resource.h"

namespace DreamEngine::Core::Resources
{

class CORE_API Font : public Resource
{
   public:
    std::vector<unsigned char> data;
    std::string path;

    explicit Font(std::vector<unsigned char> data) : data(std::move(data)) {}

    virtual ~Font() = default;
};

}  // namespace DreamEngine::Core::Resources
#endif