#ifndef _WIN32

#include "co/os.h"
#include <stdio.h>
#include <unistd.h>

#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif

namespace os {

fastring env(const char* name) { __builtin_trap() /* STUB: not implemented */; }

bool env(const char* name, const char* value) { __builtin_trap() /* STUB: not implemented */; }

fastring homedir() { __builtin_trap() /* STUB: not implemented */; }

fastring cwd() { __builtin_trap() /* STUB: not implemented */; }

fastring exedir() { __builtin_trap() /* STUB: not implemented */; }

fastring exename() { __builtin_trap() /* STUB: not implemented */; }

int pid() { __builtin_trap() /* STUB: not implemented */; }

int cpunum() { __builtin_trap() /* STUB: not implemented */; }

size_t pagesize() { __builtin_trap() /* STUB: not implemented */; }

#ifdef __linux__
fastring exepath() { __builtin_trap() /* STUB: not implemented */; }

void daemon() { __builtin_trap() /* STUB: not implemented */; }

#else
fastring exepath() { __builtin_trap() /* STUB: not implemented */; }

void daemon() { __builtin_trap() /* STUB: not implemented */; }
#endif

sig_handler_t signal(int sig, sig_handler_t handler, int flag) { __builtin_trap() /* STUB: not implemented */; }

bool system(const char* cmd) { __builtin_trap() /* STUB: not implemented */; }

} // os

#endif
