#ifndef LEARNOPENGL_COMMON_H
#define LEARNOPENGL_COMMON_H

#include "engine/scripting.h"
#include "engine/window.h"

typedef enum Program
{
	ProgTexturedSquare = 0,
	ProgRotatingCube = 1,
} Program;

extern GLFWwindow *W;
extern lua_State *L;
extern bool quit;
extern bool fullreload;

void main_TexturedSquare();
void main_RotatingCube();
void window_key_callback_shared(GLFWwindow *w, i32 key, i32 scancode, i32 action, i32 mods);

#endif
