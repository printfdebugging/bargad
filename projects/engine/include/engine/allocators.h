#ifndef ENGINE_ALLOCATORS_H
#define ENGINE_ALLOCATORS_H

#include "engine/features.h"
#include "engine/types.h"

#include <stddef.h>

struct PoolOptions
{
	u64 alignment;
	u64 chunksz;
	u64 reserve;
};

struct Pool
{
	u8 *beg;
	u8 *cur;
	u8 *end;
	struct PoolOptions opts;
};

/*!
 * @brief `pool_init`
 * - Pool should be allocated/managed by the caller
 * - Reserves `options.reserve` size virtual address space
 * - Commits `options.chunksize` for the initial capacity
 */
bool pool_Init(struct Pool *p, struct PoolOptions o);

/*!
 * @brief `pool_allocate`
 * - Returns a pointer to a chunk of size bytes
 * - todo: Aligns the pointer to `options.alignment` boundary
 * - Commits an extra chunk when it expands to have some spare capacity
 */
attribute_malloc
attribute_alloc_size(2)
void *pool_Allocate(struct Pool *p, u64 sz);

/*!
 * @brief `pool_reset`
 * - Resets the current pointer to the beginning.
 * - Does not free the memory, for that use pool_deinit(p);
 * - Used with small, temporary pools.
 */
void pool_Reset(struct Pool *p);

/*!
 * @brief `pool_deinit`
 * - Unmaps the address space page mappings
 * - Does not free the pool itself
 */
void pool_DeInit(struct Pool *p);

#endif
