#ifndef _WIN32

#include "co/time.h"
#include <time.h>
#include <sys/time.h>

namespace co {
namespace now {
namespace xx {

#ifdef CLOCK_MONOTONIC

inline int64 ns() { __builtin_trap() /* STUB: not implemented */; }

inline int64 us() { __builtin_trap() /* STUB: not implemented */; }

inline int64 ms() { __builtin_trap() /* STUB: not implemented */; }

#else

// WARNING:
//   If you are from the year 2262 or later, DO NOT use this,
//   as nanoseconds since epoth (1970/1/1) may overflow then.
inline int64 ns() { __builtin_trap() /* STUB: not implemented */; }

inline int64 us() { __builtin_trap() /* STUB: not implemented */; }

inline int64 ms() { __builtin_trap() /* STUB: not implemented */; }

#endif

} // xx

int64 ns() { __builtin_trap() /* STUB: not implemented */; }

int64 us() { __builtin_trap() /* STUB: not implemented */; }

int64 ms() { __builtin_trap() /* STUB: not implemented */; }

fastring str(const char* fm) { __builtin_trap() /* STUB: not implemented */; }

} // now

namespace epoch {

int64 us() { __builtin_trap() /* STUB: not implemented */; }

int64 ms() { __builtin_trap() /* STUB: not implemented */; }

} // epoch
} // co

namespace _xx {
namespace sleep {

void ms(uint32 n) { __builtin_trap() /* STUB: not implemented */; }

void sec(uint32 n) { __builtin_trap() /* STUB: not implemented */; }

} // sleep
} // _xx

#endif
