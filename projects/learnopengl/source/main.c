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

GLFWwindow *W = NULL;
lua_State *L = NULL;
bool quit = false;
bool fullreload = false;
Program p = ProgRotatingCube;

static void
LoadConfig()
{
	if(!LuaLoadFile(L, __FILE__ ".lua"))
	{
		LOG_WARNING("Failed to load config %s\n", __FILE__ ".lua");
		return;
	}
}

void
window_key_callback_shared(GLFWwindow *w, i32 key, i32 scancode, i32 action, i32 mods)
{
	if((mods & GLFW_MOD_SHIFT) && (key == GLFW_KEY_Q) && (action == GLFW_PRESS))
	{
		glfwSetWindowShouldClose(w, GLFW_TRUE);
		quit = true;
		return;
	}

	/* todo: note down how really window manager's quit touches glfw and or disable that if possible.. it
	 * hangs the window..*/

	if((mods & GLFW_MOD_SHIFT) && (key == GLFW_KEY_R) && (action == GLFW_PRESS))
		fullreload = true;
}

int
main(int argc, char *argv[])
{
	W = window_create(wo);
	L = LuaInit(true);

	LoadConfig();

	while(!quit)
	{
		switch(p)
		{
			case ProgTexturedSquare: main_TexturedSquare(); break;
			case ProgRotatingCube:   main_RotatingCube(); break;
		}

		if(fullreload == true)
		{
			LoadConfig();
			fullreload = false;
		}
	}

	window_destroy(W);
	LuaDeInit(L);
	glfwTerminate();
}
