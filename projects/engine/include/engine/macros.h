#ifndef ENGINE_MACROS_H
#define ENGINE_MACROS_H

#include "engine/types.h"

#define HexRGB(c)  (((c >> 16) & 0xFF) / 255.0f), (((c >> 8) & 0xFF) / 255.0f), (((c) & 0xFF) / 255.0f)
#define HexRGBA(c) (((c >> 24) & 0xFF) / 255.0f), HexRGB(c)

#define countof(a)  (sizeof(a) / sizeof(*(a)))
#define lengthof(s) (countof(s) - 1)

static inline bool
ispowerof2(u64 x)
{
	return x && !(x & (x - 1));
}

#define valueof(type, ptr, off) *(((type *)(void *)ptr) + off)

#endif
