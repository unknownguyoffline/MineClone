#include "Game.hpp"
#include <print>
#include <vulkan/vulkan_core.h>

void Game::OnStart() { mWindow.ToggleFullscreen(); }

void Game::OnUpdate()
{
    static float t = 0;

    float dt = glfwGetTime() - t;
    t = glfwGetTime();

    float speed = 1.f * dt;
    float sensitivity = 12.f * dt;

    static float yaw, pitch;

    if (mHideCursor)
        glfwSetInputMode(mWindow.GetHandle(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    else
        glfwSetInputMode(mWindow.GetHandle(), GLFW_CURSOR, GLFW_CURSOR_NORMAL);

    if (mHideCursor)
    {
        yaw -= mWindow.GetInput().mouse.offset.x * sensitivity;
        pitch -= mWindow.GetInput().mouse.offset.y * sensitivity;

        pitch = glm::clamp(pitch, -89.f, 89.f);

        glm::vec3 front = glm::vec3(0);
        front.x = glm::sin(glm::radians(yaw)) * glm::cos(glm::radians(pitch));
        front.y = glm::sin(glm::radians(pitch));
        front.z = glm::cos(glm::radians(yaw)) * glm::cos(glm::radians(pitch));
        mCamera.SetFront(front);
    }

    static bool f11clicked = false;

    if (mWindow.GetInput().keyboard.f11)
    {
        if (f11clicked == false)
        {
            mWindow.ToggleFullscreen();
        }
        f11clicked = true;
    }
    else
    {
        f11clicked = false;
    }
    if (mWindow.GetInput().keyboard.w)
    {
        glm::vec3 pos = mCamera.GetPosition();
        pos += glm::normalize(mCamera.GetFront() * glm::vec3(1, 0, 1)) * speed;
        mCamera.SetPosition(pos);
    }
    if (mWindow.GetInput().keyboard.s)
    {
        glm::vec3 pos = mCamera.GetPosition();
        pos -= glm::normalize(mCamera.GetFront() * glm::vec3(1, 0, 1)) * speed;
        mCamera.SetPosition(pos);
    }
    if (mWindow.GetInput().keyboard.a)
    {
        glm::vec3 pos = mCamera.GetPosition();
        pos -= glm::normalize(glm::cross(mCamera.GetFront(), mCamera.GetUp())) * speed;
        mCamera.SetPosition(pos);
    }
    if (mWindow.GetInput().keyboard.d)
    {
        glm::vec3 pos = mCamera.GetPosition();
        pos += glm::normalize(glm::cross(mCamera.GetFront(), mCamera.GetUp())) * speed;
        mCamera.SetPosition(pos);
    }
    if (mWindow.GetInput().keyboard.space)
    {
        glm::vec3 pos = mCamera.GetPosition();
        pos += glm::normalize(mCamera.GetUp()) * speed;
        mCamera.SetPosition(pos);
    }
    if (mWindow.GetInput().keyboard.leftShift)
    {
        glm::vec3 pos = mCamera.GetPosition();
        pos -= glm::normalize(mCamera.GetUp()) * speed;
        mCamera.SetPosition(pos);
    }
    if (mWindow.GetInput().keyboard.escape)
    {
        mRunning = false;
    }

    static bool clicked = false;

    if (mWindow.GetInput().keyboard.q)
    {
        if (clicked == false)
        {
            mHideCursor = !mHideCursor;
        }
        clicked = true;
    }
    else
    {
        clicked = false;
    }
    mRenderer.SetCamera(mCamera);
    mRenderer.BeginFrame();
}

void Game::OnEnd() {}

void Game::Initialize()
{
    mWindow.Create(800, 600, "mine");
    mWindow.AddListener(mWindowListener);

    mRenderer.Create(mWindow.GetHandle());
}

void Game::Terminate() { mWindow.Destroy(); }

void Game::Run()
{
    Initialize();
    OnStart();

    while (mRunning)
    {
        PollEvent();
        mWindow.ProcessEvents();

        OnUpdate();
    }

    OnEnd();
    Terminate();
}

void Game::OnEvent(uint32_t eventCode, void *eventData)
{
    switch (eventCode)
    {
    case WINDOW_CLOSE: {
        OnWindowClose();
        break;
    }
    case WINDOW_RESIZE: {
        glm::uvec2 size = *((glm::uvec2 *)(eventData));
        mRenderer.Resize(size.x, size.y);
        mCamera.SetAspectRatio(float(mWindow.GetSize().x) / float(mWindow.GetSize().y));
        break;
    }
    case WINDOW_MONITOR_CHANGE: {
        glm::uvec2 size = mWindow.GetSize();
        mRenderer.Resize(size.x, size.y);
        mCamera.SetAspectRatio(float(mWindow.GetSize().x) / float(mWindow.GetSize().y));
        break;
    }
    }
}

void Game::OnWindowClose() { mRunning = false; }

Game::Game() : mRunning(true), mWindowListener(SET_METHOD_CALLBACK(Game::OnEvent)), mHideCursor(true) {}
Game::~Game() {}
