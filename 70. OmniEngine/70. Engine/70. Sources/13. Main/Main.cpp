/* INCLUDES */

#include <Environments/Environment.h>
#include <45. Basics/Enums.h>
#include <45. Basics/Types.h>
#include <45. Basics/Defines.h>
#include <13. Main/70. Runner/Runner.h>
#include <30. Systems/Rendering_/RenderingSystem.h>
#include <90. Modules/70. Reflection_/70. Sources/25. Manager/Manager.h>

#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/Unique_/UniquePtr.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/00. Public/Public.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Math/50. Vectors/Vector2.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/Array.h>
#include <90. Modules/50. Input_/70. Sources/20. System/System.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/70. Device/Device.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/20. Level_/20. Manager/SceneManager.h>
#include <70. OmniEngine/70. Engine/70. Sources/30. Systems/Resource_/ResourceManager.h>
/* FDeclare */
ENGINE_USING::RenderingSystem;
ENGINE_USING::Runner;
// ENGINE_USING::WinObjects;

IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

/* FUNCTIONS */
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
#ifdef ENGINE_IMGUI
    if (ImGui_ImplWin32_WndProcHandler(hWnd, message, wParam, lParam))
        return true;
#endif

    /* TODO
    1. OS메세지에서 받는 입력 시스템 쪽으로 동기화.
    2. 화면 크기 변화시 그래픽스 시스템 쪽으로 동기화. */

    /* VARIABLES */
    static constexpr DATA_STRUCTURES::Array<INPUT::KeyType, INPUT::KeyType::Count> keyMap = []()
        {
            DATA_STRUCTURES::Array<INPUT::KeyType, INPUT::KeyType::Count> map{};

            map[VK_LBUTTON] = INPUT::KeyType::LButton;
            map[VK_RBUTTON] = INPUT::KeyType::RButton;

            map[VK_SHIFT] = INPUT::KeyType::Shift;
            map[VK_CONTROL] = INPUT::KeyType::Ctrl;
            map[VK_MENU] = INPUT::KeyType::Alt;
            map[VK_LEFT] = INPUT::  KeyType::Left;
            map[VK_RIGHT] = INPUT::KeyType::Right;

            map['W'] = INPUT::KeyType::W;
            map['A'] = INPUT::KeyType::A;
            map['S'] = INPUT::KeyType::S;
            map['D'] = INPUT::KeyType::D;

            map[VK_F1] = INPUT::KeyType::F1;
            map[VK_F2] = INPUT::KeyType::F2;
            map[VK_F3] = INPUT::KeyType::F3;
            map[VK_F4] = INPUT::KeyType::F4;
            map[VK_F5] = INPUT::KeyType::F5;
            map[VK_F6] = INPUT::KeyType::F6;

            return map;
        }();

    /* Handle */
    switch (message)
    {
    case WM_SIZE:
    {
        if (wParam != SIZE_MINIMIZED)
        {
            if (GRAPHICS::Device::Get())
            {
                int width = LOWORD(lParam);
                int height = HIWORD(lParam);

                RenderingSystem::setResolution(
                    LOWORD(lParam),
                    HIWORD(lParam)
                );
            }
        }

        break;
    }

    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
    {
        if (!(lParam & (1 << 30)))
            INPUT::System::Set(keyMap[wParam], INPUT::InputState::Down);


        if (INPUT::System::Get(INPUT::KeyType::S) == INPUT::InputState::Down &&
            INPUT::System::Get(INPUT::KeyType::Ctrl) == INPUT::InputState::Hold)
        {
            ENGINE::SceneManager::Save();
            ENGINE::ResourceManager::Save();
        }

        break;
    }
    case WM_KEYUP:
    case WM_SYSKEYUP:
    {
        INPUT::System::Set(keyMap[wParam], INPUT::InputState::Up);
        break;
    }

    case WM_MOUSEMOVE:
    {
        INPUT::System::SetMousePos(MATH::Vector2(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)));
        break;
    }
    case WM_LBUTTONDOWN:
    {
        INPUT::System::Set(INPUT::KeyType::LButton, INPUT::InputState::Down);
        break;
    }
    case WM_LBUTTONUP:
    {
        INPUT::System::Set(INPUT::KeyType::LButton, INPUT::InputState::Up);
        break;
    }
    case WM_RBUTTONDOWN:
    {
        INPUT::System::Set(INPUT::KeyType::RButton, INPUT::InputState::Down);
        break;
    }
    case WM_RBUTTONUP:
    {
        INPUT::System::Set(INPUT::KeyType::RButton, INPUT::InputState::Up);
        break;
    }

    case WM_KILLFOCUS:
    {
        INPUT::System::Reset();
        break;
    }

    case WM_SYSCOMMAND:
    {
        if (wParam == SC_KEYMENU)
            return 0;

        break;
    }
    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        switch (wmId)
        {
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        }
        break;
    }
    case WM_DESTROY:
    {
        PostQuitMessage(0);
        break;
    }
    }

    return DefWindowProc(hWnd, message, wParam, lParam);
}

#include <25. Objects\30. Components_\Transform_\Transform.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/12. All/_.h>
#include <90. Modules/80. StringInterning_/70. Sources/40. Tag/Tag.h>
#include <90. Modules/60. Platform_/70. Sources/20. App/App.h>
#include <90. Modules/50. Graphics_/70. Sources/30. Registry/Registry.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/40. GI/60. SwapChain/SwapChain.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/50. Abstraction/Lifecycle.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/70. Device/Device.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/50. RenderTargetView/RenderTargetView.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/55. Texture/Texture.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/50. DepthStencilView/DepthStencilView.h>
#include <90. Modules/50. Graphics_/70. Sources/20. Lifecycle/_.h>
int APIENTRY WinMain(_In_ HINSTANCE hInst, _In_opt_ HINSTANCE hPrevInst, _In_ LPSTR cmdLine, _In_ int cmdShow)
{
#ifdef VERITAS_DEBUG
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    // _CrtSetBreakAlloc(3632);
    int* x = new int;
#endif

    // Platform
    auto window = PLATFORM::App::Register
    (
        PLATFORM::WindowDesc
        {
			"Main",
			"Main",

            1080,
            1700,
            0,
			0,

            LoadIcon(hInst, MAKEINTRESOURCE(IDI_ICON)),
            WndProc,
            hInst,
        }
    );

    // Graphics
    GRAPHICS::Initialize();
    auto swapchain = GRAPHICS::Registry::Register<GRAPHICS::SwapChain>
    (
        "Main",
        GRAPHICS::SwapChainDesc
        {
            window->Get(),
        }
    );
    GRAPHICS::Registry::Register<GRAPHICS::RenderTargetView>
    (
        "Main",
        GRAPHICS::RenderTargetViewDesc
        {
            swapchain->GetBackBuffer(),
        }
    );
    auto depthstencilTarget = GRAPHICS::Registry::Register<GRAPHICS::Texture>
    (
        "MainDepthStencilTarget",
        GRAPHICS::TextureDesc
        {
            D3D11_BIND_DEPTH_STENCIL,
            DXGI_FORMAT_D24_UNORM_S8_UINT,
    
            window->GetHeight(),
            window->GetWidth(),
        }
    );
    GRAPHICS::Registry::Register<GRAPHICS::DepthStencilView>
    (
        "Main",
        GRAPHICS::DepthStencilViewDesc
        {
            depthstencilTarget->Get(),
        }
    );

	VERITAS::UIEnvironment::HWnd = PLATFORM::App::Find("Main")->Get();

    // Engine
    if (Runner::initialize(hInst))
        Runner::update();
    Runner::shutdown();

    GRAPHICS::Shutdown();

    return 0;
}