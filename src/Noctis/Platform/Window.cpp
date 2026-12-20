#include "Noctis/Platform/Window.hpp"

#include <GLFW/glfw3.h>

#include <iostream>

namespace Noctis {

Window::~Window() {
    Destroy();
}

bool Window::Create(int width, int height, const char* title) {
    glfwSetErrorCallback(GLFWErrorCallback);

    if (!glfwInit()) {
        std::cerr << "[NOCTIS] Failed to initialize GLFW.\n";
        return false;
    }

    m_glfwInitialized = true;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);

    m_window = glfwCreateWindow(
        width,
        height,
        title,
        nullptr,
        nullptr
    );

    if (!m_window) {
        std::cerr << "[NOCTIS] Failed to create GLFW window.\n";
        Destroy();
        return false;
    }

    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1);

    return true;
}

void Window::Destroy() {
    if (m_window) {
        glfwDestroyWindow(m_window);
        m_window = nullptr;
    }

    if (m_glfwInitialized) {
        glfwTerminate();
        m_glfwInitialized = false;
    }
}

void Window::PollEvents() const {
    glfwPollEvents();
}

void Window::SwapBuffers() const {
    if (m_window) {
        glfwSwapBuffers(m_window);
    }
}

bool Window::ShouldClose() const {
    return !m_window || glfwWindowShouldClose(m_window);
}

GLFWwindow* Window::GetNativeWindow() const {
    return m_window;
}

void Window::GLFWErrorCallback(int error, const char* description) {
    std::cerr << "[GLFW] Error " << error << ": "
              << description << '\n';
}

}

