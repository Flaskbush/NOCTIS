#pragma once

struct GLFWwindow;

namespace Noctis {

class Window {
public:
    Window() = default;
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool Create(int width, int height, const char* title);
    void Destroy();

    void PollEvents() const;
    void SwapBuffers() const;

    [[nodiscard]] bool ShouldClose() const;
    [[nodiscard]] GLFWwindow* GetNativeWindow() const;

private:
    static void GLFWErrorCallback(int error, const char* description);

    GLFWwindow* m_window = nullptr;
    bool m_glfwInitialized = false;
};

}
