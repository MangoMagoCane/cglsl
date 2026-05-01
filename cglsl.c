/*
  NOTE(val):
    Instead of using a renderer and texture,
    the window's surface can be grabbed,
    converted to a new surface with the right
    pixel format and then blitted to the
    original surface.
*/

#include <dlfcn.h>
#include <sys/stat.h>

#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "frag.h"

#include "Hal/types.h"
#include "Hal/macros.h"
#define HAL_FILEIO_IMPLEMENTATION
#include "Hal/fileio.c"
#define HAL_ARENA_IMPLEMENTATION
#include "Hal/arena.c"

typedef struct Pixel
{
    u8 R;
    u8 G;
    u8 B;
    u8 A;
}
pixel;

typedef struct var_table
{
    cc8 *Symbol;
    void **VarRef;
}
var_table;

global_variable i32              GlobalSubSystemFlags = SDL_INIT_VIDEO;
global_variable SDL_Window      *GlobalWindow;
global_variable SDL_Renderer    *GlobalRenderer;
global_variable SDL_Texture     *GlobalTexture;

i64 LastDLLModTime;
cc8 *DLLFileName = "./frag.so";
void *DLLHandle;
void (*FragMain)();
vec2s *gl_FragCoord;
vec4s *FragColor;
dll_var *Uniforms;

internal i64
GetTimeOfLastFileMod(cc8 *FileName)
{
    struct stat FileStat = {};
    stat(FileName, &FileStat);
    i64 Result = FileStat.st_mtim.tv_sec;
    return Result;
}

SDL_AppResult
SDL_AppInit(void **AppState, i32 argc, c8 **argv)
{
    SDL_InitSubSystem(GlobalSubSystemFlags);

    GlobalWindow = SDL_CreateWindow(
        "CGLSL lmao",
        600,
        600,
        SDL_WINDOW_HIDDEN);
    GlobalRenderer = SDL_CreateRenderer(GlobalWindow, NULL);
    GlobalTexture = SDL_CreateTexture(GlobalRenderer, SDL_PIXELFORMAT_RGBX32, SDL_TEXTUREACCESS_STREAMING, 640, 480);

    if (argc > 1)
    {
        DLLFileName = argv[1];
    }
    DLLHandle = dlopen(DLLFileName, RTLD_NOW | RTLD_LOCAL);

    SDL_ShowWindow(GlobalWindow);
    return SDL_APP_CONTINUE;
}

SDL_AppResult
SDL_AppEvent(void *AppState, SDL_Event *Event)
{
    switch (Event->type)
    {
        case SDL_EVENT_QUIT:
        {
            return SDL_APP_SUCCESS;
        } break;

        case SDL_EVENT_WINDOW_RESIZED:
        {
            // NOTE(val): May need to be considered.
        } break;

        case SDL_EVENT_KEY_DOWN:
        {
            if (Event->key.scancode == SDL_SCANCODE_SPACE)
            {
                return SDL_APP_SUCCESS;
            }
        } break;
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult
SDL_AppIterate(void *AppState)
{
    const cc8 *error = SDL_GetError();
    if (strlen(error) > 0)
    {
        FormatLog("%s\n", error);
    }

    i64 NewDLLModTile = GetTimeOfLastFileMod(DLLFileName);
    if (NewDLLModTile > LastDLLModTime)
    {
        LastDLLModTime = NewDLLModTile;
        dlclose(DLLHandle);
        DLLHandle = dlopen(DLLFileName,  RTLD_NOW | RTLD_LOCAL);
        FragMain = dlsym(DLLHandle, "FragMain");
        gl_FragCoord = dlsym(DLLHandle, "gl_FragCoord");
        FragColor = dlsym(DLLHandle, "FragColor");
        Uniforms = dlsym(DLLHandle, "uniforms");
    }

    vec2s *Resolution;
    f32 *Time;
    var_table UniformsTable[] =
    {
        "Resolution", (void **)&Resolution,
        "Time", (void **)&Time,
    };

    for (i32 Idx = 0;
        Idx < ArrayCount (UniformsTable);
        ++Idx)
    {
        *UniformsTable[Idx].VarRef = NULL;
        for (dll_var *Uniform = Uniforms;
            Uniform->Symbol;
            ++Uniform)
        {
            if (strcmp(UniformsTable[Idx].Symbol, Uniform->Symbol) == 0)
            {
                *UniformsTable[Idx].VarRef = Uniform->Var;
                break;
            }
        }
        if (!UniformsTable[Idx].VarRef)
        {
            printf("Err: Could not find uniform: %s\n", UniformsTable[Idx].Symbol);
            return SDL_APP_FAILURE;
        }
    }

    void *Pixels;
    i32 Pitch;
    SDL_LockTexture(GlobalTexture, NULL, &Pixels, &Pitch);

    f32 TextureWidth;
    f32 TextureHeight;
    SDL_GetTextureSize(GlobalTexture, &TextureWidth, &TextureHeight);
    if (!(
        DLLHandle &&
        FragMain &&
        gl_FragCoord &&
        FragColor &&
        Uniforms))
    {
        printf("Err: Could not properly load shared object: %s\n", DLLFileName);
        return SDL_APP_FAILURE;
    }

    *Resolution = (vec2s){TextureWidth, TextureHeight};
    *Time = SDL_GetTicks() / 1000.0;
    u8 *Row = Pixels;
    for (i32 Y = 0; Y < (i32)TextureHeight; ++Y)
    {
        pixel *Pixel = (pixel *)Row;
        for (i32 X = 0; X < (i32)TextureWidth; ++X)
        {
            *gl_FragCoord = (vec2s){X, Y};
            *FragColor = (vec4s){}; // NOTE(val): Fun tearing if this is obmitted and FragMain() conditionally updates FragColor!!
            FragMain();

            Pixel->R = Clamp(0.0, FragColor->r, 1.0) * 255;
            Pixel->G = Clamp(0.0, FragColor->g, 1.0) * 255;
            Pixel->B = Clamp(0.0, FragColor->b, 1.0) * 255;
            Pixel->A = Clamp(0.0, FragColor->a, 1.0) * 255;
            Pixel += 1;
        }
        Row += Pitch;
    }

    SDL_UnlockTexture(GlobalTexture);

    SDL_RenderTexture(GlobalRenderer, GlobalTexture, NULL, NULL);
    SDL_RenderPresent(GlobalRenderer);

    return SDL_APP_CONTINUE;
}

void
SDL_AppQuit(void *AppState, SDL_AppResult result)
{
    SDL_DestroyTexture(GlobalTexture);
    SDL_DestroyRenderer(GlobalRenderer);
    SDL_DestroyWindow(GlobalWindow);
    SDL_QuitSubSystem(GlobalSubSystemFlags);
}
