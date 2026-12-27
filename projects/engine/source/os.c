#include "engine/os.h"
#include "engine/constants.h"
#include "engine/features.h"
#include "engine/logger.h"

#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

#if defined(__USE_POSIX)
#	include <sys/mman.h>
#	include <sys/sysinfo.h>
#	include <unistd.h>
#	include <errno.h>
#elif defined(_WIN32)
#	include <memoryapi.h>
#	include <sysinfoapi.h>
#endif

attribute_maybe_unused
inline static void
os_info_log()
{
	const char *fmt =
		"\n"
		"struct system_info {\n"
		"▏	u32 procs =  %" PRIu32 "\n"
		"▏	struct {\n"
		"▏	▏	u64 total;     = %" PRIu64 " GB\n"
		"▏	▏	u64 free;      = %" PRIu64 " GB\n"
		"▏	▏	u64 page_size; = %" PRIu64 " B\n"
		"▏	};\n"
		"};\n";

	const struct osinfo info = os_getinfo();
	LOG_WARNING(fmt, info.procs, info.memory.total / GB, info.memory.free / GB, info.memory.page_size);
}

void *
os_malloc(u64 size)
{
	return malloc(size);
}

void
os_free(void *chunk)
{
	free(chunk);
}

#if defined(__USE_POSIX)

struct osinfo
os_getinfo(void)
{
	u64 pages = (u64)sysconf(_SC_PHYS_PAGES);
	u64 page_size = (u64)sysconf(_SC_PAGESIZE);

	struct sysinfo usysinfo = {};
	sysinfo(&usysinfo);

	struct osinfo info = {
		.procs = (u32)get_nprocs(),
		.memory = {
			.total = pages * page_size,
			.free = usysinfo.freeram,
			.page_size = (u64)getpagesize(),
		},
	};

	return info;
}

void *
os_mmap(u64 size)
{
	void *chunk = mmap(0, size, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if(chunk == MAP_FAILED)
	{
		LOG_ERROR("mmap returned MAP_FAILED for size: %" PRIu64 "\n", size);
		os_info_log();
		return NULL;
	}
	return chunk;
}

bool
os_mprotect(void *chunk, u64 size)
{
	i32 status = mprotect(chunk, size, PROT_READ | PROT_WRITE);
	if(status == 0)
		return true;

	LOG_ERROR("mprotect failed with status: %i\n", status);
	LOG_ERROR("errno: %s\n", strerror(errno));
	return false;
}

void
os_munmap(void *chunk, u64 size)
{
	munmap(chunk, size);
}

#elif defined(_WIN32)

struct osinfo
os_getinfo(void)
{
	SYSTEM_INFO system = {};
	MEMORYSTATUSEX memory = { .dwLength = sizeof(MEMORYSTATUSEX) };
	GetSystemInfo(&system);
	GlobalMemoryStatusEx(&memory);

	struct osinfo info = {
		.procs = system.dwNumberOfProcessors,
		.memory = {
			.total = memory.ullTotalPhys,
			.free = memory.ullAvailPhys,
			.page_size = system.dwPageSize,
		},
	};

	return info;
}

void *
os_mmap(u64 size)
{
	return VirtualAlloc(0, size, MEM_RESERVE, PAGE_READWRITE);
}

bool
os_mprotect(void *chunk, u64 size)
{
	return VirtualAlloc(chunk, size, MEM_COMMIT, PAGE_READWRITE);
}

void
os_munmap(void *chunk, u64 size)
{
	(void)size;
	VirtualFree(chunk, 0, MEM_RELEASE);
}

#endif
