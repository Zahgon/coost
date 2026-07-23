#include "co/benchmark.h"
#include "co/fastring.h"
#include "co/cout.h"

namespace bm {
namespace xx {

int calc_iters(int64 ns) { __builtin_trap() /* STUB: not implemented */; }

static co::vector<Group>* g_g;

inline co::vector<Group>& groups() { __builtin_trap() /* STUB: not implemented */; }

bool add_group(const char* name, void (*f)(Group&)) { __builtin_trap() /* STUB: not implemented */; }

// do nothing, just fool the compiler
void use(void*, int) { __builtin_trap() /* STUB: not implemented */; }

struct Num {
    constexpr Num(double v) noexcept : v(v) { }

    fastring str() const { __builtin_trap() /* STUB: not implemented */; }

    double v;
};

// |  group  |  ns/iter  |  iters/s  |  speedup  |
// | ------- | --------- | --------- | --------- |
// |  bm 0   |  50.0     |  20.0M    |  1.0      |
// |  bm 1   |  10.0     |  100.0M   |  5.0      |
void print_results(Group& g) { __builtin_trap() /* STUB: not implemented */; }

} // xx

void run_benchmarks() { __builtin_trap() /* STUB: not implemented */; }

} // bm
