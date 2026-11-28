#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <shader.h>
#include <camera.h>
#include <utils.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <iostream>

// This program renders 2 cubes on a plane.
// The object's vertex data contains triangle primitives with counter-clockwise winding order so face culling can be used.

const unsigned int WINDOW_WIDTH = 800;
const unsigned int WINDOW_HEIGHT = 600;

Camera camera(glm::vec3(0.0f, 0.0f, 4.0f));
float mouse_last_x = WINDOW_WIDTH / 2.0f;
float mouse_last_y = WINDOW_HEIGHT / 2.0f;
bool first_focus = true;

float delta_time = 0.0f;
float last_frame = 0.0f;

// Called when the user resizes the window.
void framebufferSizeCallback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

// Called when the mouse moves.
void mouseCallback(GLFWwindow *window, double x_pos_in, double y_pos_in)
{
    float x_pos = static_cast<float>(x_pos_in);
    float y_pos = static_cast<float>(y_pos_in);

    if (first_focus)
    {
        mouse_last_x = x_pos;
        mouse_last_y = y_pos;
        first_focus = false;
    }

    float x_offset = x_pos - mouse_last_x;
    float y_offset = mouse_last_y - y_pos;

    mouse_last_x = x_pos;
    mouse_last_y = y_pos;

    camera.processMouseMovement(x_offset, y_offset);
}

// Called when the mouse scroll wheel moves.
void scrollCallback(GLFWwindow *window, double x_offset, double y_offset)
{
    camera.processMouseScroll(static_cast<float>(y_offset));
}

void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    Camera::CamMoveDir forward_backward = Camera::NO_DIR;
    Camera::CamMoveDir left_right = Camera::NO_DIR;
    Camera::CamMoveDir up_down = Camera::NO_DIR;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        forward_backward = Camera::FORWARD;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        if (forward_backward == Camera::NO_DIR)
            forward_backward = Camera::BACKWARD;
        else
            forward_backward = Camera::NO_DIR;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        left_right = Camera::LEFT;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        if (left_right == Camera::NO_DIR)
            left_right = Camera::RIGHT;
        else
            left_right = Camera::NO_DIR;
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        up_down = Camera::UP;
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
        if (up_down == Camera::NO_DIR)
            up_down = Camera::DOWN;
        else
            up_down = Camera::NO_DIR;
    camera.processKeyboard(delta_time, forward_backward, left_right, up_down);
}

int main()
{
    // Initialize and configure GLFW
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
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
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // Initialize GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // Register callbacks
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetCursorPosCallback(window, mouseCallback);
    glfwSetScrollCallback(window, scrollCallback);

    stbi_set_flip_vertically_on_load(true);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    // Build the shader program
    Shader shader("shader.vert", "shader.frag");

    // Define vertex data for 1 cube, containing vertex positions and texture coordinates
    float cube_vertices[] = {
        // back face (as seen from viewer facing front face)
        -0.5f,
        -0.5f,
        -0.5f,
        0.0f,
        0.0f, // bottom-left
        0.5f,
        0.5f,
        -0.5f,
        1.0f,
        1.0f, // top-right
        0.5f,
        -0.5f,
        -0.5f,
        1.0f,
        0.0f, // bottom-right
        0.5f,
        0.5f,
        -0.5f,
        1.0f,
        1.0f, // top-right
        -0.5f,
        -0.5f,
        -0.5f,
        0.0f,
        0.0f, // bottom-left
        -0.5f,
        0.5f,
        -0.5f,
        0.0f,
        1.0f, // top-left
        // front face (as seen from viewer facing front face)
        -0.5f,
        -0.5f,
        0.5f,
        0.0f,
        0.0f, // bottom-left
        0.5f,
        -0.5f,
        0.5f,
        1.0f,
        0.0f, // bottom-right
        0.5f,
        0.5f,
        0.5f,
        1.0f,
        1.0f, // top-right
        0.5f,
        0.5f,
        0.5f,
        1.0f,
        1.0f, // top-right
        -0.5f,
        0.5f,
        0.5f,
        0.0f,
        1.0f, // top-left
        -0.5f,
        -0.5f,
        0.5f,
        0.0f,
        0.0f, // bottom-left
        // left face (as seen from viewer facing left face)
        -0.5f,
        0.5f,
        0.5f,
        1.0f,
        0.0f, // top-right
        -0.5f,
        0.5f,
        -0.5f,
        1.0f,
        1.0f, // top-left
        -0.5f,
        -0.5f,
        -0.5f,
        0.0f,
        1.0f, // bottom-left
        -0.5f,
        -0.5f,
        -0.5f,
        0.0f,
        1.0f, // bottom-left
        -0.5f,
        -0.5f,
        0.5f,
        0.0f,
        0.0f, // bottom-right
        -0.5f,
        0.5f,
        0.5f,
        1.0f,
        0.0f, // top-right
        // right face (as seen from viewer facing right face)
        0.5f,
        0.5f,
        0.5f,
        1.0f,
        0.0f, // top-left
        0.5f,
        -0.5f,
        -0.5f,
        0.0f,
        1.0f, // bottom-right
        0.5f,
        0.5f,
        -0.5f,
        1.0f,
        1.0f, // top-right
        0.5f,
        -0.5f,
        -0.5f,
        0.0f,
        1.0f, // bottom-right
        0.5f,
        0.5f,
        0.5f,
        1.0f,
        0.0f, // top-left
        0.5f,
        -0.5f,
        0.5f,
        0.0f,
        0.0f, // bottom-left
        // bottom face (as seen from viewer facing front face)
        -0.5f,
        -0.5f,
        -0.5f,
        0.0f,
        1.0f, // top-left
        0.5f,
        -0.5f,
        -0.5f,
        1.0f,
        1.0f, // top-right
        0.5f,
        -0.5f,
        0.5f,
        1.0f,
        0.0f, // bottom-right
        0.5f,
        -0.5f,
        0.5f,
        1.0f,
        0.0f, // bottom-right
        -0.5f,
        -0.5f,
        0.5f,
        0.0f,
        0.0f, // bottom-left
        -0.5f,
        -0.5f,
        -0.5f,
        0.0f,
        1.0f, // top-left
        // top face (as seen from viewer facing front face)
        -0.5f,
        0.5f,
        -0.5f,
        0.0f,
        1.0f, // top-left
        0.5f,
        0.5f,
        0.5f,
        1.0f,
        0.0f, // bottom-right
        0.5f,
        0.5f,
        -0.5f,
        1.0f,
        1.0f, // top-right
        -0.5f,
        0.5f,
        -0.5f,
        0.0f,
        1.0f, // top-left
        -0.5f,
        0.5f,
        0.5f,
        0.0f,
        0.0f, // bottom-left
        0.5f,
        0.5f,
        0.5f,
        1.0f,
        0.0f, // bottom-right
    };
    float plane_vertices[] = {
        5.0f,
        0.0f,
        5.0f,
        2.0f,
        0.0f, // bottom-right
        -5.0f,
        0.0f,
        -5.0f,
        0.0f,
        2.0f, // top-left
        -5.0f,
        0.0f,
        5.0f,
        0.0f,
        0.0f, // bottom-left

        5.0f,
        0.0f,
        5.0f,
        2.0f,
        0.0f, // bottom-right
        5.0f,
        0.0f,
        -5.0f,
        2.0f,
        2.0f, // top-right
        -5.0f,
        0.0f,
        -5.0f,
        0.0f,
        2.0f, // top-left
    };

    glm::vec3 cube_positions[] = {
        glm::vec3(-1.0f, 0.01f, -1.0f),
        glm::vec3(2.0f, 0.01f, 0.0f)};
    unsigned int num_cubes = sizeof(cube_positions) / sizeof(glm::vec3);
    glm::vec3 plane_position = glm::vec3(0.0f, -0.5f, 0.0f);

    // Set cube VBO and VAO
    unsigned int vbo_cube = 0, vao_cube = 0;
    glGenVertexArrays(1, &vao_cube);
    glGenBuffers(1, &vbo_cube);
    glBindVertexArray(vao_cube);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_cube);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cube_vertices), cube_vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);

    // Set plane VBO and VAO
    unsigned int vbo_plane = 0, vao_plane = 0;
    glGenVertexArrays(1, &vao_plane);
    glGenBuffers(1, &vbo_plane);
    glBindVertexArray(vao_plane);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_plane);
    glBufferData(GL_ARRAY_BUFFER, sizeof(plane_vertices), plane_vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);

    // Set parameters for the perspective projection matrix
    float aspect = (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT;
    float near = 0.1f;
    float far = 100.0f;

    // Load textures
    unsigned int cube_texture = loadTexture("../res/textures/marble.jpg");
    unsigned int plane_texture = loadTexture("../res/textures/metal.png");

    shader.use();
    shader.setInt("texture1", 0);

    while (!glfwWindowShouldClose(window))
    {
        float current_frame = static_cast<float>(glfwGetTime());
        delta_time = current_frame - last_frame;
        last_frame = current_frame;
        if (delta_time > 0.07f)
            delta_time = 0.07f;

        processInput(window);

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 view_mat = camera.getViewMatrix();
        glm::mat4 projection_mat = glm::perspective(camera.Fov, aspect, near, far);

        shader.use();
        shader.setMat4("view", view_mat);
        shader.setMat4("projection", projection_mat);

        // Render plane
        glBindVertexArray(vao_plane);
        glBindTexture(GL_TEXTURE_2D, plane_texture);
        glm::mat4 model_mat = glm::mat4(1.0f);
        model_mat = glm::translate(model_mat, plane_position);
        shader.setMat4("model", model_mat);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        // Render cubes
        glBindVertexArray(vao_cube);
        glBindTexture(GL_TEXTURE_2D, cube_texture);
        for (unsigned int i = 0; i < num_cubes; i++)
        {
            glm::mat4 model_mat = glm::mat4(1.0f);
            model_mat = glm::translate(model_mat, cube_positions[i]);
            shader.setMat4("model", model_mat);
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glDeleteVertexArrays(1, &vao_cube);
    glDeleteVertexArrays(1, &vao_plane);
    glDeleteBuffers(1, &vbo_cube);
    glDeleteBuffers(1, &vbo_plane);

    glfwTerminate();
    return 0;
}
