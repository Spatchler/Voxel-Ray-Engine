#pragma once
#include <print>
#include <functional>

#include <glad/glad.h> 
#include <GLFW/glfw3.h>
#include <cstdlib>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace RTVE {
  class Window {
  public:
    static Window& get() {
      static Window sInstance;
      return sInstance;
    }
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(Window&&) = delete;

    void setTitle(const char* pTitle) { glfwSetWindowTitle(mWindow, pTitle); }
    ~Window() { glfwDestroyWindow(mWindow); }

    void setClearColor(const glm::vec4& pClearColor) { mClearColor = pClearColor; }
    void clear();
    void swapBuffers() { glfwSwapBuffers(mWindow); }
    void pollEvents() { glfwPollEvents(); }
    void captureCursor() { glfwSetInputMode(mWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED); }
    void uncaptureCursor() { glfwSetInputMode(mWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL); }
    bool isCursorCaptured() { return glfwGetInputMode(mWindow, GLFW_CURSOR) == GLFW_CURSOR_DISABLED; }

    int getKeyGLFW(int pKey) { return glfwGetKey(mWindow, pKey); }

    bool shouldWindowClose() { return glfwWindowShouldClose(mWindow); }

    void setViewportSize(glm::vec2 pSize);
    void updateViewportSize();
    glm::vec2 getSize() { return mSize; }

    double getTime() { return glfwGetTime(); }

    std::function<void(glm::vec2)> mouseCallback { [](glm::vec2 pOffset){} };
    std::function<void(glm::vec2)> framebufferSizeCallback { [](glm::vec2 pSize){} };
    std::function<void(double)> scrollCallback { [](double pOffset){} };
  private:
    static void GLFWframebufferSizeCallback(GLFWwindow* pWindow, int pWidth, int pHeight) { Window::get().setViewportSize({pWidth, pHeight}); }
    static void GLFWmouseCallback(GLFWwindow* pWindow, double pX, double pY) { Window::get().mouseCallback({pX, pY}); }
    static void GLFWscrollCallback(GLFWwindow* pWindow, double pXoffset, double pYoffset) { Window::get().scrollCallback(pYoffset); }
    Window();

    glm::vec2 mSize;
    glm::vec4 mClearColor = glm::vec4(0.f, 0.f, 0.f, 1.f);

    GLFWwindow* mWindow = NULL;
  };
}

