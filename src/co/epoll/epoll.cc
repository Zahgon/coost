#ifdef __linux__
#include "epoll.h"
#include "../close.h"

namespace co {

Epoll::Epoll(int sched_id) : _signaled(0), _sched_id(sched_id) { __builtin_trap() /* STUB: not implemented */; }

Epoll::~Epoll() { __builtin_trap() /* STUB: not implemented */; }

bool Epoll::add_ev_read(int fd, int32 co_id) { __builtin_trap() /* STUB: not implemented */; }

bool Epoll::add_ev_write(int fd, int32 co_id) { __builtin_trap() /* STUB: not implemented */; }

void Epoll::del_ev_read(int fd) { __builtin_trap() /* STUB: not implemented */; }

void Epoll::del_ev_write(int fd) { __builtin_trap() /* STUB: not implemented */; }

void Epoll::del_event(int fd) { __builtin_trap() /* STUB: not implemented */; }

inline void closesocket(int& fd) { __builtin_trap() /* STUB: not implemented */; }

void Epoll::close() { __builtin_trap() /* STUB: not implemented */; }

void Epoll::handle_ev_pipe() { __builtin_trap() /* STUB: not implemented */; }

} // co

#endif
