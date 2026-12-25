#include "VulcantVGraphicCommand.h"

#include "Vulcant/VulcantV/Resource/VulcantVBuffer.h"
#include "Vulcant/Wrapper/Graphic/VulcanGraphicPipeline.h"
#include "Vulcant/VulcantV/Graphic/VulcantVGraphicPipeline.h"
#include "Vulcant/VulcantV/Resource/VulcantVImage.h"
#include "Vulcant/VulcantV/Resource/VulcantVSet.h"
#include "Vulcant/VulcantV/VulcantVShader.h"
#include "Vulcant/Wrapper/Graphic/VulcanGraphicCommand.h"
#include "Vulcant/Wrapper/Resource/VulcanImage.h"
#include "Vulcant/Wrapper/Shader/VulcanShader.h"

namespace Vulcant::VulcantV
{
    VulcantVGraphicCommand::VulcantVGraphicCommand(Wrapper::VulcanPool& pool, Wrapper::VulcanDevice& device)
    {
        cmd = std::make_unique<Wrapper::VulcanGraphicCommand>(pool, device);
    }

    VulcantVGraphicCommand::~VulcantVGraphicCommand() {}

    void VulcantVGraphicCommand::runSync()
    {
        cmd->runSync();
    }
    void VulcantVGraphicCommand::runAsync()
    {
        cmd->runAsync();
    }
    void VulcantVGraphicCommand::wait()
    {
        cmd->wait();
    }
    bool VulcantVGraphicCommand::isFinished()
    {
        return cmd ? cmd->isFinished() : true;
    }

    void VulcantVGraphicCommand::startRecord()
    {
        cmd->startRecord();
    }
    void VulcantVGraphicCommand::endRecord()
    {
        cmd->endRecord();
    }

    void VulcantVGraphicCommand::setClearColor(const glm::vec4& color)
    {
        cmd->setClearColor(color);
    }

    void VulcantVGraphicCommand::beginRendering(Vulcant::VulcantGraphicPipeline& pipeline)
    {
        auto& vPipe = (Vulcant::VulcantV::VulcantVGraphicPipeline&)pipeline;
        cmd->beginRendering(*vPipe.pipe);
    }

    void VulcantVGraphicCommand::beginRendering(Vulcant::VulcantGraphicPipeline& pipeline, const glm::vec4& clearColor)
    {
        auto& vPipe = (Vulcant::VulcantV::VulcantVGraphicPipeline&)pipeline;
        cmd->beginRendering(*vPipe.pipe, clearColor);
    }

    void VulcantVGraphicCommand::endRendering()
    {
        cmd->endRendering();
    }

    void VulcantVGraphicCommand::setViewportAndScissor(glm::uvec2 extent)
    {
        cmd->setViewportAndScissor(extent);
    }

    void VulcantVGraphicCommand::draw(uint32_t vertexCount, VulcantSet* set, VulcantBuffer* vertexBuffer, uint32_t instanceCount)
    {
        Wrapper::VulcanSet* s = nullptr;
        if (set)
            s = ((VulcantVSet*)set)->set.get();

        Wrapper::VulcanBuffer* vb = nullptr;
        if (vertexBuffer)
        {
            vb = static_cast<VulcantVBuffer*>(vertexBuffer)->buffer.get();
        }

        cmd->draw(vertexCount, s, vb, instanceCount);
    }

    void VulcantVGraphicCommand::drawIndirect(VulcantBuffer& indirectBuffer, VulcantSet* set, VulcantBuffer* vertexBuffer, uint32_t offset, uint32_t drawCount, uint32_t stride)
    {
        Wrapper::VulcanSet* s = nullptr;
        if (set)
            s = ((VulcantVSet*)set)->set.get();

        Wrapper::VulcanBuffer* vb = nullptr;
        if (vertexBuffer)
        {
            vb = static_cast<VulcantVBuffer*>(vertexBuffer)->buffer.get();
        }

        auto& ib = static_cast<VulcantVBuffer&>(indirectBuffer);
        cmd->drawIndirect(*ib.buffer, s, vb, offset, drawCount, stride);
    }

    void VulcantVGraphicCommand::addBarrier(VulcantImage& inputImg, const VulcantResourceLayout& dest)
    {
        cmd->addBarrier(*((VulcantVImage&)inputImg).img, dest);
    }

    void VulcantVGraphicCommand::addBarrier(VulcantBuffer& buffer)
    {
        cmd->addBarrier(*static_cast<VulcantVBuffer&>(buffer).buffer);
    }
}

#ifdef ISTESTPROJECT
#include "../VulcantVDevice.h"
#include <catch2/catch_test_macros.hpp>

// Note: Graphic pipeline shader tests with source strings are omitted as ShaderCompiler currently defaults to compute shader stage.
#endif
