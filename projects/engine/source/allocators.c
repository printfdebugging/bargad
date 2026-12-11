#include "engine/allocators.h"
#include "engine/logger.h"
#include "engine/macros.h"
#include "engine/os.h"

#include <inttypes.h>

bool
pool_init(struct pool *p, struct pool_options o)
{
#if defined(DEBUG)

	if(!o.alignment || !o.chunksz || !o.reserve)
	{
		LOG_ERROR("invalid pool_options\n");
		return false;
	}

	if(!is_power_of_two(o.alignment) || !is_power_of_two(o.chunksz))
	{
		LOG_ERROR("options.alignment %" PRIu64 ", or options.chunksize %" PRIu64 " is not a power of 2\n", o.alignment, o.chunksz);
		return false;
	}
#endif

	void *chunk = os_mmap(o.reserve);
	if(!chunk || !os_mprotect(chunk, o.chunksz))
	{
		LOG_ERROR("failed to allocate, reserve, or commit memory\n");
		return false;
	}

	p->beg = chunk;
	p->cur = chunk;
	p->end = p->cur + o.chunksz;
	p->opts = o;
	return true;
}

void *
pool_allocate(struct pool *p, u64 sz)
{
	u64 committed = (u64)(p->end - p->beg);
	u64 used = (u64)(p->cur - p->beg);
	u64 available = committed - used;

	if(sz < available)
	{
		void *chunk = p->cur;
		p->cur += sz;
		return chunk;
	}

	u64 needed = sz - available + p->opts.chunksz;
	u64 remaining = p->opts.reserve - committed;

	if(remaining < needed)
		LOG_FATAL("the reserves can't fulfill this request\n");

	if(!os_mprotect(p->end, needed))
		LOG_FATAL("failed to commit memory\n");

	p->end += needed;
	return pool_allocate(p, sz);
}

void
pool_reset(struct pool *p)
{
	p->cur = p->beg;
}

void
pool_deinit(struct pool *p)
{
	os_munmap(p->beg, p->opts.reserve);
}
