#ifdef _WIN32

#include "sched.h"
#include <ws2spi.h>

namespace co {

LPFN_CONNECTEX connect_ex = 0;
LPFN_ACCEPTEX accept_ex = 0;
LPFN_GETACCEPTEXSOCKADDRS get_accept_ex_addrs = 0;
bool can_skip_iocp_on_success = false;

inline void set_skip_iocp_on_success(sock_t fd) { __builtin_trap() /* STUB: not implemented */; }

sock_t socket(int domain, int type, int protocol) { __builtin_trap() /* STUB: not implemented */; }

int close(sock_t fd, int ms) { __builtin_trap() /* STUB: not implemented */; }

int shutdown(sock_t fd, char c) { __builtin_trap() /* STUB: not implemented */; }

int bind(sock_t fd, const void* addr, int addrlen) { __builtin_trap() /* STUB: not implemented */; }

int listen(sock_t fd, int backlog) { __builtin_trap() /* STUB: not implemented */; }

inline int get_address_family(sock_t fd) { __builtin_trap() /* STUB: not implemented */; }

sock_t accept(sock_t fd, void* addr, int* addrlen) { __builtin_trap() /* STUB: not implemented */; }

int connect(sock_t fd, const void* addr, int addrlen, int ms) { __builtin_trap() /* STUB: not implemented */; }

int recv(sock_t fd, void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

int recvn(sock_t fd, void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

int recvfrom(sock_t fd, void* buf, int n, void* addr, int* addrlen, int ms) { __builtin_trap() /* STUB: not implemented */; }

int send(sock_t fd, const void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

int sendto(sock_t fd, const void* buf, int n, const void* addr, int addrlen, int ms) { __builtin_trap() /* STUB: not implemented */; }

void set_nonblock(sock_t fd) { __builtin_trap() /* STUB: not implemented */; }

bool _can_skip_iocp_on_success() { __builtin_trap() /* STUB: not implemented */; }

// call init_sock() first, then init_hook()
extern void init_hook();
void init_sock() { __builtin_trap() /* STUB: not implemented */; }

void cleanup_sock() { __builtin_trap() /* STUB: not implemented */; }

} // co

#if defined(_MSC_VER) && defined(BUILDING_CO_SHARED)
extern "C" {

BOOL WINAPI DllMain(HINSTANCE, DWORD reason, LPVOID) { __builtin_trap() /* STUB: not implemented */; }

} // extern "C"
#endif

#endif // _WIN32
