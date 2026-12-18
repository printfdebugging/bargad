#ifndef LEARNOPENGL_COMMON_H
#define LEARNOPENGL_COMMON_H

#include "engine/scripting.h"
#include "engine/shader.h"
#include "engine/window.h"

enum program
{
	program_textured_square,
	program_rotating_cube,
};

enum vertex_attribute
{
	vertex_attribute_position,
	vertex_attribute_color,
	vertex_attribute_uv,
};

static const char *attributes[] = {
	[vertex_attribute_position] = "position",
	[vertex_attribute_color] = "color",
	[vertex_attribute_uv] = "uv",
};

extern GLFWwindow *W;
extern lua_State *L;
extern bool full_reload;
extern bool quit;
extern u32 shader_program;

void main_textured_square();
void main_rotating_cube();
void window_key_callback_shared(GLFWwindow *w, i32 key, i32 scancode, i32 action, i32 mods);
void window_close_callback_shared(GLFWwindow *w);

void LuaReloadConfig();

#endif
