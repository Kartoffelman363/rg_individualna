#version 330
layout(location=0) in vec3 in_Pos;
layout(location=1) in vec3 in_Norm;
layout(location=2) in vec2 in_UV;
layout(location=3) in vec3 in_Color;
uniform mat4 PVM;
out vec3 gPos;
out vec3 gNorm;
out vec2 gUV;
out vec3 gColor;
void main(){
    gl_Position=PVM*vec4(in_Pos, 1);
    gPos = in_Pos;
    gNorm = in_Norm;
    gUV = in_UV;
    gColor = in_Color;
}