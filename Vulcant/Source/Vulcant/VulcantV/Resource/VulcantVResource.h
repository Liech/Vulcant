#pragma once

#include "Vulcant/Wrapper/Resource/VulcanResource.h"
#include "Vulcant/Interface/Resource/VulcantResource.h"

namespace Vulcant::VulcantV
{
  class VulcantVResource : public VulcantResource
    {
      public:
        Wrapper::VulcanResource res;
  };
}