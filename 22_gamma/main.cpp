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

// In this program, a floor plane and 4 light sources with different light intensities are rendered.
// By pressing the "B" key, the scene can be toggled between sRGB enabled and sRGB disabled (gamma-incorrect).

const unsigned int WINDOW_WIDTH = 800;
const unsigned int WINDOW_HEIGHT = 600;

Camera camera(glm::vec3(0.0f, 1.0f, 5.0f));
float mouse_last_x = WINDOW_WIDTH / 2.0f;
float mouse_last_y = WINDOW_HEIGHT / 2.0f;
bool first_focus = true;

float delta_time = 0.0f;
float last_frame = 0.0f;

bool srgb_enabled = false;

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

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_B && action == GLFW_PRESS)
    {
        srgb_enabled = !srgb_enabled;
        if (srgb_enabled)
        {
            glEnable(GL_FRAMEBUFFER_SRGB);
            std::cout << "sRGB enabled" << std::endl;
        }
        else
        {
            glDisable(GL_FRAMEBUFFER_SRGB);
            std::cout << "sRGB disabled" << std::endl;
        }
    }
}

int main()
{
    // Initialize and configure GLFW
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    // Set the GLFW default framebuffer color attachment as sRGB capable. (Might already be the default on most systems).
    glfwWindowHint(GLFW_SRGB_CAPABLE, GLFW_TRUE);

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
    glfwSetKeyCallback(window, keyCallback);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    // Build the shader programs
    Shader lit_shader("lit.vert", "lit.frag");
    Shader light_shader("light.vert", "light.frag");

    // Define vertex data for 1 cube, containing vertex positions
    float cube_vertices[] = {
        -0.5f, -0.5f, -0.5f,
        0.5f, 0.5f, -0.5f,
        0.5f, -0.5f, -0.5f,
        0.5f, 0.5f, -0.5f,
        -0.5f, -0.5f, -0.5f,
        -0.5f, 0.5f, -0.5f,

        -0.5f, -0.5f, 0.5f,
        0.5f, -0.5f, 0.5f,
        0.5f, 0.5f, 0.5f,
        0.5f, 0.5f, 0.5f,
        -0.5f, 0.5f, 0.5f,
        -0.5f, -0.5f, 0.5f,

        -0.5f, 0.5f, 0.5f,
        -0.5f, 0.5f, -0.5f,
        -0.5f, -0.5f, -0.5f,
        -0.5f, -0.5f, -0.5f,
        -0.5f, -0.5f, 0.5f,
        -0.5f, 0.5f, 0.5f,

        0.5f, 0.5f, 0.5f,
        0.5f, -0.5f, -0.5f,
        0.5f, 0.5f, -0.5f,
        0.5f, -0.5f, -0.5f,
        0.5f, 0.5f, 0.5f,
        0.5f, -0.5f, 0.5f,

        -0.5f, -0.5f, -0.5f,
        0.5f, -0.5f, -0.5f,
        0.5f, -0.5f, 0.5f,
        0.5f, -0.5f, 0.5f,
        -0.5f, -0.5f, 0.5f,
        -0.5f, -0.5f, -0.5f,

        -0.5f, 0.5f, -0.5f,
        0.5f, 0.5f, 0.5f,
        0.5f, 0.5f, -0.5f,
        -0.5f, 0.5f, -0.5f,
        -0.5f, 0.5f, 0.5f,
        0.5f, 0.5f, 0.5f};
    float plane_vertices[] = {
        // positions        // normals        // texture coords
        10.0f, 0.0f, 10.0f, 0.0f, 1.0f, 0.0f, 10.0f, 0.0f,
        -10.0f, 0.0f, -10.0f, 0.0f, 1.0f, 0.0f, 0.0f, 10.0f,
        -10.0f, 0.0f, 10.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,

        10.0f, 0.0f, 10.0f, 0.0f, 1.0f, 0.0f, 10.0f, 0.0f,
        10.0f, 0.0f, -10.0f, 0.0f, 1.0f, 0.0f, 10.0f, 10.0f,
        -10.0f, 0.0f, -10.0f, 0.0f, 1.0f, 0.0f, 0.0f, 10.0f};

    glm::vec3 light_positions[] = {
        glm::vec3(-3.0f, 1.0f, 0.0f),
        glm::vec3(-1.0f, 1.0f, 0.0f),
        glm::vec3(1.0f, 1.0f, 0.0f),
        glm::vec3(3.0f, 1.0f, 0.0f)};
    glm::vec3 light_colors[] = {
        glm::vec3(0.25),
        glm::vec3(0.50),
        glm::vec3(0.75),
        glm::vec3(1.00)};
    unsigned int num_lights = sizeof(light_positions) / sizeof(glm::vec3);

    // Set cube VBO and VAO
    unsigned int vbo_cube = 0, vao_cube = 0;
    glGenVertexArrays(1, &vao_cube);
    glGenBuffers(1, &vbo_cube);
    glBindVertexArray(vao_cube);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_cube);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cube_vertices), cube_vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    // Set plane VBO and VAO
    unsigned int vbo_plane = 0, vao_plane = 0;
    glGenVertexArrays(1, &vao_plane);
    glGenBuffers(1, &vbo_plane);
    glBindVertexArray(vao_plane);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_plane);
    glBufferData(GL_ARRAY_BUFFER, sizeof(plane_vertices), plane_vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glBindVertexArray(0);

    // Set parameters for the perspective projection matrix
    float aspect = (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT;
    float near = 0.1f;
    float far = 100.0f;

    // Load the floor texture once without sRGB support and once with sRGB support.
    unsigned int diffuse_map = loadTexture("../res/textures/wood.png");
    unsigned int diffuse_map_srgb = loadTexture("../res/textures/wood.png", true);
    unsigned int specular_map = loadTexture("../res/textures/wood_specular.png");

    lit_shader.use();
    lit_shader.setInt("material.diffuse", 0);
    lit_shader.setInt("material.specular", 1);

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

        // render plane
        lit_shader.use();
        for (unsigned int i = 0; i < num_lights; i++)
        {
            glm::vec3 light_pos_view = view_mat * glm::vec4(light_positions[i], 1.0f);
            lit_shader.setVec3("lights[" + std::to_string(i) + "].position", light_pos_view);
            glm::vec3 diffuse_color = light_colors[i] * 1.0f;
            glm::vec3 ambient_color = light_colors[i] * 0.0f;
            lit_shader.setVec3("lights[" + std::to_string(i) + "].ambient", ambient_color);
            lit_shader.setVec3("lights[" + std::to_string(i) + "].diffuse", diffuse_color);
            lit_shader.setVec3("lights[" + std::to_string(i) + "].specular", diffuse_color);
            float att_constant = 1.0f;
            float att_linear = 0.018f;
            float att_quadratic = 0.0064f;
            // Use higher light attenuation in the sRGB-enabled scene
            if (srgb_enabled)
            {
                att_linear = 0.09f;
                att_quadratic = 0.032f;
            }
            lit_shader.setFloat("lights[" + std::to_string(i) + "].constant", att_constant);
            lit_shader.setFloat("lights[" + std::to_string(i) + "].linear", att_linear);
            lit_shader.setFloat("lights[" + std::to_string(i) + "].quadratic", att_quadratic);
        }
        lit_shader.setFloat("material.shininess", 32.0f);

        glm::mat4 model_mat = glm::mat4(1.0f);
        glm::mat3 normal_mat = glm::transpose(glm::inverse(view_mat * model_mat));
        lit_shader.setMat4("view", view_mat);
        lit_shader.setMat4("projection", projection_mat);
        lit_shader.setMat4("model", model_mat);
        lit_shader.setMat3("normal", normal_mat);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, srgb_enabled ? diffuse_map_srgb : diffuse_map);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, specular_map);
        glBindVertexArray(vao_plane);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        // render lights
        light_shader.use();
        light_shader.setMat4("projection", projection_mat);
        light_shader.setMat4("view", view_mat);
        glBindVertexArray(vao_cube);
        for (unsigned int i = 0; i < num_lights; i++)
        {
            light_shader.setVec3("lightColor", light_colors[i]);
            model_mat = glm::mat4(1.0f);
            model_mat = glm::translate(model_mat, light_positions[i]);
            model_mat = glm::scale(model_mat, glm::vec3(0.2f));
            light_shader.setMat4("model", model_mat);
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glDeleteVertexArrays(1, &vao_cube);
    glDeleteBuffers(1, &vbo_cube);
    glDeleteVertexArrays(1, &vao_plane);
    glDeleteBuffers(1, &vbo_plane);

    glfwTerminate();
    return 0;
}
