#pragma once

#include <glm/glm.hpp>
#include <memory>
#include <string>
#include <vector>

#include "Examples/Example.h"
#include "Examples/SphereRasterizerScenes/SphereScene.h"
#include "Vulcant/Toolkit/Light.h"
#include "Vulcant/Toolkit/SceneData.h"
namespace Vulcant
{
    class VulcantDevice;
    class VulcantImage;
    class VulcantShader;
    class VulcantSet;
    class VulcantBuffer;
    class VulcantWindow;
    class VulcantComputeCommand;
    class VulcantGraphicCommand;
    class VulcantGraphicPipeline;
    class VulcantUi;
    namespace Toolkit
    {
        class DeferredShading;
        class Camera;
        class Freecam;
        class ArcCam;
    }
}

constexpr uint32_t MAX_FRAMES_IN_FLIGHT = 3;

struct SphereAnimUniforms
{
    float    time;
    float    animSpeed;
    float    baseRadius;
    uint32_t activeSphereCount;
    uint32_t pad0;
    uint32_t pad1;
    uint32_t pad2;
};

#include "Vulcant/Toolkit/Renderer/CubeRenderer.h"
#include "Vulcant/Toolkit/Renderer/SphereRenderer.h"

struct FrameResources
{
    // Commands
    std::unique_ptr<Vulcant::VulcantGraphicCommand> cmdG;
    std::unique_ptr<Vulcant::VulcantGraphicCommand> uiCmdG;
    std::unique_ptr<Vulcant::VulcantComputeCommand> defcmd;
    std::unique_ptr<Vulcant::VulcantComputeCommand> animCmd;
    std::unique_ptr<Vulcant::VulcantComputeCommand> cullcmd;

    // Buffers & Sets
    std::unique_ptr<Vulcant::VulcantBuffer> animUbo;
    std::unique_ptr<Vulcant::VulcantSet>    animSet;

    // Renderers
    std::unique_ptr<Vulcant::Toolkit::SphereRenderer> sphereRenderer;
    std::unique_ptr<Vulcant::Toolkit::CubeRenderer>   cubeRenderer;
};

class SphereRasterizer : public Vulcant::Examples::Example
{
  public:
    static void demo();

    SphereRasterizer();
    virtual ~SphereRasterizer();

    virtual std::string getName() override
    {
        return "SphereRasterizer";
    }

    virtual std::string getDescription() override
    {
        return "High-performance instanced dynamic sphere rasterization";
    }

    Vulcant::VulcantImage& getColor();
    Vulcant::VulcantImage& getDepth();
    Vulcant::VulcantImage& getNormal();

    virtual void                    createWindow(Vulcant::VulcantDevice& deviceInput, const glm::ivec2& resolution) override;
    virtual void                    prepare(Vulcant::VulcantDevice& deviceInput, const glm::ivec2& resolution) override;
    virtual void                    changeResolution(const glm::ivec2& newResolution) override;
    virtual void                    record(Vulcant::VulcantComputeCommand& cmd) override;
    virtual void                    prepareRun() override;
    virtual Vulcant::VulcantImage&  getResult() override;
    virtual Vulcant::VulcantWindow& getWindow() override;

    void updateSpheres(float time, float dt);
    void regenerateSpheres(size_t count);

    std::vector<Vulcant::Toolkit::Light> lightData;

  private:
    Vulcant::Toolkit::Light getExampleLight();

    glm::ivec2 resolution = glm::ivec2(-1, -1);

    Vulcant::VulcantDevice* device = nullptr;

    std::vector<Vulcant::Toolkit::SphereData> spheres;
    std::vector<SphereInitData>               sphereInitData;

    std::vector<std::unique_ptr<Vulcant::Examples::SphereScene>> scenes;
    int                                                          currentSceneIndex = 0;

    // Simulation / Rendering parameters
    enum class RenderMode
    {
        Spheres,
        Cubes
    };
    RenderMode              renderMode        = RenderMode::Spheres;
    static constexpr size_t MAX_SPHERES       = 50000000;
    int                     activeSphereCount = 50000;
    float                   baseRadius        = 0.05f;
    float                   animSpeed         = 1.0f;
    bool                    animate           = true;
    bool                    prevAnimate       = true;
    bool                    enableCulling     = true;
    float                   elapsedTime       = 0.0f;

    void syncAnimationBuffers();

    std::vector<FrameResources> frameResources;
    uint32_t                    currentFrame = 0;

    std::unique_ptr<Vulcant::Toolkit::DeferredShading> deferred;
    std::unique_ptr<Vulcant::VulcantBuffer>            sphereInitBuffer;
    std::unique_ptr<Vulcant::VulcantShader>            animShader;

    std::unique_ptr<Vulcant::VulcantImage> color;
    std::unique_ptr<Vulcant::VulcantImage> depth;
    std::unique_ptr<Vulcant::VulcantImage> normal;

    std::unique_ptr<Vulcant::VulcantWindow> window;
    std::unique_ptr<Vulcant::VulcantUi>     ui;

    enum class CameraType
    {
        Freecam,
        ArcCam
    };
    CameraType                                 cameraType = CameraType::Freecam;
    std::unique_ptr<Vulcant::Toolkit::Freecam> freecam;
    std::unique_ptr<Vulcant::Toolkit::ArcCam>  arccam;
    Vulcant::Toolkit::Camera*                  cam = nullptr;
};
