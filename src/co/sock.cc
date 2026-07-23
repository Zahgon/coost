#ifndef _WIN32
#include "close.h"
#include "sched.h"

#ifdef __APPLE__
#include <dlfcn.h>

typedef int (*close_t)(int);
static close_t g_close_nocancel;
std::once_flag g_close_flag;

int _close_nocancel(int fd) { __builtin_trap() /* STUB: not implemented */; }
#endif

namespace co {

void set_nonblock(sock_t fd) { __builtin_trap() /* STUB: not implemented */; }

void set_cloexec(sock_t fd) { __builtin_trap() /* STUB: not implemented */; }

#ifdef SOCK_NONBLOCK
sock_t socket(int domain, int type, int protocol) { __builtin_trap() /* STUB: not implemented */; }

#else
sock_t socket(int domain, int type, int protocol) { __builtin_trap() /* STUB: not implemented */; }
#endif

int close(sock_t fd, int ms) { __builtin_trap() /* STUB: not implemented */; }

int shutdown(sock_t fd, char c) { __builtin_trap() /* STUB: not implemented */; }

int bind(sock_t fd, const void* addr, int addrlen) { __builtin_trap() /* STUB: not implemented */; }

int listen(sock_t fd, int backlog) { __builtin_trap() /* STUB: not implemented */; }

sock_t accept(sock_t fd, void* addr, int* addrlen) { __builtin_trap() /* STUB: not implemented */; }

int connect(sock_t fd, const void* addr, int addrlen, int ms) { __builtin_trap() /* STUB: not implemented */; }

int recv(sock_t fd, void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

int recvn(sock_t fd, void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

int recvfrom(sock_t fd, void* buf, int n, void* addr, int* addrlen, int ms) { __builtin_trap() /* STUB: not implemented */; }

int send(sock_t fd, const void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

int sendto(sock_t fd, const void* buf, int n, const void* addr, int addrlen, int ms) { __builtin_trap() /* STUB: not implemented */; }

} // co

#endif
