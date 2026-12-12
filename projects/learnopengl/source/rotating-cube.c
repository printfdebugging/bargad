#include "engine/features.h"
#include "engine/image.h"
#include "engine/logger.h"
#include "engine/macros.h"
#include "engine/shader.h"
#include "engine/window.h"

#include "cglm/struct.h"

#include <stdlib.h>

static const char vshader_source[] = {
#embed "rotating-cube.vert"
	, '\0'
};

static const char fshader_source[] = {
#embed "rotating-cube.frag"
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

struct uniform_locations
{
	i32 T0;
	i32 M;
	i32 V;
	i32 P;
};

#define version "#version 460 core"
static const char *vshader[] = { version, vshader_source };
static const char *fshader[] = { version, fshader_source };

static void window_scroll_callback(GLFWwindow *window, f64 x, f64 y);
static void window_framebuffer_resize_callback(GLFWwindow *window, i32 width, i32 height);
static void window_cursor_position_callback(GLFWwindow *window, f64 x, f64 y);
static void window_key_callback(GLFWwindow *window, i32 key, i32 scancode, i32 action, i32 mods);
static void window_error_callback(i32 code, const char *description);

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
	-0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
	 0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
	-0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

	-0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	-0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	-0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	-0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f
};
/* clang-format on */

int
rotating_cube(int argc, char *argv[])
{
	GLFWwindow *window = window_create(window_options);

	u32 varray;
	glGenVertexArrays(1, &varray);
	glBindVertexArray(varray);

	u32 buffer_vertex;
	glGenBuffers(1, &buffer_vertex);
	glBindBuffer(GL_ARRAY_BUFFER, buffer_vertex);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	glVertexAttribPointer(vertex_attribute_position, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(f32), (void *)0);
	glVertexAttribPointer(vertex_attribute_uv, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(f32), (void *)(3 * sizeof(f32)));
	glEnableVertexAttribArray(vertex_attribute_position);
	glEnableVertexAttribArray(vertex_attribute_uv);

	u32 sp = shader_create_program(vshader, countof(vshader), fshader, countof(fshader), attributes, countof(attributes));

	image img = { 0 };
	image_init_from_file(&img, PROJECT_ASSETS "bargad.png");
	u64 imgfmt = image_format_from_channels(img.ch);

	u32 texture_unit = 0;
	glActiveTexture(GL_TEXTURE0 + texture_unit);

	u32 texture;
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexImage2D(GL_TEXTURE_2D, 0, (i32)imgfmt, img.w, img.h, 0, (u32)imgfmt, GL_UNSIGNED_BYTE, img.data);
	glGenerateMipmap(GL_TEXTURE_2D);
	glTextureParameteri(texture, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
	glTextureParameteri(texture, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
	glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	struct uniform_locations locations = {
		.T0 = shader_get_location(sp, "T0"),
		.M = shader_get_location(sp, "M"),
		.V = shader_get_location(sp, "V"),
		.P = shader_get_location(sp, "P"),
	};

	glProgramUniform1i(sp, locations.T0, (i32)texture_unit);

	{
		mat4s V = { GLM_MAT4_IDENTITY_INIT };
		vec3s translate = { { 0.0f, 0.0f, -5.0f } };
		V = glms_translate(V, translate);
		glProgramUniformMatrix4fv(sp, locations.V, 1, GL_FALSE, V.col[0].raw);
	}

	{
		mat4s P = {};
		attribute_maybe_unused f32 angle = glm_rad(45.0f);
		attribute_maybe_unused f32 aspect = (f32)window_options.properties.width / (f32)window_options.properties.height;
		f32 near = 10.f;
		f32 far = 100.0f;
		// P = glms_perspective(angle, aspect, near, far);
		P = glms_ortho(-600, 600, -300, 300, near, far);
		glProgramUniformMatrix4fv(sp, locations.P, 1, GL_FALSE, P.col[0].raw);
	}

	glEnable(GL_DEPTH_TEST);
	glClearColor(HexRGBA(0X00212bFF));
	glUseProgram(sp);

	while(!glfwWindowShouldClose(window))
	{
		window_poll_events();

		{
			mat4s M = { GLM_MAT4_IDENTITY_INIT };
			f32 t = (f32)glfwGetTime();
			f32 angle = glm_rad(200.0f * t);
			vec3s axis = { { 1.0f, 1.0f, 0.0f } };
			vec3s scale = { { 100.0f, 100.0f, 100.0f } };
			M = glms_rotate(M, angle, axis);
			M = glms_scale(M, scale);
			glProgramUniformMatrix4fv(sp, locations.M, 1, GL_FALSE, M.col[0].raw);
		}

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glDrawArrays(GL_TRIANGLES, 0, 36);
		window_swap_buffers(window);
	}

	image_deinit(&img);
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
