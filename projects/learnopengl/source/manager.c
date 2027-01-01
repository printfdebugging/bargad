#include "manager.h"

/* clang-format off */
static f32 vertices[] = {
	-0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 	
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 
	 0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 
	-0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 
	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 

	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 
	 0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 
	 0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 
	-0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 
	
	-0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 
	-0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 
	-0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 
	
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 
	 0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 
	 0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 
	 0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 
	
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 
	 0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 
	
	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 
	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 
	-0.5f,  0.5f,  0.5f,  0.0f, 0.0f  
};
/* clang-format on */

void
manager_UnloadPrimitive(struct Primitive *p)
{
	glDeleteBuffers(1, &p->buffer);
	glDeleteVertexArrays(1, &p->array);
}

void
manager_UnloadTexture(struct Texture *t)
{
	glDeleteTextures(1, &t->handle);
}

void
manager_Init(struct Manager *m)
{
	for(u32 i = 0; i < MAX_TEXTURES; ++i)
		m->textures[i] = (struct Texture) {};
	m->texture_count = 0;

	for(u32 i = 0; i < MAX_PRIMITIVES; ++i)
		m->primitives[i] = (struct Primitive) {};
	m->primitive_count = 0;

	for(u32 i = 0; i < MAX_MODELS; ++i)
		m->models[i] = (struct Model) {};
	m->model_count = 0;
}

void
manager_DeInit(struct Manager *m)
{
	for(u32 i = 0; i < m->texture_count; ++i)
		manager_UnloadTexture(&m->textures[i]);
	m->texture_count = 0;

	for(u32 i = 0; i < m->primitive_count; ++i)
		manager_UnloadPrimitive(&m->primitives[i]);
	m->primitive_count = 0;

	/*!
	 * @note We don't need to unload models as they are
	 * nothing but indices into the texture/primitive
	 * arrays.
	 */
	m->model_count = 0;
}

u32
manager_LoadCubeModel(struct Manager *m, const char *texture_filepath)
{
	u32 index = m->model_count++;
	ENSURE(m->model_count < MAX_MODELS);

	struct Model model = {};
	model.primitive = manager_LoadCubePrimitive(m);
	model.texture = manager_LoadTexture(m, texture_filepath);

	m->models[index] = model;
	return index;
}

u32
manager_LoadCubePrimitive(struct Manager *m)
{
	u32 index = m->primitive_count++;
	ENSURE(m->primitive_count < MAX_PRIMITIVES);

	struct Primitive primitive = {};
	glGenVertexArrays(1, &primitive.array);
	glBindVertexArray(primitive.array);

	glGenBuffers(1, &primitive.buffer);
	glBindBuffer(GL_ARRAY_BUFFER, primitive.buffer);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(SHADER_VERTEX_ATTRIBUTE_TYPE_POSITION, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(f32), (void *)0);
	glVertexAttribPointer(SHADER_VERTEX_ATTRIBUTE_TYPE_UV, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(f32), (void *)(3 * sizeof(f32)));
	glEnableVertexAttribArray(SHADER_VERTEX_ATTRIBUTE_TYPE_POSITION);
	glEnableVertexAttribArray(SHADER_VERTEX_ATTRIBUTE_TYPE_UV);

	m->primitives[index] = primitive;
	return index;
}

u32
manager_LoadTexture(struct Manager *m, const char *filepath)
{
	u32 index = m->texture_count++;
	ENSURE(m->texture_count < MAX_TEXTURES);

	struct Texture texture = {
		.unit = index,
		.wrap = {
			.s = GL_MIRRORED_REPEAT,
			.t = GL_MIRRORED_REPEAT,
		},
		.filter = {
			.min = GL_LINEAR_MIPMAP_LINEAR,
			.mag = GL_LINEAR,
		},
	};

	struct Image image;
	image_InitFromFile(&image, filepath);

	glActiveTexture(GL_TEXTURE0 + texture.unit);
	glGenTextures(1, &texture.handle);
	glBindTexture(GL_TEXTURE_2D, texture.handle);
	glTexImage2D(GL_TEXTURE_2D, 0, (i32)image.format, image.width, image.height, 0, image.format, GL_UNSIGNED_BYTE, image.data);

	image_DeInit(&image);

	glGenerateMipmap(GL_TEXTURE_2D);
	glTextureParameteri(texture.handle, GL_TEXTURE_WRAP_S, texture.wrap.s);
	glTextureParameteri(texture.handle, GL_TEXTURE_WRAP_T, texture.wrap.t);
	glTextureParameteri(texture.handle, GL_TEXTURE_MIN_FILTER, texture.filter.min);
	glTextureParameteri(texture.handle, GL_TEXTURE_MAG_FILTER, texture.filter.mag);

	m->textures[index] = texture;
	return index;
}

struct Primitive *
manager_GetPrimitive(struct Manager *m, u32 id)
{
	ENSURE(id < MAX_PRIMITIVES);
	ASSERT(id < m->primitive_count);
	return &m->primitives[id];
}

struct Texture *
manager_GetTexture(struct Manager *m, u32 id)
{
	ENSURE(id < MAX_TEXTURES);
	ASSERT(id < m->texture_count);
	return &m->textures[id];
}
