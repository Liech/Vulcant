#include "VulcanGraphicPipeline.h"

#include "Vulcant/Wrapper/Graphic/GraphicPipelineGenerator.h"
#include "Vulcant/Wrapper/VulcanDevice.h"
#include "Vulcant/Wrapper/Resource/VulcanImage.h"
#include "Vulcant/Wrapper/VulcanInstance.h"
#include "Vulcant/Wrapper/Shader/VulcanShader.h"
#include <array>
#include <stdexcept>

namespace Vulcant::Wrapper
{
    VulcanGraphicPipeline::VulcanGraphicPipeline(VulcanDevice&                     deviceInput,
                                                 const std::vector<VulcanShader*>& shader,
                                                 const std::vector<VulcanImage*>&  color,
                                                 VulcanImage*                      depth,
                                                 VulcanImage*                      stencil,
                                                 const VulcantRasterizationConfig& rasterConfig)
      : device(deviceInput)
      , colorImages(color)
      , depthImage(depth)
    {
        createClearValues(color, depth, stencil);
        createRenderPass(color, depth, stencil, rasterConfig);
        createFramebuffer(color, depth, stencil);
        createPipeline(shader, color, depth, stencil, rasterConfig);
    }

    VulcanGraphicPipeline::~VulcanGraphicPipeline()
    {
        if (pipeline != VK_NULL_HANDLE)
        {
            vkDestroyPipeline(device.getDevice(), pipeline, nullptr);
        }
        if (framebuffer != VK_NULL_HANDLE)
        {
            vkDestroyFramebuffer(device.getDevice(), framebuffer, nullptr);
        }
        if (renderPass != VK_NULL_HANDLE)
        {
            vkDestroyRenderPass(device.getDevice(), renderPass, nullptr);
        }
    }

    VkPipeline VulcanGraphicPipeline::getPipeline()
    {
        return pipeline;
    }

    VkPipelineLayout VulcanGraphicPipeline::getLayout()
    {
        return layout;
    }

    VkRenderPass VulcanGraphicPipeline::getRenderPass()
    {
        return renderPass;
    }

    VkFramebuffer VulcanGraphicPipeline::getFramebuffer()
    {
        return framebuffer;
    }

    glm::uvec2 VulcanGraphicPipeline::getExtent() const
    {
        return extent;
    }

    void VulcanGraphicPipeline::markRenderPassFinished()
    {
        for (VulcanImage* img : colorImages)
        {
            if (img)
            {
                img->setCurrentLayout(VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
            }
        }
        if (depthImage)
        {
            depthImage->setCurrentLayout(VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL);
        }
    }

    const std::vector<VkClearValue>& VulcanGraphicPipeline::getClearValues() const
    {
        return clearValues;
    }

    void VulcanGraphicPipeline::createClearValues(const std::vector<VulcanImage*>& color, VulcanImage* depth, VulcanImage* stencil)
    {
        clearValues.clear();
        clearValues.reserve(color.size() + (depth ? 1 : 0) + (stencil ? 1 : 0));

        for (size_t i = 0; i < color.size(); i++)
        {
            VkClearValue cv{};
            if (i == 0)
            {
                cv.color = {
                    { 0.1f, 0.1f, 0.15f, 1.0f }
                };
            }
            else
            {
                cv.color = {
                    { 0.0f, 0.0f, 0.0f, 0.0f }
                };
            }
            clearValues.push_back(cv);
        }

        if (depth)
        {
            VkClearValue cv{};
            cv.depthStencil = { 1.0f, 0 };
            clearValues.push_back(cv);
        }

        if (stencil)
        {
            VkClearValue cv{};
            cv.depthStencil = { 1.0f, 0 };
            clearValues.push_back(cv);
        }
    }

    void VulcanGraphicPipeline::createRenderPass(const std::vector<VulcanImage*>& color, VulcanImage* depth, VulcanImage* stencil, const VulcantRasterizationConfig& rasterConfig)
    {
        std::vector<VkAttachmentDescription> attachments;
        std::vector<VkAttachmentReference>   colorAttachmentRefs;
        bool                                 clear = rasterConfig.isClear();

        for (size_t i = 0; i < color.size(); i++)
        {
            VkAttachmentDescription colorAttachment{};
            colorAttachment.format         = color[i]->getFormat();
            colorAttachment.samples        = VK_SAMPLE_COUNT_1_BIT;
            colorAttachment.loadOp         = clear ? VK_ATTACHMENT_LOAD_OP_CLEAR : VK_ATTACHMENT_LOAD_OP_LOAD;
            colorAttachment.storeOp        = VK_ATTACHMENT_STORE_OP_STORE;
            colorAttachment.stencilLoadOp  = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
            colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
            colorAttachment.initialLayout  = clear ? VK_IMAGE_LAYOUT_UNDEFINED : VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
            colorAttachment.finalLayout    = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;

            attachments.push_back(colorAttachment);

            VkAttachmentReference colorRef{};
            colorRef.attachment = static_cast<uint32_t>(i);
            colorRef.layout     = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
            colorAttachmentRefs.push_back(colorRef);
        }

        VkAttachmentReference depthAttachmentRef{};
        if (depth)
        {
            VkAttachmentDescription depthAttachment{};
            depthAttachment.format         = depth->getFormat();
            depthAttachment.samples        = VK_SAMPLE_COUNT_1_BIT;
            depthAttachment.loadOp         = clear ? VK_ATTACHMENT_LOAD_OP_CLEAR : VK_ATTACHMENT_LOAD_OP_LOAD;
            depthAttachment.storeOp        = VK_ATTACHMENT_STORE_OP_STORE;
            depthAttachment.stencilLoadOp  = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
            depthAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
            depthAttachment.initialLayout  = clear ? VK_IMAGE_LAYOUT_UNDEFINED : VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
            depthAttachment.finalLayout    = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

            depthAttachmentRef.attachment = static_cast<uint32_t>(attachments.size());
            depthAttachmentRef.layout     = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
            attachments.push_back(depthAttachment);
        }

        VkSubpassDescription subpass{};
        subpass.pipelineBindPoint       = VK_PIPELINE_BIND_POINT_GRAPHICS;
        subpass.colorAttachmentCount    = static_cast<uint32_t>(colorAttachmentRefs.size());
        subpass.pColorAttachments       = colorAttachmentRefs.data();
        subpass.pDepthStencilAttachment = depth ? &depthAttachmentRef : nullptr;

        VkSubpassDependency dependency{};
        dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
        dependency.dstSubpass = 0;
        if (clear)
        {
            dependency.srcStageMask  = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | (depth ? VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT : 0);
            dependency.srcAccessMask = 0;
        }
        else
        {
            dependency.srcStageMask  = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | (depth ? VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT : 0) | VK_PIPELINE_STAGE_TRANSFER_BIT;
            dependency.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | (depth ? VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT : 0) | VK_ACCESS_TRANSFER_WRITE_BIT;
        }
        dependency.dstStageMask  = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | (depth ? VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT : 0);
        dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | (depth ? VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT : 0);

        VkRenderPassCreateInfo renderPassInfo{};
        renderPassInfo.sType           = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        renderPassInfo.attachmentCount = static_cast<uint32_t>(attachments.size());
        renderPassInfo.pAttachments    = attachments.data();
        renderPassInfo.subpassCount    = 1;
        renderPassInfo.pSubpasses      = &subpass;
        renderPassInfo.dependencyCount = 1;
        renderPassInfo.pDependencies   = &dependency;

        VK_CHECK_RESULT(vkCreateRenderPass(device.getDevice(), &renderPassInfo, nullptr, &renderPass));
    }

    void VulcanGraphicPipeline::createFramebuffer(const std::vector<VulcanImage*>& color, VulcanImage* depth, VulcanImage* stencil)
    {
        std::vector<VkImageView> attachments;
        for (auto* c : color)
        {
            attachments.push_back(c->getView());
        }
        if (depth)
        {
            attachments.push_back(depth->getView());
        }

        extent = { color[0]->getWidth(), color[0]->getHeight() };

        VkFramebufferCreateInfo framebufferInfo{};
        framebufferInfo.sType           = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        framebufferInfo.renderPass      = renderPass;
        framebufferInfo.attachmentCount = static_cast<uint32_t>(attachments.size());
        framebufferInfo.pAttachments    = attachments.data();
        framebufferInfo.width           = extent.x;
        framebufferInfo.height          = extent.y;
        framebufferInfo.layers          = 1;

        VK_CHECK_RESULT(vkCreateFramebuffer(device.getDevice(), &framebufferInfo, nullptr, &framebuffer));
    }

    void VulcanGraphicPipeline::createPipeline(const std::vector<VulcanShader*>& shader,
                                               const std::vector<VulcanImage*>&  color,
                                               VulcanImage*                      depth,
                                               VulcanImage*                      stencil,
                                               const VulcantRasterizationConfig& rasterConfig)
    {
        Vulcant::Wrapper::Graphic::GraphicPipelineGenerator pipeOptions;
        pipeOptions.setBoiler();
        pipeOptions.setColor(color);
        pipeOptions.setDepthStencil(depth, stencil);
        pipeOptions.setShader(shader);
        pipeOptions.setRenderPass(renderPass, 0);
        pipeOptions.setRasterizationConfig(rasterConfig);

        VkGraphicsPipelineCreateInfo& pipeInfo = pipeOptions.get();

        VK_CHECK_RESULT(vkCreateGraphicsPipelines(device.getDevice(), VK_NULL_HANDLE, 1, &pipeInfo, nullptr, &pipeline));
        layout = pipeInfo.layout;
    }
}