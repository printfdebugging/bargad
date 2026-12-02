#include "engine/shader.h"
#include "engine/logger.h"

uint32_t csp = 0;

bool
shCompileStatus(uint32_t object)
{
	int32_t status;
	glGetShaderiv(object, GL_COMPILE_STATUS, &status);
	if(status)
		return true;

	int32_t len;
	glGetShaderiv(object, GL_INFO_LOG_LENGTH, &len);

	char log[len];
	glGetShaderInfoLog(object, len, NULL, log);
	LOG_ERROR("failed to compile shader, error message: %s\n", log);
	return false;
}

bool
shLinkStatus(uint32_t sp)
{
	int32_t status;
	glGetProgramiv(sp, GL_LINK_STATUS, &status);
	if(status)
		return true;

	int32_t len;
	glGetProgramiv(sp, GL_INFO_LOG_LENGTH, &len);

	char log[len];
	glGetProgramInfoLog(sp, len, NULL, log);
	LOG_ERROR("failed to link shader program: %s\n", log);
	return false;
}

uint32_t
shCompile(uint32_t type, const char **src, int32_t sz)
{
	uint32_t sh = glCreateShader(type);
	glShaderSource(sh, sz, src, NULL);
	glCompileShader(sh);

	if(!shCompileStatus(sh))
	{
		glDeleteShader(sh);
		return 0;
	}

	return sh;
}

uint32_t
shCreateProg(const char **vsrc, int32_t vsz, const char **fsrc, int32_t fsz, const char **attr, uint32_t attrsz)
{
	uint32_t v = shCompile(GL_VERTEX_SHADER, vsrc, vsz);
	if(!v)
		return 0;

	uint32_t f = shCompile(GL_FRAGMENT_SHADER, fsrc, fsz);
	if(!f)
	{
		glDeleteShader(v);
		return 0;
	}

	uint32_t sp = glCreateProgram();
	glAttachShader(sp, v);
	glAttachShader(sp, f);

	if(attr)
	{
		for(uint32_t i = 0; i < attrsz; ++i)
			glBindAttribLocation(sp, i, attr[i]);
	}

	glLinkProgram(sp);
	glDeleteShader(v);
	glDeleteShader(f);

	if(!shLinkStatus(sp))
	{
		glDeleteProgram(sp);
		return 0;
	}

	return sp;
}

void
shDestroyProg(uint32_t sp)
{
	glDeleteProgram(sp);
}
