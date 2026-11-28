#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <shader.h>
#include <ft2build.h>
#include FT_FREETYPE_H

#include <iostream>
#include <map>
#include <random>
#include <format>

// This program uses the FreeType library to render text on the screen with a TrueType font.
// For each of the first 128 ASCII characters a separate texture is generated.
// Each glyph texture is then rendered on a quad based on the characters that shall be rendered.
// Press the "B" key to enable/ disable blending. If blending is disabled, the quad dimensions can be seen.

const unsigned int WINDOW_WIDTH = 800;
const unsigned int WINDOW_HEIGHT = 600;

float delta_time = 0.0f;
float last_frame = 0.0f;

bool enable_blending = true;

// struct that stores relevant information for a character loaded using FreeType
struct Character
{
    unsigned int texture_id; // Glyph texture ID
    glm::ivec2 size;         // Size of glyph in pixels
    glm::ivec2 bearing;      // Offset from vertical/ horizontal baseline to left/ top of glyph in pixels
    unsigned int advance;    // Horizontal offset from baseline to advance to next glyph in 1/64 pixels
};

// Called when the user resizes the window.
void framebufferSizeCallback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_B && action == GLFW_PRESS)
    {
        enable_blending = !enable_blending;
        if (enable_blending)
            std::cout << "Blending enabled" << std::endl;
        else
            std::cout << "Blending disabled" << std::endl;
    }
}

// Render a line of text at position x, y. The text size can be scaled and the text color can be set.
// x is the left edge and y is the bottom edge of the text.
void renderText(Shader &shader, unsigned int vbo, unsigned int vao, std::map<GLchar, Character> &characters,
                std::string text, float x, float y, float scale, glm::vec3 color)
{
    shader.use();
    shader.setVec3("textColor", color);
    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(vao);

    for (std::string::const_iterator char_it = text.begin(); char_it != text.end(); char_it++)
    {
        // Use the ASCII code as key to the character map.
        Character character = characters[*char_it];

        // Move the quad to the right by bearing.x and down by the amount that the glyph is below the baseline.
        float xpos = x + character.bearing.x * scale;
        float ypos = y - (character.size.y - character.bearing.y) * scale;
        float width = character.size.x * scale;
        float height = character.size.y * scale;

        // Update the VBO for each character
        float vertices[][4] = {
            // positions // texture coordinates
            {xpos, ypos, 0.0f, 1.0f},                 // bottom-left
            {xpos + width, ypos, 1.0f, 1.0f},         // bottom-right
            {xpos, ypos + height, 0.0f, 0.0f},        // top-left
            {xpos + width, ypos + height, 1.0f, 0.0f} // top-right
        };
        // Render glyph texture on quad
        glBindTexture(GL_TEXTURE_2D, character.texture_id);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        // glBufferSubData is used instead of glBufferData to avoid reallocating the data store
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
        glBindBuffer(GL_ARRAY_BUFFER, 0);

        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        // Advance cursor to the next glyph.
        // Bitshift by 6 to divide by 64 to get amount of pixels.
        x += (character.advance >> 6) * scale;
    }
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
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

    // Initialize GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // Register callbacks
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetKeyCallback(window, keyCallback);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Build the shader program
    Shader shader("text.vert", "text.frag");

    // Set orthographic projection matrix.
    // With this matrix, all vertex coordinates can be set in screen coordinates.
    glm::mat4 projection_mat = glm::ortho(0.0f, static_cast<float>(WINDOW_WIDTH), 0.0f, static_cast<float>(WINDOW_HEIGHT));
    shader.use();
    shader.setMat4("projection", projection_mat);

    // Initialize freetype library
    FT_Library freetype;
    if (FT_Init_FreeType(&freetype))
    {
        std::cout << "ERROR::FREETYPE: Could not init FreeType Library" << std::endl;
        return -1;
    }

    // Load font
    FT_Face face;
    if (FT_New_Face(freetype, "../res/fonts/consola.ttf", 0, &face))
    {
        std::cout << "ERROR::FREETYPE: Failed to load font" << std::endl;
        return -1;
    }

    // Set glyph height in pixels. The width will be calculated dynamically.
    FT_Set_Pixel_Sizes(face, 0, 48);

    // Set the byte-alignment for the texture width to 1. (Default: 4)
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    // Load the first 128 ASCII characters
    std::map<GLchar, Character> characters;
    for (unsigned char char_code = 0; char_code < 128; char_code++)
    {
        // Load character glyph
        if (FT_Load_Char(face, char_code, FT_LOAD_RENDER))
        {
            std::cout << "ERROR::FREETYTPE: Failed to load Glyph" << std::endl;
            continue;
        }
        // Generate texture for each glyph
        unsigned int texture;
        glGenTextures(1, &texture);
        glBindTexture(GL_TEXTURE_2D, texture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, face->glyph->bitmap.width, face->glyph->bitmap.rows, 0, GL_RED,
                     GL_UNSIGNED_BYTE, face->glyph->bitmap.buffer);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        Character character = {
            texture,
            glm::ivec2(face->glyph->bitmap.width, face->glyph->bitmap.rows),
            glm::ivec2(face->glyph->bitmap_left, face->glyph->bitmap_top),
            static_cast<unsigned int>(face->glyph->advance.x)};
        characters.insert(std::pair<char, Character>(char_code, character));
    }
    glBindTexture(GL_TEXTURE_2D, 0);
    // Destroy FreeType library object and all of it's resources
    FT_Done_Face(face);
    FT_Done_FreeType(freetype);

    // Configure VBO/ VAO for glyph texture quads
    unsigned int vbo_quad = 0, vao_quad = 0;
    glGenVertexArrays(1, &vao_quad);
    glGenBuffers(1, &vbo_quad);
    glBindVertexArray(vao_quad);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_quad);
    // The vertex data will be set later before rendering each glyph.
    // Because the VBO will change repeatedly, GL_DYNAMIC_DRAW has to be used.
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 4 * 4, NULL, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    float fps_update_timer = 0.0f;
    const float fps_update_period = 0.2f;
    std::string fps_str = "";
    while (!glfwWindowShouldClose(window))
    {
        float current_frame = static_cast<float>(glfwGetTime());
        delta_time = current_frame - last_frame;
        last_frame = current_frame;
        if (delta_time > 0.07f)
            delta_time = 0.07f;
        fps_update_timer += delta_time;
        if (fps_update_timer > fps_update_period)
        {
            fps_str = std::to_string(int(1 / delta_time));
            fps_update_timer = 0.0f;
        }

        processInput(window);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        if (enable_blending)
            glEnable(GL_BLEND);
        else
            glDisable(GL_BLEND);

        renderText(shader, vbo_quad, vao_quad, characters, "This is sample text", 25.0f, 25.0f, 1.0f, glm::vec3(0.5f, 0.8f, 0.2f));
        renderText(shader, vbo_quad, vao_quad, characters, "(C) LearnOpenGL.com", 540.0f, 570.0f, 0.5f, glm::vec3(0.3f, 0.7f, 0.9f));
        renderText(shader, vbo_quad, vao_quad, characters, fps_str + " FPS", 15.0f, 575.0f, 0.4f, glm::vec3(0.1f, 0.9f, 0.1f));

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glDeleteVertexArrays(1, &vao_quad);
    glDeleteBuffers(1, &vbo_quad);

    glfwTerminate();
    return 0;
}
