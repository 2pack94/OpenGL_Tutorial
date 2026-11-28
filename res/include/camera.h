#ifndef CAMERA_H
#define CAMERA_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

// Default camera values
const float YAW_DEFAULT = -90.0f;
const float PITCH_DEFAULT = 0.0f;
const float MOVE_SPEED_DEFAULT = 3.0f;
const float SENSITIVITY_DEFAULT = 0.1f;
const float SCROLL_SENSITIVITY_DEFAULT = 0.1f;
const float FOV_DEFAULT = 45.0f;

// A camera class that processes input and calculates the view Matrix for use in OpenGL.
class Camera
{
public:
    // Defines the possible directions for camera Movement when processing keyboard input.
    enum CamMoveDir
    {
        NO_DIR,
        FORWARD,
        BACKWARD,
        LEFT,
        RIGHT,
        UP,
        DOWN
    };

    // Camera Attributes
    glm::vec3 Position;
    glm::vec3 Forward;
    glm::vec3 Up;
    glm::vec3 Right;
    glm::vec3 WorldUp;
    // Euler Angles: Yaw: Rotation around y-axis. Pitch: Rotation around x-axis
    float Yaw;
    float Pitch;
    // Camera options
    float MovementSpeed;
    float MouseSensitivity;
    float ScrollSensitivity;
    float Fov;

    // Constructor
    Camera(
        glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f),
        float yaw = YAW_DEFAULT,
        float pitch = PITCH_DEFAULT,
        float movement_speed = MOVE_SPEED_DEFAULT,
        float mouse_sensitivity = SENSITIVITY_DEFAULT,
        float scroll_sensitivity = SCROLL_SENSITIVITY_DEFAULT,
        float fov = FOV_DEFAULT,
        glm::vec3 world_up = glm::vec3(0.0f, 1.0f, 0.0f))
    {
        Position = position;
        WorldUp = world_up;
        Yaw = yaw;
        Pitch = pitch;
        MovementSpeed = movement_speed;
        MouseSensitivity = mouse_sensitivity;
        ScrollSensitivity = scroll_sensitivity;
        Fov = fov;
        updateCameraVectors();
    }

    glm::mat4 getViewMatrix()
    {
        return glm::lookAt(Position, Position + Forward, Up);
    }

    void processKeyboard(float delta_time, CamMoveDir forward_backward = NO_DIR, CamMoveDir left_right = NO_DIR, CamMoveDir up_down = NO_DIR)
    {
        if (forward_backward == NO_DIR && left_right == NO_DIR && up_down == NO_DIR)
            return;
        glm::vec3 movement_vector = glm::vec3(0.0f, 0.0f, 0.0f);
        if (forward_backward == FORWARD)
            movement_vector += Forward;
        else if (forward_backward == BACKWARD)
            movement_vector -= Forward;
        if (left_right == LEFT)
            movement_vector -= Right;
        else if (left_right == RIGHT)
            movement_vector += Right;
        if (up_down == UP)
            movement_vector += WorldUp;
        else if (up_down == DOWN)
            movement_vector -= WorldUp;
        Position += glm::normalize(movement_vector) * MovementSpeed * delta_time;
    }

    void processMouseMovement(float x_offset, float y_offset)
    {
        Yaw += x_offset * MouseSensitivity;
        Pitch += y_offset * MouseSensitivity;

        if (Pitch > 89.0f)
            Pitch = 89.0f;
        if (Pitch < -89.0f)
            Pitch = -89.0f;

        updateCameraVectors();
    }

    void processMouseScroll(float y_offset)
    {
        Fov -= y_offset * ScrollSensitivity;
        if (Fov < 1.0f)
            Fov = 1.0f;
        if (Fov > 45.0f)
            Fov = 45.0f;
    }

private:
    // Calculate the forward, right and up vector from the camera pitch and yaw angles.
    void updateCameraVectors()
    {
        glm::vec3 forward;
        forward.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        forward.y = sin(glm::radians(Pitch));
        forward.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        Forward = glm::normalize(forward);
        Right = glm::normalize(glm::cross(Forward, WorldUp));
        Up = glm::cross(Right, Forward);
    }
};
#endif // CAMERA_H
