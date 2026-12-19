#include "engine/allocators.h"
#include "engine/constants.h"
#include "engine/logger.h"
#include "engine/macros.h"
#include "engine/types.h"

#include <inttypes.h>
#include <stdlib.h>

int
test_allocator_pool(int argc, char *argv[])
{
	struct PoolOptions options = {
		.alignment = sizeof(u64),
		.chunksz = 64u * KB,
		.reserve = 1u * GB
	};

	struct Pool pool;
	if(!pool_Init(&pool, options))
		return EXIT_FAILURE;

	for(u64 idx = 0; idx < 8'000'000; ++idx)
	{
		u64 *integer = pool_Allocate(&pool, sizeof(u64));
		*integer = idx;
	}

	for(u64 idx = 0; idx < 8'000'000; ++idx)
	{
		u64 integer = valueof(u64, pool.beg, idx);
		if(integer != idx)
		{
			LOG_ERROR("integer at index %" PRIu64 " is not the same as the index, expected: %" PRIu64 ", got %" PRIu64 "\n", idx, integer, idx);
			pool_DeInit(&pool);
			return EXIT_FAILURE;
		}
	}

	pool_DeInit(&pool);
	return EXIT_SUCCESS;
}
