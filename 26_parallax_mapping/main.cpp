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

// This program renders a light source and 2 quads that use a parallax map.
// The parallax effect is calculated in the fragment shader in tangent space using parallax occlusion mapping.

// Input options:
// Enable parallax mapping: B Key. Use the parallax map to calculate displaced texture coordinates.
// Adjust parallax scale: Q and E Key. Decrease/ increase parallax scale factor.

const unsigned int WINDOW_WIDTH = 800;
const unsigned int WINDOW_HEIGHT = 600;

Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
float mouse_last_x = WINDOW_WIDTH / 2.0f;
float mouse_last_y = WINDOW_HEIGHT / 2.0f;
bool first_focus = true;

float delta_time = 0.0f;
float last_frame = 0.0f;

bool enable_parallax_map = true;
float parallax_scale = 0.1f;
const float parallax_scale_change_speed = 0.05f;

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

    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
        parallax_scale = glm::max(0.0f, parallax_scale - parallax_scale_change_speed * delta_time);
    else if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        parallax_scale = glm::min(1.0f, parallax_scale + parallax_scale_change_speed * delta_time);
}

void keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_B && action == GLFW_PRESS)
    {
        enable_parallax_map = !enable_parallax_map;
        if (enable_parallax_map)
            std::cout << "Parallax mapping enabled" << std::endl;
        else
            std::cout << "Parallax mapping disabled" << std::endl;
    }
}

void initQuad(unsigned int &vbo, unsigned int &vao)
{
    // vertex positions
    glm::vec3 pos1(-1.0f, 1.0f, 0.0f);
    glm::vec3 pos2(-1.0f, -1.0f, 0.0f);
    glm::vec3 pos3(1.0f, -1.0f, 0.0f);
    glm::vec3 pos4(1.0f, 1.0f, 0.0f);
    // texture coordinates
    glm::vec2 uv1(0.0f, 1.0f);
    glm::vec2 uv2(0.0f, 0.0f);
    glm::vec2 uv3(1.0f, 0.0f);
    glm::vec2 uv4(1.0f, 1.0f);
    // normal vector
    glm::vec3 nm(0.0f, 0.0f, 1.0f);

    // calculate tangent/ bitangent vectors of both triangles
    glm::vec3 tan1, bitan1;
    glm::vec3 tan2, bitan2;
    // triangle 1
    // ----------
    glm::vec3 edge1 = pos2 - pos1;
    glm::vec3 edge2 = pos3 - pos1;
    glm::vec2 delta_uv1 = uv2 - uv1;
    glm::vec2 delta_uv2 = uv3 - uv1;

    float factor = 1.0f / (delta_uv1.x * delta_uv2.y - delta_uv2.x * delta_uv1.y);

    tan1.x = factor * (delta_uv2.y * edge1.x - delta_uv1.y * edge2.x);
    tan1.y = factor * (delta_uv2.y * edge1.y - delta_uv1.y * edge2.y);
    tan1.z = factor * (delta_uv2.y * edge1.z - delta_uv1.y * edge2.z);

    bitan1.x = factor * (-delta_uv2.x * edge1.x + delta_uv1.x * edge2.x);
    bitan1.y = factor * (-delta_uv2.x * edge1.y + delta_uv1.x * edge2.y);
    bitan1.z = factor * (-delta_uv2.x * edge1.z + delta_uv1.x * edge2.z);

    // triangle 2
    // ----------
    edge1 = pos3 - pos1;
    edge2 = pos4 - pos1;
    delta_uv1 = uv3 - uv1;
    delta_uv2 = uv4 - uv1;

    factor = 1.0f / (delta_uv1.x * delta_uv2.y - delta_uv2.x * delta_uv1.y);

    tan2.x = factor * (delta_uv2.y * edge1.x - delta_uv1.y * edge2.x);
    tan2.y = factor * (delta_uv2.y * edge1.y - delta_uv1.y * edge2.y);
    tan2.z = factor * (delta_uv2.y * edge1.z - delta_uv1.y * edge2.z);

    bitan2.x = factor * (-delta_uv2.x * edge1.x + delta_uv1.x * edge2.x);
    bitan2.y = factor * (-delta_uv2.x * edge1.y + delta_uv1.x * edge2.y);
    bitan2.z = factor * (-delta_uv2.x * edge1.z + delta_uv1.x * edge2.z);

    float vertices[] = {
        pos1.x, pos1.y, pos1.z, nm.x, nm.y, nm.z, uv1.x, uv1.y, tan1.x, tan1.y, tan1.z, bitan1.x, bitan1.y, bitan1.z,
        pos2.x, pos2.y, pos2.z, nm.x, nm.y, nm.z, uv2.x, uv2.y, tan1.x, tan1.y, tan1.z, bitan1.x, bitan1.y, bitan1.z,
        pos3.x, pos3.y, pos3.z, nm.x, nm.y, nm.z, uv3.x, uv3.y, tan1.x, tan1.y, tan1.z, bitan1.x, bitan1.y, bitan1.z,

        pos1.x, pos1.y, pos1.z, nm.x, nm.y, nm.z, uv1.x, uv1.y, tan2.x, tan2.y, tan2.z, bitan2.x, bitan2.y, bitan2.z,
        pos3.x, pos3.y, pos3.z, nm.x, nm.y, nm.z, uv3.x, uv3.y, tan2.x, tan2.y, tan2.z, bitan2.x, bitan2.y, bitan2.z,
        pos4.x, pos4.y, pos4.z, nm.x, nm.y, nm.z, uv4.x, uv4.y, tan2.x, tan2.y, tan2.z, bitan2.x, bitan2.y, bitan2.z};

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), &vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 14 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 14 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 14 * sizeof(float), (void *)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, 14 * sizeof(float), (void *)(8 * sizeof(float)));
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(4, 3, GL_FLOAT, GL_FALSE, 14 * sizeof(float), (void *)(11 * sizeof(float)));
    glEnableVertexAttribArray(4);
}

void initCube(unsigned int &vbo, unsigned int &vao)
{
    float cube_vertices[] = {
        -1.0f, -1.0f, -1.0f,
        1.0f, 1.0f, -1.0f,
        1.0f, -1.0f, -1.0f,
        1.0f, 1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f, 1.0f, -1.0f,

        -1.0f, -1.0f, 1.0f,
        1.0f, -1.0f, 1.0f,
        1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f,
        -1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, 1.0f,

        -1.0f, 1.0f, 1.0f,
        -1.0f, 1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f, 1.0f,
        -1.0f, 1.0f, 1.0f,

        1.0f, 1.0f, 1.0f,
        1.0f, -1.0f, -1.0f,
        1.0f, 1.0f, -1.0f,
        1.0f, -1.0f, -1.0f,
        1.0f, 1.0f, 1.0f,
        1.0f, -1.0f, 1.0f,

        -1.0f, -1.0f, -1.0f,
        1.0f, -1.0f, -1.0f,
        1.0f, -1.0f, 1.0f,
        1.0f, -1.0f, 1.0f,
        -1.0f, -1.0f, 1.0f,
        -1.0f, -1.0f, -1.0f,

        -1.0f, 1.0f, -1.0f,
        1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, -1.0f,
        -1.0f, 1.0f, -1.0f,
        -1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f};

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cube_vertices), cube_vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
}

void renderLightCube(const Shader &shader, glm::vec3 light_pos, unsigned int vao)
{
    glm::mat4 model_mat = glm::mat4(1.0f);
    model_mat = glm::translate(model_mat, light_pos);
    model_mat = glm::scale(model_mat, glm::vec3(0.1f));
    shader.setMat4("model", model_mat);
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);
}

int main()
{
    // Initialize and configure GLFW
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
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

    stbi_set_flip_vertically_on_load(true);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glEnable(GL_FRAMEBUFFER_SRGB);

    // Build the shader programs
    Shader lit_shader("lit.vert", "lit.frag");
    Shader light_shader("light.vert", "light.frag");

    unsigned int vbo_quad = 0, vao_quad = 0;
    initQuad(vbo_quad, vao_quad);
    unsigned int vbo_cube = 0, vao_cube = 0;
    initCube(vbo_cube, vao_cube);

    // Set parameters for the perspective projection matrix
    float aspect = (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT;
    float near = 0.1f;
    float far = 100.0f;

    // Point light position
    glm::vec3 light_pos(0.0f, 1.0f, 0.0f);

    unsigned int diffuse_map_bricks = loadTexture("../res/textures/bricks2.jpg", true);
    unsigned int normal_map_bricks = loadTexture("../res/textures/bricks2_normal.jpg");
    unsigned int parallax_map_bricks = loadTexture("../res/textures/bricks2_disp.jpg");
    unsigned int diffuse_map_toy_box = loadTexture("../res/textures/toy_box_diffuse.png", true);
    unsigned int normal_map_toy_box = loadTexture("../res/textures/toy_box_normal.png");
    unsigned int parallax_map_toy_box = loadTexture("../res/textures/toy_box_disp.png");

    lit_shader.use();
    lit_shader.setInt("material.diffuse", 0);
    lit_shader.setInt("material.normal", 1);
    lit_shader.setInt("material.parallax", 2);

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
        glm::vec3 light_color = glm::vec3(1.0f, 1.0f, 1.0f);
        glm::vec3 diffuse_color = light_color * 1.0f;
        glm::vec3 ambient_color = light_color * 0.05f;

        // Render brick wall quad
        glm::mat4 model_mat = glm::mat4(1.0f);
        model_mat = glm::translate(model_mat, glm::vec3(1.5f, 0.0f, -1.5f));
        glm::mat3 normal_mat = glm::transpose(glm::inverse(view_mat * model_mat));
        lit_shader.use();
        lit_shader.setMat4("view", view_mat);
        lit_shader.setMat4("projection", projection_mat);
        lit_shader.setMat4("model", model_mat);
        lit_shader.setMat3("normal", normal_mat);
        lit_shader.setVec3("lightPos", view_mat * glm::vec4(light_pos, 1.0f));
        lit_shader.setVec3("light.ambient", ambient_color);
        lit_shader.setVec3("light.diffuse", diffuse_color);
        lit_shader.setVec3("light.specular", diffuse_color);
        lit_shader.setFloat("light.constant", 1.0f);
        lit_shader.setFloat("light.linear", 0.09f);
        lit_shader.setFloat("light.quadratic", 0.032f);
        lit_shader.setFloat("material.shininess", 64.0f);
        lit_shader.setVec3("material.specular", glm::vec3(0.1f));
        lit_shader.setFloat("parallaxScale", parallax_scale);
        lit_shader.setBool("enableParallaxMap", enable_parallax_map);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, diffuse_map_bricks);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, normal_map_bricks);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, parallax_map_bricks);
        glBindVertexArray(vao_quad);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);

        // Render toy box quad
        model_mat = glm::mat4(1.0f);
        model_mat = glm::translate(model_mat, glm::vec3(-1.5f, 0.0f, -1.5f));
        normal_mat = glm::transpose(glm::inverse(view_mat * model_mat));
        lit_shader.setMat4("model", model_mat);
        lit_shader.setMat3("normal", normal_mat);
        lit_shader.setFloat("material.shininess", 64.0f);
        lit_shader.setVec3("material.specular", glm::vec3(0.1f));
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, diffuse_map_toy_box);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, normal_map_toy_box);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, parallax_map_toy_box);
        glBindVertexArray(vao_quad);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);

        // Render light cube to represent the point light
        light_shader.use();
        light_shader.setVec3("lightColor", light_color);
        light_shader.setMat4("projection", projection_mat);
        light_shader.setMat4("view", view_mat);
        renderLightCube(light_shader, light_pos, vao_cube);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glDeleteVertexArrays(1, &vao_quad);
    glDeleteVertexArrays(1, &vao_cube);
    glDeleteBuffers(1, &vbo_quad);
    glDeleteBuffers(1, &vbo_cube);

    glfwTerminate();
    return 0;
}
