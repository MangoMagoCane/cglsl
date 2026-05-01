    // vec4s FragColorB = {};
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

void
FragMain()
{
    FragColor = (vec4s){};
    f32 I;

    f32 Fract;
    vec4s FragColorA = (vec4s){};
    {
        vec2s ST = glms_vec2_div(gl_FragCoord, Resolution);
        ST.x += cosf(Time) / 4.0;
        ST.y += sinf(Time) / 4.0;
        ST = glms_vec2_subs(glms_vec2_scale(ST, 2.0), 1);
        f32 D = glms_vec2_norm(glms_vec2_subs(glms_vec2_abs(ST), 0.75 * fabs(sinf(Time / 2.0))));
        Fract = modff(D * 10.0 * fabs(0.01 + sinf(Time) * 4.0), &I);
        FragColorA = (vec4s)
        {
            (Fract) * fabs(cosf(Time)) / 1.3,
            fabs(sinf(Time / powf(2.0, D))) * Fract,
            fabs(sinf(Time)) / 5.0 + (1.0 - Fract) * 0.2,
            1.0,
        };
    }

    f32 Fract2;
    vec4s FragColorB = (vec4s){};
    {
        vec2s ST = glms_vec2_div(gl_FragCoord, Resolution);
        ST.x += sinf(Time) / 3.0;
        ST.y += cosf(Time) / 3.0;
        ST = glms_vec2_subs(glms_vec2_scale(ST, 2.0), 1);
        f32 D = glms_vec2_norm(glms_vec2_subs(glms_vec2_abs(ST), 0.75 * fabs(cosf(Time / 2.0))));
        Fract2 = modff(D * 10.0 * fabs(0.01 + cosf(Time) * 4.0), &I);
        FragColorB = (vec4s)
        {
            (1.0 - Fract2) * fabs(sinf(Time)) / 1.3,
            (fabs(sinf(Time * D * D)) * Fract2),
            (1.0 - Fract2) * fabs(sinf(Time)) / 5.0,
            1.0,
        };
    }

    if (Fract <= Fract2)
    {
        FragColor.r = glm_lerp(FragColorA.r, FragColorA.r, 0.5 + sinf(Time / 10.0) / 5.0);
        FragColor.g = glm_lerp(FragColorA.g, FragColorA.g, 0.5 + cosf(Time / 10.0) / 5.0);
        FragColor.b = glm_lerp(FragColorA.b, FragColorA.b, 0.5);
    }
}
