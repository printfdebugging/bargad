#include "common.h"

static struct window_options wo = {
	.userdata = NULL,
	.properties = (struct window_properties) {
		.width = 1200,
		.height = 600,
		.title = "GLFWwindow",
	},
	.attributes = (struct window_attributes) {
		.resizable = false,
		.scalable = true,
		.decorated = true,
		.transparent = false,
		.samples = 4,
	},
};

GLFWwindow *W;
lua_State *L;
enum program P = program_rotating_cube;

u32 shader_program = 0;
bool full_reload = true;
bool quit = false;

void
window_key_callback_shared(GLFWwindow *w, i32 key, i32 scancode, i32 action, i32 mods)
{
	if((mods & GLFW_MOD_SHIFT) && (key == GLFW_KEY_Q) && (action == GLFW_PRESS))
	{
		glfwSetWindowShouldClose(w, GLFW_TRUE);
		quit = true;
		return;
	}

	if((mods & GLFW_MOD_CONTROL) && (key == GLFW_KEY_R) && (action == GLFW_PRESS))
		LuaReloadConfig();

	if((mods & GLFW_MOD_SHIFT) && (key == GLFW_KEY_R) && (action == GLFW_PRESS))
		full_reload = true;
}

void
window_close_callback_shared(GLFWwindow *w)
{
	quit = true;
	glfwSetWindowShouldClose(w, GLFW_TRUE);
}

void
LuaReloadConfig()
{
	LuaClearPackageCache(L);
	if(!LuaLoadFile(L, APPLICATION_LUA_RUNTIME_PATH "init.lua"))
	{
		LOG_WARNING("Failed to load config %s\n", APPLICATION_LUA_RUNTIME_PATH "init.lua");
		return;
	}
}

int
main(int argc, char *argv[])
{
	W = window_create(wo);
	L = LuaInit(true);
	LuaAppendRuntimePath(L, APPLICATION_LUA_RUNTIME_PATH "?.lua");
	LuaAppendRuntimePath(L, PROJECT_LUA_RUNTIME_PATH "?.lua");

	LuaSetString(L, "PROJECT_ASSETS", PROJECT_ASSETS);
	LuaSetString(L, "APPLICATION_ASSETS", APPLICATION_ASSETS);

	while(!quit)
	{
		if(full_reload)
		{
			LuaReloadConfig();
			full_reload = false;
		}

		P = LuaGetNumber(L, "P");

		switch(P)
		{
			case program_textured_square: main_textured_square(); break;
			case program_rotating_cube:   main_rotating_cube(); break;
		}
	}

	lua_close(L);
	shader_destroy_program(shader_program);
	window_destroy(W);
	glfwTerminate();
}
