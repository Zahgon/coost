#ifdef _WIN32

#include "co/os.h"
#include <signal.h>
#include <algorithm>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

namespace os {

fastring env(const char* name) { __builtin_trap() /* STUB: not implemented */; }

bool env(const char* name, const char* value) { __builtin_trap() /* STUB: not implemented */; }

inline void backslash_to_slash(fastring& s) { __builtin_trap() /* STUB: not implemented */; }

fastring homedir() { __builtin_trap() /* STUB: not implemented */; }

fastring cwd() { __builtin_trap() /* STUB: not implemented */; }

static fastring _get_module_path() { __builtin_trap() /* STUB: not implemented */; }

fastring exepath() { __builtin_trap() /* STUB: not implemented */; }

fastring exedir() { __builtin_trap() /* STUB: not implemented */; }

fastring exename() { __builtin_trap() /* STUB: not implemented */; }

int pid() { __builtin_trap() /* STUB: not implemented */; }

int cpunum() { __builtin_trap() /* STUB: not implemented */; }

size_t pagesize() { __builtin_trap() /* STUB: not implemented */; }

void daemon() { __builtin_trap() /* STUB: not implemented */; }

sig_handler_t signal(int sig, sig_handler_t handler, int) { __builtin_trap() /* STUB: not implemented */; }

bool system(const char* cmd) { __builtin_trap() /* STUB: not implemented */; }

} // os

#endif
