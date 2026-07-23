#include "co/fast.h"
#include <string.h>

namespace fast {
namespace xx {

static int g_nifty_counter;
static uint16 g_itoh_tb[256];
static uint32 g_itoa_tb[10000];

Initializer::Initializer() { __builtin_trap() /* STUB: not implemented */; }

} // xx

using xx::g_itoh_tb;
using xx::g_itoa_tb;

int u32toh(uint32 v, char* buf) { __builtin_trap() /* STUB: not implemented */; }

int u64toh(uint64 v, char* buf) { __builtin_trap() /* STUB: not implemented */; }

int u32toa(uint32 v, char* buf) { __builtin_trap() /* STUB: not implemented */; }

int u64toa(uint64 v, char* buf) { __builtin_trap() /* STUB: not implemented */; }

} // namespace fast
