#ifndef ENGINE_PROFILER_H
#define ENGINE_PROFILER_H

#include "engine/types.h"

#include <time.h>

#define __profiler_concat_tokens(a, b) a##b
#define __profiler_concat(a, b)        __profiler_concat_tokens(a, b)
#define __profiler_slot_name           __profiler_concat(profiler_slot_, __LINE__)

static inline f64
profiler_NowMs(void)
{
	struct timespec now;
	timespec_get(&now, TIME_UTC);
	return ((f64)now.tv_sec * 1e3) + ((f64)now.tv_nsec / 1e6);
}

/*!
 * @brief `profiler_profile_max`
 * - Profiles a bunch of statements
 * - Prints warnings when the execution time exceeds `max_allowed_ms`.
 * - eg. profiler_profile_max("foo", 20) { ... }
 */
#define profiler_ProfileMax(block_name, max_allowed_ms) \
	static struct ProfilerSlot __profiler_slot_name = { \
		.name = (block_name), \
		.file = __FILE__, \
		.line = __LINE__, \
		.ms.limit = (max_allowed_ms) \
	}; \
	for(f64 start = profiler_NowMs(), elapsed = -1; elapsed < 0; elapsed = profiler_NowMs() - start, profiler_Add(&__profiler_slot_name, elapsed))

#define profiler_Profile(block_name) \
	profiler_ProfileMax(block_name, 0.0)

struct ProfilerSlot
{
	const char *name;
	const char *file;
	const i32 line;

	struct
	{
		f64 limit;
		f64 total;
		f64 max;
	} ms;

	i64 call_count;
	struct ProfilerSlot *next;
};

void profiler_Add(struct ProfilerSlot *slot, f64 elapsed_ms);
void profiler_Frame(void);
void profiler_Report(void);

#endif
