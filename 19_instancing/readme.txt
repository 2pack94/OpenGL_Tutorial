Instancing:
Instancing is a technique where many objects with equal vertex data are drawn at once with a single render call.
This removes all communication between CPU and GPU between rendering each object.
To render using instancing, the functions glDrawArraysInstanced and glDrawElementsInstanced are used.
They take an additional parameter of instancecount, that specifies the number of instances to be rendered.
The vertex shader has a built-in variable called gl_InstanceID, which is incremented for each instance being rendered,
starting at 0.
gl_InstanceID can be used for example to index a uniform array that contains a model matrix for each instance.
Note that the amount of uniform data that can be send to the vertex shader is limited by GL_MAX_VERTEX_UNIFORM_COMPONENTS.

Instanced arrays:
An alternative of sending an array of uniform data to the vertex shader where each element contains data for an instance,
instanced arrays can be used. This avoids the limitations in the maximum amount of uniform data.
Instanced arrays are defined as a vertex attribute that are updated per instance instead of per vertex.

glVertexAttribDivisor: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glVertexAttribDivisor.xhtml
This function tells OpenGL when to update the content of a vertex attribute to the next element.
parameters:
    index: Specify the index of the vertex attribute.
    divisor: Number of instances at which vertex attributes advance.
        If 0, the vertex attribute advances once per vertex.
        If 1, the content of the vertex attribute is updated when a new instance is rendered.
