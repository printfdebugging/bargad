#include "engine/allocators.h"
#include "engine/constants.h"
#include "engine/logger.h"
#include "engine/macros.h"
#include "engine/os.h"

#include "uv.h"

#include <inttypes.h>
#include <stdlib.h>

struct thread_context
{
	u64 number;
	struct Arena arena;
};

void
thread_writer(void *arg)
{
	struct thread_context *ctx = arg;
	for(u64 idx = 0; idx < 16'000; ++idx)
	{
		u64 *integer = arena_Allocate(&ctx->arena, sizeof(u64));
		*integer = idx;
	}
}

void
thread_reader(void *arg)
{
	struct thread_context *ctx = arg;
	for(u64 idx = 0; idx < 16'000; ++idx)
	{
		u64 integer = valueof(u64, ctx->arena.beginning, idx);
		if(integer != idx)
		{
			LOG_ERROR("integer %" PRIu64 " is not the same as idx %" PRIu64 " in thread %" PRIu64 "\n", integer, idx, ctx->number);
			exit(1);
		}
	}
}

int
test_allocator_arena_threading(int argc, char *argv[])
{
	u64 procs = os_getinfo().procs;
	uv_thread_t threads[procs];
	struct thread_context contexts[procs];

	struct ArenaOptions options = {
		.alignment = sizeof(u64),
		.chunksz = 64u * KB,
		.reserve = 1u * MB,
	};

	for(u64 proc = 0; proc < procs; ++proc)
	{
		contexts[proc].number = proc;
		if(!arena_Init(&contexts[proc].arena, options))
			return EXIT_FAILURE;
	}

	for(u64 proc = 0; proc < procs; ++proc)
		uv_thread_create(&threads[proc], thread_writer, &contexts[proc]);
	for(u64 proc = 0; proc < procs; ++proc)
		uv_thread_join(&threads[proc]);
	for(u64 proc = 0; proc < procs; ++proc)
		uv_thread_create(&threads[proc], thread_reader, &contexts[proc]);
	for(u64 proc = 0; proc < procs; ++proc)
		uv_thread_join(&threads[proc]);

	for(u64 proc = 0; proc < procs; ++proc)
		arena_DeInit(&contexts[proc].arena);

	return EXIT_SUCCESS;
}
