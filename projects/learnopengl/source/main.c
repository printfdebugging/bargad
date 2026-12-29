#include "data.h"
#include "types.h"

#include "engine/engine.h"

#include <stdlib.h>

static const char *attributes[] = {
	[VERTEX_ATTRIBUTE_TYPE_POSITION] = "position",
	[VERTEX_ATTRIBUTE_TYPE_COLOR] = "color",
	[VERTEX_ATTRIBUTE_TYPE_UV] = "uv",
};

struct OrthographicProjection orthographic = {};
struct PerspectiveProjection perspective = {};
struct OpenGLCamera C = {};
struct FrameTime T = {};
struct Image img = {};
struct OpenGLState opengl = {};
struct ModelShader shader = {};
struct ShaderUniforms uniforms = {};

mat4s M = { GLM_MAT4_IDENTITY_INIT };
mat4s V = { GLM_MAT4_IDENTITY_INIT };
mat4s P = { GLM_MAT4_IDENTITY_INIT };

GLFWwindow *W;
lua_State *L;
bool fullreload = true;
bool quit = false;
const i32 width = 1200;
const i32 height = 600;
f32 mouse_lastx;
f32 mouse_lasty;

u32 vertex_array = 0;
u32 vertex_buffer = 0;
u32 texture;
u32 texture_unit = 0;
u32 shader_program_outline = 0;

vec3s translate;
vec3s rotation_axis;
vec3s scale;
f32 rotatin_speed;
bool ortho_enable;

const char *T0_PATH;

static const char *VERT_SHADER_PATH = __FILE__ ".vert.glsl";
static const char *FRAG_SHADER_PATH = __FILE__ ".frag.glsl";
static const char *DECL_SHADER_PATH = __FILE__ ".decl.glsl";

static struct WindowOptions wo = {
	.userdata = NULL,
	.properties = (struct WindowProperties) {
		.width = width,
		.height = height,
		.title = "GLFWwindow",
		.cursor_input_mode = GLFW_CURSOR_DISABLED,
	},
	.callbacks = (struct WindowCallbacks) {
		.cursor_position = window_CursorPositionChangeCB,
		.scroll = window_ScrollCB,
		.framebuffer_resize = window_FramebufferResizeCB,
		.key = window_KeyEventCB,
		.error = window_ErrorCB,
		.close = window_CloseCB,
	},
	.attributes = (struct WindowAttributes) {
		.resizable = false,
		.scalable = true,
		.decorated = true,
		.transparent = false,
		.samples = 4,
	},
};

void
window_CloseCB(GLFWwindow *w)
{
	quit = true;
	glfwSetWindowShouldClose(w, GLFW_TRUE);
}

void
window_ScrollCB(GLFWwindow *w, f64 x, f64 y)
{
	camera_UpdateZoomCB((f32)x, (f32)y);
}

void
window_FramebufferResizeCB(GLFWwindow *w, i32 fbwidth, i32 fbheight)
{
	glViewport(0, 0, fbwidth, fbheight);
}

void
window_CursorPositionChangeCB(GLFWwindow *w, f64 x, f64 y)
{
	camera_UpdateDirectionCB((f32)x, (f32)y);
}

void
window_KeyEventCB(GLFWwindow *w, i32 key, i32 scancode, i32 action, i32 mods)
{
	if((mods & GLFW_MOD_SHIFT) && (key == GLFW_KEY_Q) && (action == GLFW_PRESS))
	{
		glfwSetWindowShouldClose(w, GLFW_TRUE);
		quit = true;
		return;
	}

	if((mods & GLFW_MOD_CONTROL) && (key == GLFW_KEY_R) && (action == GLFW_PRESS))
	{
		lua_ClearPackageCache(L);
		lua_LoadFile(L, APPLICATION_LUA_RUNTIME_PATH "init.lua");
		game_LoadConfig();
	}

	if((mods & GLFW_MOD_SHIFT) && (key == GLFW_KEY_R) && (action == GLFW_PRESS))
		fullreload = true;
}

void
frame_UpdateTime()
{
	T.now = (f32)glfwGetTime();
	T.delta = T.now - T.last;
	T.last = T.now;
}

void
camera_UpdatePositionCB()
{
	const f32 speed = C.speed * T.delta;
	if(glfwGetKey(W, GLFW_KEY_E) == GLFW_PRESS)
	{
		vec3s v = glms_vec3_scale(C.front, speed);
		C.position = glms_vec3_add(C.position, v);
	}
	if(glfwGetKey(W, GLFW_KEY_D) == GLFW_PRESS)
	{
		vec3s v = glms_vec3_scale(C.front, speed);
		C.position = glms_vec3_sub(C.position, v);
	}
	if(glfwGetKey(W, GLFW_KEY_S) == GLFW_PRESS)
	{
		vec3s v = glms_normalize(glms_cross(C.front, C.up));
		v = glms_vec3_scale(v, speed);
		C.position = glms_vec3_sub(C.position, v);
	}
	if(glfwGetKey(W, GLFW_KEY_F) == GLFW_PRESS)
	{
		vec3s v = glms_normalize(glms_cross(C.front, C.up));
		v = glms_vec3_scale(v, speed);
		C.position = glms_vec3_add(C.position, v);
	}
}

static bool firstmouse = true;

void
camera_UpdateDirectionCB(f32 x, f32 y)
{
	if(firstmouse)
	{
		mouse_lastx = x;
		mouse_lasty = y;
		firstmouse = false;
	}

	f32 xoffset = x - mouse_lastx;
	f32 yoffset = mouse_lasty - y;
	mouse_lastx = x;
	mouse_lasty = y;

	xoffset *= C.sensitivity;
	yoffset *= C.sensitivity;
	C.yaw += xoffset;
	C.pitch += yoffset;

	if(C.pitch > 89.0f)
		C.pitch = 89.0f;
	if(C.pitch < -89.0f)
		C.pitch = -89.0f;

	C.front.x = (f32)(cos(glm_rad(C.yaw)) * cos(glm_rad(C.pitch)));
	C.front.y = (f32)(sin(glm_rad(C.pitch)));
	C.front.z = (f32)(sin(glm_rad(C.yaw)) * cos(glm_rad(C.pitch)));
}

void
camera_UpdateZoomCB(f32 x, f32 y)
{
	perspective.angle -= y;

	if(perspective.angle < 0.1f)
		perspective.angle = 1.0f;
	if(perspective.angle > 45.0f)
		perspective.angle = 45.0f;
}

void
window_ErrorCB(i32 code, const char *description)
{
	LOG_ERROR("[code: %i], description: %s\n", code, description);
}

void
game_Init()
{
	W = window_Create(wo);
	L = lua_Init(true);
	lua_AppendRuntimePath(L, APPLICATION_LUA_RUNTIME_PATH "?.lua");
	lua_AppendRuntimePath(L, PROJECT_LUA_RUNTIME_PATH "?.lua");
	lua_SetString(L, "PROJECT_ASSETS", PROJECT_ASSETS);
	lua_SetString(L, "APPLICATION_ASSETS", APPLICATION_ASSETS);
	lua_SetString(L, "VERT_SHADER_PATH", VERT_SHADER_PATH);
	lua_SetString(L, "FRAG_SHADER_PATH", FRAG_SHADER_PATH);
	lua_SetString(L, "DECL_SHADER_PATH", DECL_SHADER_PATH);
}

void
game_DeInit()
{
	lua_DeInit(L);
	window_Destroy(W);
	glfwTerminate();
}

int
main(int argc, char *argv[])
{
	game_Init();
	while(!quit)
	{
		if(fullreload)
		{
			lua_ClearPackageCache(L);
			lua_LoadFile(L, APPLICATION_LUA_RUNTIME_PATH "init.lua");
			game_LoadConfig();
			fullreload = false;
		}

		game_Run();
	}

	game_DeInit();
}

void
game_LoadConfig()
{
	translate = lua_GetVec3(L, "translate");
	rotation_axis = lua_GetVec3(L, "rotation_axis");
	rotatin_speed = (f32)lua_GetNumber(L, "rotation_speed");
	scale = lua_GetVec3(L, "scale");
	ortho_enable = lua_GetBoolean(L, "ortho_enable");

	orthographic = (struct OrthographicProjection) {
		.left = (f32)lua_GetNumber(L, "ortho_left"),
		.right = (f32)lua_GetNumber(L, "ortho_right"),
		.bottom = (f32)lua_GetNumber(L, "ortho_bottom"),
		.top = (f32)lua_GetNumber(L, "ortho_top"),
		.near = (f32)lua_GetNumber(L, "ortho_near"),
		.far = (f32)lua_GetNumber(L, "ortho_far"),
	};

	perspective = (struct PerspectiveProjection) {
		.near = (f32)lua_GetNumber(L, "persp_near"),
		.far = (f32)lua_GetNumber(L, "persp_far"),
		.angle = (f32)lua_GetNumber(L, "persp_angle"),
	};

	C = (struct OpenGLCamera) {
		.position = lua_GetVec3(L, "camera_position"),
		.front = lua_GetVec3(L, "camera_front"),
		.up = lua_GetVec3(L, "camera_up"),
		.speed = (f32)lua_GetNumber(L, "camera_speed"),
		.pitch = (f32)lua_GetNumber(L, "camera_pitch"),
		.yaw = (f32)lua_GetNumber(L, "camera_yaw"),
		.sensitivity = (f32)lua_GetNumber(L, "camera_sensitivity"),
	};

	opengl.enable_depth = (u32)lua_GetBoolean(L, "opengl_enable_depth");
	opengl.enable_stencil = (u32)lua_GetBoolean(L, "opengl_enable_stencil");
	opengl.depth_function = (u32)lua_GetNumber(L, "opengl_depth_function");
	opengl.clear_parameters = (u32)lua_GetNumber(L, "opengl_clear_parameters");

	T0_PATH = lua_GetString(L, "T0_PATH");
}

void
model_CreateGLObjects()
{
	glGenVertexArrays(1, &vertex_array);
	glBindVertexArray(vertex_array);

	glGenBuffers(1, &vertex_buffer);
	glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	glVertexAttribPointer(VERTEX_ATTRIBUTE_TYPE_POSITION, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(f32), (void *)0);
	glVertexAttribPointer(VERTEX_ATTRIBUTE_TYPE_UV, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(f32), (void *)(3 * sizeof(f32)));
	glEnableVertexAttribArray(VERTEX_ATTRIBUTE_TYPE_POSITION);
	glEnableVertexAttribArray(VERTEX_ATTRIBUTE_TYPE_UV);
}

void
shader_CreateModelShader()
{
	const char *VERT_SHADER_SOURCE = lua_GetString(L, "VERT_SHADER_SOURCE");
	const char *FRAG_SHADER_SOURCE = lua_GetString(L, "FRAG_SHADER_SOURCE");
	const char *DECL_SHADER_SOURCE = lua_GetString(L, "DECL_SHADER_SOURCE");
	const char *vert_shader_sources[] = { DECL_SHADER_SOURCE, VERT_SHADER_SOURCE };
	const char *frag_shader_sources[] = { DECL_SHADER_SOURCE, FRAG_SHADER_SOURCE };

	u32 sp = shader_CreateProgram(vert_shader_sources, countof(vert_shader_sources), frag_shader_sources, countof(frag_shader_sources), attributes, countof(attributes));
	if(sp == 0)
	{
		LOG_WARNING("shader_CreateProgram returned 0\n");
		return;
	}

	shader.program = sp;
	shader.texture_locations[0] = shader_GetLocation(shader.program, "T0");
}

void
game_Run()
{
	shader_CreateModelShader();
	model_CreateGLObjects();

	u32 uniform_block_index = glGetUniformBlockIndex(shader.program, "ShaderUniforms");
	glUniformBlockBinding(shader.program, uniform_block_index, 0);

	u32 shader_uniforms_object;
	glGenBuffers(1, &shader_uniforms_object);
	glBindBuffer(GL_UNIFORM_BUFFER, shader_uniforms_object);
	glBufferData(GL_UNIFORM_BUFFER, sizeof(struct ShaderUniforms), NULL, GL_DYNAMIC_DRAW);
	glBindBuffer(GL_UNIFORM_BUFFER, 0);
	glBindBufferRange(GL_UNIFORM_BUFFER, 0, shader_uniforms_object, 0, sizeof(struct ShaderUniforms));

	image_InitFromFile(&img, T0_PATH);
	u64 imgfmt = image_GetChannelsFromFormat(img.ch);

	glActiveTexture(GL_TEXTURE0);
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexImage2D(GL_TEXTURE_2D, 0, (i32)imgfmt, img.w, img.h, 0, (u32)imgfmt, GL_UNSIGNED_BYTE, img.data);
	glGenerateMipmap(GL_TEXTURE_2D);
	glTextureParameteri(texture, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
	glTextureParameteri(texture, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
	glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glProgramUniform1i(shader.program, shader.texture_locations[0], (i32)0);

	if(opengl.enable_depth)
		glEnable(GL_DEPTH_TEST);
	if(opengl.enable_stencil)
		glEnable(GL_STENCIL_TEST);

	glEnable(GL_MULTISAMPLE);
	glEnable(GL_CULL_FACE);
	glCullFace(GL_FRONT);
	glFrontFace(GL_CCW);

	glDepthFunc(opengl.depth_function);
	glClearColor(HexRGBA(0X00212bFF));
	shader_UseProgram(shader.program);

	while(!window_ShouldClose(W))
	{
		frame_UpdateTime();

		if(fullreload)
			break;

		window_PollEvents();
		camera_UpdatePositionCB();

		{
			f32 rotation = glm_rad(rotatin_speed * T.now);
			M = (mat4s) { GLM_MAT4_IDENTITY_INIT };
			M = glms_rotate(M, rotation, rotation_axis);
			M = glms_scale(M, scale);
			// glProgramUniformMatrix4fv(shader.program, shader.locations.M, 1, GL_FALSE, M.col[0].raw);
		}

		{
			C.front.x = (f32)(cos(glm_rad(C.yaw)) * cos(glm_rad(C.pitch)));
			C.front.y = (f32)(sin(glm_rad(C.pitch)));
			C.front.z = (f32)(sin(glm_rad(C.yaw)) * cos(glm_rad(C.pitch)));

			vec3s target = glms_vec3_add(C.position, C.front);
			V = glms_lookat(C.position, target, C.up);
			// glProgramUniformMatrix4fv(shader.program, shader.locations.V, 1, GL_FALSE, V.col[0].raw);
		}

		// {
		// 	glProgramUniform1f(shader.program, shader.locations.NEAR, perspective.near);
		// 	glProgramUniform1f(shader.program, shader.locations.FAR, perspective.far);
		// }

		{
			const f32 aspect = (f32)width / (f32)height;
			P = (mat4s) { GLM_MAT4_IDENTITY_INIT };
			P = ortho_enable ? glms_ortho(orthographic.left, orthographic.right, orthographic.top, orthographic.bottom, orthographic.near, orthographic.far)
											 : glms_perspective(glm_rad(perspective.angle), aspect, perspective.near, perspective.far);
			// glProgramUniformMatrix4fv(shader.program, shader.locations.P, 1, GL_FALSE, P.col[0].raw);
		}

		uniforms.NEAR = perspective.near;
		uniforms.FAR = perspective.far;
		uniforms.M = M;
		uniforms.V = V;
		uniforms.P = P;
		glBindBuffer(GL_UNIFORM_BUFFER, shader_uniforms_object);
		glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(struct ShaderUniforms), &uniforms);

		glClear(opengl.clear_parameters);
		glDrawArrays(GL_TRIANGLES, 0, 36);
		window_SwapBuffers(W);
	}

	if(opengl.enable_depth)
		glDisable(GL_DEPTH_TEST);
	if(opengl.enable_stencil)
		glDisable(GL_STENCIL_TEST);

	glBindVertexArray(0);
	glDeleteBuffers(1, &vertex_buffer);
	glDeleteVertexArrays(1, &vertex_array);
	glDeleteTextures(1, &texture);

	shader_UseProgram(0);
	shader_DestroyProgram(shader.program);

	image_DeInit(&img);
}
