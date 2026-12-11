#include "engine/image.h"
#include "engine/logger.h"
#include "engine/macros.h"
#include "engine/shader.h"
#include "engine/window.h"

#include <stdlib.h>

static const char vshader_source[] = {
#embed "textured-square.vert"
	, '\0'
};

static const char fshader_source[] = {
#embed "textured-square.frag"
	, '\0'
};

enum vertex_attribute
{
	vertex_attribute_position,
	vertex_attribute_color,
	vertex_attribute_uv,
};

static const char *attributes[] = {
	[vertex_attribute_position] = "in_vertex_position",
	[vertex_attribute_color] = "in_vertex_color",
	[vertex_attribute_uv] = "in_vertex_uv",
};

#define version "#version 460 core"
static const char *vshader[] = { version, vshader_source };
static const char *fshader[] = { version, fshader_source };

static void window_scroll_callback(GLFWwindow *window, f64 x, f64 y);
static void window_framebuffer_resize_callback(GLFWwindow *window, i32 width, i32 height);
static void window_cursor_position_callback(GLFWwindow *window, f64 x, f64 y);
static void window_key_callback(GLFWwindow *window, i32 key, i32 scancode, i32 action, i32 mods);
static void window_error_callback(int code, const char *description);

static struct window_options window_options = {
	.userdata = NULL,
	.properties = (struct window_properties) {
		.width = 1200,
		.height = 600,
		.title = "GLFWwindow",
	},
	.callbacks = (struct window_callbacks) {
		.cursor_position = window_cursor_position_callback,
		.scroll = window_scroll_callback,
		.framebuffer_resize = window_framebuffer_resize_callback,
		.key = window_key_callback,
		.error = window_error_callback,
	},
	.attributes = (struct window_attributes) {
		.resizable = false,
		.scalable = true,
		.decorated = true,
		.transparent = false,
		.samples = 4,
	},
};

/* clang-format off */
static f32 vertices[] = {
	-0.25f, -0.5f, 0.0f,
	 0.25f, -0.5f, 0.0f,
	 0.25f,  0.5f, 0.0f,
	-0.25f,  0.5f, 0.0f,
};

static f32 colors[] = {
   1.0f, 0.0f, 0.0f, 
   0.0f, 1.0f, 0.0f,
   0.0f, 0.0f, 1.0f,
   1.0f, 1.0f, 0.0f,
};

f32 uv[] = {
	0.0f, 0.0f,
	1.0f, 0.0f,
	1.0f, 1.0f,
	0.0f, 1.0f,
};

u32 indices[] = {
	0, 1, 2,
	0, 2, 3,
};
/* clang-format on */

int
textured_square(int argc, char *argv[])
{
	GLFWwindow *window = window_create(window_options);

	u32 varray;
	glGenVertexArrays(1, &varray);
	glBindVertexArray(varray);

	u32 buffer_vertex;
	glGenBuffers(1, &buffer_vertex);
	glBindBuffer(GL_ARRAY_BUFFER, buffer_vertex);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	glVertexAttribPointer(vertex_attribute_position, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(f32), (void *)0);
	glEnableVertexAttribArray(vertex_attribute_position);

	u32 buffer_color;
	glGenBuffers(1, &buffer_color);
	glBindBuffer(GL_ARRAY_BUFFER, buffer_color);
	glBufferData(GL_ARRAY_BUFFER, sizeof(colors), colors, GL_STATIC_DRAW);
	glVertexAttribPointer(vertex_attribute_color, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(f32), (void *)0);
	glEnableVertexAttribArray(vertex_attribute_color);

	u32 buffer_uv;
	glGenBuffers(1, &buffer_uv);
	glBindBuffer(GL_ARRAY_BUFFER, buffer_uv);
	glBufferData(GL_ARRAY_BUFFER, sizeof(uv), uv, GL_STATIC_DRAW);
	glVertexAttribPointer(vertex_attribute_uv, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(f32), (void *)0);
	glEnableVertexAttribArray(vertex_attribute_uv);

	u32 buffer_indices;
	glGenBuffers(1, &buffer_indices);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffer_indices);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	u32 program = shCreateProg(vshader, countof(vshader), fshader, countof(fshader), attributes, countof(attributes));

	image image = { 0 };
	image_init_from_file(&image, PROJECT_ASSETS "bargad.png");
	u64 image_format = image_format_from_channels(image.ch);

	u32 texture_unit = 0;
	glActiveTexture(GL_TEXTURE0 + texture_unit);

	u32 texture;
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexImage2D(GL_TEXTURE_2D, 0, (i32)image_format, image.w, image.h, 0, (u32)image_format, GL_UNSIGNED_BYTE, image.data);
	glGenerateMipmap(GL_TEXTURE_2D);
	glTextureParameteri(texture, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
	glTextureParameteri(texture, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
	glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	{
		i32 location = glGetUniformLocation(program, "uniform_texture0");
		if(location == -1)
			LOG_FATAL("Invalid uniform location, got -1\n");
		glProgramUniform1i(program, location, (i32)texture_unit);
	}

	glClearColor(HexRGBA(0X00212bFF));
	glUseProgram(program);

	while(!glfwWindowShouldClose(window))
	{
		window_poll_events();
		glClear(GL_COLOR_BUFFER_BIT);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		window_swap_buffers(window);
	}

	image_deinit(&image);
	window_destroy(window);
	glfwTerminate();
	return EXIT_SUCCESS;
}

void
window_scroll_callback(GLFWwindow *window, f64 x, f64 y)
{
}

void
window_framebuffer_resize_callback(GLFWwindow *window, i32 width, i32 height)
{
	glViewport(0, 0, width, height);
}

void
window_cursor_position_callback(GLFWwindow *window, f64 x, f64 y)
{
}

void
window_key_callback(GLFWwindow *window, i32 key, i32 scancode, i32 action, i32 mods)
{
	if((mods & GLFW_MOD_SHIFT) && (key == GLFW_KEY_Q) && (action == GLFW_PRESS))
		glfwSetWindowShouldClose(window, GLFW_TRUE);
}

void
window_error_callback(i32 code, const char *description)
{
	LOG_ERROR("[code: %i], description: %s\n", code, description);
}
