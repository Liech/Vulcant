#include "VulcanGraphicCommand.h"
#include "Vulcant/Wrapper/VulcanDevice.h"
#include "Vulcant/Wrapper/Graphic/VulcanGraphicPipeline.h"
#include "Vulcant/Wrapper/Helper/VulcanBarrier.h"
#include "Vulcant/Wrapper/Resource/VulcanBuffer.h"
#include "Vulcant/Wrapper/Resource/VulcanSet.h"
#include "Vulcant/Wrapper/VulcanInstance.h"
#include "Vulcant/Wrapper/VulcanPool.h"
#include <array>
#include <cassert>

namespace Vulcant::Wrapper
{
    VulcanGraphicCommand::VulcanGraphicCommand(VulcanPool& poolInput, VulcanDevice& deviceInput)
      : device(deviceInput)
      , pool(poolInput)
    {
        cmd           = std::make_unique<VulcanCommand>(poolInput, device);
        barrier       = std::make_unique<VulcanBarrier>(*cmd);
        currentStatus = status::ready;
    }

    VulcanGraphicCommand::~VulcanGraphicCommand()
    {
        if (currentStatus == status::ongpu)
            wait();
    }

    void VulcanGraphicCommand::startRecord()
    {
        if (currentStatus == status::ongpu)
            wait();

        assert(currentStatus == status::ready);
        barrier = std::make_unique<VulcanBarrier>(*cmd);
        cmd->startRecord();
        currentStatus = status::started;
    }

    void VulcanGraphicCommand::setClearColor(const glm::vec4& color)
    {
        clearColor = color;
    }

    void VulcanGraphicCommand::setClearDepth(float depth, uint32_t stencil)
    {
        clearDepth   = depth;
        clearStencil = stencil;
    }

    void VulcanGraphicCommand::setClearValues(const std::vector<VkClearValue>& values)
    {
        customClearValues = values;
    }

    void VulcanGraphicCommand::beginRendering(VulcanGraphicPipeline& pipeline, const glm::vec4& clearColorInput)
    {
        setClearColor(clearColorInput);
        beginRendering(pipeline);
    }

    void VulcanGraphicCommand::beginRendering(VulcanGraphicPipeline& pipeline)
    {
        assert(currentStatus == status::started);
        assert(currentPipeline == nullptr);

        currentPipeline = &pipeline;

        VkRenderPassBeginInfo renderPassInfo{};
        renderPassInfo.sType             = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        renderPassInfo.renderPass        = pipeline.getRenderPass();
        renderPassInfo.framebuffer       = pipeline.getFramebuffer();
        renderPassInfo.renderArea.offset = { 0, 0 };
        renderPassInfo.renderArea.extent = { pipeline.getExtent().x, pipeline.getExtent().y };

        std::vector<VkClearValue> clearValues;
        if (!customClearValues.empty())
        {
            clearValues = customClearValues;
        }
        else
        {
            const auto& pipeClearValues = pipeline.getClearValues();
            clearValues.reserve(pipeClearValues.size());
            for (size_t i = 0; i < pipeClearValues.size(); ++i)
            {
                if (i == 0)
                {
                    VkClearValue cv{};
                    cv.color = {
                        { clearColor.r, clearColor.g, clearColor.b, clearColor.a }
                    };
                    clearValues.push_back(cv);
                }
                else
                {
                    clearValues.push_back(pipeClearValues[i]);
                }
            }
        }

        renderPassInfo.clearValueCount = static_cast<uint32_t>(clearValues.size());
        renderPassInfo.pClearValues    = clearValues.data();

        vkCmdBeginRenderPass(cmd->getCommandBuffer(), &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);
        currentStatus = status::inRenderPass;
    }

    void VulcanGraphicCommand::setViewportAndScissor(glm::uvec2 extent)
    {
        assert(currentStatus == status::inRenderPass);

        VkViewport viewport{};
        viewport.x        = 0.0f;
        viewport.y        = 0.0f;
        viewport.width    = static_cast<float>(extent.x);
        viewport.height   = static_cast<float>(extent.y);
        viewport.minDepth = 0.0f;
        viewport.maxDepth = 1.0f;
        vkCmdSetViewport(cmd->getCommandBuffer(), 0, 1, &viewport);

        VkRect2D scissor{};
        scissor.offset = { 0, 0 };
        scissor.extent = { extent.x, extent.y };
        vkCmdSetScissor(cmd->getCommandBuffer(), 0, 1, &scissor);
    }

    void VulcanGraphicCommand::draw(uint32_t vertexCount, VulcanSet* set, VulcanBuffer* vertexBuffer, uint32_t instanceCount)
    {
        assert(currentStatus == status::inRenderPass);

        vkCmdBindPipeline(cmd->getCommandBuffer(), VK_PIPELINE_BIND_POINT_GRAPHICS, currentPipeline->getPipeline());

        if (set)
        {
            const auto& allSets = set->getSets();
            vkCmdBindDescriptorSets(cmd->getCommandBuffer(), VK_PIPELINE_BIND_POINT_GRAPHICS, currentPipeline->getLayout(), 0, static_cast<uint32_t>(allSets.size()), allSets.data(), 0, nullptr);
        }

        if (vertexBuffer)
        {
            VkBuffer     buffers[] = { vertexBuffer->__getBuffer() };
            VkDeviceSize offsets[] = { 0 };
            vkCmdBindVertexBuffers(cmd->getCommandBuffer(), 0, 1, buffers, offsets);
        }

        vkCmdDraw(cmd->getCommandBuffer(), vertexCount, instanceCount, 0, 0);
    }

    void VulcanGraphicCommand::drawIndirect(VulcanBuffer& indirectBuffer, VulcanSet* set, VulcanBuffer* vertexBuffer, uint32_t offset, uint32_t drawCount, uint32_t stride)
    {
        assert(currentStatus == status::inRenderPass);

        vkCmdBindPipeline(cmd->getCommandBuffer(), VK_PIPELINE_BIND_POINT_GRAPHICS, currentPipeline->getPipeline());

        if (set)
        {
            const auto& allSets = set->getSets();
            vkCmdBindDescriptorSets(cmd->getCommandBuffer(), VK_PIPELINE_BIND_POINT_GRAPHICS, currentPipeline->getLayout(), 0, static_cast<uint32_t>(allSets.size()), allSets.data(), 0, nullptr);
        }

        if (vertexBuffer)
        {
            VkBuffer     buffers[] = { vertexBuffer->__getBuffer() };
            VkDeviceSize offsets[] = { 0 };
            vkCmdBindVertexBuffers(cmd->getCommandBuffer(), 0, 1, buffers, offsets);
        }

        vkCmdDrawIndirect(cmd->getCommandBuffer(), indirectBuffer.__getBuffer(), offset, drawCount, stride);
    }

    void VulcanGraphicCommand::endRendering()
    {
        assert(currentStatus == status::inRenderPass);
        vkCmdEndRenderPass(cmd->getCommandBuffer());
        currentPipeline->markRenderPassFinished();
        currentPipeline = nullptr;
        currentStatus   = status::filled;
    }

    void VulcanGraphicCommand::endRecord()
    {
        assert(currentStatus == status::filled || currentStatus == status::started);
        cmd->endRecord();
        currentStatus = status::ready;
    }

    void VulcanGraphicCommand::addBarrier(VulcanBuffer& buffer)
    {
        barrier->addBarrier(buffer);
    }

    void VulcanGraphicCommand::addBarrier(VulcanImage& inputImg, const VulcantResourceLayout& dest)
    {
        barrier->addBarrier(inputImg, dest);
    }

    void VulcanGraphicCommand::runAsync()
    {
        if (currentStatus == status::ongpu)
            wait();
        assert(currentStatus == status::ready);

        VkSubmitInfo submitInfo       = {};
        submitInfo.sType              = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.pNext              = &barrier->getTimeline();
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers    = &cmd->getCommandBuffer();
        submitInfo.waitSemaphoreCount = barrier->getSemaphores().size();
        submitInfo.pWaitSemaphores    = barrier->getSemaphores().data();
        std::vector<VkPipelineStageFlags> waitStages(barrier->getSemaphores().size(), VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT);
        submitInfo.pWaitDstStageMask    = waitStages.data();
        submitInfo.signalSemaphoreCount = barrier->getSemaphores().size();
        submitInfo.pSignalSemaphores    = barrier->getSemaphores().data();

        VK_CHECK_RESULT(vkQueueSubmit(device.getQueue(), 1, &submitInfo, cmd->getFence()));

        currentStatus = status::ongpu;
    }

    void VulcanGraphicCommand::runSync()
    {
        runAsync();
        wait();
    }

    void VulcanGraphicCommand::wait()
    {
        if (currentStatus == status::ongpu)
        {
            cmd->wait();
            currentStatus = status::ready;
        }
    }

    bool VulcanGraphicCommand::isFinished()
    {
        if (currentStatus != status::ongpu)
        {
            return true;
        }
        if (cmd->isFinished())
        {
            currentStatus = status::ready;
            return true;
        }
        return false;
    }
}
