#include "co/str.h"
#include <math.h>
#include <algorithm>

namespace str {

fastring replace(const char* s, size_t n, const char* sub, size_t m, const char* to, size_t l, size_t t) { __builtin_trap() /* STUB: not implemented */; }

co::vector<fastring> split(const char* s, size_t n, char c, size_t t) { __builtin_trap() /* STUB: not implemented */; }

co::vector<fastring> split(const char* s, size_t n, const char* c, size_t m, size_t t) { __builtin_trap() /* STUB: not implemented */; }

// co::error() is equal to errno on linux/mac, that's not the fact on windows.
#ifdef _WIN32
#define _co_set_error(e) co::error(e)
#define _co_reset_error() do { errno = 0; co::error(0); } while (0)
#else
#define _co_set_error(e)
#define _co_reset_error() errno = 0
#endif

bool to_bool(const char* s) { __builtin_trap() /* STUB: not implemented */; }

int32 to_int32(const char* s) { __builtin_trap() /* STUB: not implemented */; }

uint32 to_uint32(const char* s) { __builtin_trap() /* STUB: not implemented */; }

inline int _Shift(char c) { __builtin_trap() /* STUB: not implemented */; }

int64 to_int64(const char* s) { __builtin_trap() /* STUB: not implemented */; }

uint64 to_uint64(const char* s) { __builtin_trap() /* STUB: not implemented */; }

double to_double(const char* s) { __builtin_trap() /* STUB: not implemented */; }

#undef _co_set_error
#undef _co_reset_error

} // namespace str
