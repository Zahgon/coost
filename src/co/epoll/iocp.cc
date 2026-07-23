#ifdef _WIN32

#include "iocp.h"

namespace co {

Iocp::Iocp(int sched_id)
    : _signaled(0), _sched_id(sched_id) { __builtin_trap() /* STUB: not implemented */; }

Iocp::~Iocp() { __builtin_trap() /* STUB: not implemented */; }

} // co

#endif
