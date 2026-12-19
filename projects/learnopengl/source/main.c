#include "data.h"

#include "engine/features.h"
#include "engine/image.h"
#include "engine/logger.h"
#include "engine/macros.h"
#include "engine/scripting.h"
#include "engine/shader.h"
#include "engine/window.h"

#include "cglm/struct.h"

#include <stdlib.h>

static void window_scroll_callback(GLFWwindow *w, f64 x, f64 y);
static void window_framebuffer_resize_callback(GLFWwindow *w, i32 width, i32 height);
static void window_cursor_position_callback(GLFWwindow *w, f64 x, f64 y);
static void window_error_callback(int code, const char *description);
static void window_key_callback(GLFWwindow *w, i32 key, i32 scancode, i32 action, i32 mods);
static void window_close_callback_shared(GLFWwindow *w);

enum VertexAttributeType
{
	VERTEX_ATTRIBUTE_TYPE_POSITION,
	VERTEX_ATTRIBUTE_TYPE_COLOR,
	VERTEX_ATTRIBUTE_TYPE_UV,
};

struct OrthographicProjection
{
	f32 left;
	f32 right;
	f32 bottom;
	f32 top;
	f32 near;
	f32 far;
};

struct PerspectiveProjection
{
	f32 near;
	f32 far;
	f32 angle;
};

struct Camera
{
	vec3s position;       /* world coordinates of the camera */
	vec3s face_direction; /* a unit direction vector */
	vec3s up;             /* the y axis */
	f32 speed;            /* movement speed */
	f32 pitch;
	f32 yaw;
	f32 sensitivity;
};

struct FrameTime
{
	f32 now;
	f32 last;
	f32 delta;
};

struct UniformLocations
{
	i32 T0;
	i32 M, V, P;
};

static const char *attributes[] = {
	[VERTEX_ATTRIBUTE_TYPE_POSITION] = "position",
	[VERTEX_ATTRIBUTE_TYPE_COLOR] = "color",
	[VERTEX_ATTRIBUTE_TYPE_UV] = "uv",
};

void init();
void loadluaconfigs();
void run();
void deinit();
void UpdateCameraPositionCB();
void UpdateFrameTime();

struct OrthographicProjection orthographic = {};
struct PerspectiveProjection perspective = {};
struct UniformLocations locations = {};

mat4s M = { GLM_MAT4_IDENTITY_INIT };
mat4s V = { GLM_MAT4_IDENTITY_INIT };
mat4s P = { GLM_MAT4_IDENTITY_INIT };

GLFWwindow *W;
lua_State *L;
struct Camera C = {};
struct FrameTime T = {};
u32 shader_program = 0;
bool fullreload = true;
bool quit = false;
const i32 width = 1200;
const i32 height = 600;

u32 varray = 0;
u32 buffer_vertex = 0;
image img = { 0 };
u32 texture;
u32 texture_unit = 0;

vec3s translate;
vec3s rotation_axis;
f32 rotation_speed;
vec3s scale;
bool ortho_enable;

const char *T0_PATH;

static const char *VERT_SHADER_PATH = __FILE__ ".vert";
static const char *FRAG_SHADER_PATH = __FILE__ ".frag";

static struct window_options wo = {
	.userdata = NULL,
	.properties = (struct window_properties) {
		.width = width,
		.height = height,
		.title = "GLFWwindow",
	},
	.callbacks = (struct window_callbacks) {
		.cursor_position = window_cursor_position_callback,
		.scroll = window_scroll_callback,
		.framebuffer_resize = window_framebuffer_resize_callback,
		.key = window_key_callback,
		.error = window_error_callback,
		.close = window_close_callback_shared,
	},
	.attributes = (struct window_attributes) {
		.resizable = false,
		.scalable = true,
		.decorated = true,
		.transparent = false,
		.samples = 4,
	},
};

void
window_close_callback_shared(GLFWwindow *w)
{
	quit = true;
	glfwSetWindowShouldClose(w, GLFW_TRUE);
}

void
window_scroll_callback(GLFWwindow *w, f64 x, f64 y)
{
}

void
window_framebuffer_resize_callback(GLFWwindow *w, i32 fbwidth, i32 fbheight)
{
	glViewport(0, 0, fbwidth, fbheight);
}

void
window_cursor_position_callback(GLFWwindow *w, f64 x, f64 y)
{
}

void
window_key_callback(GLFWwindow *w, i32 key, i32 scancode, i32 action, i32 mods)
{
	if((mods & GLFW_MOD_SHIFT) && (key == GLFW_KEY_Q) && (action == GLFW_PRESS))
	{
		glfwSetWindowShouldClose(w, GLFW_TRUE);
		quit = true;
		return;
	}

	if((mods & GLFW_MOD_CONTROL) && (key == GLFW_KEY_R) && (action == GLFW_PRESS))
	{
		LuaClearPackageCache(L);
		LuaLoadFile(L, APPLICATION_LUA_RUNTIME_PATH "init.lua");
		loadluaconfigs();
	}

	if((mods & GLFW_MOD_SHIFT) && (key == GLFW_KEY_R) && (action == GLFW_PRESS))
		fullreload = true;
}

void
UpdateFrameTime()
{
	T.now = (f32)glfwGetTime();
	T.delta = T.now - T.last;
	T.last = T.now;
}

void
UpdateCameraPositionCB()
{
	const f32 speed = C.speed * T.delta;
	if(glfwGetKey(W, GLFW_KEY_K) == GLFW_PRESS)
	{
		vec3s v = glms_vec3_scale(C.face_direction, speed);
		C.position = glms_vec3_add(C.position, v);
	}
	if(glfwGetKey(W, GLFW_KEY_J) == GLFW_PRESS)
	{
		vec3s v = glms_vec3_scale(C.face_direction, speed);
		C.position = glms_vec3_sub(C.position, v);
	}
	if(glfwGetKey(W, GLFW_KEY_H) == GLFW_PRESS)
	{
		vec3s v = glms_normalize(glms_cross(C.face_direction, C.up));
		v = glms_vec3_scale(v, speed);
		C.position = glms_vec3_sub(C.position, v);
	}
	if(glfwGetKey(W, GLFW_KEY_L) == GLFW_PRESS)
	{
		vec3s v = glms_normalize(glms_cross(C.face_direction, C.up));
		v = glms_vec3_scale(v, speed);
		C.position = glms_vec3_add(C.position, v);
	}
}

void
window_error_callback(i32 code, const char *description)
{
	LOG_ERROR("[code: %i], description: %s\n", code, description);
}

void
init()
{
	W = window_create(wo);
	L = LuaInit(true);
	LuaAppendRuntimePath(L, APPLICATION_LUA_RUNTIME_PATH "?.lua");
	LuaAppendRuntimePath(L, PROJECT_LUA_RUNTIME_PATH "?.lua");
	LuaSetString(L, "PROJECT_ASSETS", PROJECT_ASSETS);
	LuaSetString(L, "APPLICATION_ASSETS", APPLICATION_ASSETS);
	LuaSetString(L, "VERT_SHADER_PATH", VERT_SHADER_PATH);
	LuaSetString(L, "FRAG_SHADER_PATH", FRAG_SHADER_PATH);
}

void
deinit()
{
	LuaDeInit(L);
	window_destroy(W);
	glfwTerminate();
}

int
main(int argc, char *argv[])
{
	init();
	while(!quit)
	{
		if(fullreload)
		{
			LuaClearPackageCache(L);
			LuaLoadFile(L, APPLICATION_LUA_RUNTIME_PATH "init.lua");
			loadluaconfigs();
			fullreload = false;
		}

		run();
	}

	deinit();
}

void
loadluaconfigs()
{
	translate = LuaGetVec3(L, "translate");
	rotation_axis = LuaGetVec3(L, "rotation_axis");
	rotation_speed = (f32)LuaGetNumber(L, "rotation_speed");
	scale = LuaGetVec3(L, "scale");
	ortho_enable = LuaGetBoolean(L, "ortho_enable");

	orthographic = (struct OrthographicProjection) {
		.left = (f32)LuaGetNumber(L, "ortho_left"),
		.right = (f32)LuaGetNumber(L, "ortho_right"),
		.bottom = (f32)LuaGetNumber(L, "ortho_bottom"),
		.top = (f32)LuaGetNumber(L, "ortho_top"),
		.near = (f32)LuaGetNumber(L, "ortho_near"),
		.far = (f32)LuaGetNumber(L, "ortho_far"),
	};

	perspective = (struct PerspectiveProjection) {
		.near = (f32)LuaGetNumber(L, "persp_near"),
		.far = (f32)LuaGetNumber(L, "persp_far"),
		.angle = (f32)LuaGetNumber(L, "persp_angle"),
	};

	C = (struct Camera) {
		.position = LuaGetVec3(L, "camera_position"),
		.face_direction = LuaGetVec3(L, "camera_face_direction"),
		.up = LuaGetVec3(L, "camera_up"),
		.speed = (f32)LuaGetNumber(L, "camera_speed"),
		.pitch = (f32)LuaGetNumber(L, "camera_pitch"),
		.yaw = (f32)LuaGetNumber(L, "camera_yaw"),
		.sensitivity = (f32)LuaGetNumber(L, "camera_sensitivity"),
	};

	T0_PATH = LuaGetString(L, "T0_PATH");
}

void
run()
{
	f32 aspect = (f32)width / (f32)height;
	f32 angle = glm_rad(perspective.angle);

	glGenVertexArrays(1, &varray);
	glBindVertexArray(varray);

	glGenBuffers(1, &buffer_vertex);
	glBindBuffer(GL_ARRAY_BUFFER, buffer_vertex);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	glVertexAttribPointer(VERTEX_ATTRIBUTE_TYPE_POSITION, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(f32), (void *)0);
	glVertexAttribPointer(VERTEX_ATTRIBUTE_TYPE_UV, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(f32), (void *)(3 * sizeof(f32)));
	glEnableVertexAttribArray(VERTEX_ATTRIBUTE_TYPE_POSITION);
	glEnableVertexAttribArray(VERTEX_ATTRIBUTE_TYPE_UV);

	const char *VERT_SHADER_SOURCE = LuaGetString(L, "VERT_SHADER_SOURCE");
	const char *FRAG_SHADER_SOURCE = LuaGetString(L, "FRAG_SHADER_SOURCE");
	u32 sp = shader_create_program(&VERT_SHADER_SOURCE, 1, &FRAG_SHADER_SOURCE, 1, attributes, countof(attributes));
	if(sp != 0)
		shader_program = sp;

	locations = (struct UniformLocations) {
		.T0 = shader_get_location(shader_program, "T0"),
		.M = shader_get_location(shader_program, "M"),
		.V = shader_get_location(shader_program, "V"),
		.P = shader_get_location(shader_program, "P"),
	};

	image_init_from_file(&img, T0_PATH);
	u64 imgfmt = image_format_from_channels(img.ch);

	glActiveTexture(GL_TEXTURE0 + texture_unit);
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexImage2D(GL_TEXTURE_2D, 0, (i32)imgfmt, img.w, img.h, 0, (u32)imgfmt, GL_UNSIGNED_BYTE, img.data);
	glGenerateMipmap(GL_TEXTURE_2D);
	glTextureParameteri(texture, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
	glTextureParameteri(texture, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
	glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glProgramUniform1i(shader_program, locations.T0, (i32)texture_unit);

	{
		P = (mat4s) { GLM_MAT4_IDENTITY_INIT };
		P = ortho_enable ? glms_ortho(orthographic.left, orthographic.right, orthographic.top, orthographic.bottom, orthographic.near, orthographic.far)
										 : glms_perspective(angle, aspect, perspective.near, perspective.far);
		glProgramUniformMatrix4fv(shader_program, locations.P, 1, GL_FALSE, P.col[0].raw);
	}

	glEnable(GL_DEPTH_TEST);
	glClearColor(HexRGBA(0X00212bFF));
	shader_use_program(shader_program);

	while(!glfwWindowShouldClose(W))
	{
		UpdateFrameTime();

		if(fullreload)
			break;

		window_poll_events();

		UpdateCameraPositionCB();

		{
			f32 rotation = glm_rad(rotation_speed * T.now);
			M = (mat4s) { GLM_MAT4_IDENTITY_INIT };
			M = glms_rotate(M, rotation, rotation_axis);
			M = glms_scale(M, scale);
			glProgramUniformMatrix4fv(shader_program, locations.M, 1, GL_FALSE, M.col[0].raw);
		}

		{
			vec3s target = glms_vec3_add(C.position, C.face_direction);
			V = glms_lookat(C.position, target, C.up);
			glProgramUniformMatrix4fv(shader_program, locations.V, 1, GL_FALSE, V.col[0].raw);
		}

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glDrawArrays(GL_TRIANGLES, 0, 36);
		window_swap_buffers(W);
	}

	glDisable(GL_DEPTH_TEST);

	shader_use_program(0);
	shader_destroy_program(shader_program);

	glBindVertexArray(0);
	glDeleteBuffers(1, &buffer_vertex);
	glDeleteVertexArrays(1, &varray);
	glDeleteTextures(1, &texture);
	image_deinit(&img);
}
