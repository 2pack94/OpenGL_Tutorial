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

// This program has multiple bright lights an lit objects.
// Multiple iterations of two-pass Gaussian blur are used to implement Bloom.
// The scene's color buffer, bright light color buffer and the 2 ping-pong color buffers are floating point buffers
// to support HDR.

// Input options:
// Enable Bloom: B Key. Enable Bloom by adding the blur color buffer values to the normal scene color buffer values.
// Bloom Iterations: Q and E Key. Decrease/ increase iterations used for blurring the blur color buffers.

const unsigned int WINDOW_WIDTH = 800;
const unsigned int WINDOW_HEIGHT = 600;

Camera camera(glm::vec3(0.0f, 0.5f, 4.0f));
float mouse_last_x = WINDOW_WIDTH / 2.0f;
float mouse_last_y = WINDOW_HEIGHT / 2.0f;
bool first_focus = true;

float delta_time = 0.0f;
float last_frame = 0.0f;

bool enable_bloom = true;
int bloom_iterations = 5;
float exposure = 1.0f;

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

void keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_B && action == GLFW_PRESS)
    {
        enable_bloom = !enable_bloom;
        if (enable_bloom)
            std::cout << "Bloom enabled" << std::endl;
        else
            std::cout << "Bloom disabled" << std::endl;
    }
    else if (key == GLFW_KEY_E && (action == GLFW_PRESS || action == GLFW_REPEAT))
    {
        bloom_iterations = glm::min(50, bloom_iterations + 1);
        std::cout << "Bloom Iterations: " << bloom_iterations << std::endl;
    }
    else if (key == GLFW_KEY_Q && (action == GLFW_PRESS || action == GLFW_REPEAT))
    {
        bloom_iterations = glm::max(0, bloom_iterations - 1);
        std::cout << "Bloom Iterations: " << bloom_iterations << std::endl;
    }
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

void initCube(unsigned int &vbo, unsigned int &vao)
{
    // Define vertex data for 1 cube, containing vertex positions, normals and texture coordinates
    float vertices[] = {
        // back face
        -1.0f, -1.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, // bottom-left
        1.0f, 1.0f, -1.0f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,   // top-right
        1.0f, -1.0f, -1.0f, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f,  // bottom-right
        1.0f, 1.0f, -1.0f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,   // top-right
        -1.0f, -1.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, // bottom-left
        -1.0f, 1.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f,  // top-left
        // front face
        -1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, // bottom-left
        1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f,  // bottom-right
        1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,   // top-right
        1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,   // top-right
        -1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,  // top-left
        -1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, // bottom-left
        // left face
        -1.0f, 1.0f, 1.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,   // top-right
        -1.0f, 1.0f, -1.0f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,  // top-left
        -1.0f, -1.0f, -1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // bottom-left
        -1.0f, -1.0f, -1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // bottom-left
        -1.0f, -1.0f, 1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,  // bottom-right
        -1.0f, 1.0f, 1.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,   // top-right
        // right face
        1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,   // top-left
        1.0f, -1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // bottom-right
        1.0f, 1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,  // top-right
        1.0f, -1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // bottom-right
        1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,   // top-left
        1.0f, -1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,  // bottom-left
        // bottom face
        -1.0f, -1.0f, -1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, // top-right
        1.0f, -1.0f, -1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 1.0f,  // top-left
        1.0f, -1.0f, 1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,   // bottom-left
        1.0f, -1.0f, 1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,   // bottom-left
        -1.0f, -1.0f, 1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f,  // bottom-right
        -1.0f, -1.0f, -1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, // top-right
        // top face
        -1.0f, 1.0f, -1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, // top-left
        1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,   // bottom-right
        1.0f, 1.0f, -1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f,  // top-right
        1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,   // bottom-right
        -1.0f, 1.0f, -1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, // top-left
        -1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f   // bottom-left
    };
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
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
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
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
    Shader screen_shader("screen.vert", "screen.frag");
    Shader blur_shader("blur.vert", "blur.frag");
    Shader light_shader("light.vert", "light.frag");

    unsigned int vbo_quad = 0, vao_quad = 0;
    initQuad(vbo_quad, vao_quad);
    unsigned int vbo_cube = 0, vao_cube = 0;
    initCube(vbo_cube, vao_cube);

    // Create floating point framebuffer with 2 color buffers.
    // One for rendering the scene normally and one for storing fragments that exceed the brightness threshold.
    unsigned int fbo_hdr;
    glGenFramebuffers(1, &fbo_hdr);
    const unsigned int num_color_buffers = 2;
    unsigned int color_buffers[num_color_buffers];
    glGenTextures(num_color_buffers, color_buffers);
    unsigned int fbo_hdr_attachments[num_color_buffers];
    glBindFramebuffer(GL_FRAMEBUFFER, fbo_hdr);
    for (unsigned int i = 0; i < num_color_buffers; i++)
    {
        glBindTexture(GL_TEXTURE_2D, color_buffers[i]);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, WINDOW_WIDTH, WINDOW_HEIGHT, 0, GL_RGBA, GL_FLOAT, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        fbo_hdr_attachments[i] = GL_COLOR_ATTACHMENT0 + i;
        glFramebufferTexture2D(GL_FRAMEBUFFER, fbo_hdr_attachments[i], GL_TEXTURE_2D, color_buffers[i], 0);
    }
    glDrawBuffers(num_color_buffers, fbo_hdr_attachments);
    unsigned int rbo_depth;
    glGenRenderbuffers(1, &rbo_depth);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo_depth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, WINDOW_WIDTH, WINDOW_HEIGHT);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rbo_depth);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "ERROR::FRAMEBUFFER:: HDR Framebuffer is not complete!" << std::endl;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // Create 2 ping-pong floating point framebuffers to be used for blurring
    const unsigned int num_blur_fbos = 2;
    unsigned int fbos_blur[num_blur_fbos];
    glGenFramebuffers(num_blur_fbos, fbos_blur);
    unsigned int blur_color_buffers[num_blur_fbos];
    glGenTextures(num_blur_fbos, blur_color_buffers);
    for (unsigned int i = 0; i < num_blur_fbos; i++)
    {
        glBindTexture(GL_TEXTURE_2D, blur_color_buffers[i]);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, WINDOW_WIDTH, WINDOW_HEIGHT, 0, GL_RGBA, GL_FLOAT, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glBindFramebuffer(GL_FRAMEBUFFER, fbos_blur[i]);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, blur_color_buffers[i], 0);
        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
            std::cout << "ERROR::FRAMEBUFFER:: Blur Framebuffer is not complete!" << std::endl;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // Set parameters for the perspective projection matrix
    float aspect = (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT;
    float near = 0.1f;
    float far = 100.0f;

    // Point light positions and colors
    std::vector<glm::vec3> light_positions = {
        glm::vec3(0.0f, 0.5f, 1.5f),
        glm::vec3(-4.0f, 0.5f, -3.0f),
        glm::vec3(3.0f, 0.5f, 1.0f),
        glm::vec3(-.8f, 2.4f, -1.0f)};
    std::vector<glm::vec3> light_colors = {
        glm::vec3(5.0f, 5.0f, 5.0f),
        glm::vec3(10.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 0.0f, 15.0f),
        glm::vec3(0.0f, 5.0f, 0.0f)};
    // Cube parameters
    std::vector<glm::vec3> cube_positions = {
        glm::vec3(0.0f, 1.5f, 0.0f),
        glm::vec3(2.0f, 0.0f, 1.0f),
        glm::vec3(-1.0f, -1.0f, 2.0f),
        glm::vec3(0.0f, 2.7f, 4.0f),
        glm::vec3(-2.0f, 1.0f, -3.0f),
        glm::vec3(-3.0f, 0.0f, 0.0f)};
    std::vector<glm::vec3> cube_scales = {
        glm::vec3(0.5f),
        glm::vec3(0.5f),
        glm::vec3(1.0f),
        glm::vec3(1.25f),
        glm::vec3(0.25f),
        glm::vec3(0.5f)};
    std::vector<glm::vec3> cube_rot_axis = {
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::normalize(glm::vec3(1.0f, 0.0f, 1.0f)),
        glm::normalize(glm::vec3(1.0f, 0.0f, 1.0f)),
        glm::normalize(glm::vec3(1.0f, 0.0f, 1.0f)),
        glm::vec3(0.0f, 1.0f, 0.0f)};
    std::vector<float> cube_angles = {0.0f, 0.0f, glm::radians(60.0f), glm::radians(23.0f), glm::radians(124.0f), 0.0f};
    // Plane parameters
    glm::vec3 plane_position = glm::vec3(0.0f, -1.0f, 0.0f);
    glm::vec3 plane_scale = glm::vec3(12.5f, 0.5f, 12.5f);

    unsigned int wood_diffuse_map = loadTexture("../res/textures/wood.png", true);
    unsigned int wood_specular_map = loadTexture("../res/textures/wood_specular.png");
    unsigned int container_diffuse_map = loadTexture("../res/textures/container2.png", true);
    unsigned int container_specular_map = loadTexture("../res/textures/container2_specular.png");

    lit_shader.use();
    lit_shader.setInt("material.diffuse", 0);
    lit_shader.setInt("material.specular", 1);
    blur_shader.use();
    blur_shader.setInt("image", 0);
    screen_shader.use();
    screen_shader.setInt("sceneTexture", 0);
    screen_shader.setInt("bloomTexture", 1);

    while (!glfwWindowShouldClose(window))
    {
        float current_frame = static_cast<float>(glfwGetTime());
        delta_time = current_frame - last_frame;
        last_frame = current_frame;
        if (delta_time > 0.07f)
            delta_time = 0.07f;

        processInput(window);

        glm::mat4 view_mat = camera.getViewMatrix();
        glm::mat4 projection_mat = glm::perspective(camera.Fov, aspect, near, far);

        // 1. Render scene into floating point framebuffer
        glBindFramebuffer(GL_FRAMEBUFFER, fbo_hdr);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        lit_shader.use();
        lit_shader.setMat4("view", view_mat);
        lit_shader.setMat4("projection", projection_mat);
        for (unsigned int i = 0; i < light_positions.size(); i++)
        {
            lit_shader.setVec3("lights[" + std::to_string(i) + "].position", view_mat * glm::vec4(light_positions[i], 1.0f));
            lit_shader.setVec3("lights[" + std::to_string(i) + "].diffuse", light_colors[i]);
            lit_shader.setVec3("lights[" + std::to_string(i) + "].ambient", light_colors[i] * 0.05f);
            lit_shader.setVec3("lights[" + std::to_string(i) + "].specular", light_colors[i]);
            lit_shader.setFloat("lights[" + std::to_string(i) + "].constant", 1.0f);
            lit_shader.setFloat("lights[" + std::to_string(i) + "].linear", 0.09f);
            lit_shader.setFloat("lights[" + std::to_string(i) + "].quadratic", 0.032f);
        }
        lit_shader.setFloat("material.shininess", 64.0f);
        // Render cube that acts as the floor
        glBindVertexArray(vao_cube);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, wood_diffuse_map);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, wood_specular_map);
        glm::mat4 model_mat = glm::mat4(1.0f);
        model_mat = glm::translate(model_mat, plane_position);
        model_mat = glm::scale(model_mat, plane_scale);
        glm::mat3 normal_mat = glm::transpose(glm::inverse(view_mat * model_mat));
        lit_shader.setMat4("model", model_mat);
        lit_shader.setMat3("normal", normal_mat);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        // Render cubes
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, container_diffuse_map);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, container_specular_map);
        for (unsigned int i = 0; i < cube_positions.size(); i++)
        {
            glm::mat4 model_mat = glm::mat4(1.0f);
            model_mat = glm::translate(model_mat, cube_positions[i]);
            model_mat = glm::rotate(model_mat, cube_angles[i], cube_rot_axis[i]);
            model_mat = glm::scale(model_mat, cube_scales[i]);
            glm::mat3 normal_mat = glm::transpose(glm::inverse(view_mat * model_mat));
            lit_shader.setMat4("model", model_mat);
            lit_shader.setMat3("normal", normal_mat);
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }
        // Render lights
        light_shader.use();
        light_shader.setMat4("projection", projection_mat);
        light_shader.setMat4("view", view_mat);
        for (unsigned int i = 0; i < light_positions.size(); i++)
        {
            light_shader.setVec3("lightColor", light_colors[i]);
            renderLightCube(light_shader, light_positions[i], vao_cube);
        }

        // 2. Blur bright fragments with two-pass Gaussian Blur. Use multiple blur iterations for a stronger bloom effect.
        bool horizontal_blur = true;
        const unsigned int blur_iterations = bloom_iterations * num_blur_fbos;
        // Initialize the first blur color buffer by copying the texture from color attachment 1 of currently bound fbo_hdr.
        glReadBuffer(GL_COLOR_ATTACHMENT1);
        glCopyTextureSubImage2D(blur_color_buffers[0], 0, 0, 0, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
        glBindVertexArray(vao_quad);
        blur_shader.use();
        for (unsigned int i = 0; i < blur_iterations; i++)
        {
            blur_shader.setInt("horizontalBlur", horizontal_blur);
            // Bind target framebuffer to render into the next color buffer
            glBindFramebuffer(GL_FRAMEBUFFER, fbos_blur[(i + 1) % num_blur_fbos]);
            // Bind source texture to sample from the current color buffer
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, blur_color_buffers[i % num_blur_fbos]);
            glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
            horizontal_blur = !horizontal_blur;
        }
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        // 3. Render floating point color buffer to 2D screen quad using HDR shader
        glDisable(GL_DEPTH_TEST);
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        screen_shader.use();
        screen_shader.setBool("enableBloom", enable_bloom);
        screen_shader.setFloat("exposure", exposure);
        // Bind normal scene color buffer and blur color buffer that was written to last.
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, color_buffers[0]);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, blur_color_buffers[blur_iterations % num_blur_fbos]);
        glBindVertexArray(vao_quad);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        glEnable(GL_DEPTH_TEST);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glDeleteVertexArrays(1, &vao_quad);
    glDeleteVertexArrays(1, &vao_cube);
    glDeleteBuffers(1, &vbo_quad);
    glDeleteBuffers(1, &vbo_cube);
    glDeleteRenderbuffers(1, &rbo_depth);
    glDeleteFramebuffers(1, &fbo_hdr);
    glDeleteFramebuffers(2, fbos_blur);

    glfwTerminate();
    return 0;
}
