#pragma once

#include "Vulcant/Interface/Resource/VulcantResource.h"
#include "VulcantG/Wrapper/Resource/VulcanResource.h"

namespace Vulcant::VulcantG
{
    class VulcantGResource : public VulcantResource
    {
      public:
        Wrapper::VulcanResource res;
    };
}