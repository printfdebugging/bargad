#ifndef ENGINE_SHADER_H
#define ENGINE_SHADER_H

#include "engine/logger.h"
#include "engine/types.h"

#include "glad/glad.h"

u32 shader_CreateProgram(const char **vs, i32 vsz, const char **fs, i32 fsz, const char **attr, u32 attrsz);
i32 shader_GetLocation(u32 sp, const char *u);

bool shader_CompileStatus(u32 object);
bool shader_LinkStatus(u32 sp);
void shader_UseProgram(u32 sp);
void shader_DestroyProgram(u32 sp);

#endif
