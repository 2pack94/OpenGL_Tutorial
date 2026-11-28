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

// This program renders point light inside a cube filled with cubes that cast a shadow.
// 6 different light transformation matrices containing a perspective projection matrix are used to
// create the depth cubemap.

// Input options:
// Move light: C Key. Change the light position over time.
// Debug depth map: V Key. Render the shadow cubemap around the light source.
// Debug closest depth: B Key. Display the closest depth value from light's perspective as a grayscale.

const unsigned int WINDOW_WIDTH = 800;
const unsigned int WINDOW_HEIGHT = 600;

Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
float mouse_last_x = WINDOW_WIDTH / 2.0f;
float mouse_last_y = WINDOW_HEIGHT / 2.0f;
bool first_focus = true;

float delta_time = 0.0f;
float last_frame = 0.0f;

bool move_light = false;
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
        move_light = !move_light;
        if (move_light)
            std::cout << "Move light enabled" << std::endl;
        else
            std::cout << "Move light disabled" << std::endl;
    }
    else if (key == GLFW_KEY_V && action == GLFW_PRESS)
    {
        debug_depth_map = !debug_depth_map;
        if (debug_depth_map)
            std::cout << "Cubemap debug enabled" << std::endl;
        else
            std::cout << "Cubemap debug disabled" << std::endl;
    }
    else if (key == GLFW_KEY_B && action == GLFW_PRESS)
    {
        debug_closest_depth = !debug_closest_depth;
        if (debug_depth_map)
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

void renderScene(const Shader &shader, glm::mat4 view_mat, unsigned int vao_cube)
{
    glm::vec3 cube_positions[] = {
        glm::vec3(4.0f, -3.5f, 0.0f),
        glm::vec3(2.0f, 3.0f, 1.0f),
        glm::vec3(-3.0f, -1.0f, 0.0f),
        glm::vec3(-1.5f, 1.0f, 1.5f),
        glm::vec3(-1.5f, 2.0f, -3.0f)};
    glm::vec3 cube_scales[] = {
        glm::vec3(0.5f),
        glm::vec3(0.75f),
        glm::vec3(0.5f),
        glm::vec3(0.5f),
        glm::vec3(0.75f)};
    glm::vec3 cube_rot_axis[] = {
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::normalize(glm::vec3(1.0f, 0.0f, 1.0f))};
    float cube_angles[] = {0.0f, 0.0f, 0.0f, 0.0f, glm::radians(60.0f)};
    unsigned int num_cubes = sizeof(cube_positions) / sizeof(glm::vec3);

    // Render room cube
    // Because the inside of the cube should be visible, use a reverseNormals uniform value
    // to invert the normals in the vertex shader.
    // Face culling must also be inverted.
    glCullFace(GL_FRONT);
    shader.setBool("reverseNormals", true);
    glm::mat4 model_mat = glm::mat4(1.0f);
    model_mat = glm::scale(model_mat, glm::vec3(5.0f));
    glm::mat3 normal_mat = glm::transpose(glm::inverse(view_mat * model_mat));
    shader.setMat4("model", model_mat);
    shader.setMat3("normal", normal_mat);
    glBindVertexArray(vao_cube);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    shader.setBool("reverseNormals", false);
    glCullFace(GL_BACK);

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
    Shader shadow_map_shader("shadow_map.vert", "shadow_map.frag", "shadow_map.geom");
    Shader debug_depth_shader("debug_depth.vert", "debug_depth.frag");

    unsigned int vbo_cube = 0, vao_cube = 0;
    initCube(vbo_cube, vao_cube);

    // Configure depth map FBO
    const unsigned int SHADOW_WIDTH = 1024, SHADOW_HEIGHT = 1024;
    unsigned int fbo_depth_cubemap;
    glGenFramebuffers(1, &fbo_depth_cubemap);
    // Create depth cubemap texture
    unsigned int depth_cubemap;
    glGenTextures(1, &depth_cubemap);
    glBindTexture(GL_TEXTURE_CUBE_MAP, depth_cubemap);
    for (unsigned int i = 0; i < 6; i++)
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0,
                     GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    // Attach depth texture as FBO's depth buffer
    glBindFramebuffer(GL_FRAMEBUFFER, fbo_depth_cubemap);
    glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, depth_cubemap, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "ERROR::FRAMEBUFFER:: Framebuffer is not complete!" << std::endl;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // Set parameters for the perspective projection matrix
    float aspect = (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT;
    float near = 0.1f;
    float far = 100.0f;

    // Create the point light's perspective projection matrix
    float near_light = 1.0f, far_light = 25.0f;
    float light_fov = glm::radians(90.0f);
    float light_aspect = (float)SHADOW_WIDTH / (float)SHADOW_HEIGHT;
    glm::mat4 light_projection_mat = glm::perspective(light_fov, light_aspect, near_light, far_light);

    // Point light position
    glm::vec3 light_pos(0.0f, 0.0f, 0.0f);
    glm::vec3 light_pos_orig = light_pos;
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

        if (move_light)
        {
            light_time += delta_time;
            light_pos.z = static_cast<float>(light_pos_orig.z + sin(light_time * 0.5) * 3.0);
        }

        glm::mat4 view_mat = camera.getViewMatrix();
        glm::mat4 projection_mat = glm::perspective(camera.Fov, aspect, near, far);
        // Create a light space transformation matrix for each cubemap face.
        // The cubemap faces are in the following order: right (+x), left (-x), top (+y), bottom (-y), far (+z), near (-z).
        // The up vector for the lookAt function must be the same as the orientation of the y-axis for the cubemap face.
        glm::mat4 light_space_mats[] = {
            light_projection_mat * glm::lookAt(light_pos, light_pos + glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, -1.0f, 0.0f)),
            light_projection_mat * glm::lookAt(light_pos, light_pos + glm::vec3(-1.0f, 0.0f, 0.0f), glm::vec3(0.0f, -1.0f, 0.0f)),
            light_projection_mat * glm::lookAt(light_pos, light_pos + glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f)),
            light_projection_mat * glm::lookAt(light_pos, light_pos + glm::vec3(0.0f, -1.0f, 0.0f), glm::vec3(0.0f, 0.0f, -1.0f)),
            light_projection_mat * glm::lookAt(light_pos, light_pos + glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.0f, -1.0f, 0.0f)),
            light_projection_mat * glm::lookAt(light_pos, light_pos + glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.0f, -1.0f, 0.0f)),
        };

        // 1. Render the depth of the scene from the light's perspective to the depth cubemap
        shadow_map_shader.use();
        glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
        glBindFramebuffer(GL_FRAMEBUFFER, fbo_depth_cubemap);
        glClear(GL_DEPTH_BUFFER_BIT);
        for (unsigned int i = 0; i < 6; i++)
            shadow_map_shader.setMat4("lightSpace[" + std::to_string(i) + "]", light_space_mats[i]);
        shadow_map_shader.setFloat("farPlane", far_light);
        shadow_map_shader.setVec3("lightPos", light_pos);
        renderScene(shadow_map_shader, view_mat, vao_cube);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        // reset viewport
        glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // 2. Render the scene normally. Use the generated shadow cubemap to create shadows.
        glm::vec3 light_color = glm::vec3(1.0f, 1.0f, 1.0f);
        glm::vec3 diffuse_color = light_color * 1.0f;
        glm::vec3 ambient_color = light_color * 0.05f;

        // Render light cube to represent the point light
        light_shader.use();
        light_shader.setVec3("lightColor", light_color);
        light_shader.setMat4("projection", projection_mat);
        light_shader.setMat4("view", view_mat);
        renderLightCube(light_shader, light_pos, vao_cube);

        if (debug_depth_map)
        {
            // Draw the shadow cubemap around the light.
            // Reuse the VAO from the other cubes. The model matrix scale can be used to adjust the cubemap size.
            glDisable(GL_CULL_FACE);
            debug_depth_shader.use();
            glm::mat4 model_mat = glm::mat4(1.0f);
            model_mat = glm::translate(model_mat, light_pos);
            model_mat = glm::scale(model_mat, glm::vec3(5.0f));
            debug_depth_shader.setMat4("model", model_mat);
            debug_depth_shader.setMat4("view", view_mat);
            debug_depth_shader.setMat4("projection", projection_mat);
            debug_depth_shader.setVec3("lightPos", light_pos);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_CUBE_MAP, depth_cubemap);
            glBindVertexArray(vao_cube);
            glDrawArrays(GL_TRIANGLES, 0, 36);
            glBindVertexArray(0);
            glEnable(GL_CULL_FACE);
        }
        else
        {
            lit_shader.use();
            lit_shader.setMat4("view", view_mat);
            lit_shader.setMat4("projection", projection_mat);
            lit_shader.setVec3("light.position", view_mat * glm::vec4(light_pos, 1.0f));
            lit_shader.setVec3("light.positionWorld", light_pos);
            lit_shader.setVec3("light.ambient", ambient_color);
            lit_shader.setVec3("light.diffuse", diffuse_color);
            lit_shader.setVec3("light.specular", diffuse_color);
            lit_shader.setFloat("light.farPlane", far_light);
            lit_shader.setFloat("light.constant", 1.0f);
            lit_shader.setFloat("light.linear", 0.09f);
            lit_shader.setFloat("light.quadratic", 0.032f);
            lit_shader.setFloat("material.shininess", 64.0f);
            lit_shader.setBool("debug", debug_closest_depth);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, diffuse_map);
            glActiveTexture(GL_TEXTURE1);
            glBindTexture(GL_TEXTURE_2D, specular_map);
            glActiveTexture(GL_TEXTURE2);
            glBindTexture(GL_TEXTURE_CUBE_MAP, depth_cubemap);
            renderScene(lit_shader, view_mat, vao_cube);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glDeleteVertexArrays(1, &vao_cube);
    glDeleteBuffers(1, &vbo_cube);
    glDeleteFramebuffers(1, &fbo_depth_cubemap);

    glfwTerminate();
    return 0;
}
