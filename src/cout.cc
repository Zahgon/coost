#include "co/cout.h"

static const char* fg[16] = {
    "\033[0m",   // default
    "\033[31m",  // red
    "\033[32m",  // green
    "\033[33m",  // yellow
    "\033[34m",  // blue
    "\033[35m",  // magenta
    "\033[36m",  // cyan
    "\033[37m",  // white
    "\033[1m",   // bold
    "\033[1m\033[91m",
    "\033[1m\033[32m",
    "\033[1m\033[33m",
    "\033[1m\033[94m",
    "\033[1m\033[95m",
    "\033[1m\033[96m",
    "\033[1m\033[97m",
};

#ifdef _WIN32
#include "co/os.h"

#ifdef _MSC_VER
#pragma warning(disable:4503)
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

namespace co {
namespace color {

std::once_flag g_h_flag;
static HANDLE g_h;

inline HANDLE cout_handle() { __builtin_trap() /* STUB: not implemented */; }

static bool has_vterm() { __builtin_trap() /* STUB: not implemented */; }

std::once_flag g_vterm_flag;
static int g_vterm;

inline bool ansi_esc_seq_enabled() { __builtin_trap() /* STUB: not implemented */; }

inline int get_default_color() { __builtin_trap() /* STUB: not implemented */; }

} // color
} // co

static const int fgi[16] = {
    color::get_default_color(), // default
    FOREGROUND_RED,
    FOREGROUND_GREEN,
    FOREGROUND_RED | FOREGROUND_GREEN,  // yellow
    FOREGROUND_BLUE,
    FOREGROUND_BLUE | FOREGROUND_RED,   // magenta
    FOREGROUND_BLUE | FOREGROUND_GREEN, // cyan
    FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED, // white
    FOREGROUND_INTENSITY,
    FOREGROUND_INTENSITY | FOREGROUND_RED,
    FOREGROUND_INTENSITY | FOREGROUND_GREEN,
    FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN,
    FOREGROUND_INTENSITY | FOREGROUND_BLUE,
    FOREGROUND_INTENSITY | FOREGROUND_BLUE | FOREGROUND_RED,
    FOREGROUND_INTENSITY | FOREGROUND_BLUE | FOREGROUND_GREEN,
    FOREGROUND_INTENSITY | FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED,
};

std::ostream& operator<<(std::ostream& os, color::Color c) { __builtin_trap() /* STUB: not implemented */; }

// ANSI color sequence may be not supported on windows
fastream& operator<<(fastream& s, color::Color c) { __builtin_trap() /* STUB: not implemented */; }

#else
std::ostream& operator<<(std::ostream& os, color::Color c) { __builtin_trap() /* STUB: not implemented */; }

fastream& operator<<(fastream& s, color::Color c) { __builtin_trap() /* STUB: not implemented */; }
#endif

namespace co {
namespace xx {

std::once_flag g_m_flag;
static std::mutex* g_m;

inline std::mutex& cmutex() { __builtin_trap() /* STUB: not implemented */; }

static __thread fastream* g_s;

inline fastream& cstream() { __builtin_trap() /* STUB: not implemented */; }

Cout::Cout() : s(cstream()) { __builtin_trap() /* STUB: not implemented */; }

Cout::~Cout() { __builtin_trap() /* STUB: not implemented */; }

} // xx
} // co
