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
	[vertex_attribute_position] = "in_vertex_position",
	[vertex_attribute_color] = "in_vertex_color",
	[vertex_attribute_uv] = "in_vertex_uv",
};

struct uniform_locations
{
	int T0;
	int M;
	int V;
	int P;
};

#define version "#version 460 core"
static const char *vshader[] = { version, vshader_source };
static const char *fshader[] = { version, fshader_source };

static void window_scroll_callback(GLFWwindow *window, double x, double y);
static void window_framebuffer_resize_callback(GLFWwindow *window, int32_t width, int32_t height);
static void window_cursor_position_callback(GLFWwindow *window, double x, double y);
static void window_key_callback(GLFWwindow *window, int32_t key, int32_t scancode, int32_t action, int32_t mods);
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
static float vertices[] = {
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

	uint32_t varray;
	glGenVertexArrays(1, &varray);
	glBindVertexArray(varray);

	uint32_t buffer_vertex;
	glGenBuffers(1, &buffer_vertex);
	glBindBuffer(GL_ARRAY_BUFFER, buffer_vertex);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	glVertexAttribPointer(vertex_attribute_position, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
	glVertexAttribPointer(vertex_attribute_uv, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(3 * sizeof(float)));
	glEnableVertexAttribArray(vertex_attribute_position);
	glEnableVertexAttribArray(vertex_attribute_uv);

	uint32_t sp = shCreateProg(vshader, countof(vshader), fshader, countof(fshader), attributes, countof(attributes));

	struct image img = { 0 };
	image_init_from_file(&img, PROJECT_ASSETS "bargad.png");
	uint64_t imgfmt = image_format_from_channels(img.ch);

	uint32_t texture_unit = 0;
	glActiveTexture(GL_TEXTURE0 + texture_unit);

	uint32_t texture;
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexImage2D(GL_TEXTURE_2D, 0, (int)imgfmt, img.w, img.h, 0, (uint32_t)imgfmt, GL_UNSIGNED_BYTE, img.data);
	glGenerateMipmap(GL_TEXTURE_2D);
	glTextureParameteri(texture, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
	glTextureParameteri(texture, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
	glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	struct uniform_locations locations = {
		.T0 = shGetLoc(sp, "T0"),
		.M = shGetLoc(sp, "M"),
		.V = shGetLoc(sp, "V"),
		.P = shGetLoc(sp, "P"),
	};

	glProgramUniform1i(sp, locations.T0, (int)texture_unit);

	{
		mat4s V = { GLM_MAT4_IDENTITY_INIT };
		vec3s translate = { { 0.0f, 0.0f, -5.0f } };
		V = glms_translate(V, translate);
		glProgramUniformMatrix4fv(sp, locations.V, 1, GL_FALSE, V.col[0].raw);
	}

	{
		mat4s P = {};
		float angle = glm_rad(45.0f);
		float aspect = (float)window_options.properties.width / (float)window_options.properties.height;
		float near = 0.1f;
		float far = 100.0f;
		P = glms_perspective(angle, aspect, near, far);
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
			float t = (float)glfwGetTime();
			float angle = glm_rad(200.0f * t);
			vec3s axis = { { 1.0f, 1.0f, 0.0f } };
			M = glms_rotate(M, angle, axis);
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
window_scroll_callback(GLFWwindow *window, double x, double y)
{
}

void
window_framebuffer_resize_callback(GLFWwindow *window, int32_t width, int32_t height)
{
	glViewport(0, 0, width, height);
}

void
window_cursor_position_callback(GLFWwindow *window, double x, double y)
{
}

void
window_key_callback(GLFWwindow *window, int32_t key, int32_t scancode, int32_t action, int32_t mods)
{
	if((mods & GLFW_MOD_SHIFT) && (key == GLFW_KEY_Q) && (action == GLFW_PRESS))
		glfwSetWindowShouldClose(window, GLFW_TRUE);
}

void
window_error_callback(int code, const char *description)
{
	LOG_ERROR("[code: %i], description: %s\n", code, description);
}
