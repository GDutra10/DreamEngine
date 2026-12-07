#include "Application.h"

#include "Render/RenderViewProvider.h"
#include "Render/OpenGL/OpenGLRenderAPI.h"
#include "../Core/Inputs/Input.h"
#include "../Core/Resources/ResourceManager.h"
#include "../Core/Loggers/Logger.h"
#include "../Core/Systems/InputSystem.h"

using namespace DreamEngine::Core;
using namespace DreamEngine::Core::Inputs;
using namespace DreamEngine::Core::Loggers;
using namespace DreamEngine::Core::Resources;
using namespace DreamEngine::Core::Render::OpenGL;
using namespace DreamEngine::Core::Systems;

bool Application::m_sFirstMouseCallback = true;
float Application::m_sMouseLastX = 0.0f;
float Application::m_sMouseLastY = 0.0f;

Application& Application::Instance()
{
    static Application application;

    return application;
}

bool Application::Run(Game* game, ApplicationOptions& options)
{
    try
    {
        SetRenderAPI(options.renderType);

        if (m_renderAPI == nullptr)
            throw std::exception("Render is null!");

        GLFWInit();
        InitializeWindow(options);

        glfwMakeContextCurrent(m_window);

        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
            throw std::exception("Failed to initialized GLAD");

        if (game->hasScriptEngine)
        {
            Logger::LogDebug<Application>("Initializing scripting subsystem");

            m_scriptEngine = new ScriptEngine(options.scriptEngineOptions);

            if (!m_scriptEngine->Initialize())
            {
                delete m_scriptEngine;
                m_scriptEngine = nullptr;

                throw std::runtime_error("Failed to initialize scripting subsystem");
            }

            const auto& initialAssemblyPath = options.scriptEngineOptions.initialAssemblyPath;

            if (!initialAssemblyPath.empty())
            {
                if (!m_scriptEngine->LoadAssembly(initialAssemblyPath.string()))
                {
                    delete m_scriptEngine;
                    m_scriptEngine = nullptr;

                    throw std::runtime_error("Could not load initial gameplay assembly: " + initialAssemblyPath.string());
                }
            }
        }

        m_game = game;
        m_renderPipeline->Initialize(m_renderAPI, m_window, options.windowConfiguration.width, options.windowConfiguration.height, options.defaultRenderMask);

        // Request startup scene
        if (m_game->GetActiveScene() == nullptr)
        {
            if (!m_game->ChangeActiveScene())
                throw std::runtime_error("Could not initialize startup scene");
        }

        while (true)
        {
            if (glfwWindowShouldClose(m_window))
                break;

            // Process pending scene transition
            m_game->ProcessPendingSceneChange();

            Scene* currentScene = m_game->GetActiveScene();

            if (currentScene == nullptr)
                throw std::runtime_error("No active scene");

            // update window size
            glfwGetWindowSize(m_window, &options.windowConfiguration.width, &options.windowConfiguration.height);

            m_game->width = options.windowConfiguration.width;
            m_game->height = options.windowConfiguration.height;

            // show cursor
            glfwSetInputMode(m_window, GLFW_CURSOR, currentScene->GetShowCursor() ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED);

            // per-frame time logic
            const float currentFrame = static_cast<float>(glfwGetTime());
            m_deltaTime = currentFrame - m_lastFrame;
            m_lastFrame = currentFrame;

            // update scene and entities
            currentScene->Update(m_deltaTime);

            // render
            if (const int isMinimized = glfwGetWindowAttrib(m_window, GLFW_ICONIFIED); !isMinimized)
            {
                int displayW, displayH;
                glfwGetFramebufferSize(m_window, &displayW, &displayH);

                game->width = displayW;
                game->height = displayH;

                for (RenderView* renderView : RenderViewProvider::GetAll())
                {
                    // default framebuffer
                    if (renderView->frameBuffer == nullptr)
                    {
                        renderView->width = displayW;
                        renderView->height = displayH;
                    }

                    m_renderPipeline->Render(currentScene, *renderView);
                }
            }

            glfwSwapBuffers(m_window);
            glfwPollEvents();
        }

        UiManager::Shutdown();
        glfwTerminate();

        return true;
    }
    catch (const std::exception& e)
    {
        std::string exception = e.what();
        Logger::LogError<Application>("Exception: " + exception);
        glfwTerminate();

        return false;
    }
}

GLFWwindow* Application::GetWindow() const
{
    return m_window;
}

void Application::Close() const
{
    glfwSetWindowShouldClose(m_window, GLFW_TRUE);
}

//void Application::Run(const int width, const int height, const std::string& name, RenderType renderType)
//{
//    // TODO: get from embeded dll
//    Game* game = nullptr;
//
//    Run(width, height, name, renderType, game, {});
//}

void Application::SetRenderAPI(const RenderType renderType)
{
    m_renderPipeline = new RenderPipeline();
    m_renderType = renderType;

    switch (renderType)
    {
        case RenderType::openGL:
            m_renderAPI = new OpenGLRenderAPI();
            break;
        case RenderType::vulkan:
        case RenderType::none:
        default: 
            break;
    }
}

void Application::GLFWInit()
{
    if (glfwInit() != GLFW_TRUE)
        throw std::runtime_error("Failed to initialize GLFW");

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, true);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
}

void Application::InitializeWindow(const ApplicationOptions& options)
{
    m_window = glfwCreateWindow(options.windowConfiguration.width, options.windowConfiguration.height, options.windowConfiguration.title.data(), nullptr, nullptr);

    if (m_window == nullptr)
        throw std::exception("Window is null");

    glfwMakeContextCurrent(m_window);
    glfwSetFramebufferSizeCallback(m_window, FrameBufferSizeCallback);
    /*glfwSetScrollCallback(m_window, ScrollCallback);*/
    glfwSetCursorPosCallback(m_window, MousePositionCallback);
    glfwSetMouseButtonCallback(m_window, MouseButtonCallback);
    glfwSetKeyCallback(m_window, KeyCallback);

    // tell GLFW to capture our mouse
    glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    glfwPollEvents();

    switch (options.windowConfiguration.mode)
    {
        case WindowMode::Windowed:
        {
            glfwWindowHint(GLFW_DECORATED, GLFW_TRUE);
            glfwSetWindowMonitor(m_window, nullptr, 0, 0, options.windowConfiguration.width, options.windowConfiguration.height, 0);
            break;
        }
        case WindowMode::Borderless:
        {
            glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);
            glfwSetWindowMonitor(m_window, nullptr, 0, 0, options.windowConfiguration.width, options.windowConfiguration.height, 0);
            break;
        }
        case WindowMode::Fullscreen:
        {
            glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);

            GLFWmonitor* monitor = glfwGetPrimaryMonitor();
            const GLFWvidmode* mode = glfwGetVideoMode(monitor);

            glfwSetWindowMonitor(m_window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
            break;
        }
        default:
            throw std::exception("Window mode not implemented");
    }
}

bool Application::GetIsFocused() const
{
    return glfwGetWindowAttrib(m_window, GLFW_FOCUSED);
}

void Application::MousePositionCallback(GLFWwindow* window, double xPosIn, double yPosIn)
{
    const auto xPos = static_cast<float>(xPosIn);
    const auto yPos = static_cast<float>(yPosIn);

    if (m_sFirstMouseCallback)
    {
        m_sMouseLastX = xPos;
        m_sMouseLastY = yPos;
        m_sFirstMouseCallback = false;
    }

    const float xOffset = xPos - m_sMouseLastX;
    const float yOffset = m_sMouseLastY - yPos;  // reversed since y-coordinates go from bottom to top

    m_sMouseLastX = xPos;
    m_sMouseLastY = yPos;

    UiManager::ProcessMouseMove(static_cast<int>(xPos), static_cast<int>(yPos));
    InputSystem::SetMousePosition({xOffset, yOffset});
}

void Application::MouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
    UiManager::ProcessMouseButton(button, action, mods);
    InputSystem::SetMouseButton(GetMouseButtonByGLFW(button), GetIsButtonDown(action));
}

void Application::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    UiManager::ProcessKey(key, scancode, action, mods);
    InputSystem::SetKey(GetKeyByGLFWKey(key), GetIsButtonDown(action));
}

void Application::FrameBufferSizeCallback(GLFWwindow* window, const int width, const int height)
{
    //Application::Instance().GetRenderAPI()->RescaleFrameBuffers(width, height);
}

MouseButton Application::GetMouseButtonByGLFW(const int mouseButton)
{
    switch (mouseButton)
    {
        case GLFW_MOUSE_BUTTON_1:
            return MOUSE_BUTTON_LEFT;
        case GLFW_MOUSE_BUTTON_2:
            return MOUSE_BUTTON_RIGHT;
        case GLFW_MOUSE_BUTTON_3:
            return MOUSE_BUTTON_MIDDLE;
        case GLFW_MOUSE_BUTTON_4:
            return MOUSE_BUTTON_4;
        case GLFW_MOUSE_BUTTON_5:
            return MOUSE_BUTTON_5;
        case GLFW_MOUSE_BUTTON_6:
            return MOUSE_BUTTON_6;
        case GLFW_MOUSE_BUTTON_7:
            return MOUSE_BUTTON_7;
        case GLFW_MOUSE_BUTTON_8:
            return MOUSE_BUTTON_8;
        default:
        {
            throw std::exception("Mouse not mapped");
            return UNKNOW;
        }
    }
}

Key Application::GetKeyByGLFWKey(const int key)
{
    switch (key)
    {
        case GLFW_KEY_KP_0:
            return KP_NUM_0;
        case GLFW_KEY_KP_1:
            return KP_NUM_1;
        case GLFW_KEY_KP_2:
            return KP_NUM_2;
        case GLFW_KEY_KP_3:
            return KP_NUM_3;
        case GLFW_KEY_KP_4:
            return KP_NUM_4;
        case GLFW_KEY_KP_5:
            return KP_NUM_5;
        case GLFW_KEY_KP_6:
            return KP_NUM_6;
        case GLFW_KEY_KP_7:
            return KP_NUM_7;
        case GLFW_KEY_KP_8:
            return KP_NUM_8;
        case GLFW_KEY_KP_9:
            return KP_NUM_9;
        case GLFW_KEY_0:
            return NUM_0;
        case GLFW_KEY_1:
            return NUM_1;
        case GLFW_KEY_2:
            return NUM_2;
        case GLFW_KEY_3:
            return NUM_3;
        case GLFW_KEY_4:
            return NUM_4;
        case GLFW_KEY_5:
            return NUM_5;
        case GLFW_KEY_6:
            return NUM_6;
        case GLFW_KEY_7:
            return NUM_7;
        case GLFW_KEY_8:
            return NUM_8;
        case GLFW_KEY_9:
            return NUM_9;
        case GLFW_KEY_A:
            return A;
        case GLFW_KEY_B:
            return B;
        case GLFW_KEY_C:
            return C;
        case GLFW_KEY_D:
            return D;
        case GLFW_KEY_E:
            return E;
        case GLFW_KEY_F:
            return F;
        case GLFW_KEY_G:
            return G;
        case GLFW_KEY_H:
            return H;
        case GLFW_KEY_I:
            return I;
        case GLFW_KEY_J:
            return J;
        case GLFW_KEY_K:
            return K;
        case GLFW_KEY_L:
            return L;
        case GLFW_KEY_M:
            return M;
        case GLFW_KEY_N:
            return N;
        case GLFW_KEY_O:
            return O;
        case GLFW_KEY_P:
            return P;
        case GLFW_KEY_Q:
            return Q;
        case GLFW_KEY_R:
            return R;
        case GLFW_KEY_S:
            return S;
        case GLFW_KEY_T:
            return T;
        case GLFW_KEY_U:
            return U;
        case GLFW_KEY_V:
            return V;
        case GLFW_KEY_W:
            return W;
        case GLFW_KEY_X:
            return X;
        case GLFW_KEY_Y:
            return Y;
        case GLFW_KEY_Z:
            return Z;
        case GLFW_KEY_F1:
            return F1;
        case GLFW_KEY_F2:
            return F2;
        case GLFW_KEY_F3:
            return F3;
        case GLFW_KEY_F4:
            return F4;
        case GLFW_KEY_F5:
            return F5;
        case GLFW_KEY_F6:
            return F6;
        case GLFW_KEY_F7:
            return F7;
        case GLFW_KEY_F8:
            return F8;
        case GLFW_KEY_F9:
            return F9;
        case GLFW_KEY_F10:
            return F10;
        case GLFW_KEY_F11:
            return F11;
        case GLFW_KEY_F12:
            return F12;
        case GLFW_KEY_LEFT_ALT:
            return LEFT_ALT;
        case GLFW_KEY_RIGHT_ALT:
            return RIGHT_ALT;
        case GLFW_KEY_LEFT_CONTROL:
            return LEFT_CONTROL;
        case GLFW_KEY_RIGHT_CONTROL:
            return RIGHT_CONTROL;
        case GLFW_KEY_LEFT_SHIFT:
            return LEFT_SHIFT;
        case GLFW_KEY_RIGHT_SHIFT:
            return RIGHT_SHIFT;
        case GLFW_KEY_TAB:
            return TAB;
        case GLFW_KEY_SPACE:
            return SPACE;
        case GLFW_KEY_ESCAPE:
            return ESCAPE;
        case GLFW_KEY_BACKSPACE:
            return BACKSPACE;
        case GLFW_KEY_SLASH:
            return SLASH;
        case GLFW_KEY_BACKSLASH:
            return BACKSLASH;
        case GLFW_KEY_CAPS_LOCK:
            return CAPS_LOCK;
        case GLFW_KEY_ENTER:
            return ENTER;
        case GLFW_KEY_APOSTROPHE:
            return APOSTROPHE;
        case GLFW_KEY_COMMA:
            return COMMA;
        case GLFW_KEY_INSERT:
            return INSERT;
        case GLFW_KEY_DELETE:
            return DELETE;
        case GLFW_KEY_HOME:
            return HOME;
        case GLFW_KEY_END:
            return END;
        case GLFW_KEY_PAGE_UP:
            return PAGE_UP;
        case GLFW_KEY_PAGE_DOWN:
            return PAGE_DOWN;
        case GLFW_KEY_PRINT_SCREEN:
            return PRINT_SCREEN;
        case GLFW_KEY_SCROLL_LOCK:
            return SCROLL_LOCK;
        case GLFW_KEY_PAUSE:
            return PAUSE;
        case GLFW_KEY_UP:
            return UP;
        case GLFW_KEY_DOWN:
            return DOWN;
        case GLFW_KEY_LEFT:
            return LEFT;
        case GLFW_KEY_RIGHT:
            return RIGHT;
        case GLFW_KEY_EQUAL:
            return EQUAL;
        case GLFW_KEY_GRAVE_ACCENT:
            return GRAVE_ACCENT;
        case GLFW_KEY_SEMICOLON:
            return SEMICOLON;
        case GLFW_KEY_MINUS:
            return MINUS;
        case GLFW_KEY_LEFT_BRACKET:
            return LEFT_BRACKET;
        case GLFW_KEY_RIGHT_BRACKET:
            return RIGHT_BRACKET;
        case GLFW_KEY_PERIOD:
            return PERIOD;
        case GLFW_KEY_WORLD_1:
            return WORLD_1;
        case GLFW_KEY_WORLD_2:
            return WORLD_2;
        default:
        {
            Logger::LogWarning<Application>("Key '" + std::to_string(key) + "' not mapped!");
            //throw std::exception("Key not mapped");
            return Key::UNKONOW;
        }
    }
}

bool Application::GetIsButtonDown(const int action)
{
    switch (action)
    {
        case GLFW_PRESS:
            return true;
        case GLFW_RELEASE:
        default:
            return false;
    }
}
