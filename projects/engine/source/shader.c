#include "engine/shader.h"
#include "engine/logger.h"

u32 csp = 0;

bool
shCompileStatus(u32 object)
{
	i32 status;
	glGetShaderiv(object, GL_COMPILE_STATUS, &status);
	if(status)
		return true;

	i32 len;
	glGetShaderiv(object, GL_INFO_LOG_LENGTH, &len);

	char log[len];
	glGetShaderInfoLog(object, len, NULL, log);
	LOG_ERROR("failed to compile shader, error message: %s\n", log);
	return false;
}

bool
shLinkStatus(u32 sp)
{
	i32 status;
	glGetProgramiv(sp, GL_LINK_STATUS, &status);
	if(status)
		return true;

	i32 len;
	glGetProgramiv(sp, GL_INFO_LOG_LENGTH, &len);

	char log[len];
	glGetProgramInfoLog(sp, len, NULL, log);
	LOG_ERROR("failed to link shader program: %s\n", log);
	return false;
}

u32
shCompile(u32 type, const char **src, i32 sz)
{
	u32 sh = glCreateShader(type);
	glShaderSource(sh, sz, src, NULL);
	glCompileShader(sh);

	if(!shCompileStatus(sh))
	{
		glDeleteShader(sh);
		return 0;
	}

	return sh;
}

u32
shCreateProg(const char **vsrc, i32 vsz, const char **fsrc, i32 fsz, const char **attr, u32 attrsz)
{
	u32 v = shCompile(GL_VERTEX_SHADER, vsrc, vsz);
	if(!v)
		return 0;

	u32 f = shCompile(GL_FRAGMENT_SHADER, fsrc, fsz);
	if(!f)
	{
		glDeleteShader(v);
		return 0;
	}

	u32 sp = glCreateProgram();
	glAttachShader(sp, v);
	glAttachShader(sp, f);

	if(attr)
	{
		for(u32 i = 0; i < attrsz; ++i)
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
shDestroyProg(u32 sp)
{
	glDeleteProgram(sp);
}
