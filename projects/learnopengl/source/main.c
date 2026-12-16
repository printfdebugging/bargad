#include "common.h"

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

GLFWwindow *W;

int
main(int argc, char *argv[])
{
	W = window_create(wo);
	switch(p)
	{
		case prog_textured_square: textured_square();
		case prog_rotating_cube:   rotating_cube();
	}

	window_destroy(W);
	glfwTerminate();
}
