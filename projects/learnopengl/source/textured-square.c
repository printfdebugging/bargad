#include "common.h"

#include "engine/image.h"
#include "engine/logger.h"
#include "engine/macros.h"
#include "engine/shader.h"

#include <stdlib.h>

static const char vshader_source[] = {
#embed "textured-square.c.vert"
	, '\0'
};

static const char fshader_source[] = {
#embed "textured-square.c.frag"
	, '\0'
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

#define version "#version 460 core"
static const char *vshader[] = { version, vshader_source };
static const char *fshader[] = { version, fshader_source };

static void window_scroll_callback(GLFWwindow *w, f64 x, f64 y);
static void window_framebuffer_resize_callback(GLFWwindow *w, i32 width, i32 height);
static void window_cursor_position_callback(GLFWwindow *w, f64 x, f64 y);
static void window_key_callback(GLFWwindow *w, i32 key, i32 scancode, i32 action, i32 mods);
static void window_error_callback(int code, const char *description);

static struct window_callbacks cb = {
	.cursor_position = window_cursor_position_callback,
	.scroll = window_scroll_callback,
	.framebuffer_resize = window_framebuffer_resize_callback,
	.key = window_key_callback,
	.error = window_error_callback,
	.close = window_close_callback_shared,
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

static void
load_lua_config()
{
	if(!LuaLoadFile(L, __FILE__ ".lua"))
	{
		LOG_WARNING("Failed to load config %s\n", __FILE__ ".lua");
		return;
	}
}

void
main_textured_square()
{
	window_setup_callbacks(W, cb);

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

	u32 sp = shader_create_program(vshader, countof(vshader), fshader, countof(fshader), attributes, countof(attributes));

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

	i32 T0 = shader_get_location(sp, "T0");
	glProgramUniform1i(sp, T0, (i32)texture_unit);

	glClearColor(HexRGBA(0X00212bFF));
	glUseProgram(sp);

	while(!glfwWindowShouldClose(W))
	{
		if(full_reload)
			break;

		window_poll_events();
		glClear(GL_COLOR_BUFFER_BIT);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		window_swap_buffers(W);
	}

	glDeleteBuffers(1, &buffer_vertex);
	glDeleteBuffers(1, &buffer_color);
	glDeleteBuffers(1, &buffer_uv);
	glDeleteBuffers(1, &buffer_indices);
	glDeleteVertexArrays(1, &varray);

	glDeleteTextures(1, &texture);

	shader_destroy_program(sp);
	image_deinit(&image);
}

void
window_scroll_callback(GLFWwindow *w, f64 x, f64 y)
{
}

void
window_framebuffer_resize_callback(GLFWwindow *w, i32 width, i32 height)
{
	glViewport(0, 0, width, height);
}

void
window_cursor_position_callback(GLFWwindow *w, f64 x, f64 y)
{
}

void
window_key_callback(GLFWwindow *w, i32 key, i32 scancode, i32 action, i32 mods)
{
	if((mods & GLFW_MOD_CONTROL) && (key == GLFW_KEY_R) && (action == GLFW_PRESS))
		load_lua_config();
	window_key_callback_shared(w, key, scancode, action, mods);
}

void
window_error_callback(i32 code, const char *description)
{
	LOG_ERROR("[code: %i], description: %s\n", code, description);
}
