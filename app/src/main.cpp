//#ifdef WIN32
//int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) // MainFunc for windows
//#else
//int main(int __argc, const char** __argv) // Main func for others like linux
//#endif

#include "Application.h"
#include <donut/core/log.h>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    nvrhi::GraphicsAPI api = app::GetGraphicsAPIFromCommandLine(__argc, __argv); // Which graphics API we choosing
    app::DeviceManager* deviceManager = app::DeviceManager::Create(api); // Communcates between code and gpu

    app::DeviceCreationParameters deviceParams; // settings for device
    deviceParams.depthBufferFormat = nvrhi::Format::D24S8; // 24-bit depth + 8-bit stencil

// For Debug Mode
//#ifdef _DEBUG
//    deviceParams.enableDebugRuntime = true;
//    deviceParams.enableNvrhiValidationLayer = true;
//#endif

    if (!deviceManager->CreateWindowDeviceAndSwapChain(deviceParams, "Physics Engine"))
    {
        donut::log::fatal("Cannot initialize a graphics device with the requested parameters");
        return 1;
    }
    else
    {
        PhysicsSimApp app(deviceManager);
        if (app.Init())
        {
            deviceManager->AddRenderPassToBack(&app);
            deviceManager->RunMessageLoop();
            deviceManager->RemoveRenderPass(&app);
        }
    }

    deviceManager->Shutdown();
    delete deviceManager;
    return 0;
}