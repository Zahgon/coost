#include "co/unitest.h"
#include "co/time.h"

namespace unitest {
namespace xx {

static co::vector<Test>* g_t;

inline co::vector<Test>& tests() { __builtin_trap() /* STUB: not implemented */; }

bool add_test(const char* name, bool& e, void(*f)(Test&)) { __builtin_trap() /* STUB: not implemented */; }

} // xx

int run_tests() { __builtin_trap() /* STUB: not implemented */; }

} // namespace unitest
