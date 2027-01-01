#include "engine/allocators.h"
#include "engine/logger.h"
#include "engine/macros.h"
#include "engine/os.h"

#include <inttypes.h>

bool
arena_Init(struct Arena *arena, struct ArenaOptions opts)
{
	ASSERT(ispowerof2(opts.alignment));
	ASSERT(ispowerof2(opts.chunksz));
	ASSERT(ispowerof2(opts.reserve));

	u64 pagesz = os_getinfo().memory.pagesz;
	opts.reserve = roundup(opts.reserve, pagesz);
	opts.chunksz = roundup(opts.chunksz, pagesz);

	void *chunk = os_mmap(opts.reserve);
	if(!chunk || !os_mprotect(chunk, opts.chunksz))
		LOG_FATAL("failed to allocate, reserve, or commit memory\n");

	arena->beginning = chunk;
	arena->current = chunk;
	arena->end = arena->current + opts.chunksz;
	arena->options = opts;
	return true;
}

void *
arena_Allocate(struct Arena *arena, u64 size)
{
	/* clang-format off */
	i64 committed = arena->end - arena->beginning;
	u64 remaining = arena->options.reserve - (u64)committed;
	u64 padding   = paddingfor((u64)arena->current, arena->options.alignment);
	u64 required  = padding + size;
	u64 available = (u64)(committed - (arena->current - arena->beginning));
	/* clang-format on */

	if(required <= available)
	{
		void *chunk = arena->current + padding;
		arena->current += required;
		return chunk;
	}

	required = roundup(required - available, arena->options.chunksz);

	if(remaining < required)
		LOG_FATAL("the reserves can't fulfill this request\n");
	if(!os_mprotect(arena->end, required))
		LOG_FATAL("failed to commit memory\n");

	arena->end += required;
	return arena_Allocate(arena, size);
}

void
arena_Reset(struct Arena *arena)
{
	arena->current = arena->beginning;
}

void
arena_DeInit(struct Arena *arena)
{
	os_munmap(arena->beginning, arena->options.reserve);
}
