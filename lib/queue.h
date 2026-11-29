#ifndef R8_QUEUE
#define R8_QUEUE

#include "stddef.h"

// Generic queue (circular buffer) via cpp macros

#define DEFINE_QUEUE(Name, Type)                                               \
	typedef struct {                                                           \
		Type *data;                                                            \
		size_t capacity;                                                       \
		size_t head;                                                           \
		size_t count;                                                          \
	} Name;                                                                    \
                                                                               \
	static inline void Name##_init(Name *q, Type *storage, size_t capacity) {  \
		q->data = storage;                                                     \
		q->capacity = capacity;                                                \
		q->head = 0;                                                           \
		q->count = 0;                                                          \
	}                                                                          \
                                                                               \
	static inline int Name##_push(Name *q, Type value) {                       \
		if (q->capacity == 0)                                                  \
			return 0;                                                          \
		if (q->count == q->capacity) {                                         \
			q->head = (q->head + 1) % q->capacity;                             \
			q->count--;                                                        \
		}                                                                      \
		size_t tail = (q->head + q->count) % q->capacity;                      \
		q->data[tail] = value;                                                 \
		q->count++;                                                            \
		return 1;                                                              \
	}                                                                          \
                                                                               \
	static inline int Name##_pop(Name *q, Type *out) {                         \
		if (q->count == 0)                                                     \
			return 0;                                                          \
		*out = q->data[q->head];                                               \
		q->head = (q->head + 1) % q->capacity;                                 \
		q->count--;                                                            \
		return 1;                                                              \
	}

#endif