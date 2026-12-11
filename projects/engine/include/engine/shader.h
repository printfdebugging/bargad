#ifndef ENGINE_SHADER_H
#define ENGINE_SHADER_H

#include "engine/logger.h"
#include "engine/types.h"

#include "glad/glad.h"

u32 shCreateProg(const char **vs, i32 vsz, const char **fs, i32 fsz, const char **attr, u32 attrsz);
void shDestroyProg(u32 program);

static inline void
shUseProg(u32 sp)
{
	extern u32 csp;
	if(sp != csp)
	{
		glUseProgram(sp);
		csp = sp;
	}
}

static inline i32
shGetLoc(u32 sp, const char *u)
{
	i32 loc = glGetUniformLocation(sp, u);
	if(loc == -1)
		LOG_FATAL("Got invalid shader location for %s\n", u);
	return loc;
}

#endif
