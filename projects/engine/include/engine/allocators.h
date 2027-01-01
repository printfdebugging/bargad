#ifndef ENGINE_ALLOCATORS_H
#define ENGINE_ALLOCATORS_H

#include "engine/features.h"
#include "engine/types.h"

#include <stddef.h>

struct ArenaOptions
{
	u64 alignment;
	u64 chunksz;
	u64 reserve;
};

struct Arena
{
	u8 *beginning;
	u8 *current;
	u8 *end;
	struct ArenaOptions options;
};

/*!
 * @brief `arena_Init`
 * - Arena should be allocated/managed by the caller
 * - Reserves `options.reserve` size virtual address space
 * - Commits `options.chunksize` for the initial capacity
 */
void arena_Init(struct Arena *arena, struct ArenaOptions opts);

/*!
 * @brief `arena_allocate`
 * - Returns a pointer to a chunk of size bytes
 * - todo: Aligns the pointer to `options.alignment` boundary
 * - Commits an extra chunk when it expands to have some spare capacity
 */
attribute_malloc
attribute_alloc_size(2)
void *arena_Allocate(struct Arena *arena, u64 sz);

/*!
 * @brief `arena_reset`
 * - Resets the current pointer to the beginning.
 * - Does not free the memory, for that use arena_DeInit(p);
 * - Used with small, temporary arenas.
 */
void arena_Reset(struct Arena *arena);

/*!
 * @brief `arena_DeInit`
 * - Unmaps the address space page mappings
 * - Does not free the arena itself
 */
void arena_DeInit(struct Arena *arena);

#endif
