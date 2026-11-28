#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <shader.h>
#include <compute_shader.h>

#include <iostream>

// This program uses a compute shader to write color values to an image.
// The color values are computed from their image coordinates and shifted horizontally over time.

const unsigned int WINDOW_WIDTH = 800;
const unsigned int WINDOW_HEIGHT = 600;

const unsigned int TEXTURE_WIDTH = 1000;
const unsigned int TEXTURE_HEIGHT = 1000;

float delta_time = 0.0f;
float last_frame = 0.0f;

// Called when the user resizes the window.
void framebufferSizeCallback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void initQuad(unsigned int &vbo, unsigned int &vao)
{
    float vertices[] = {
        // positions // texture coords
        -1.0f, 1.0f, 0.0f, 1.0f,
        -1.0f, -1.0f, 0.0f, 0.0f,
        1.0f, 1.0f, 1.0f, 1.0f,
        1.0f, -1.0f, 1.0f, 0.0f};
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), &vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

int main()
{
    // Initialize and configure GLFW
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // Initialize GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // Register callbacks
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    // Build the shader programs
    ComputeShader compute_shader("texture_scroll.comp");
    Shader screen_shader("screen.vert", "screen.frag");

    unsigned int vbo_quad = 0, vao_quad = 0;
    initQuad(vbo_quad, vao_quad);

    // Query OpenGL limitations and print them
    int max_compute_work_group_count[3];
    int max_compute_work_group_size[3];
    int max_compute_work_group_invocations;

    for (int idx = 0; idx < 3; idx++)
    {
        glGetIntegeri_v(GL_MAX_COMPUTE_WORK_GROUP_COUNT, idx, &max_compute_work_group_count[idx]);
        glGetIntegeri_v(GL_MAX_COMPUTE_WORK_GROUP_SIZE, idx, &max_compute_work_group_size[idx]);
    }
    glGetIntegerv(GL_MAX_COMPUTE_WORK_GROUP_INVOCATIONS, &max_compute_work_group_invocations);

    std::cout << "OpenGL Limitations:" << std::endl;
    std::cout << "Maximum number of work groups in X dimension: " << max_compute_work_group_count[0] << std::endl;
    std::cout << "Maximum number of work groups in Y dimension: " << max_compute_work_group_count[1] << std::endl;
    std::cout << "Maximum number of work groups in Z dimension: " << max_compute_work_group_count[2] << std::endl;
    std::cout << "Maximum size of a work group (local size) in X dimension: " << max_compute_work_group_size[0] << std::endl;
    std::cout << "Maximum size of a work group (local size) in Y dimension: " << max_compute_work_group_size[1] << std::endl;
    std::cout << "Maximum size of a work group (local size) in Z dimension: " << max_compute_work_group_size[2] << std::endl;
    std::cout << "Number of invocations in a single work group that may be dispatched to a compute shader: "
              << max_compute_work_group_invocations << std::endl;

    // Create texture for the compute shader
    unsigned int compute_tex;
    glGenTextures(1, &compute_tex);
    glBindTexture(GL_TEXTURE_2D, compute_tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, TEXTURE_WIDTH, TEXTURE_HEIGHT, 0, GL_RGBA, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    // Bind mipmap level 0 of the texture to image unit 0 to be used in the compute shader.
    glBindImageTexture(0, compute_tex, 0, GL_FALSE, 0, GL_READ_WRITE, GL_RGBA32F);

    screen_shader.use();
    screen_shader.setInt("tex", 0);

    while (!glfwWindowShouldClose(window))
    {
        float current_frame = static_cast<float>(glfwGetTime());
        delta_time = current_frame - last_frame;
        last_frame = current_frame;
        if (delta_time > 0.07f)
            delta_time = 0.07f;

        processInput(window);

        compute_shader.use();
        compute_shader.setFloat("time", current_frame);
        // Launch the compute shader with the specified number of work groups in the x, y, z dimension.
        glDispatchCompute((unsigned int)TEXTURE_WIDTH / 10, (unsigned int)TEXTURE_HEIGHT / 10, 1);

        // Ensure writing to the image has finished before reading from it (before glDrawArrays)
        glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT);

        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Render the image from the compute shader to the screen
        screen_shader.use();
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, compute_tex);
        glBindVertexArray(vao_quad);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glDeleteVertexArrays(1, &vao_quad);
    glDeleteBuffers(1, &vbo_quad);

    glfwTerminate();
    return 0;
}
