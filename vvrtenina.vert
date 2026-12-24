#version 330
layout(location=0) in vec3 in_Pos;
layout(location=1) in vec3 in_Norm;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec3 fragPos;
out vec3 fragNormal;

void main() {
    fragPos    = vec3(model * vec4(in_Pos, 1.0));
    fragNormal = mat3(transpose(inverse(model))) * in_Norm;
    gl_Position = projection * view * vec4(fragPos, 1.0);
}