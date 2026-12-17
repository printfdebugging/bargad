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

int
main(int argc, char *argv[])
{
	W = window_create(wo);
	switch(P)
	{
		case program_textured_square: main_textured_square();
		case program_rotating_cube:   main_rotating_cube();
	}

	window_destroy(W);
	glfwTerminate();
}
