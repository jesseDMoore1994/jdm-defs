#ifndef JDM_DEFS_H
#define JDM_DEFS_H
#include <stddef.h>
#include <stdint.h>
#include <string.h>

// Macro to mark a variable as unused to avoid compiler warnings
#define JDM_UNUSED(x) (void)(x)

// Common data types
#define u8 uint8_t
#define u16 uint16_t
#define u32 uint32_t
#define u64 uint64_t
#define s8 int8_t
#define s16 int16_t
#define s32 int32_t
#define s64 int64_t
#define f32 float
#define f64 double
#define b8 u8
#define b16 u16
#define b32 u32
#define b64 u64
#define pointer void*
#define sz size_t

#define JDM_TRUE 1
#define JDM_FALSE 0
#define JDM_NULL NULL

// Define function like macros for common utilities
#define JDM_MIN(a, b) ((a) < (b) ? (a) : (b))
#define JDM_MAX(a, b) ((a) > (b) ? (a) : (b))
#define JDM_CLAMP(x, min, max) (JDM_MIN(JDM_MAX((x), (min)), (max)))
#define JDM_ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))
#define JDM_ALIGN_UP(x, align) (((x) + ((align) - 1)) & ~((align) - 1))
#define JDM_ALIGN_DOWN(x, align) ((x) & ~((align) - 1))
#define JDM_IS_ALIGNED(x, align) (((x) & ((align) - 1)) == 0)
#define JDM_SWAP(a, b)       \
    do {                     \
        typeof(a) tmp = (a); \
        (a) = (b);           \
        (b) = tmp;           \
    } while (0)

#define JDM_ZERO_MEMORY(ptr, size) \
    do {                           \
        memset((ptr), 0, (size));  \
    } while (0)

#define JDM_COPY_MEMORY(dest, src, size) \
    do {                                 \
        memcpy((dest), (src), (size));   \
    } while (0)

#define JDM_SET_MEMORY(ptr, value, size) \
    do {                                 \
        memset((ptr), (value), (size));  \
    } while (0)
#define JDM_MOVE_MEMORY(dest, src, size) \
    do {                                 \
        memmove((dest), (src), (size));  \
    } while (0)

#define JDM_IS_POWER_OF_TWO(x) (((x) != 0) && (((x) & ((x) - 1)) == 0))

#define JDM_ROUND_UP_TO_POWER_OF_TWO(x) \
    (JDM_IS_POWER_OF_TWO(x) ? (x) : (1 << (32 - __builtin_clz((x) - 1))))

#define JDM_ROUND_DOWN_TO_POWER_OF_TWO(x) \
    (JDM_IS_POWER_OF_TWO(x) ? (x) : (1 << (31 - __builtin_clz((x)))))

#define JDM_NEXT_POWER_OF_TWO(x) \
    (JDM_IS_POWER_OF_TWO(x) ? (x) : (1 << (32 - __builtin_clz((x)))))

#define JDM_STATUS_LIST(X) \
    X(JDM_OK, "Success.") \
    X(JDM_ARRAY_ERR_MAX_CAP, "Error: Array at max capacity") \
    X(JDM_ARRAY_ERR_ALLOC, "Error: Cannot allocate for array operation") \
    X(JDM_ARRAY_ERR_INVALID_IDX, "Error: Invalid array index") \
    X(JDM_ARRAY_ERR_NOT_FOUND, "Error: Array element not found") \
    X(JDM_DEQUE_ERR_MAX_CAP, "Error: Deque at max capacity") \
    X(JDM_DEQUE_ERR_ALLOC, "Error: Cannot allocate for deque operation") \
    X(JDM_DEQUE_ERR_INVALID_IDX, "Error: Invalid deque index") \
    X(JDM_DEQUE_ERR_NOT_FOUND, "Error: Deque element not found") \
    X(JDM_HASHMAP_ERR_MAX_CAP, "Error: Hashmap at max capacity") \
    X(JDM_HASHMAP_ERR_ALLOC, "Error: Cannot allocate for hashmap operation") \
    X(JDM_HASHMAP_ERR_BAD_KEY, "Error: Bad key for hashmap operation") \
    X(JDM_HASHMAP_ERR_KEY_NOT_FOUND, "Error: Key not found in hashmap") \
    X(JDM_LIST_ERR_ALLOC, "Error: Cannot allocate for list operation") \
    X(JDM_LIST_ERR_INVALID_IDX, "Error: Invalid list index") \
    X(JDM_LIST_ERR_NOT_FOUND, "Error: List element not found") \
    X(JDM_LIST_ERR_OUT_OF_RANGE, "Error: List operation out of range") \
    X(JDM_STRING_ERR_ALLOC, "Error: Cannot allocate for string operation") \
    X(JDM_STRING_ERR_INVALID_IDX, "Error: Invalid string index") \
    X(JDM_STRING_ERR_NOT_FOUND, "Error: String element not found") \
    X(JDM_STRING_ERR_OUT_OF_RANGE, "Error: String operation out of range") \
    X(JDM_STRING_ERR_OVERFLOW, "Error: String operation overflow") \
    X(JDM_PRIOQUEUE_ERR_MAX_CAP, "Error: Prioqueue at max capacity") \
    X(JDM_PRIOQUEUE_ERR_ALLOC, "Error: Cannot allocate for prioqueue operation") \
    X(JDM_PRIOQUEUE_ERR_OUT_OF_RANGE, "Error: Prioqueue operation out of range") \
    X(JDM_RING_BUFFER_ERR_OUT_OF_RANGE, "Error: Ring buffer operation out of range") \
    X(JDM_NNG_EINTR, "Error: NNG_EINTR") \
    X(JDM_NNG_ENOMEM, "Error: NNG_ENOMEM") \
    X(JDM_NNG_EINVAL, "Error: NNG_EINVAL") \
    X(JDM_NNG_EBUSY, "Error: NNG_EBUSY") \
    X(JDM_NNG_ETIMEDOUT, "Error: NNG_ETIMEDOUT") \
    X(JDM_NNG_ECONNREFUSED, "Error: NNG_ECONNREFUSED") \
    X(JDM_NNG_ECLOSED, "Error: NNG_ECLOSED") \
    X(JDM_NNG_EAGAIN, "Error: NNG_EAGAIN") \
    X(JDM_NNG_ENOTSUP, "Error: NNG_ENOTSUP") \
    X(JDM_NNG_EADDRINUSE, "Error: NNG_EADDRINUSE") \
    X(JDM_NNG_ESTATE, "Error: NNG_ESTATE") \
    X(JDM_NNG_ENOENT, "Error: NNG_ENOENT") \
    X(JDM_NNG_EPROTO, "Error: NNG_EPROTO") \
    X(JDM_NNG_EUNREACHABLE, "Error: NNG_EUREACHABLE") \
    X(JDM_NNG_EADDRINVAL, "Error: NNG_EADDRINVAL") \
    X(JDM_NNG_EPERM, "Error: NNG_EPERM") \
    X(JDM_NNG_EMSGSIZE, "Error: NNG_EMSGSIZE") \
    X(JDM_NNG_ECONNABORTED, "Error: NNG_ECONNABORTED") \
    X(JDM_NNG_ECONNRESET, "Error: NNG_ECONNRESET") \
    X(JDM_NNG_ECANCELED, "Error: NNG_ECANCELED") \
    X(JDM_NNG_ENOFILES, "Error: NNG_ENOFILES") \
    X(JDM_NNG_ENOSPC, "Error: NNG_ENOSPC") \
    X(JDM_NNG_EEXIST, "Error: NNG_EEXIST") \
    X(JDM_NNG_EREADONLY, "Error: NNG_EREADONLY") \
    X(JDM_NNG_EWRITEONLY, "Error: NNG_EWRITEONLY") \
    X(JDM_NNG_ECRYPTO, "Error: NNG_ECRYPTO") \
    X(JDM_NNG_EPEERAUTH, "Error: NNG_EPEERAUTH") \
    X(JDM_NNG_EBADTYPE, "Error: NNG_EBADTYPE") \
    X(JDM_NNG_ECONNSHUT, "Error: NNG_ECONNSHUT") \
    X(JDM_NNG_ESTOPPED, "Error: NNG_ESTOPPED") \
    X(JDM_NNG_EINTERNAL, "Error: NNG_EINTERNAL") \
    X(JDM_NNG_ESYSERR, "Error: NNG_ESYSERR") \
    X(JDM_NNG_ETRANERR, "Error: NNG_ETRANERR") \
    X(JDM_ERR_UNKNOWN, "Error: An unkown error has occurred.")

typedef enum {
#define AS_ENUM(name, msg) name,
    JDM_STATUS_LIST(AS_ENUM)
#undef AS_ENUM
    JDM_STATUS_COUNT
} jdm_status_t;

static inline const char *jdm_status_name(jdm_status_t s) {
    switch(s) {
#define AS_NAME(name, msg) case name: #name;
    JDM_STATUS_LIST(AS_NAME)
#undef AS_NAME
        default: return "JDM_ERR_UNKNOWN";
    }
}

static inline const char *jdm_status_message(jdm_status_t s) {
    static const char *messages[] = {
#define AS_MSG(name, msg) msg,
    JDM_STATUS_LIST(AS_MSG)
#undef AS_MSG
    };
    if(s >= 0 && s < JDM_STATUS_COUNT) {
        return messages[s];
    }
    return "Error: Unknown";
}

/*
* API parameter conventions
1. Object / Context (Ctx *ctx)
2. Inputs (const Type *in, paired with size_t in_len)
3. In-Out / Outputs (Type *out, paired with size_t out_cap)
4. Modifiers / Flags (uint32_t flags)
5. Callbacks & User Data (CallbackFn cb, void *user_data)
*/

#endif  // JDM_DEFS_H
