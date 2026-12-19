#ifndef ENGINE_WINDOW_H
#define ENGINE_WINDOW_H

#include "engine/types.h"

#include "glad/glad.h"

#include "GLFW/glfw3.h"

struct window_userdata;

struct window_options
{
	struct window_properties
	{
		i32 width;
		i32 height;
		const char *title;
		i32 cursor_input_mode;
	} properties;

	struct window_callbacks
	{
		GLFWcursorposfun cursor_position;
		GLFWscrollfun scroll;
		GLFWframebuffersizefun framebuffer_resize;
		GLFWkeyfun key;
		GLFWerrorfun error;
		GLFWwindowclosefun close;
	} callbacks;

	struct window_attributes
	{
		bool resizable;
		bool scalable;
		bool decorated;
		bool transparent;
		i32 samples;
	} attributes;

	struct window_userdata *userdata;
};

GLFWwindow *window_create(struct window_options wo);

void window_destroy(GLFWwindow *w);
void window_get_bounds(GLFWwindow *w, i32 *width, i32 *height);
void window_swap_buffers(GLFWwindow *w);
void window_poll_events();
void window_setup_callbacks(GLFWwindow *w, struct window_callbacks wc);

#endif
