Camera coordinate system:
The camera direction/ forward vector can be calculated by subtracting the camera position vector from a camera target point.
By convention (in OpenGL) the camera points towards the negative z-axis.
That means the inverted direction vector of the camera is the camera z-axis.
The camera right axis is the camera positive x-axis which points towards the left of the camera z-axis.
The camera right axis can be constructed by the cross product of the world up-axis and the camera z-axis:
V_cam_right_axis = V_world_up_axis x V_cam_z_axis
Note: When building a cross product c = a x b the right hand rule applies, where a is the thumb and b is the index finger.
Note: In order for this to work, the camera must not be allowed to point straight up or straight down.
The camera up-axis (positive y-axis) can then be calculated with the cross product:
V_cam_up_axis = V_cam_z_axis x V_cam_right_axis

Look at:
A LookAt matrix transforms a vector from a coordinate system to another coordinate system.
The function glm::lookAt creates such a matrix from the camera position, a target point and the world up vector.
This matrix can then be used as the view matrix.

Look around:
pitch: Rotation around the x-axis. Represents how much the camera is looking up or down.
yaw: Rotation around the y-axis. Represents how much the camera is looking to the left or to the right.
roll: Rotation around the z-axis. Mostly used for space-flight cameras.
This description is about a normal FPS-style camera.
Here the roll-angle is always 0 and the pitch angle is constrained between -89 and 89 degrees.
Horizontal mouse movement affects the yaw and vertical mouse movement affects the pitch.
The yaw and pitch value will be updated each frame by adding the mouse offset since the last frame
multiplied by a mouse sensitivity value:
yaw = yaw_old + (x_offset * sensitivity)
pitch = pitch_old + (y_offset * sensitivity)
From the yaw and pitch angles, the new camera forward vector can be calculated as follows:
forward_x = cos(yaw) * cos(pitch);
forward_y = sin(pitch);
forward_z = sin(yaw) * cos(pitch);
These formulas can be derived from trigonometric relationships.
Individually look at the forward vector on the xz-plane, yx-plane and the yz-plane
of the camera coordinate system and assume a triangle hypotenuse length of 1.
From this forward vector, the camera right- and up-axis can be recalculated.
