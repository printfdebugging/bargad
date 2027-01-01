#ifndef MANAGER_H
#define MANAGER_H

#include "engine/engine.h"

struct Texture
{
	u32 unit, handle;
	struct TextureWrap { i32 s, t; } wrap;
	struct TextureFilter { i32 mag, min; } filter;
};

struct Primitive { u32 array, buffer; };

constexpr u32 MAX_TEXTURES = 32;
constexpr u32 MAX_PRIMITIVES = 32;

struct Manager
{
	struct Texture textures[MAX_TEXTURES];
	struct Primitive primitives[MAX_PRIMITIVES];
	u32 texture_count, primitive_count;
};

void manager_Init(struct Manager *m);
void manager_DeInit(struct Manager *m);
void manager_UnloadPrimitive(struct Primitive *p);
void manager_UnloadTexture(struct Texture *t);

u32 manager_LoadCubePrimitive(struct Manager *m);
u32 manager_LoadTexture(struct Manager *m, const char *filepath);

struct Primitive *manager_GetPrimitive(struct Manager *m, u32 id);
struct Texture *manager_GetTexture(struct Manager *m, u32 id);

#endif
