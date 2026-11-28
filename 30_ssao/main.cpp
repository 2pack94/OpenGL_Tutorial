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
#include <random>

// This program renders a room cube with a light source and a model lying on the floor.
// Deferred rendering is used to calculate the lighting.
// Between the geometry pass and lighting pass, a SSAO texture is generated that is used in the lighting pass
// to decrease the ambient lighting in regions with a non-zero occlusion factor.

// Input options:
// Enable SSAO: B Key. Use the SSAO texture in the lighting pass.
// Adjust SSAO kernel radius: Q and E Key. Decrease/ increase SSAO kernel radius.
// Debug SSAO: Render the final SSAO texture to the screen.

const unsigned int WINDOW_WIDTH = 800;
const unsigned int WINDOW_HEIGHT = 600;

Camera camera(glm::vec3(0.0f, 2.0f, 4.0f));
float mouse_last_x = WINDOW_WIDTH / 2.0f;
float mouse_last_y = WINDOW_HEIGHT / 2.0f;
bool first_focus = true;

float delta_time = 0.0f;
float last_frame = 0.0f;

float exposure = 1.0f;
bool enable_ssao = true;
float kernel_radius = 0.5f;
float kernel_radius_change_step = 0.1f;
bool debug_ssao = false;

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
        enable_ssao = !enable_ssao;
        if (enable_ssao)
            std::cout << "SSAO enabled" << std::endl;
        else
            std::cout << "SSAO disabled" << std::endl;
    }
    if (key == GLFW_KEY_V && action == GLFW_PRESS)
    {
        debug_ssao = !debug_ssao;
        if (debug_ssao)
            std::cout << "SSAO debug enabled" << std::endl;
        else
            std::cout << "SSAO debug disabled" << std::endl;
    }
    else if (key == GLFW_KEY_E && (action == GLFW_PRESS || action == GLFW_REPEAT))
    {
        kernel_radius += kernel_radius_change_step;
        std::cout << "Kernel Radius: " << kernel_radius << std::endl;
    }
    else if (key == GLFW_KEY_Q && (action == GLFW_PRESS || action == GLFW_REPEAT))
    {
        kernel_radius = glm::max(0.0f, kernel_radius - kernel_radius_change_step);
        std::cout << "Kernel Radius: " << kernel_radius << std::endl;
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

// Linearly interpolate between start- and endpoint (a and b), using the percentage f with range [0,1]
float lerp(float a, float b, float f)
{
    return a + f * (b - a);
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
    Shader g_buffer_shader("gbuffer.vert", "gbuffer.frag");
    Shader lit_shader("screen.vert", "lit.frag");
    Shader light_shader("light.vert", "light.frag");
    Shader screen_shader("screen.vert", "screen.frag");
    Shader ssao_shader("screen.vert", "ssao.frag");
    Shader ssao_blur_shader("screen.vert", "ssao_blur.frag");
    Shader ssao_debug_shader("screen.vert", "debug_ssao.frag");

    unsigned int vbo_quad = 0, vao_quad = 0;
    initQuad(vbo_quad, vao_quad);
    unsigned int vbo_cube = 0, vao_cube = 0;
    initCube(vbo_cube, vao_cube);

    Model model("../res/models/nanosuit/nanosuit.obj", false, false, true);

    unsigned int diffuse_map = loadTexture("../res/textures/wood.png", true);
    unsigned int specular_map = loadTexture("../res/textures/wood_specular.png");

    // Create floating point framebuffer.
    // Used for HDR support in the lighting pass and in the following forward rendering stage.
    unsigned int fbo_hdr;
    glGenFramebuffers(1, &fbo_hdr);
    unsigned int screen_tex;
    glGenTextures(1, &screen_tex);
    glBindTexture(GL_TEXTURE_2D, screen_tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, WINDOW_WIDTH, WINDOW_HEIGHT, 0, GL_RGBA, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    unsigned int rbo_hdr_depth;
    glGenRenderbuffers(1, &rbo_hdr_depth);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo_hdr_depth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, WINDOW_WIDTH, WINDOW_HEIGHT);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo_hdr);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, screen_tex, 0);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rbo_hdr_depth);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "ERROR::FRAMEBUFFER:: HDR framebuffer is not complete!" << std::endl;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // Create G-buffer framebuffer.
    // Create 3 color buffer attachments: position buffer, normal vector buffer, combined albedo and specular buffer
    unsigned int fbo_g_buffer;
    glGenFramebuffers(1, &fbo_g_buffer);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo_g_buffer);
    unsigned int num_attachments = 3;
    unsigned int g_color_buffers[num_attachments];
    glGenTextures(num_attachments, g_color_buffers);
    unsigned int fbo_g_buffer_attachments[num_attachments];
    for (unsigned int i = 0; i < num_attachments; i++)
    {
        glBindTexture(GL_TEXTURE_2D, g_color_buffers[i]);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, WINDOW_WIDTH, WINDOW_HEIGHT, 0, GL_RGBA, GL_FLOAT, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        fbo_g_buffer_attachments[i] = GL_COLOR_ATTACHMENT0 + i;
        glFramebufferTexture2D(GL_FRAMEBUFFER, fbo_g_buffer_attachments[i], GL_TEXTURE_2D, g_color_buffers[i], 0);
    }
    glDrawBuffers(num_attachments, fbo_g_buffer_attachments);
    unsigned int rbo_g_buffer_depth;
    glGenRenderbuffers(1, &rbo_g_buffer_depth);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo_g_buffer_depth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, WINDOW_WIDTH, WINDOW_HEIGHT);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rbo_g_buffer_depth);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "ERROR::FRAMEBUFFER:: G-buffer framebuffer is not complete!" << std::endl;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // Create Framebuffers for the SSAO and SSAO blur stage
    unsigned int fbo_ssao, fbo_ssao_blur;
    unsigned int ssao_buffer, ssao_blur_buffer;
    // SSAO color buffer with 1 color component
    glGenFramebuffers(1, &fbo_ssao);
    glGenTextures(1, &ssao_buffer);
    glBindTexture(GL_TEXTURE_2D, ssao_buffer);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, WINDOW_WIDTH, WINDOW_HEIGHT, 0, GL_RED, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo_ssao);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, ssao_buffer, 0);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "ERROR::FRAMEBUFFER:: SSAO framebuffer is not complete!" << std::endl;
    // SSAO blur color buffer with 1 color component
    glGenFramebuffers(1, &fbo_ssao_blur);
    glGenTextures(1, &ssao_blur_buffer);
    glBindTexture(GL_TEXTURE_2D, ssao_blur_buffer);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, WINDOW_WIDTH, WINDOW_HEIGHT, 0, GL_RED, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo_ssao_blur);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, ssao_blur_buffer, 0);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "ERROR::FRAMEBUFFER:: SSAO blur framebuffer is not complete!" << std::endl;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // Set parameters for the perspective projection matrix
    float aspect = (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT;
    float near = 0.1f;
    float far = 100.0f;

    // Generate SSAO sample kernel
    // rand_dist generates random float numbers between 0.0 and 1.0
    std::uniform_real_distribution<GLfloat> rand_dist(0.0, 1.0);
    std::default_random_engine generator;
    std::vector<glm::vec3> ssao_kernel;
    const unsigned int ssao_kernel_size = 64;
    for (unsigned int i = 0; i < ssao_kernel_size; i++)
    {
        // Create sample vectors in tangent space
        glm::vec3 sample_vec(rand_dist(generator) * 2.0 - 1.0, rand_dist(generator) * 2.0 - 1.0, rand_dist(generator));
        sample_vec = glm::normalize(sample_vec);
        sample_vec *= rand_dist(generator);
        // Scale sample vectors so that they're more aligned to center of kernel
        float scale = float(i) / ssao_kernel_size;
        scale = lerp(0.1f, 1.0f, scale * scale);
        sample_vec *= scale;
        ssao_kernel.push_back(sample_vec);
    }

    // Generate noise texture that stores random tangent vectors for the SSAO sample kernel TBN matrix.
    // This is used for randomly rotating the SSAO sample kernel around the tangent space normal vector (z-axis).
    std::vector<glm::vec3> ssao_noise;
    const unsigned int noise_tex_width = 4;
    for (unsigned int i = 0; i < (noise_tex_width * noise_tex_width); i++)
    {
        glm::vec3 rand_vec(rand_dist(generator) * 2.0 - 1.0, rand_dist(generator) * 2.0 - 1.0, 0.0f);
        ssao_noise.push_back(rand_vec);
    }
    unsigned int noise_tex;
    glGenTextures(1, &noise_tex);
    glBindTexture(GL_TEXTURE_2D, noise_tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, noise_tex_width, noise_tex_width, 0, GL_RGB, GL_FLOAT, &ssao_noise[0]);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    // Point light parameters
    glm::vec3 light_pos = glm::vec3(2.0f, 3.0f, -2.0f);
    glm::vec3 light_color = glm::vec3(0.4f, 0.4f, 1.4f);
    glm::vec3 diffuse_color = light_color * 1.0f;
    glm::vec3 ambient_color = light_color * 0.3f;

    lit_shader.use();
    lit_shader.setInt("gBufferPosition", 0);
    lit_shader.setInt("gBufferNormal", 1);
    lit_shader.setInt("gBufferAlbedoAndSpec", 2);
    lit_shader.setInt("textureSsao", 3);
    ssao_shader.use();
    ssao_shader.setInt("gBufferPosition", 0);
    ssao_shader.setInt("gBufferNormal", 1);
    ssao_shader.setInt("textureNoise", 2);
    ssao_blur_shader.use();
    ssao_blur_shader.setInt("textureSsao", 0);
    screen_shader.use();
    screen_shader.setInt("sceneTexture", 0);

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

        // 1. Geometry pass: Render scene data into G-buffer
        glBindFramebuffer(GL_FRAMEBUFFER, fbo_g_buffer);
        // Set the clear color to all 0 to initialize all G-buffer textures with 0.
        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        g_buffer_shader.use();
        g_buffer_shader.setMat4("view", view_mat);
        g_buffer_shader.setMat4("projection", projection_mat);
        // Render room cube
        glCullFace(GL_FRONT);
        glm::mat4 model_mat = glm::mat4(1.0f);
        model_mat = glm::translate(model_mat, glm::vec3(0.0f, 6.0f, 0.0f));
        model_mat = glm::scale(model_mat, glm::vec3(6.5f));
        glm::mat3 normal_mat = glm::transpose(glm::inverse(view_mat * model_mat));
        g_buffer_shader.setMat4("model", model_mat);
        g_buffer_shader.setMat3("normal", normal_mat);
        g_buffer_shader.setBool("enableNormalMap", false);
        g_buffer_shader.setBool("reverseNormals", true);
        g_buffer_shader.setInt("textureDiffuse1", 0);
        g_buffer_shader.setInt("textureSpecular1", 2);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, diffuse_map);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, specular_map);
        glBindVertexArray(vao_cube);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        g_buffer_shader.setBool("reverseNormals", false);
        glCullFace(GL_BACK);
        // Render model
        model_mat = glm::mat4(1.0f);
        model_mat = glm::translate(model_mat, glm::vec3(0.0f, 0.0f, 0.0f));
        model_mat = glm::rotate(model_mat, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
        model_mat = glm::scale(model_mat, glm::vec3(0.3f));
        normal_mat = glm::transpose(glm::inverse(view_mat * model_mat));
        g_buffer_shader.setMat4("model", model_mat);
        g_buffer_shader.setMat3("normal", normal_mat);
        g_buffer_shader.setBool("enableNormalMap", true);
        model.draw(g_buffer_shader);

        // 2. Generate SSAO texture
        glBindFramebuffer(GL_FRAMEBUFFER, fbo_ssao);
        glDisable(GL_DEPTH_TEST);
        glClear(GL_COLOR_BUFFER_BIT);
        ssao_shader.use();
        for (unsigned int i = 0; i < ssao_kernel_size; i++)
            ssao_shader.setVec3("ssaoKernel[" + std::to_string(i) + "]", ssao_kernel[i]);
        ssao_shader.setMat4("projection", projection_mat);
        // Scale the sample position for noise_tex by that amount to scale noise_tex over the screen.
        ssao_shader.setVec2("noiseTexScale", glm::vec2(WINDOW_WIDTH / noise_tex_width, WINDOW_HEIGHT / noise_tex_width));
        ssao_shader.setFloat("kernelRadius", kernel_radius);
        ssao_shader.setFloat("bias", 0.025f);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, g_color_buffers[0]);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, g_color_buffers[1]);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, noise_tex);
        glBindVertexArray(vao_quad);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        glEnable(GL_DEPTH_TEST);

        // 3. Blur SSAO texture to remove noise
        glBindFramebuffer(GL_FRAMEBUFFER, fbo_ssao_blur);
        glDisable(GL_DEPTH_TEST);
        glClear(GL_COLOR_BUFFER_BIT);
        ssao_blur_shader.use();
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, ssao_buffer);
        glBindVertexArray(vao_quad);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        glEnable(GL_DEPTH_TEST);

        // 4. Lighting pass: Calculate lighting for the scene on a screen quad by using the G-buffer
        glBindFramebuffer(GL_FRAMEBUFFER, fbo_hdr);
        glDisable(GL_DEPTH_TEST);
        glDepthMask(GL_FALSE);
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        for (unsigned int i = 0; i < num_attachments; i++)
        {
            glActiveTexture(GL_TEXTURE0 + i);
            glBindTexture(GL_TEXTURE_2D, g_color_buffers[i]);
        }
        glActiveTexture(GL_TEXTURE0 + num_attachments);
        glBindTexture(GL_TEXTURE_2D, ssao_blur_buffer);
        lit_shader.use();
        lit_shader.setVec3("light.position", view_mat * glm::vec4(light_pos, 1.0f));
        lit_shader.setVec3("light.ambient", ambient_color);
        lit_shader.setVec3("light.diffuse", diffuse_color);
        lit_shader.setVec3("light.specular", diffuse_color);
        lit_shader.setFloat("light.constant", 1.0f);
        lit_shader.setFloat("light.linear", 0.09f);
        lit_shader.setFloat("light.quadratic", 0.032f);
        lit_shader.setFloat("material.shininess", 64.0f);
        lit_shader.setBool("enableSsao", enable_ssao);
        glBindVertexArray(vao_quad);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        glEnable(GL_DEPTH_TEST);
        glDepthMask(GL_TRUE);

        // 5. Copy the G-buffer depth buffer to fbo_hdr depth buffer
        glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo_g_buffer);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo_hdr);
        glBlitFramebuffer(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, GL_DEPTH_BUFFER_BIT, GL_NEAREST);
        glBindFramebuffer(GL_FRAMEBUFFER, fbo_hdr);

        // 6. Render lights
        light_shader.use();
        light_shader.setMat4("projection", projection_mat);
        light_shader.setMat4("view", view_mat);
        light_shader.setVec3("lightColor", light_color);
        renderLightCube(light_shader, light_pos, vao_cube);

        // 7. Render floating point color buffer to 2D quad using HDR shader
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glDisable(GL_DEPTH_TEST);
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        if (debug_ssao)
        {
            ssao_debug_shader.use();
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, ssao_blur_buffer);
        }
        else
        {
            screen_shader.use();
            screen_shader.setFloat("exposure", exposure);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, screen_tex);
        }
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
    glDeleteRenderbuffers(1, &rbo_g_buffer_depth);
    glDeleteFramebuffers(1, &fbo_g_buffer);
    glDeleteRenderbuffers(1, &rbo_hdr_depth);
    glDeleteFramebuffers(1, &fbo_hdr);
    glDeleteFramebuffers(1, &fbo_ssao);
    glDeleteFramebuffers(1, &fbo_ssao_blur);
    model.deallocate();

    glfwTerminate();
    return 0;
}
