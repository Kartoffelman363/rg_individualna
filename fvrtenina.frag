#version 330
in vec3 fragPos;
in vec3 fragNormal;

uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec3 I_a;
uniform vec3 I_p;
uniform vec3 R_a;
uniform vec3 R_d;
uniform vec3 R_s;
uniform float n_s;

out vec4 out_Color;

void main() {
    vec3 N = normalize(fragNormal);
    if (!gl_FrontFacing) N = -N;

    vec3 L = normalize(lightPos - fragPos);
    vec3 V = normalize(viewPos - fragPos);
    vec3 R = reflect(-L, N);

    float NdotL = max(dot(N, L), 0.0);
    float RdotV = (NdotL > 0.0) ? max(dot(R, V), 0.0) : 0.0;

    vec3 I = R_a * I_a
    + R_d * I_p * NdotL
    + R_s * I_p * pow(RdotV, n_s);
    out_Color = vec4(I, 1.0);
}