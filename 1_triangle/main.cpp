#include <glad/glad.h>
#include <glfw/glfw3.h>

#include <iostream>

// This program renders an orange rectangle consting of 2 triangles.

const bool DRAW_WIREFRAME = false;
const unsigned int WINDOW_WIDTH = 800;
const unsigned int WINDOW_HEIGHT = 600;

// Vertex shader implementation
// The first line contains the GLSL version and profile declaration.
// The next line declares the input vertex attributes with the in keyword.
// It is a single vertex attribute containing the 3D coordinates.
// "layout(location = 0)" sets the location of the vertex attribute to 0.
// Layout Qualifier: https://wikis.khronos.org/opengl/Layout_Qualifier_(GLSL)
// The index of the vertex attribute pointer defined by glVertexAttribPointer must be set to this location.
// The output of the vertex shader will be set by the built-in variable gl_Position.
// Here the input position data is assigned without any modification.
// The fourth value in the output vector is used for perspective divide.
const char *VERTEX_SHADER_SOURCE =
    "#version 330 core\n"
    "layout(location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    "}\0";

// Fragment shader implementation
// The output of a fragment shader is a vector of size 4 representing the red, green, blue and alpha component (RGBA).
// The output value is declared with the out keyword.
// This shader always output an orange color.
const char *FRAGMENT_SHADER_SOURCE =
    "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main()\n"
    "{\n"
    "   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
    "}\n\0";

// Called when the user resizes the window.
void framebufferSizeCallback(GLFWwindow *window, int width, int height)
{
    // Set the OpenGL viewport to the size of the rendering window.
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

int main()
{
    // Initialize and configure GLFW
    glfwInit();
    // Set minimum supported OpenGL version
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    // Select OpenGL core profile
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create a window with GLFW and make the context of this window the main context on the current thread.
    GLFWwindow *window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // Initialize GLAD to load all OpenGL function pointers
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // Register a callback for when the user resizes the window.
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

    // Build and compile the shader program
    // Vertex shader
    unsigned int vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex_shader, 1, &VERTEX_SHADER_SOURCE, NULL);
    glCompileShader(vertex_shader);
    // Check for shader compile errors
    int success = 0;
    char info_log[512];
    glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(vertex_shader, sizeof(info_log), NULL, info_log);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n"
                  << info_log << std::endl;
        return -1;
    }
    // Fragment shader
    unsigned int fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment_shader, 1, &FRAGMENT_SHADER_SOURCE, NULL);
    glCompileShader(fragment_shader);
    // Check for shader compile errors
    glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(fragment_shader, sizeof(info_log), NULL, info_log);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n"
                  << info_log << std::endl;
        return -1;
    }
    // link shaders
    unsigned int shader_program = glCreateProgram();
    glAttachShader(shader_program, vertex_shader);
    glAttachShader(shader_program, fragment_shader);
    glLinkProgram(shader_program);
    // check for linking errors
    glGetProgramiv(shader_program, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(shader_program, 512, NULL, info_log);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n"
                  << info_log << std::endl;
        return -1;
    }
    // Once the shader program is linked, the shader objects are not needed any more.
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

    // Define vertex and index data
    float vertices[] = {
        0.5f, 0.5f, 0.0f,   // top right
        0.5f, -0.5f, 0.0f,  // bottom right
        -0.5f, -0.5f, 0.0f, // bottom left
        -0.5f, 0.5f, 0.0f   // top left
    };
    unsigned int indices[] = {
        0, 1, 3, // first Triangle
        1, 2, 3  // second Triangle
    };

    // Bind and generate the buffers
    unsigned int vbo = 0, vao = 0, ebo = 0;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);
    // Bind the VAO to store the following configurations in it
    glBindVertexArray(vao);

    // Bind the VBO to the buffer binding point GL_ARRAY_BUFFER.
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    // Copy the vertex data into the VBO. This copies the data to the GPU memory.
    // GL_STATIC_DRAW is selected for the intended usage of the data.
    // This is because the vertex data does not change and the data is used for every render call.
    // For other use cases see: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glBufferData.xhtml
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Configure the EBO similarly to the VBO.
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // Specify the location and data format of the vertex attributes (In this case its only one).
    // Parameters:
    // 1. index: Should match the location of the vertex attribute defined in the shader.
    // 2. size: Number of components of the vertex attribute.
    // 3. type: Data type of the components.
    // 4. normalized: If True and the input values are in integer format, map them to the
    //  range [-1,1] (for signed values) or [0,1] (for unsigned values).
    // 5. stride: Specifies the byte offset between consecutive vertex attributes.
    //  If the values in the array are tightly packed, stride can be set to 0 and OpenGL will automatically calculate it.
    // 6. pointer: Specifies the offset of the first component of the vertex attribute in the array.
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    // Enable the vertex attribute at index 0
    glEnableVertexAttribArray(0);

    // Optionally unbind the buffer objects by setting the buffer binding points to 0.
    // The VBO must not be unbound before calling glVertexAttribPointer and
    // the EBO must not be unbound before unbinding the VAO.
    // Manually unbinding is usually not needed, because a call to glBindVertexArray or glBindBuffer
    // automatically removes the previous binding.
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    if (DRAW_WIREFRAME)
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    // Render loop
    while (!glfwWindowShouldClose(window))
    {
        // Handle input
        processInput(window);

        // Clear the color buffer with a solid color
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shader_program);
        // Bind the VAO to access the stored configuration in it.
        // Because only 1 VAO and shader program is used,
        // glUseProgram and glBindVertexArray could also be called once outside of the loop.
        glBindVertexArray(vao);
        // glDrawElements takes its indices from the EBO currently bound to GL_ELEMENT_ARRAY_BUFFER.
        // When not using indexed rendering, the function glDrawArrays could be used.
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        // For the specified window, tell the GPU to swap the front and back buffers.
        glfwSwapBuffers(window);
        // Poll IO and window events (keys pressed/released, mouse moved etc.).
        // Causes the window and input callbacks associated with those events to be called.
        glfwPollEvents();
    }

    // Deallocate all resources
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ebo);
    glDeleteProgram(shader_program);

    glfwTerminate();
    return 0;
}
