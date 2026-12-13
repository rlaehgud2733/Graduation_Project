/* INCLUDES */

/* Runner */
#include "Runner.h"

/* Subsystem */
#include <30. Systems/Sound_/SoundManager.h>
#include <30. Systems/Rendering_/RenderingSystem.h>
#include <30. Systems/Resource_/ResourceManager.h>
#include <25. Objects\20. Level_\20. Manager\SceneManager.h>
#include <30. Systems/Event_/EventManager.h>
#include <30. Systems/Collision_/CollisionManager.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/00. Public/Public.h>
#include <42. UIs/Details_/Inspector.h>
#include <25. Objects/20. Level_/10. Window/Hierarchy.h>
#include <42. UIs/Assets_/Assets.h>
#include <90. Modules/50. Time_/70. Sources/20. System/System.h>
#include <90. Modules/50. Input_/70. Sources/20. System/System.h>

ENGINE_BEGIN
/* FUNCTIONS */
bool Runner::initialize(HINSTANCE handle)
{   
    TIME::System::Initialize();
    
    RenderingSystem::initialize();
    SoundManager::Init();

#ifdef VERITAS_DEBUG
    VERITAS::UIEnvironment::UIs.push_back(SMART_PTRS::UniquePtr<Hierarchy>{Val<OverloadTag>});
    VERITAS::UIEnvironment::UIs.push_back(SMART_PTRS::UniquePtr<Inspector>{Val<OverloadTag>});
    VERITAS::UIEnvironment::UIs.push_back(SMART_PTRS::UniquePtr<Assets>{Val<OverloadTag>});
    UIManager::Initialize();
#endif

    ResourceManager::Init();
    SceneManager::Init();

    return true;
}

void Runner::update()
{
    MSG msg = { 0 };
    while (msg.message != WM_QUIT)
    {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);

            DispatchMessage(&msg);
        }
        else
        {
            TIME::System::Update();
            
            RenderingSystem::RenderBegin();
            
            CollisionManager::Update();
            SceneManager::Update();
            
#ifdef VERITAS_DEBUG
            ResourceManager::EngineUpdate();
            UIManager::Update();
#endif
            INPUT::System::Update();

            RenderingSystem::RenderEnd();
            
            EventManager::Update();
        }
    }
}

void Runner::shutdown()
{
    SoundManager::End();

#ifdef VERITAS_DEBUG
    UIManager::Shutdown();
#endif
}
ENGINE_END