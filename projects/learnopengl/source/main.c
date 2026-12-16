#include "engine/window.h"

int textured_square(GLFWwindow *w);
int rotating_cube(GLFWwindow *w);

enum prog
{
	prog_textured_square,
	prog_rotating_cube,
};

enum prog p = prog_rotating_cube;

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

int
main(int argc, char *argv[])
{
	GLFWwindow *w = window_create(wo);
	switch(p)
	{
		case prog_textured_square: return textured_square(w);
		case prog_rotating_cube:   return rotating_cube(w);
	}

	window_destroy(w);
	glfwTerminate();
}
