#include "engine/shader.h"
#include "engine/logger.h"

bool
shader_CompileStatus(u32 object)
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
shader_LinkStatus(u32 sp)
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
shader_Compile(u32 type, const char **src, i32 sz)
{
	u32 sh = glCreateShader(type);
	glShaderSource(sh, sz, src, NULL);
	glCompileShader(sh);

	if(!shader_CompileStatus(sh))
	{
		glDeleteShader(sh);
		return 0;
	}

	return sh;
}

u32
shader_CreateProgram(const char **vsrc, i32 vsz, const char **fsrc, i32 fsz, const char **attr, u32 attrsz)
{
	u32 vs = shader_Compile(GL_VERTEX_SHADER, vsrc, vsz);
	if(!vs)
		return 0;

	u32 fs = shader_Compile(GL_FRAGMENT_SHADER, fsrc, fsz);
	if(!fs)
	{
		glDeleteShader(vs);
		return 0;
	}

	u32 sp = glCreateProgram();
	glAttachShader(sp, vs);
	glAttachShader(sp, fs);

	if(attr)
	{
		for(u32 i = 0; i < attrsz; ++i)
			glBindAttribLocation(sp, i, attr[i]);
	}

	glLinkProgram(sp);
	glDeleteShader(vs);
	glDeleteShader(fs);

	if(!shader_LinkStatus(sp))
	{
		glDeleteProgram(sp);
		return 0;
	}

	return sp;
}

void
shader_UseProgram(u32 sp)
{
	static u32 csp = 0;
	if(sp != csp)
	{
		glUseProgram(sp);
		csp = sp;
	}
}

i32
shader_GetLocation(u32 sp, const char *u)
{
	i32 loc = glGetUniformLocation(sp, u);
	if(loc == -1)
		LOG_WARNING("Got invalid shader location for %s\n", u);
	return loc;
}

void
shader_DestroyProgram(u32 sp)
{
	glDeleteProgram(sp);
}
