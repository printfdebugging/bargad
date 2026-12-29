#ifndef LEARNOPENGL_TYPES_H
#define LEARNOPENGL_TYPES_H

#include "cglm/struct.h"
#include "engine/types.h"
#include "engine/window.h"

#include <assert.h>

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

struct OpenGLCamera
{
	vec3s position; /*! @brief world coordinates of the camera */
	vec3s front;    /*! @brief a unit direction vector */
	vec3s up;       /*! @brief the y axis */
	f32 speed;      /*! @brief movement speed */
	f32 pitch;
	f32 yaw;
	f32 sensitivity;
};

struct OpenGLState
{
	bool enable_depth;
	bool enable_stencil;
	u32 depth_function;
	u32 clear_parameters;
};

struct FrameTime
{
	f32 now;
	f32 last;
	f32 delta;
};

struct ShaderUniforms
{
	mat4s M, V, P;
	float NEAR, FAR;
};

struct ModelShader
{
	u32 program;
	struct ShaderUniforms state;
	i32 texture_locations[32];
	u32 texture_handles[32];
};

static_assert(sizeof(struct ShaderUniforms) % 16 == 0);

void game_Init();
void game_LoadConfig();
void game_Run();
void game_DeInit();

void model_CreateGLObjects();
void shader_CreateModelShader();

void camera_UpdatePositionCB();
void camera_UpdateDirectionCB(f32 x, f32 y);
void camera_UpdateZoomCB(f32 x, f32 y);
void frame_UpdateTime();

void window_ScrollCB(GLFWwindow *w, f64 x, f64 y);
void window_FramebufferResizeCB(GLFWwindow *w, i32 width, i32 height);
void window_CursorPositionChangeCB(GLFWwindow *w, f64 x, f64 y);
void window_ErrorCB(int code, const char *description);
void window_KeyEventCB(GLFWwindow *w, i32 key, i32 scancode, i32 action, i32 mods);
void window_CloseCB(GLFWwindow *w);

#endif
