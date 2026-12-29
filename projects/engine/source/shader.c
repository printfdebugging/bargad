#include "engine/shader.h"
#include "engine/constants.h"
#include "engine/logger.h"

bool
shader_GetCompileStatus(u32 object)
{
	i32 status;
	glGetShaderiv(object, GL_COMPILE_STATUS, &status);
	if(status)
		return true;

	char log[4 KB];
	glGetShaderInfoLog(object, 4 KB, NULL, log);
	LOG_ERROR("failed to compile shader, error message: %s\n", log);
	return false;
}

bool
shader_GetLinkStatus(u32 program)
{
	i32 status;
	glGetProgramiv(program, GL_LINK_STATUS, &status);
	if(status)
		return true;

	char log[4 KB];
	glGetProgramInfoLog(program, 4 KB, NULL, log);
	LOG_ERROR("failed to link shader program: %s\n", log);
	return false;
}

u32
shader_Compile(u32 type, const char **sources, i32 size)
{
	u32 shader = glCreateShader(type);
	glShaderSource(shader, size, sources, NULL);

	glCompileShader(shader);
	if(shader_GetCompileStatus(shader))
		return shader;

	glDeleteShader(shader);
	return 0;
}

u32
shader_CreateProgram(const char **vertex_sources, i32 vertex_sources_size, const char **fragment_sources, i32 fragment_sources_size, const char **attributes, u32 attributes_size)
{
	u32 vertex_shader = shader_Compile(GL_VERTEX_SHADER, vertex_sources, vertex_sources_size);
	if(!vertex_shader)
		return 0;

	u32 fragment_shader = shader_Compile(GL_FRAGMENT_SHADER, fragment_sources, fragment_sources_size);
	if(!fragment_shader)
	{
		glDeleteShader(vertex_shader);
		return 0;
	}

	u32 program = glCreateProgram();
	glAttachShader(program, vertex_shader);
	glAttachShader(program, fragment_shader);

	if(attributes)
		for(u32 i = 0; i < attributes_size; ++i)
			glBindAttribLocation(program, i, attributes[i]);

	glLinkProgram(program);
	glDeleteShader(vertex_shader);
	glDeleteShader(fragment_shader);

	if(!shader_GetLinkStatus(program))
	{
		glDeleteProgram(program);
		return 0;
	}

	return program;
}

void
shader_DeInit(struct Shader *shader)
{
	glDeleteProgram(shader->program);
}

void
shader_UseProgram(struct Shader *shader)
{
	static u32 csp = 0;
	if(shader->program != csp)
	{
		glUseProgram(shader->program);
		csp = shader->program;
	}
}

i32
shader_GetLocation(struct Shader *shader, const char *uniform)
{
	i32 location = glGetUniformLocation(shader->program, uniform);
	if(location == -1)
		LOG_WARNING("Got invalid shader location for %s\n", uniform);
	return location;
}
