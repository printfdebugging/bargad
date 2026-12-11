#ifndef ENGINE_IMAGE_H
#define ENGINE_IMAGE_H

#include "engine/logger.h"
#include "engine/types.h"

#include "glad/glad.h"
#include "stb_image.h"

#include <inttypes.h>

struct image
{
	i32 w, h, ch, sz;
	void *data;
};

typedef struct image image;

static inline u64
image_format_from_channels(i32 ch)
{
	switch(ch)
	{
		case 3:  return GL_RGB;
		case 4:  return GL_RGBA;
		default: LOG_FATAL("Unknown channel count %i\n", ch);
	}
}

/*!
 * @brief
 * - Loads an image, flipped vertically
 */
static inline void
image_init_from_file(struct image *img, const char *path)
{
	stbi_set_flip_vertically_on_load(true);
	img->data = stbi_load(path, &img->w, &img->h, &img->ch, 0);

	if(!img->data)
		LOG_FATAL("Failed to load image %s\n", path);
}

/*!
 * @brief
 * - Only free's the image data, `image->data`
 * - Does not free the `struct image` itself
 */
static inline void
image_deinit(struct image *image)
{
	stbi_image_free(image->data);
}

#endif
