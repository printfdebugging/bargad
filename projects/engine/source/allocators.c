#include "engine/allocators.h"
#include "engine/logger.h"
#include "engine/macros.h"
#include "engine/os.h"

#include <inttypes.h>

bool
arena_Init(struct Arena *arena, struct ArenaOptions opts)
{
#if defined(DEBUG)
	if(!opts.alignment || !opts.chunksz || !opts.reserve)
	{
		LOG_ERROR("invalid arena_options\n");
		return false;
	}

	if(!ispowerof2(opts.alignment) || !ispowerof2(opts.chunksz))
	{
		LOG_ERROR("options.alignment %" PRIu64 ", or options.chunksize %" PRIu64 " is not a power of 2\n", opts.alignment, opts.chunksz);
		return false;
	}
#endif

	u64 pagesz = os_getinfo().memory.pagesz;
	opts.reserve = roundup(opts.reserve, pagesz);
	opts.chunksz = roundup(opts.chunksz, pagesz);

	void *chunk = os_mmap(opts.reserve);
	if(!chunk || !os_mprotect(chunk, opts.chunksz))
	{
		LOG_ERROR("failed to allocate, reserve, or commit memory\n");
		return false;
	}

	arena->beginning = chunk;
	arena->current = chunk;
	arena->end = arena->current + opts.chunksz;
	arena->options = opts;
	return true;
}

void *
arena_Allocate(struct Arena *arena, u64 size)
{
	u64 committed = (u64)(arena->end - arena->beginning);
	u64 used = (u64)(arena->current - arena->beginning);
	u64 available = committed - used;

	if(size < available)
	{
		void *chunk = arena->current;
		arena->current += size;
		return chunk;
	}

	u64 needed = size - available + arena->options.chunksz;
	u64 remaining = arena->options.reserve - committed;

	if(remaining < needed)
		LOG_FATAL("the reserves can't fulfill this request\n");

	if(!os_mprotect(arena->end, needed))
		LOG_FATAL("failed to commit memory\n");

	arena->end += needed;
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
