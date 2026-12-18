#include "common.h"

#include "engine/features.h"
#include "engine/image.h"
#include "engine/logger.h"
#include "engine/macros.h"
#include "engine/shader.h"
#include "engine/window.h"

#include "cglm/struct.h"

#include <stdlib.h>

static const char *VERT_SHADER_PATH = __FILE__ ".vert";
static const char *FRAG_SHADER_PATH = __FILE__ ".frag";

struct uniform_locations
{
	i32 T0;
	i32 M;
	i32 V;
	i32 P;
};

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
	window_key_callback_shared(w, key, scancode, action, mods);
}

void
window_error_callback(i32 code, const char *description)
{
	LOG_ERROR("[code: %i], description: %s\n", code, description);
}

void
main_rotating_cube()
{
	LuaSetString(L, "VERT_SHADER_PATH", VERT_SHADER_PATH);
	LuaSetString(L, "FRAG_SHADER_PATH", FRAG_SHADER_PATH);
	LuaLoadFile(L, APPLICATION_LUA_RUNTIME_PATH "init.lua");

	window_setup_callbacks(W, cb);

	// clang-format off

	vec3s translate       = LuaGetVec3(L, "rotating_cube_translate");
	vec3s rotation_axis   = LuaGetVec3(L, "rotating_cube_rotation_axis");
	f32 rotation_speed    = (f32)LuaGetNumber(L, "rotating_cube_rotation_speed");
	vec3s scale           = LuaGetVec3(L, "rotating_cube_scale");
	bool ortho_enable     = LuaGetBoolean(L, "rotating_cube_ortho_enable");
	f32 ortho_left        = (f32)LuaGetNumber(L, "rotating_cube_ortho_left");
	f32 ortho_right       = (f32)LuaGetNumber(L, "rotating_cube_ortho_right");
	f32 ortho_bottom      = (f32)LuaGetNumber(L, "rotating_cube_ortho_bottom");
	f32 ortho_top         = (f32)LuaGetNumber(L, "rotating_cube_ortho_top");
	f32 ortho_near        = (f32)LuaGetNumber(L, "rotating_cube_ortho_near");
	f32 ortho_far         = (f32)LuaGetNumber(L, "rotating_cube_ortho_far");
	f32 persp_near        = (f32)LuaGetNumber(L, "rotating_cube_persp_near");
	f32 persp_far         = (f32)LuaGetNumber(L, "rotating_cube_persp_far");
	f32 persp_angle       = (f32)LuaGetNumber(L, "rotating_cube_persp_angle");
	const char *T0_PATH   = LuaGetString(L, "rotating_cube_T0_PATH");

	// clang-format on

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

	const char *VERT_SHADER_SOURCE = LuaGetString(L, "VERT_SHADER_SOURCE");
	const char *FRAG_SHADER_SOURCE = LuaGetString(L, "FRAG_SHADER_SOURCE");
	u32 sp = shader_create_program(&VERT_SHADER_SOURCE, 1, &FRAG_SHADER_SOURCE, 1, attributes, countof(attributes));
	if(sp != 0)
	{
		LOG_INFO("Shader Compiled\n");
		shader_program = sp;
	}

	image img = { 0 };
	image_init_from_file(&img, T0_PATH);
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
		.T0 = shader_get_location(shader_program, "T0"),
		.M = shader_get_location(shader_program, "M"),
		.V = shader_get_location(shader_program, "V"),
		.P = shader_get_location(shader_program, "P"),
	};

	glProgramUniform1i(shader_program, locations.T0, (i32)texture_unit);

	{
		mat4s V = { GLM_MAT4_IDENTITY_INIT };
		V = glms_translate(V, translate);
		glProgramUniformMatrix4fv(shader_program, locations.V, 1, GL_FALSE, V.col[0].raw);
	}

	{
		mat4s P = {};
		if(ortho_enable)
		{
			P = glms_ortho(ortho_left, ortho_right, ortho_top, ortho_bottom, ortho_near, ortho_far);
		}
		else
		{
			i32 width, height;
			window_get_bounds(W, &width, &height);

			f32 aspect = (f32)width / (f32)height;
			f32 angle = glm_rad(persp_angle);
			P = glms_perspective(angle, aspect, persp_near, persp_far);
		}

		glProgramUniformMatrix4fv(shader_program, locations.P, 1, GL_FALSE, P.col[0].raw);
	}

	glEnable(GL_DEPTH_TEST);
	glClearColor(HexRGBA(0X00212bFF));
	shader_use_program(shader_program);

	while(!glfwWindowShouldClose(W))
	{
		if(full_reload)
			break;

		window_poll_events();

		{
			mat4s M = { GLM_MAT4_IDENTITY_INIT };
			f32 t = (f32)glfwGetTime();
			f32 angle = glm_rad(rotation_speed * t);
			M = glms_rotate(M, angle, rotation_axis);
			M = glms_scale(M, scale);
			glProgramUniformMatrix4fv(shader_program, locations.M, 1, GL_FALSE, M.col[0].raw);
		}

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glDrawArrays(GL_TRIANGLES, 0, 36);
		window_swap_buffers(W);
	}

	glDisable(GL_DEPTH_TEST);

	shader_use_program(0);
	glBindVertexArray(0);
	glDeleteBuffers(1, &buffer_vertex);
	glDeleteVertexArrays(1, &varray);
	glDeleteTextures(1, &texture);
	image_deinit(&img);
}
