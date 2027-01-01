#ifndef ENGINE_IMAGE_H
#define ENGINE_IMAGE_H

#include "engine/logger.h"
#include "engine/types.h"

#include "glad/glad.h"
#include "stb_image.h"

#include <inttypes.h>

struct Image
{
	i32 width, height;
	i32 channels, size;
	u32 format;
	void *data;
};

static inline u32
image_GetFormatFromChannels(i32 ch)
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
image_InitFromFile(struct Image *img, const char *path)
{
	stbi_set_flip_vertically_on_load(true);
	img->data = stbi_load(path, &img->width, &img->height, &img->channels, 0);
	img->format = image_GetFormatFromChannels(img->channels);
	ENSURE(img->data);
}

/*!
 * @brief
 * - Only free's the image data, `image->data`
 * - Does not free the `struct image` itself
 */
static inline void
image_DeInit(struct Image *image)
{
	stbi_image_free(image->data);
}

#endif
