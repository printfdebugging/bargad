#ifndef ENGINE_LOGGER_H
#define ENGINE_LOGGER_H

#include <stdio.h>
#include <stdlib.h>

#define LOG(level, color, ...) \
	do \
	{ \
		fprintf(stderr, "\033[0;" color "m" level ": %s: ", __func__); \
		fprintf(stderr, __VA_ARGS__); \
		fprintf(stderr, "\033[0m"); \
	} while(0)

#if defined(DEBUG)
#	define LOG_INFO(...)    LOG("[INFO]   ", "34", __VA_ARGS__)
#	define LOG_WARNING(...) LOG("[WARNING]", "33", __VA_ARGS__)

#	define LOG_ERROR(...) \
		{ \
			LOG("[ERROR]  ", "31", __VA_ARGS__); \
			abort(); \
		}

#else
#	define LOG_INFO(...)
#	define LOG_WARNING(...)
#	define LOG_ERROR(...)
#endif

#define LOG_FATAL(...) \
	{ \
		LOG("[FATAL]  ", "33", __VA_ARGS__); \
		abort(); \
	}

#if defined(DEBUG)
#	define ASSERT(x) \
		do \
		{ \
			if(!(x)) \
				LOG_FATAL("assertion failed: %s\n", #x); \
		} while(0)
#else
#	define ASSERT(x) ((void)0)
#endif

#define ENSURE(x, ...) \
	do \
	{ \
		if(!(x)) \
			LOG_FATAL("failed: %s. %s\n", #x, "" __VA_ARGS__); \
	} while(0)

#endif
