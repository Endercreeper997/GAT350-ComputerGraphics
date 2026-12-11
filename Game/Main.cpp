#include "Engine.h"
#include "Core/File.h"
#include "Framework/Scene.h"
#include "Resources/ResourceManager.h"

//#define RTT
#define POST_PROCESS

using namespace nu;

int main()
{
    SetWorkingDirectory("Assets");

    // INITIALIZATION
    Engine::Instance().Initialize();

    auto& renderer = Engine::Instance().GetRenderer();

    auto colorTexture = std::make_shared<Texture>();
    colorTexture->Create(
        renderer.GetWidth(),
        renderer.GetHeight(),
        SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM,
        SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER,
        renderer

    );

    Resources().AddResource("render_texture", colorTexture);

    auto depthTexture = std::make_shared<Texture>();
    depthTexture->Create(
        renderer.GetWidth(),
        renderer.GetHeight(),
        SDL_GPU_TEXTUREFORMAT_D32_FLOAT,
        SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET,
        renderer
    );

    Scene scene;
    scene.Load("scenes/scene-final.json");  


    // MAIN LOOP
    bool quit = false;
    while (!quit)
    {
        // UPDATE
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            Engine::Instance().GetEditor().ProcessEvent(event);

            if (event.type == SDL_EVENT_QUIT)
            {
                quit = true;
            }
            if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_ESCAPE)
            {
                quit = true;
            }
        }

        // ENGINE
        Engine::Instance().Update();
        float dt = Engine::Instance().GetTime().GetDeltaTime();
        float time = Engine::Instance().GetTime().GetTime();

        // Scene
        scene.Update(dt);

        // EDITOR
        Engine::Instance().GetEditor().BeginFrame();
        Engine::Instance().GetEditor().Update(scene);

        // RENDER
#ifdef RTT
        if (renderer.BeginFrame())
        {
            // render to texture
            scene.GetActorByName("CameraA")->SetActive(false);
            scene.GetActorByName("CameraB")->SetActive(true);
            scene.GetActorByName("Cube")->SetActive(false);

            renderer.BeginRenderPass(*colorTexture, *depthTexture);
            scene.Draw(renderer);
            renderer.EndRenderPass();

            //render to screen
            scene.GetActorByName("CameraA")->SetActive(true);
            scene.GetActorByName("CameraB")->SetActive(false);

            renderer.BeginRenderPass();
            scene.Draw(renderer);
            renderer.EndRenderPass();

            Engine::Instance().GetEditor().Draw(renderer);
            renderer.EndFrame();
        }        
#elif defined(POST_PROCESS)
        if (renderer.BeginFrame())
        {
            renderer.BeginRenderPass(*colorTexture, *depthTexture);
            scene.Draw(renderer);
            renderer.EndRenderPass();
            

            renderer.BeginRenderPass();
            scene.GetActorByName("PostProcess")->Draw(renderer);            
            renderer.EndRenderPass();

            Engine::Instance().GetEditor().Draw(renderer);
            renderer.EndFrame();
        }
#else
        if (renderer.BeginFrame())
        {
            renderer.BeginRenderPass();

            scene.Draw(renderer);

            renderer.EndRenderPass();

            Engine::Instance().GetEditor().Draw(renderer);
            renderer.EndFrame();
        }
#endif
    }

    // SHUTDOWN
    Engine::Instance().Shutdown();    

    return 0;
}

