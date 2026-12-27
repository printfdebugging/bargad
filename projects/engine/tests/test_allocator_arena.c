#include "engine/allocators.h"
#include "engine/constants.h"
#include "engine/logger.h"
#include "engine/macros.h"
#include "engine/types.h"

#include <inttypes.h>
#include <stdlib.h>

int
test_allocator_arena(int argc, char *argv[])
{
	struct ArenaOptions options = {
		.alignment = sizeof(u64),
		.chunksz = 64u * KB,
		.reserve = 1u * GB
	};

	struct Arena arena;
	if(!arena_Init(&arena, options))
		return EXIT_FAILURE;

	for(u64 idx = 0; idx < 8'000'000; ++idx)
	{
		u64 *integer = arena_Allocate(&arena, sizeof(u64));
		*integer = idx;
	}

	for(u64 idx = 0; idx < 8'000'000; ++idx)
	{
		u64 integer = valueof(u64, arena.beginning, idx);
		if(integer != idx)
		{
			LOG_WARNING("integer at index %" PRIu64 " is not the same as the index, expected: %" PRIu64 ", got %" PRIu64 "\n", idx, integer, idx);
			arena_DeInit(&arena);
			return EXIT_FAILURE;
		}
	}

	arena_DeInit(&arena);
	return EXIT_SUCCESS;
}
