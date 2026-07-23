#include "co/rand.h"
#include "co/god.h"
#include <math.h>
#include <random>

#ifdef _WIN32
#include <intrin.h>

inline uint32 _get_mask(uint32 x) { __builtin_trap() /* STUB: not implemented */; }

#else
inline uint32 _get_mask(uint32 x) { __builtin_trap() /* STUB: not implemented */; }
#endif

namespace co {

class Rand {
  public:
    Rand() : _mt(std::random_device{}()) { __builtin_trap() /* STUB: not implemented */; }

    // _seed = _seed * A % M
    uint32 next() { __builtin_trap() /* STUB: not implemented */; }

    std::mt19937& mt19937() { __builtin_trap() /* STUB: not implemented */; }

    struct Cache {
        constexpr Cache() : s(), p(0) { }
        fastring s;
        const char* p;
    };

    Cache& cache() { __builtin_trap() /* STUB: not implemented */; }

  private:
    std::mt19937 _mt;
    uint32 _seed;
    Cache _cache;
};

static thread_local Rand g_rand;

uint32 rand() { __builtin_trap() /* STUB: not implemented */; }

inline void _gen_random_bytes(uint8* p, uint32 n) { __builtin_trap() /* STUB: not implemented */; }

const char kS[] = "_-0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char* const p09 = kS + 2;
const char* const paz = kS + 12;
const char* const pAZ = kS + 38;

// A thread-safe C++ implement for nanoid
// Inspired by github.com/mcmikecreations/nanoid_cpp.
// Also see https://github.com/ai/nanoid for details.
fastring randstr(int n) { __builtin_trap() /* STUB: not implemented */; }

const char* _expand(const char* p, uint32& len) { __builtin_trap() /* STUB: not implemented */; }

fastring randstr(const char* s, int n) { __builtin_trap() /* STUB: not implemented */; }

} // co
