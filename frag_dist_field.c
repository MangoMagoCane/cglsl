#include "frag.h"

vec4s FragColorA;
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
    FragColorA = (vec4s){};
    f32 I;

    f32 Fract;
    vec2s ST = glms_vec2_div(gl_FragCoord, Resolution);
    ST.x += cosf(Time) / 4.0;
    ST.y += sinf(Time) / 4.0;
    ST = glms_vec2_subs(glms_vec2_scale(ST, 2.0), 1);
    f32 D = glms_vec2_norm(glms_vec2_subs(glms_vec2_abs(ST), 0.75 * fabs(sinf(Time / 2.0))));
    Fract = modff(D * 10.0 * fabs(0.01 + sinf(Time) * 4.0), &I);
    if (Fract * Fract > D)
    {
        FragColorA = (vec4s)
            {
            (Fract) * fabs(cosf(Time)) / 1.3,
            fabs(sinf(Time / powf(2.0, D))) * Fract,
            fabs(sinf(Time)) / 5.0 + (1.0 - Fract) * 0.2,
            1.0,
        };
    }
}

