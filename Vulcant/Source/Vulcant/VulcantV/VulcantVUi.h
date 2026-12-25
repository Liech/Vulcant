#pragma once

#include "Vulcant/Interface/VulcantUi.h"
#include "Vulcant/Interface/Resource/VulcantImageFormat.h"
#include <memory>

namespace Vulcant::Wrapper
{
    class VulcanDevice;
    class VulcanPool;
    class VulcanUi;
    class Window;
}

namespace Vulcant::VulcantV
{
    class VulcantVUi : public VulcantUi
    {
      public:
        VulcantVUi(Wrapper::VulcanDevice& device, Wrapper::VulcanPool& pool, Wrapper::Window& window, VulcantImageFormat format, bool clear);
        virtual ~VulcantVUi();

        virtual void newFrame() override;
        virtual void record(VulcantGraphicCommand& cmd, VulcantImage& targetImage) override;

      private:
        std::unique_ptr<Wrapper::VulcanUi> ui;
    };
}
