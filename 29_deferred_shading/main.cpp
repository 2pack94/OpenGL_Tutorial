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

// This program renders multiple models and multiple point lights.
// Deferred rendering is used to calculate the lighting.
// The lighting pass and the following forward rendering stage is made with a floating point framebuffer to support HDR.
// The forward rendering stage is used to render light cubes to represent the light sources.

const unsigned int WINDOW_WIDTH = 800;
const unsigned int WINDOW_HEIGHT = 600;

Camera camera(glm::vec3(-1.0f, 3.0f, 6.0f));
float mouse_last_x = WINDOW_WIDTH / 2.0f;
float mouse_last_y = WINDOW_HEIGHT / 2.0f;
bool first_focus = true;

float delta_time = 0.0f;
float last_frame = 0.0f;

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

    stbi_set_flip_vertically_on_load(true);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glEnable(GL_FRAMEBUFFER_SRGB);

    // Build the shader programs
    Shader g_buffer_shader("gbuffer.vert", "gbuffer.frag");
    Shader lit_shader("screen.vert", "lit.frag");
    Shader light_shader("light.vert", "light.frag");
    Shader screen_shader("screen.vert", "screen.frag");

    unsigned int vbo_quad = 0, vao_quad = 0;
    initQuad(vbo_quad, vao_quad);
    unsigned int vbo_cube = 0, vao_cube = 0;
    initCube(vbo_cube, vao_cube);

    Model model("../res/models/nanosuit/nanosuit.obj", false, false, true);
    std::vector<glm::vec3> model_positions = {
        glm::vec3(-3.0f, -0.5f, -3.0f),
        glm::vec3(0.0f, -0.5f, -3.0f),
        glm::vec3(3.0f, -0.5f, -3.0f),
        glm::vec3(-3.0f, -0.5f, 0.0f),
        glm::vec3(0.0f, -0.5f, 0.0f),
        glm::vec3(3.0f, -0.5f, 0.0f),
        glm::vec3(-3.0f, -0.5f, 3.0f),
        glm::vec3(0.0f, -0.5f, 3.0f),
        glm::vec3(3.0f, -0.5f, 3.0f),
    };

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

    // Set parameters for the perspective projection matrix
    float aspect = (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT;
    float near = 0.1f;
    float far = 100.0f;

    // Point light parameters
    const unsigned int num_lights = 32;
    std::vector<glm::vec3> light_positions;
    std::vector<glm::vec3> light_colors;
    srand(13);
    for (unsigned int i = 0; i < num_lights; i++)
    {
        float light_x = static_cast<float>(((rand() % 100) / 100.0f) * 6.0f - 3.0f);
        float light_y = static_cast<float>(((rand() % 100) / 100.0f) * 6.0f + 1.0f);
        float light_z = static_cast<float>(((rand() % 100) / 100.0f) * 6.0f - 3.0f);
        light_positions.push_back(glm::vec3(light_x, light_y, light_z));
        float light_r = static_cast<float>(((rand() % 100) / 100.0f) * 1.5f + 0.5f);
        float light_g = static_cast<float>(((rand() % 100) / 100.0f) * 1.5f + 0.5f);
        float light_b = static_cast<float>(((rand() % 100) / 100.0f) * 1.5f + 0.5f);
        light_colors.push_back(glm::vec3(light_r, light_g, light_b));
    }
    const float att_constant = 1.0f;
    const float att_linear = 0.09f;
    const float att_quadratic = 0.032f;
    // Calculate light radius
    const float light_radius_thres = 5.0f / 256.0f;
    std::vector<float> light_radius_list;
    for (unsigned int i = 0; i < light_positions.size(); i++)
    {
        const float max_brightness = glm::max(glm::max(light_colors[i].r, light_colors[i].g), light_colors[i].b);
        float light_radius =
            (-att_linear +
             std::sqrt(att_linear * att_linear - 4 * att_quadratic * (att_constant - max_brightness / light_radius_thres))) /
            (2.0f * att_quadratic);
        light_radius_list.push_back(light_radius);
    }

    lit_shader.use();
    lit_shader.setInt("gBufferPosition", 0);
    lit_shader.setInt("gBufferNormal", 1);
    lit_shader.setInt("gBufferAlbedoAndSpec", 2);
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
        for (unsigned int i = 0; i < model_positions.size(); i++)
        {
            glm::mat4 model_mat = glm::mat4(1.0f);
            model_mat = glm::translate(model_mat, model_positions[i]);
            model_mat = glm::scale(model_mat, glm::vec3(0.2f));
            glm::mat3 normal_mat = glm::transpose(glm::inverse(view_mat * model_mat));
            g_buffer_shader.setMat4("model", model_mat);
            g_buffer_shader.setMat3("normal", normal_mat);
            model.draw(g_buffer_shader);
        }

        // 2. Lighting pass: Calculate lighting for the scene on a screen quad by using the G-buffer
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
        lit_shader.use();
        lit_shader.setFloat("material.shininess", 64.0f);
        for (unsigned int i = 0; i < light_positions.size(); i++)
        {
            lit_shader.setVec3("lights[" + std::to_string(i) + "].position", view_mat * glm::vec4(light_positions[i], 1.0f));
            lit_shader.setVec3("lights[" + std::to_string(i) + "].diffuse", light_colors[i]);
            lit_shader.setVec3("lights[" + std::to_string(i) + "].ambient", light_colors[i] * 0.05f);
            lit_shader.setVec3("lights[" + std::to_string(i) + "].specular", light_colors[i]);
            lit_shader.setFloat("lights[" + std::to_string(i) + "].constant", att_constant);
            lit_shader.setFloat("lights[" + std::to_string(i) + "].linear", att_linear);
            lit_shader.setFloat("lights[" + std::to_string(i) + "].quadratic", att_quadratic);
            lit_shader.setFloat("lights[" + std::to_string(i) + "].radius", light_radius_list[i]);
        }
        glBindVertexArray(vao_quad);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        glEnable(GL_DEPTH_TEST);
        glDepthMask(GL_TRUE);

        // 3. Copy the G-buffer depth buffer to fbo_hdr depth buffer
        // This enables the following forward rendering steps.
        glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo_g_buffer);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo_hdr);
        glBlitFramebuffer(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, GL_DEPTH_BUFFER_BIT, GL_NEAREST);
        glBindFramebuffer(GL_FRAMEBUFFER, fbo_hdr);

        // 4. Render lights
        // This is done in a forward rendering step, because the light cubes should not be affected by lighting.
        light_shader.use();
        light_shader.setMat4("projection", projection_mat);
        light_shader.setMat4("view", view_mat);
        for (unsigned int i = 0; i < light_positions.size(); i++)
        {
            light_shader.setVec3("lightColor", light_colors[i]);
            renderLightCube(light_shader, light_positions[i], vao_cube);
        }

        // 5. Render floating point color buffer to 2D quad using HDR shader
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glDisable(GL_DEPTH_TEST);
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        screen_shader.use();
        screen_shader.setFloat("exposure", exposure);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, screen_tex);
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
    model.deallocate();

    glfwTerminate();
    return 0;
}
