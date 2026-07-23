#if !defined(_WIN32) && !defined(__linux__)
#include "kqueue.h"
#include "../close.h"

namespace co {

Kqueue::Kqueue(int sched_id) : _signaled(0) { __builtin_trap() /* STUB: not implemented */; }

Kqueue::~Kqueue() { __builtin_trap() /* STUB: not implemented */; }

bool Kqueue::add_ev_read(int fd, void* p) { __builtin_trap() /* STUB: not implemented */; }

bool Kqueue::add_ev_write(int fd, void* p) { __builtin_trap() /* STUB: not implemented */; }

void Kqueue::del_ev_read(int fd) { __builtin_trap() /* STUB: not implemented */; }

void Kqueue::del_ev_write(int fd) { __builtin_trap() /* STUB: not implemented */; }

void Kqueue::del_event(int fd) { __builtin_trap() /* STUB: not implemented */; }

inline void closesocket(int& fd) { __builtin_trap() /* STUB: not implemented */; }

void Kqueue::close() { __builtin_trap() /* STUB: not implemented */; }

void Kqueue::handle_ev_pipe() { __builtin_trap() /* STUB: not implemented */; }

} // co

#endif
