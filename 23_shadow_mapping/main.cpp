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

// This program renders a plane and cubes that cast a shadow.
// A directional light source is used, so an orthographic projection matrix is used to generate the depth map.

// Input options:
// Move light direction: C Key. Change the light direction vector over time.
// Debug depth map: V Key. Render the shadow map depth values to the screen.
// Debug closest depth: B Key. Display the closest depth value from light's perspective as a grayscale.

const unsigned int WINDOW_WIDTH = 800;
const unsigned int WINDOW_HEIGHT = 600;

Camera camera(glm::vec3(0.0f, 0.0f, 4.0f));
float mouse_last_x = WINDOW_WIDTH / 2.0f;
float mouse_last_y = WINDOW_HEIGHT / 2.0f;
bool first_focus = true;

float delta_time = 0.0f;
float last_frame = 0.0f;

bool move_light_direction = false;
bool debug_depth_map = false;
bool debug_closest_depth = false;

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
    if (key == GLFW_KEY_C && action == GLFW_PRESS)
    {
        move_light_direction = !move_light_direction;
        if (move_light_direction)
            std::cout << "Move light enabled" << std::endl;
        else
            std::cout << "Move light disabled" << std::endl;
    }
    else if (key == GLFW_KEY_V && action == GLFW_PRESS)
    {
        debug_depth_map = !debug_depth_map;
        if (debug_depth_map)
            std::cout << "Depth map debug enabled" << std::endl;
        else
            std::cout << "Depth map debug disabled" << std::endl;
    }
    else if (key == GLFW_KEY_B && action == GLFW_PRESS)
    {
        debug_closest_depth = !debug_closest_depth;
        if (debug_closest_depth)
            std::cout << "Closest depth debug enabled" << std::endl;
        else
            std::cout << "Closest depth debug disabled" << std::endl;
    }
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

void initPlane(unsigned int &vbo, unsigned int &vao)
{
    float plane_vertices[] = {
        // positions        // normals        // texture coords
        25.0f, 0.0f, 25.0f, 0.0f, 1.0f, 0.0f, 25.0f, 0.0f,
        -25.0f, 0.0f, -25.0f, 0.0f, 1.0f, 0.0f, 0.0f, 25.0f,
        -25.0f, 0.0f, 25.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,

        25.0f, 0.0f, 25.0f, 0.0f, 1.0f, 0.0f, 25.0f, 0.0f,
        25.0f, 0.0f, -25.0f, 0.0f, 1.0f, 0.0f, 25.0f, 25.0f,
        -25.0f, 0.0f, -25.0f, 0.0f, 1.0f, 0.0f, 0.0f, 25.0f};
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(plane_vertices), plane_vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glBindVertexArray(0);
}

void initDebugDepthMapQuad(unsigned int &vbo, unsigned int &vao)
{
    float vertices[] = {
        // positions       // texture coords
        -1.0f, 1.0f, 0.0f, 0.0f, 1.0f,
        -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
        1.0f, 1.0f, 0.0f, 1.0f, 1.0f,
        1.0f, -1.0f, 0.0f, 1.0f, 0.0f};
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), &vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

void renderScene(const Shader &shader, glm::mat4 view_mat, unsigned int vao_cube, unsigned int vao_plane)
{
    glm::vec3 cube_positions[] = {
        glm::vec3(0.0f, 1.5f, 0.0f),
        glm::vec3(2.0f, 0.0f, 1.0f),
        glm::vec3(-1.0f, 0.0f, 2.0f)};
    glm::vec3 cube_scales[] = {
        glm::vec3(0.5f),
        glm::vec3(0.5f),
        glm::vec3(0.25f)};
    glm::vec3 cube_rot_axis[] = {
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::normalize(glm::vec3(1.0f, 0.0f, 1.0f))};
    float cube_angles[] = {0.0f, 0.0f, glm::radians(60.0f)};
    unsigned int num_cubes = sizeof(cube_positions) / sizeof(glm::vec3);
    glm::vec3 plane_position = glm::vec3(0.0f, -0.5f, 0.0f);

    // Render floor
    glm::mat4 model_mat = glm::mat4(1.0f);
    model_mat = glm::translate(model_mat, plane_position);
    glm::mat3 normal_mat = glm::transpose(glm::inverse(view_mat * model_mat));
    shader.setMat4("model", model_mat);
    shader.setMat3("normal", normal_mat);
    glBindVertexArray(vao_plane);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    // Render cubes
    glBindVertexArray(vao_cube);
    for (unsigned int i = 0; i < num_cubes; i++)
    {
        glm::mat4 model_mat = glm::mat4(1.0f);
        model_mat = glm::translate(model_mat, cube_positions[i]);
        model_mat = glm::rotate(model_mat, cube_angles[i], cube_rot_axis[i]);
        model_mat = glm::scale(model_mat, cube_scales[i]);
        glm::mat3 normal_mat = glm::transpose(glm::inverse(view_mat * model_mat));
        shader.setMat4("model", model_mat);
        shader.setMat3("normal", normal_mat);
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }
    glBindVertexArray(0);
}

void renderLightCube(const Shader &shader, glm::vec3 light_dir, unsigned int vao)
{
    glm::vec3 light_pos = glm::normalize(-light_dir) * 40.0f;
    glm::mat4 model_mat = glm::mat4(1.0f);
    model_mat = glm::translate(model_mat, light_pos);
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
    Shader shadow_map_shader("shadow_map.vert", "shadow_map.frag");
    Shader debug_depth_shader("debug_depth.vert", "debug_depth.frag");

    unsigned int vbo_cube = 0, vao_cube = 0;
    initCube(vbo_cube, vao_cube);
    unsigned int vbo_plane = 0, vao_plane = 0;
    initPlane(vbo_plane, vao_plane);
    unsigned int vbo_debug_quad = 0, vao_debug_quad = 0;
    initDebugDepthMapQuad(vbo_debug_quad, vao_debug_quad);

    // Configure depth map FBO
    const unsigned int SHADOW_WIDTH = 1024, SHADOW_HEIGHT = 1024;
    unsigned int fbo_depth_map;
    glGenFramebuffers(1, &fbo_depth_map);
    // Create depth texture
    unsigned int depth_map;
    glGenTextures(1, &depth_map);
    glBindTexture(GL_TEXTURE_2D, depth_map);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float border_color[] = {1.0, 1.0, 1.0, 1.0};
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, border_color);
    // Attach depth texture as FBO's depth buffer
    glBindFramebuffer(GL_FRAMEBUFFER, fbo_depth_map);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depth_map, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "ERROR::FRAMEBUFFER:: Framebuffer is not complete!" << std::endl;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // Set parameters for the perspective projection matrix
    float aspect = (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT;
    float near = 0.1f;
    float far = 100.0f;

    // Create the light's orthographic projection matrix
    float near_light = 1.0f, far_light = 10.0f;
    glm::mat4 light_projection_mat = glm::ortho(-10.0f, 10.0f, -10.0f, 10.0f, near_light, far_light);
    // Directional light direction vector.
    glm::vec3 light_dir(2.0f, -4.0f, 1.0f);
    glm::vec3 light_dir_orig = light_dir;
    float light_time = 0;

    unsigned int diffuse_map = loadTexture("../res/textures/wood.png", true);
    unsigned int specular_map = loadTexture("../res/textures/wood_specular.png");

    lit_shader.use();
    lit_shader.setInt("material.diffuse", 0);
    lit_shader.setInt("material.specular", 1);
    lit_shader.setInt("shadowMap", 2);

    debug_depth_shader.use();
    debug_depth_shader.setInt("depthMap", 0);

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

        if (move_light_direction)
        {
            light_time += delta_time;
            light_dir.z = static_cast<float>(light_dir_orig.z + sin(light_time * 0.5) * 3.0);
        }

        glm::mat4 view_mat = camera.getViewMatrix();
        glm::mat4 projection_mat = glm::perspective(camera.Fov, aspect, near, far);
        // Create light space transformation matrix
        glm::mat4 light_view_mat = glm::lookAt(-light_dir, glm::vec3(0.0f), camera.WorldUp);
        glm::mat4 light_space_mat = light_projection_mat * light_view_mat;

        // 1. Render the depth of the scene from light's perspective to texture (create shadow map)
        shadow_map_shader.use();
        shadow_map_shader.setMat4("lightSpace", light_space_mat);

        glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
        glBindFramebuffer(GL_FRAMEBUFFER, fbo_depth_map);
        // Initialize the framebuffer's depth attachment with 1.0 (maximum depth value)
        glClear(GL_DEPTH_BUFFER_BIT);
        renderScene(shadow_map_shader, view_mat, vao_cube, vao_plane);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        // reset viewport
        glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // 2. Render the scene normally. Use the generated shadow map to create shadows.
        lit_shader.use();
        lit_shader.setMat4("view", view_mat);
        lit_shader.setMat4("projection", projection_mat);
        lit_shader.setMat4("lightSpace", light_space_mat);
        lit_shader.setVec3("light.direction", glm::transpose(glm::inverse(view_mat)) * glm::vec4(light_dir, 1.0f));
        glm::vec3 light_color = glm::vec3(1.0f, 1.0f, 1.0f);
        glm::vec3 diffuse_color = light_color * 1.0f;
        glm::vec3 ambient_color = light_color * 0.05f;
        lit_shader.setVec3("light.ambient", ambient_color);
        lit_shader.setVec3("light.diffuse", diffuse_color);
        lit_shader.setVec3("light.specular", diffuse_color);
        lit_shader.setFloat("material.shininess", 64.0f);
        lit_shader.setBool("debug", debug_closest_depth);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, diffuse_map);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, specular_map);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, depth_map);
        renderScene(lit_shader, view_mat, vao_cube, vao_plane);

        // Render light cube to represent the sun
        light_shader.use();
        light_shader.setVec3("lightColor", light_color);
        light_shader.setMat4("projection", projection_mat);
        light_shader.setMat4("view", view_mat);
        renderLightCube(light_shader, light_dir, vao_cube);

        // Render the depth map values to a screen quad.
        if (debug_depth_map)
        {
            glDisable(GL_DEPTH_TEST);
            debug_depth_shader.use();
            debug_depth_shader.setFloat("nearPlane", near_light);
            debug_depth_shader.setFloat("farPlane", far_light);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, depth_map);
            glBindVertexArray(vao_debug_quad);
            glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
            glBindVertexArray(0);
            glEnable(GL_DEPTH_TEST);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glDeleteVertexArrays(1, &vao_cube);
    glDeleteVertexArrays(1, &vao_plane);
    glDeleteVertexArrays(1, &vao_debug_quad);
    glDeleteBuffers(1, &vbo_cube);
    glDeleteBuffers(1, &vbo_plane);
    glDeleteBuffers(1, &vbo_debug_quad);
    glDeleteFramebuffers(1, &fbo_depth_map);

    glfwTerminate();
    return 0;
}
