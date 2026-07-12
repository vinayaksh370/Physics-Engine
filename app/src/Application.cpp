//#include "PhysicsSimApp.h"
//#include <donut/core/log.h>
//#include <donut/core/math/math.h>
//#include <nvrhi/utils.h>
//
//using namespace donut::math;
//
//bool PhysicsSimApp::Init()
//{
//    std::filesystem::path appShaderPath = app::GetDirectoryWithExecutable() / "shaders/PhysicsEngine" / app::GetShaderTypeName(GetDevice()->getGraphicsAPI());
//
//    auto nativeFS = std::make_shared<vfs::NativeFileSystem>();
//    m_ShaderFactory = std::make_shared<engine::ShaderFactory>(GetDevice(), nativeFS, appShaderPath);
//
//    m_VertexShader = m_ShaderFactory->CreateShader("main.hlsl", "main_vs", nullptr, nvrhi::ShaderType::Vertex);
//    m_PixelShader = m_ShaderFactory->CreateShader("main.hlsl", "main_ps", nullptr, nvrhi::ShaderType::Pixel);
//
//    if (!m_VertexShader || !m_PixelShader)
//        return false;
//
//    m_CommandList = GetDevice()->createCommandList();
//
//    // Camera: positioned back a bit, looking at the origin
//    m_Camera.LookAt(float3(0.f, 2.f, -8.f), float3(0.f, 0.f, 0.f));
//    m_Camera.SetMoveSpeed(5.f);
//
//    m_ViewConstants = GetDevice()->createBuffer(
//        nvrhi::utils::CreateVolatileConstantBufferDesc(sizeof(PlanarViewConstants), "ViewConstants", engine::c_MaxRenderPassConstantBufferVersions));
//
//    nvrhi::BindingSetDesc bindingSetDesc;
//    bindingSetDesc.bindings = {
//        nvrhi::BindingSetItem::ConstantBuffer(0, m_ViewConstants)
//    };
//    nvrhi::utils::CreateBindingSetAndLayout(GetDevice(), nvrhi::ShaderType::All, 0, bindingSetDesc, m_BindingLayout, m_BindingSet);
//
//    return true;
//}
//
//void PhysicsSimApp::Animate(float fElapsedTimeSeconds)
//{
//    m_Camera.Animate(fElapsedTimeSeconds);
//    GetDeviceManager()->SetInformativeWindowTitle("Physics Engine");
//
//    // PhysicsWorld::Step() will be called from here once written
//}
//
//void PhysicsSimApp::BackBufferResizing()
//{
//    m_Pipeline = nullptr;
//}
//
//void PhysicsSimApp::Render(nvrhi::IFramebuffer* framebuffer)
//{
//    const auto& fbinfo = framebuffer->getFramebufferInfo();
//
//    if (!m_Pipeline)
//    {
//        nvrhi::GraphicsPipelineDesc psoDesc;
//        psoDesc.VS = m_VertexShader;
//        psoDesc.PS = m_PixelShader;
//        psoDesc.primType = nvrhi::PrimitiveType::TriangleList;
//        psoDesc.bindingLayouts = { m_BindingLayout };
//        psoDesc.renderState.depthStencilState.depthTestEnable = true;
//        psoDesc.renderState.depthStencilState.depthFunc = nvrhi::ComparisonFunc::GreaterOrEqual;
//        psoDesc.renderState.rasterState.setCullBack();
//
//        m_Pipeline = GetDevice()->createGraphicsPipeline(psoDesc, fbinfo);
//    }
//
//    nvrhi::Viewport windowViewport(float(fbinfo.width), float(fbinfo.height));
//    m_View.SetViewport(windowViewport);
//    m_View.SetMatrices(
//        m_Camera.GetWorldToViewMatrix(),
//        perspProjD3DStyleReverse(dm::PI_f * 0.25f, windowViewport.width() / windowViewport.height(), 0.1f));
//    m_View.UpdateCache();
//
//    m_CommandList->open();
//
//    nvrhi::TextureHandle colorBuffer = framebuffer->getDesc().colorAttachments[0].texture;
//    m_CommandList->clearTextureFloat(colorBuffer, nvrhi::AllSubresources, nvrhi::Color(0.05f, 0.05f, 0.08f, 1.f));
//
//    PlanarViewConstants viewConstants;
//    m_View.FillPlanarViewConstants(viewConstants);
//    m_CommandList->writeBuffer(m_ViewConstants, &viewConstants, sizeof(viewConstants));
//
//    nvrhi::GraphicsState state;
//    state.pipeline = m_Pipeline;
//    state.framebuffer = framebuffer;
//    state.bindings = { m_BindingSet };
//    state.viewport = m_View.GetViewportState();
//    m_CommandList->setGraphicsState(state);
//
//    // Placeholder draw — will become instanced mesh draw once vertex buffer is added
//    nvrhi::DrawArguments args;
//    args.vertexCount = 3;
//    m_CommandList->draw(args);
//
//    m_CommandList->close();
//    GetDevice()->executeCommandList(m_CommandList);
//}
//
//bool PhysicsSimApp::KeyboardUpdate(int key, int scancode, int action, int mods)
//{
//    m_Camera.KeyboardUpdate(key, scancode, action, mods);
//    return true;
//}
//
//bool PhysicsSimApp::MousePosUpdate(double xpos, double ypos)
//{
//    m_Camera.MousePosUpdate(xpos, ypos);
//    return true;
//}
//
//bool PhysicsSimApp::MouseButtonUpdate(int button, int action, int mods)
//{
//    m_Camera.MouseButtonUpdate(button, action, mods);
//    return true;
//}
//
//bool PhysicsSimApp::LoadScene(std::shared_ptr<vfs::IFileSystem> fs, const std::filesystem::path& sceneFileName)
//{
//    return true; // no scene loading needed — physics objects are procedural
//}