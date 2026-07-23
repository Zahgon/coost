#include "hook.h"
#include "sched.h"

namespace co {

#ifndef _WIN32

io_event::~io_event() { __builtin_trap() /* STUB: not implemented */; }

bool io_event::wait(uint32 ms) { __builtin_trap() /* STUB: not implemented */; }

#else
using xx::PerIoInfo;
extern bool can_skip_iocp_on_success;

io_event::io_event(sock_t fd, _ev_t ev)
    : _fd(fd), _to(0), _nb_tcp(ev == ev_read ? nb_tcp_recv : nb_tcp_send), _timeout(false) { __builtin_trap() /* STUB: not implemented */; }

io_event::io_event(sock_t fd, int n)
    : _fd(fd), _to(0), _nb_tcp(0), _timeout(false) { __builtin_trap() /* STUB: not implemented */; }

io_event::io_event(sock_t fd, _ev_t ev, const void* buf, int size, int n)
    : _fd(fd), _to(0), _nb_tcp(0), _timeout(false) { __builtin_trap() /* STUB: not implemented */; }

io_event::~io_event() { __builtin_trap() /* STUB: not implemented */; }

bool io_event::wait(uint32 ms) { __builtin_trap() /* STUB: not implemented */; }

#endif

} // co
