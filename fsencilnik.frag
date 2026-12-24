#version 330
in vec3 gPos;
in vec3 gNorm;
in vec2 gUV;
in vec3 gColor;

uniform int vir_barve;
uniform vec3 dimen_min;
uniform vec3 dimen_max;
uniform vec3 solid_color;

out vec4 out_Color;
void main() {
    vec3 barva;

    switch (vir_barve) {
        case 1:
            barva = (gPos - dimen_min) / max(dimen_max - dimen_min, vec3(1e-6));
            break;
        case 2:
            barva = normalize(gNorm) * 0.5 + 0.5;
            break;
        case 3:
            barva = vec3(gUV, 0.0);
            break;
        case 4:
            barva = solid_color;
            break;
        default:
            barva = gColor;
            break;
    }

    out_Color=vec4(barva, 1);
}
