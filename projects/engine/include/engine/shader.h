#ifndef ENGINE_SHADER_H
#define ENGINE_SHADER_H

#include "engine/logger.h"
#include "engine/types.h"

#include "cglm/struct.h"
#include "glad/glad.h"

constexpr u32 TEXTURE_COUNT = 32;

enum ShaderType
{
	SHADER_TYPE_MODEL = 0,
};

enum ShaderVertexAttributeType
{
	SHADER_VERTEX_ATTRIBUTE_TYPE_POSITION = 0,
	SHADER_VERTEX_ATTRIBUTE_TYPE_COLOR = 1,
	SHADER_VERTEX_ATTRIBUTE_TYPE_UV = 2,
	SHADER_VERTEX_ATTRIBUTE_TYPE_COUNT,
};

struct Shader
{
	struct ShaderUBO
	{
		mat4s model, view, projection;
		float near, far;
	} state;

	struct ShaderUniformLocations
	{
		i32 textures[TEXTURE_COUNT];
		i32 type;
	} uniform_locations;

	struct ShaderUniformValues
	{
		u32 textures[TEXTURE_COUNT];
		enum ShaderType type;
	} uniform_values;

	u32 program;
};

static_assert(sizeof(struct ShaderUBO) % 16 == 0);

u32 shader_CreateProgram(const char **vertex_sources, i32 vertex_sources_size, const char **fragment_sources, i32 fragment_sources_size, const char **attributes, u32 attributes_size);
i32 shader_GetLocation(struct Shader *shader, const char *uniform);

bool shader_GetCompileStatus(u32 object);
bool shader_GetLinkStatus(u32 program);
void shader_UseProgram(struct Shader *shader);
void shader_DeInit(struct Shader *shader);
// todo: bool shader_Init(...);
// todo: void shader_Reload(...);

#endif
