#ifndef ENGINE_WINDOW_H
#define ENGINE_WINDOW_H

#include "engine/types.h"

#include "glad/glad.h"

#include "GLFW/glfw3.h"

struct WindowUserdata;

struct WindowOptions
{
	struct WindowProperties
	{
		i32 width;
		i32 height;
		const char *title;
		i32 cursor_input_mode;
	} properties;

	struct WindowCallbacks
	{
		GLFWcursorposfun cursor_position;
		GLFWscrollfun scroll;
		GLFWframebuffersizefun framebuffer_resize;
		GLFWkeyfun key;
		GLFWerrorfun error;
		GLFWwindowclosefun close;
	} callbacks;

	struct WindowAttributes
	{
		bool resizable;
		bool scalable;
		bool decorated;
		bool transparent;
		i32 samples;
	} attributes;

	struct WindowUserdata *userdata;
};

GLFWwindow *window_Create(struct WindowOptions wo);

void window_Destroy(GLFWwindow *w);
void window_GetBounds(GLFWwindow *w, i32 *width, i32 *height);
void window_SwapBuffers(GLFWwindow *w);
bool window_ShouldClose(GLFWwindow *w);
void window_PollEvents();
void window_SetupCallbacks(GLFWwindow *w, struct WindowCallbacks wc);

#endif
