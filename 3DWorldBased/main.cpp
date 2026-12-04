#include <glad/glad.h>      // ALWAYS before GLFW
#include <GLFW/glfw3.h>
#include <iostream>

int main()
{
    // 1. Start GLFW + ask for OpenGL 3.3 Core
    if (!glfwInit()) {
        std::cout << "Failed to init GLFW\n";
        return -1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // 2. Create window
    GLFWwindow* window = glfwCreateWindow(1280, 720, "3D World", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // 3. Load GLAD (after context is current)
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to init GLAD\n";
        return -1;
    }

    glViewport(0, 0, 1280, 720);

    // 4. Render loop
    while (!glfwWindowShouldClose(window))
    {
        // input
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

        // draw
        glClearColor(0.05f, 0.05f, 0.12f, 1.0f);   // dark night blue
        glClear(GL_COLOR_BUFFER_BIT);

        // show + events
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // 5. Cleanup
    glfwTerminate();
    return 0;
}