#include "co/error.h"
#include "co/fastream.h"
#include "co/stl.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

namespace co {
namespace xx {

struct Error {
    Error() : s(4096) { __builtin_trap() /* STUB: not implemented */; }
    fastream s;
    co::hash_map<int, uint32> pos;
};

static __thread Error* g_err = 0;

inline Error& error() { __builtin_trap() /* STUB: not implemented */; }

} // xx

#ifdef _WIN32
int error() { __builtin_trap() /* STUB: not implemented */; }
void error(int e) { __builtin_trap() /* STUB: not implemented */; }

const char* strerror(int e) { __builtin_trap() /* STUB: not implemented */; }

#else
const char* strerror(int e) { __builtin_trap() /* STUB: not implemented */; }

#endif

} // co
