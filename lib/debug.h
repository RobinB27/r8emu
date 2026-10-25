#ifndef DEBUG_H
#define DEBUG_H

#include <stdio.h>

#ifdef DEBUG
#define DEBUG_PRINT(...)                                                       \
	do {                                                                       \
		fprintf(stderr, "[%s:%d] ", __FILE__, __LINE__);                       \
		fprintf(stderr, __VA_ARGS__);                                          \
		fputc('\n', stderr);                                                   \
	} while (0)
#else
#define DEBUG_PRINT(...) ((void)0)
#endif

#endif