#include "common.h"

enum program P = program_rotating_cube;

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
bool full_reload = false;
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

	if((mods & GLFW_MOD_SHIFT) && (key == GLFW_KEY_R) && (action == GLFW_PRESS))
		full_reload = true;
}

void
window_close_callback_shared(GLFWwindow *w)
{
	quit = true;
	glfwSetWindowShouldClose(w, GLFW_TRUE);
}

static void
load_lua_config()
{
	if(!LuaLoadFile(L, __FILE__ ".lua"))
	{
		LOG_WARNING("Failed to load config %s\n", __FILE__ ".lua");
		return;
	}

	P = LuaGetNumber(L, "P");
}

int
main(int argc, char *argv[])
{
	W = window_create(wo);
	L = luaL_newstate();

	load_lua_config();

	while(!quit)
	{
		switch(P)
		{
			case program_textured_square: main_textured_square();
			case program_rotating_cube:   main_rotating_cube();
		}

		if(full_reload)
		{
			load_lua_config();
			full_reload = false;
		}
	}

	lua_close(L);
	window_destroy(W);
	glfwTerminate();
}
