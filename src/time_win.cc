#ifdef _WIN32

#include "co/time.h"
#include <time.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

namespace co {
namespace now {
namespace xx {

static int g_nifty_counter;
static int64 g_freq;

Initializer::Initializer() { __builtin_trap() /* STUB: not implemented */; }

inline int64 _query_counts() { __builtin_trap() /* STUB: not implemented */; }

inline int64 ns() { __builtin_trap() /* STUB: not implemented */; }

inline int64 us() { __builtin_trap() /* STUB: not implemented */; }

inline int64 ms() { __builtin_trap() /* STUB: not implemented */; }

} // xx

int64 ns() { __builtin_trap() /* STUB: not implemented */; }

int64 us() { __builtin_trap() /* STUB: not implemented */; }

int64 ms() { __builtin_trap() /* STUB: not implemented */; }

fastring str(const char* fm) { __builtin_trap() /* STUB: not implemented */; }

} // now

namespace epoch {

inline int64 filetime() { __builtin_trap() /* STUB: not implemented */; }

int64 ms() { __builtin_trap() /* STUB: not implemented */; }

int64 us() { __builtin_trap() /* STUB: not implemented */; }

} // epoch
} // co

namespace _xx {
namespace sleep {

void ms(uint32 n) { __builtin_trap() /* STUB: not implemented */; }

void sec(uint32 n) { __builtin_trap() /* STUB: not implemented */; }

} // sleep
} // _xx

#endif
