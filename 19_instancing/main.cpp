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
#include <ctime>

// This program renders a planet with an astroid belt around it.
// The astroids are drawn with a single render call using instanced rendering.
// An instanced array contains each astroid's model matrix.

const unsigned int WINDOW_WIDTH = 800;
const unsigned int WINDOW_HEIGHT = 600;

Camera camera(glm::vec3(0.0f, 10.0f, 180.0f), -90.0f, 0.0f, 25.0f);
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
    Shader astroid_shader("instanced.vert", "shader.frag");
    Shader planet_shader("shader.vert", "shader.frag");

    Model astroid("../res/models/rock/rock.obj");
    Model planet("../res/models/planet/planet.obj");

    // Generate a semi-random model matrix for every astroid instance and store them in an array.
    unsigned int num_astroids = 5000;
    glm::mat4 model_matrices[num_astroids];
    // Set the seed for the RNG
    srand(static_cast<unsigned int>(std::time(nullptr)));
    // The astroids will be placed in a ring on the xz-plane centered at (0,0) at a radius between
    // belt_radius - belt_inner_radius and belt_radius + belt_inner_radius.
    float belt_radius = 150.0;
    float belt_inner_radius = 25.0f;
    float belt_inner_radius_y = 10.0f;
    for (unsigned int i = 0; i < num_astroids; i++)
    {
        glm::mat4 model_mat = glm::mat4(1.0f);
        // Translation: place astroid in a ring
        float angle = ((float)i / (float)num_astroids) * 2 * M_PI;
        float offset = (rand() % static_cast<int>(2 * belt_inner_radius * 100)) / 100.0f - belt_inner_radius;
        float radius = belt_radius + offset;
        float offset_y = (rand() % static_cast<int>(2 * belt_inner_radius_y * 100)) / 100.0f - belt_inner_radius_y;
        // Convert polar coordinates (radius, angle) to cartesian coordinates.
        model_mat = glm::translate(model_mat, glm::vec3(radius * cos(angle), offset_y, radius * sin(angle)));
        // Rotation: add random rotation around a rotation axis vector
        float rot_angle = (rand() % static_cast<int>(2 * M_PI * 100)) / 100.0f;
        model_mat = glm::rotate(model_mat, rot_angle, glm::vec3(0.4f, 0.6f, 0.8f));
        // Scale: scale between 0.05 and 0.25f
        float scale = (rand() % 20) / 100.0 + 0.05;
        model_mat = glm::scale(model_mat, glm::vec3(scale));

        model_matrices[i] = model_mat;
    }

    // Store the astroid model matrices in a VBO
    unsigned int vbo_astroid_instances;
    glGenBuffers(1, &vbo_astroid_instances);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_astroid_instances);
    glBufferData(GL_ARRAY_BUFFER, num_astroids * sizeof(glm::mat4), &model_matrices[0][0], GL_STATIC_DRAW);

    // Set astroid model matrices as an instanced array by calling glVertexAttribDivisor with divisor 1.
    // Update the vertex attributes for each mesh of an astroid for that (in this case it's only 1 mesh).
    for (unsigned int i = 0; i < astroid.meshes.size(); i++)
    {
        unsigned int vao_astroid_mesh = astroid.meshes[i].vao;
        glBindVertexArray(vao_astroid_mesh);
        // vec4 is the maximum amount of data that a single vertex attribute value can hold.
        // So a mat4 takes up 4 vertex attribute locations.
        glEnableVertexAttribArray(3);
        glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void *)0);
        glEnableVertexAttribArray(4);
        glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void *)(sizeof(glm::vec4)));
        glEnableVertexAttribArray(5);
        glVertexAttribPointer(5, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void *)(2 * sizeof(glm::vec4)));
        glEnableVertexAttribArray(6);
        glVertexAttribPointer(6, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void *)(3 * sizeof(glm::vec4)));

        glVertexAttribDivisor(3, 1);
        glVertexAttribDivisor(4, 1);
        glVertexAttribDivisor(5, 1);
        glVertexAttribDivisor(6, 1);

        glBindVertexArray(0);
    }

    // Set parameters for the perspective projection matrix
    float aspect = (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT;
    float near = 0.1f;
    float far = 1000.0f;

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

        // Render planet
        planet_shader.use();
        planet_shader.setMat4("view", view_mat);
        planet_shader.setMat4("projection", projection_mat);
        glm::mat4 model_mat = glm::mat4(1.0f);
        model_mat = glm::scale(model_mat, glm::vec3(4.0f, 4.0f, 4.0f));
        planet_shader.setMat4("model", model_mat);
        planet.draw(planet_shader);

        // Render astroids
        astroid_shader.use();
        astroid_shader.setMat4("view", view_mat);
        astroid_shader.setMat4("projection", projection_mat);
        astroid.draw(astroid_shader, num_astroids);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    astroid.deallocate();
    planet.deallocate();

    glfwTerminate();
    return 0;
}
