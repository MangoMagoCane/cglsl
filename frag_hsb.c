#include "frag.h"

vec4s FragColor;
vec2s gl_FragCoord;

vec2s Resolution;
f32 Time;

dll_var uniforms[] =
{
    "Resolution", &Resolution,
    "Time", &Time,
    0,
};

vec3s
hsb2rgb(vec3s C)
{
    vec3s RGB =
        glms_vec3_clamp(
            glms_vec3_subs(
                glms_vec3_abs(
                    glms_vec3_subs(
                        glms_vec3_mods(
                            glms_vec3_adds(
                                (vec3s){0.0, 4.0, 2.0},
                                (C.x * 6.0)),
                            6.0),
                        3.0)),
                1.0),
        0.0,
        1.0);
    RGB = glms_vec3_mul(glms_vec3_mul(RGB, RGB), glms_vec3_adds(glms_vec3_scale(RGB, -2.0), 3.0));
    vec3s Result =glms_vec3_scale(glms_vec3_lerp((vec3s){1.0, 1.0, 1.0}, RGB, C.y), C.z);
    return Result;
}

void
FragMain()
{
    vec2s ST = glms_vec2_div(gl_FragCoord, Resolution);
    vec2s ToCenter = glms_vec2_sub((vec2s){0.5, 0.5}, ST);
    f32 Angle = atan2f(ToCenter.y, ToCenter.x);
    f32 Radius = glms_vec2_norm(ToCenter) * 2.0;
    vec3s Color = hsb2rgb((vec3s){Angle / TAU32 + 0.5, Radius, 1.0});
    FragColor = (vec4s){Color.x, Color.y, Color.z, 1.0};
}

