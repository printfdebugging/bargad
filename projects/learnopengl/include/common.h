#ifndef LEARNOPENGL_COMMON_H
#define LEARNOPENGL_COMMON_H

#include "engine/scripting.h"
#include "engine/window.h"

enum program
{
	program_textured_square,
	program_rotating_cube,
};

extern GLFWwindow *W;
extern lua_State *L;
extern bool full_reload;
extern bool quit;

void main_textured_square();
void main_rotating_cube();
void window_key_callback_shared(GLFWwindow *w, i32 key, i32 scancode, i32 action, i32 mods);
void window_close_callback_shared(GLFWwindow *w);
void load_lua_config();

#endif
