#include "VulcantGGraphicPipeline.h"

#include "VulcantG/Wrapper/Graphic/VulcanGraphicPipeline.h"
#include "VulcantG/Wrapper/VulcanShader.h"
#include "VulcantG/Wrapper/Resource/VulcanImage.h"
#include "../VulcantGDevice.h"
#include "../VulcantGShader.h"
#include "../Resource/VulcantGImage.h"

namespace Vulcant::VulcantG
{
    VulcantGGraphicPipeline::VulcantGGraphicPipeline(Vulcant::VulcantG::VulcantGDevice&        device,
                                                     const std::vector<VulcantGShader*>&       shader,
                                                     const std::vector<VulcantGImage*>&        color,
                                                     VulcantGImage*                            depth,
                                                     VulcantGImage*                            stencil,
                                                     const VulcantRasterizationConfig&         rasterConfig)
    {
        std::vector<Wrapper::VulcanShader*> wShader;
        for (const auto& x : shader)
            wShader.push_back(x->shader.get());
        std::vector<Wrapper::VulcanImage*> wColor;
        for (const auto& x : color)
            wColor.push_back(x->img.get());

        Wrapper::VulcanImage* wDepth   = depth ? depth->img.get() : nullptr;
        Wrapper::VulcanImage* wStencil = stencil ? stencil->img.get() : nullptr;

        pipe = std::make_unique<Wrapper::VulcanGraphicPipeline>(device.__getDevice(), wShader, wColor, wDepth, wStencil, rasterConfig);
    }

    VulcantGGraphicPipeline::~VulcantGGraphicPipeline()
    {
    }
}
