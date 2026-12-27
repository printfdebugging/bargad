#include "engine/allocators.h"
#include "engine/logger.h"
#include "engine/macros.h"
#include "engine/os.h"

#include <inttypes.h>

bool
arena_Init(struct Arena *a, struct ArenaOptions o)
{
#if defined(DEBUG)
	if(!o.alignment || !o.chunksz || !o.reserve)
	{
		LOG_ERROR("invalid arena_options\n");
		return false;
	}

	if(!ispowerof2(o.alignment) || !ispowerof2(o.chunksz))
	{
		LOG_ERROR("options.alignment %" PRIu64 ", or options.chunksize %" PRIu64 " is not a power of 2\n", o.alignment, o.chunksz);
		return false;
	}
#endif

	u64 pagesz = os_getinfo().memory.pagesz;
	o.reserve = roundup(o.reserve, pagesz);
	o.chunksz = roundup(o.chunksz, pagesz);

	void *chunk = os_mmap(o.reserve);
	if(!chunk || !os_mprotect(chunk, o.chunksz))
	{
		LOG_ERROR("failed to allocate, reserve, or commit memory\n");
		return false;
	}

	a->beg = chunk;
	a->cur = chunk;
	a->end = a->cur + o.chunksz;
	a->opts = o;
	return true;
}

void *
arena_Allocate(struct Arena *a, u64 sz)
{
	u64 committed = (u64)(a->end - a->beg);
	u64 used = (u64)(a->cur - a->beg);
	u64 available = committed - used;

	if(sz < available)
	{
		void *chunk = a->cur;
		a->cur += sz;
		return chunk;
	}

	u64 needed = sz - available + a->opts.chunksz;
	u64 remaining = a->opts.reserve - committed;

	if(remaining < needed)
		LOG_FATAL("the reserves can't fulfill this request\n");

	if(!os_mprotect(a->end, needed))
		LOG_FATAL("failed to commit memory\n");

	a->end += needed;
	return arena_Allocate(a, sz);
}

void
arena_Reset(struct Arena *a)
{
	a->cur = a->beg;
}

void
arena_DeInit(struct Arena *a)
{
	os_munmap(a->beg, a->opts.reserve);
}
