#ifndef LEARNOPENGL_COMMON_H
#define LEARNOPENGL_COMMON_H

#include "engine/scripting.h"
#include "engine/window.h"

enum program
{
	program_textured_square,
	program_rotating_cube,
};

extern GLFWwindow *W;

void main_textured_square();
void main_rotating_cube();

#endif
