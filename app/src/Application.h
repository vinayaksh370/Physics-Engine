//#pragma once
//
//#include <donut/app/ApplicationBase.h>
//#include <donut/app/Camera.h>
//#include <donut/engine/ShaderFactory.h>
//#include <donut/core/vfs/VFS.h>
//#include <nvrhi/nvrhi.h>
//#include <donut/engine/View.h>
////#include <donut/shaders/view_cb.h>
//
//using namespace donut;
//
//class PhysicsSimApp : public app::ApplicationBase
//{
//public:
//	using ApplicationBase::ApplicationBase;
//
//	bool Init();
//
//	void Animate(float fElapsedTimeSeconds) override;
//	void BackBufferResizing() override;
//	void Render(nvrhi::IFramebuffer* framebuffer) override;
//
//	bool KeyboardUpdate(int key, int scancode, int action, int mods) override;
//	bool MousePosUpdate(double xpos, double ypos) override;
//	bool MouseButtonUpdate(int button, int action, int mods) override;
//	bool LoadScene(std::shared_ptr<vfs::IFileSystem> fs, const std::filesystem::path& sceneFileName) override;
//
//private:
//	nvrhi::CommandListHandle m_CommandList;
//	nvrhi::ShaderHandle m_VertexShader;
//	nvrhi::ShaderHandle m_PixelShader;
//	nvrhi::GraphicsPipelineHandle m_Pipeline;
//	nvrhi::BindingLayoutHandle m_BindingLayout;
//	nvrhi::BindingSetHandle m_BindingSet;
//	nvrhi::BufferHandle m_ViewConstants;
//
//	std::shared_ptr<engine::ShaderFactory> m_ShaderFactory;
//
//	app::FirstPersonCamera m_Camera;
//	engine::PlanarView m_View;
//};

#pragma once

#include <donut/app/ApplicationBase.h>
#include <donut/app/Camera.h>
#include <donut/app/DeviceManager.h>
#include <donut/engine/ShaderFactory.h>
#include <donut/engine/CommonRenderPasses.h>
#include <donut/engine/View.h>
#include <donut/core/log.h>
#include <donut/core/vfs/VFS.h>
#include <donut/core/math/math.h>
#include <nvrhi/utils.h>

using namespace donut;
using namespace donut::math;

#include <donut/shaders/view_cb.h>

static const char* g_WindowTitle = "Physics Engine";

class PhysicsSimApp : public app::ApplicationBase
{
private:
    std::shared_ptr<vfs::RootFileSystem> m_RootFS;

    nvrhi::CommandListHandle m_CommandList;
    nvrhi::BindingLayoutHandle m_BindingLayout;
    nvrhi::BindingSetHandle m_BindingSet;
    nvrhi::ShaderHandle m_VertexShader;
    nvrhi::ShaderHandle m_PixelShader;
    nvrhi::GraphicsPipelineHandle m_GraphicsPipeline;

    nvrhi::BufferHandle m_ViewConstants;

    std::shared_ptr<engine::ShaderFactory> m_ShaderFactory;

    app::FirstPersonCamera m_Camera;
    engine::PlanarView m_View;

public:
    using ApplicationBase::ApplicationBase;

    bool Init()
    {
        // Two shader sources: Donut's own internal shaders (framework), and yours (app)
        std::filesystem::path frameworkShaderPath = app::GetDirectoryWithExecutable() / "shaders/framework" / app::GetShaderTypeName(GetDevice()->getGraphicsAPI());
        std::filesystem::path appShaderPath = app::GetDirectoryWithExecutable() / "shaders/PhysicsEngine" / app::GetShaderTypeName(GetDevice()->getGraphicsAPI());

        m_RootFS = std::make_shared<vfs::RootFileSystem>();
        m_RootFS->mount("/shaders/donut", frameworkShaderPath);
        m_RootFS->mount("/shaders/app", appShaderPath);

        m_ShaderFactory = std::make_shared<engine::ShaderFactory>(GetDevice(), m_RootFS, "/shaders");
        m_CommonPasses = std::make_shared<engine::CommonRenderPasses>(GetDevice(), m_ShaderFactory);

        m_VertexShader = m_ShaderFactory->CreateShader("/shaders/app/basic_triangle.hlsl", "main_vs", nullptr, nvrhi::ShaderType::Vertex);
        m_PixelShader  = m_ShaderFactory->CreateShader("/shaders/app/basic_triangle.hlsl", "main_ps", nullptr, nvrhi::ShaderType::Pixel);

        if (!m_VertexShader || !m_PixelShader)
            return false;

        m_CommandList = GetDevice()->createCommandList();

        m_Camera.LookAt(float3(0.f, 2.f, -8.f), float3(0.f, 0.f, 0.f));
        m_Camera.SetMoveSpeed(5.f);

        m_ViewConstants = GetDevice()->createBuffer(
            nvrhi::utils::CreateVolatileConstantBufferDesc(sizeof(PlanarViewConstants), "ViewConstants", engine::c_MaxRenderPassConstantBufferVersions));

        nvrhi::BindingSetDesc bindingSetDesc;
        bindingSetDesc.bindings = {
            nvrhi::BindingSetItem::ConstantBuffer(0, m_ViewConstants)
        };
        nvrhi::utils::CreateBindingSetAndLayout(GetDevice(), nvrhi::ShaderType::All, 0, bindingSetDesc, m_BindingLayout, m_BindingSet);

        return true;
    }

    // Required override from ApplicationBase — no scene files to load, we're procedural
    bool LoadScene(std::shared_ptr<vfs::IFileSystem> fs, const std::filesystem::path& sceneFileName) override
    {
        return true;
    }

    bool KeyboardUpdate(int key, int scancode, int action, int mods) override
    {
        m_Camera.KeyboardUpdate(key, scancode, action, mods);
        return true;
    }

    bool MousePosUpdate(double xpos, double ypos) override
    {
        m_Camera.MousePosUpdate(xpos, ypos);
        return true;
    }

    bool MouseButtonUpdate(int button, int action, int mods) override
    {
        m_Camera.MouseButtonUpdate(button, action, mods);
        return true;
    }

    void Animate(float fElapsedTimeSeconds) override
    {
        m_Camera.Animate(fElapsedTimeSeconds);
        GetDeviceManager()->SetInformativeWindowTitle(g_WindowTitle);

        // PhysicsWorld::Step(fElapsedTimeSeconds) will go here
    }

    void BackBufferResizing() override
    {
        m_GraphicsPipeline = nullptr;
    }

    void Render(nvrhi::IFramebuffer* framebuffer) override
    {
        const auto& fbinfo = framebuffer->getFramebufferInfo();

        if (!m_GraphicsPipeline)
        {
            nvrhi::GraphicsPipelineDesc pipelineDesc;
            pipelineDesc.VS = m_VertexShader;
            pipelineDesc.PS = m_PixelShader;
            pipelineDesc.primType = nvrhi::PrimitiveType::TriangleList;
            pipelineDesc.bindingLayouts = { m_BindingLayout };
            pipelineDesc.renderState.depthStencilState.depthTestEnable = true;
            pipelineDesc.renderState.depthStencilState.depthFunc = nvrhi::ComparisonFunc::GreaterOrEqual;
            pipelineDesc.renderState.rasterState.setCullBack();
            m_GraphicsPipeline = GetDevice()->createGraphicsPipeline(pipelineDesc, fbinfo);
        }

        nvrhi::Viewport windowViewport(float(fbinfo.width), float(fbinfo.height));
        m_View.SetViewport(windowViewport);
        m_View.SetMatrices(
            m_Camera.GetWorldToViewMatrix(),
            perspProjD3DStyleReverse(dm::PI_f * 0.25f, windowViewport.width() / windowViewport.height(), 0.1f));
        m_View.UpdateCache();

        m_CommandList->open();

        nvrhi::TextureHandle colorBuffer = framebuffer->getDesc().colorAttachments[0].texture;
        m_CommandList->clearTextureFloat(colorBuffer, nvrhi::AllSubresources, nvrhi::Color(0.05f, 0.05f, 0.08f, 1.f));

        if (framebuffer->getDesc().depthAttachment.texture)
        {
            nvrhi::TextureHandle depthBuffer = framebuffer->getDesc().depthAttachment.texture;
            m_CommandList->clearDepthStencilTexture(depthBuffer, nvrhi::AllSubresources, true, 0.f, true, 0);
        }

        PlanarViewConstants viewConstants;
        m_View.FillPlanarViewConstants(viewConstants);
        m_CommandList->writeBuffer(m_ViewConstants, &viewConstants, sizeof(viewConstants));

        nvrhi::GraphicsState state;
        state.pipeline = m_GraphicsPipeline;
        state.framebuffer = framebuffer;
        state.bindings = { m_BindingSet };
        state.viewport = m_View.GetViewportState();
        m_CommandList->setGraphicsState(state);

        // Placeholder draw — will become instanced mesh draw once vertex buffer is added
        nvrhi::DrawArguments args;
        args.vertexCount = 3;
        m_CommandList->draw(args);

        m_CommandList->close();
        GetDevice()->executeCommandList(m_CommandList);
    }
};