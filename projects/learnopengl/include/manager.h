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

/*!
 * @note For now our `Model` is going to be quite simple,
 * a primitive and a texture index. Once we have everything
 * going we can make it a proper gltf model with all the
 * fancy bells and whistles.
 *
 * @todo build a proper node hierarchy for glTF models
 */
struct Model
{
	u32 primitive;
	u32 texture;
};

constexpr u32 MAX_TEXTURES = 32;
constexpr u32 MAX_PRIMITIVES = 32;
constexpr u32 MAX_MODELS = 32;

struct Manager
{
	struct Texture textures[MAX_TEXTURES];
	struct Primitive primitives[MAX_PRIMITIVES];
	struct Model models[MAX_MODELS];
	u32 texture_count, primitive_count, model_count;
};

void manager_Init(struct Manager *m);
void manager_DeInit(struct Manager *m);
void manager_UnloadPrimitive(struct Primitive *p);
void manager_UnloadTexture(struct Texture *t);

u32 manager_LoadCubeModel(struct Manager *m, const char *texture_filepath);
u32 manager_LoadCubePrimitive(struct Manager *m);
u32 manager_LoadTexture(struct Manager *m, const char *filepath);

struct Primitive *manager_GetPrimitive(struct Manager *m, u32 id);
struct Texture *manager_GetTexture(struct Manager *m, u32 id);

#endif
