#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <shader.h>
#include <camera.h>
#include <model.h>
#include <utils.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <iostream>

// This program shows 3 concepts that can be implemented with the geometry shader:
// 1. Drawing a house consisting of 3 triangles by generating vertices in the geometry shader
// that takes point primitives as input.
// 2. Exploding a model by translating each vertex along the face normal vector in the geometry shader.
// 3. Displaying the normal vectors of a model by generating an additional vertex in the geometry shader
// to create line primitives that go along the normal vectors.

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

    // Build the shader programs
    Shader house_shader("house.vert", "house.frag", "house.geom");
    Shader explode_shader("explode.vert", "model.frag", "explode.geom");
    Shader normals_shader("normals.vert", "normals.frag", "normals.geom");
    Shader model_shader("model.vert", "model.frag");

    Model nanosuit("../res/models/nanosuit/nanosuit.obj");

    // Define vertex data for 4 points, containing position and color
    float points[] = {
        // position  // color
        -0.5f, 0.5f, 1.0f, 0.0f, 0.0f, // top-left
        0.5f, 0.5f, 0.0f, 1.0f, 0.0f,  // top-right
        0.5f, -0.5f, 0.0f, 0.0f, 1.0f, // bottom-right
        -0.5f, -0.5f, 1.0f, 1.0f, 0.0f // bottom-left
    };

    // Set points VBO and VAO
    unsigned int vbo_points = 0, vao_points = 0;
    glGenVertexArrays(1, &vao_points);
    glGenBuffers(1, &vbo_points);
    glBindVertexArray(vao_points);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_points);
    glBufferData(GL_ARRAY_BUFFER, sizeof(points), points, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);

    // Set parameters for the perspective projection matrix
    float aspect = (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT;
    float near = 0.1f;
    float far = 100.0f;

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

        // Draw houses
        house_shader.use();
        house_shader.setMat4("view", view_mat);
        house_shader.setMat4("projection", projection_mat);
        glm::mat4 model_mat = glm::mat4(1.0f);
        model_mat = glm::translate(model_mat, glm::vec3(-2.0f, 0.0f, 0.0f));
        house_shader.setMat4("model", model_mat);
        glBindVertexArray(vao_points);
        glDrawArrays(GL_POINTS, 0, 4);

        // Draw exploding model
        explode_shader.use();
        explode_shader.setMat4("view", view_mat);
        explode_shader.setMat4("projection", projection_mat);
        model_mat = glm::mat4(1.0f);
        model_mat = glm::translate(model_mat, glm::vec3(0.2f, -0.4f, 0.0f));
        model_mat = glm::scale(model_mat, glm::vec3(0.1f));
        explode_shader.setMat4("model", model_mat);
        explode_shader.setFloat("time", static_cast<float>(glfwGetTime()));
        nanosuit.draw(explode_shader);

        // Draw model normally
        model_shader.use();
        model_mat = glm::mat4(1.0f);
        model_mat = glm::translate(model_mat, glm::vec3(2.0f, -0.4f, 0.0f));
        model_mat = glm::scale(model_mat, glm::vec3(0.1f));
        glm::mat3 normal_mat = glm::transpose(glm::inverse(view_mat * model_mat));
        model_shader.setMat4("view", view_mat);
        model_shader.setMat4("projection", projection_mat);
        model_shader.setMat4("model", model_mat);
        nanosuit.draw(model_shader);

        // Draw model normal vectors
        normals_shader.use();
        normals_shader.setMat4("view", view_mat);
        normals_shader.setMat4("projection", projection_mat);
        normals_shader.setMat4("model", model_mat);
        normals_shader.setMat3("normal", normal_mat);
        nanosuit.draw(normals_shader);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glDeleteVertexArrays(1, &vao_points);
    glDeleteBuffers(1, &vbo_points);
    nanosuit.deallocate();

    glfwTerminate();
    return 0;
}
