#ifndef ENGINE_SHADER_H
#define ENGINE_SHADER_H

#include "engine/logger.h"

#include <stdint.h>

#include "glad/glad.h"

uint32_t shCreateProg(const char **vs, int32_t vsz, const char **fs, int32_t fsz, const char **attr, uint32_t attrsz);
void shDestroyProg(uint32_t program);

static inline void
shUseProg(uint32_t sp)
{
	extern uint32_t csp;
	if(sp != csp)
	{
		glUseProgram(sp);
		csp = sp;
	}
}

static inline int
shGetLoc(uint32_t sp, const char *u)
{
	int loc = glGetUniformLocation(sp, u);
	if(loc == -1)
		LOG_FATAL("Got invalid shader location for %s\n", u);
	return loc;
}

#endif
