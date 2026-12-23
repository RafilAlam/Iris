#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNorm;
layout (location = 2) in vec2 aTexCoord;

out vec3 Norm;
out vec2 TexCoord;

void main()
{
    gl_Position = vec4(aPos, 1.0);
    Norm = aNorm;
    TexCoord = aTexCoord;
}