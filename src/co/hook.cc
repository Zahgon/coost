#ifndef _WIN32
#include "hook.h"

#ifdef _CO_DISABLE_HOOK
namespace co {
void hook_sleep(bool) { __builtin_trap() /* STUB: not implemented */; }
} // co

#else
#ifdef __APPLE__
#include "fishhook/fishhook.h"
#include <sys/uio.h>
#endif
#include "sched.h"
#include "co/cout.h"
#include "co/defer.h"
#include "co/table.h"
#include <stdarg.h>
#include <errno.h>
#include <dlfcn.h>

DEF_bool(co_hook_log, false, ">>#1 print log for API hooks");

#define HOOKLOG DLOG_IF(FLG_co_hook_log)

namespace co {

class HookCtx {
  public:
    HookCtx() : _v(0) { __builtin_trap() /* STUB: not implemented */; }
    HookCtx(const HookCtx& s) { __builtin_trap() /* STUB: not implemented */; }
    ~HookCtx() = default;

    // set blocking or non_blocking mode for the socket.
    void set_non_blocking(int v) { __builtin_trap() /* STUB: not implemented */; }

    bool is_non_blocking() const { __builtin_trap() /* STUB: not implemented */; }
    bool is_blocking() const { __builtin_trap() /* STUB: not implemented */; }

    // for blocking sockets, we modify them to non_blocking, 
    // and set nb_mark to 1.
    void set_nb_mark() { __builtin_trap() /* STUB: not implemented */; }
    bool has_nb_mark() const { __builtin_trap() /* STUB: not implemented */; }

    // TODO: handle timeout > 65535
    // if the timeout is greater than 65535 ms, we truncate it to 65535.
    void set_send_timeout(uint32 ms) { __builtin_trap() /* STUB: not implemented */; }
    void set_recv_timeout(uint32 ms) { __builtin_trap() /* STUB: not implemented */; }

    int send_timeout() const { __builtin_trap() /* STUB: not implemented */; }
    int recv_timeout() const { __builtin_trap() /* STUB: not implemented */; }

    void clear() { __builtin_trap() /* STUB: not implemented */; }

    static const uint8 f_shut_read = 1;
    static const uint8 f_shut_write = 2;

    void set_shut_read() { __builtin_trap() /* STUB: not implemented */; }

    void set_shut_write() { __builtin_trap() /* STUB: not implemented */; }

    void set_sock_or_pipe() { __builtin_trap() /* STUB: not implemented */; }
    bool is_sock_or_pipe() const { __builtin_trap() /* STUB: not implemented */; }

  private:
    union {
        uint64 _v;
        struct {
            uint8  nb;      // non_blocking
            uint8  so;      // socket or pipe fd
            uint8  nb_mark; // non_blocking mark
            uint8  flags;
            uint16 recv_timeout;
            uint16 send_timeout;
        } _s;
    };
};

class Hook {
  public:
    Hook() : tb(14, 17), hook_sleep(true) { __builtin_trap() /* STUB: not implemented */; }
    ~Hook() = default;

    HookCtx* get_hook_ctx(int s) { __builtin_trap() /* STUB: not implemented */; }

    co::table<HookCtx> tb;
    bool hook_sleep;
};

} // co

static co::Hook* g_hook;

std::once_flag g_hents_flag;
static co::vector<hostent>* g_hents;

// hostent for the current scheduler
inline hostent* hent() { __builtin_trap() /* STUB: not implemented */; }

std::once_flag g_smtxs_flag;
static co::vector<co::mutex>* g_smtxs;

// mutex for the current scheduler
inline co::mutex& smtx() { __builtin_trap() /* STUB: not implemented */; }

std::once_flag g_gmtx_flag;
static co::mutex* g_gmtx;

// global mutex
inline co::mutex& gmtx() { __builtin_trap() /* STUB: not implemented */; }

extern "C" {

_CO_DEF_SYS_API(socket);
_CO_DEF_SYS_API(socketpair);
_CO_DEF_SYS_API(pipe);
_CO_DEF_SYS_API(pipe2);
_CO_DEF_SYS_API(fcntl);
_CO_DEF_SYS_API(ioctl);
_CO_DEF_SYS_API(dup);
_CO_DEF_SYS_API(dup2);
_CO_DEF_SYS_API(dup3);
_CO_DEF_SYS_API(setsockopt);
_CO_DEF_SYS_API(close);
_CO_DEF_SYS_API(shutdown);
_CO_DEF_SYS_API(connect);
_CO_DEF_SYS_API(accept);
_CO_DEF_SYS_API(read);
_CO_DEF_SYS_API(readv);
_CO_DEF_SYS_API(recv);
_CO_DEF_SYS_API(recvfrom);
_CO_DEF_SYS_API(recvmsg);
_CO_DEF_SYS_API(write);
_CO_DEF_SYS_API(writev);
_CO_DEF_SYS_API(send);
_CO_DEF_SYS_API(sendto);
_CO_DEF_SYS_API(sendmsg);
_CO_DEF_SYS_API(poll);
_CO_DEF_SYS_API(select);
_CO_DEF_SYS_API(sleep);
_CO_DEF_SYS_API(usleep);
_CO_DEF_SYS_API(nanosleep);
_CO_DEF_SYS_API(gethostbyname);
_CO_DEF_SYS_API(gethostbyaddr);

#ifdef __linux__
_CO_DEF_SYS_API(epoll_wait);
_CO_DEF_SYS_API(accept4);
_CO_DEF_SYS_API(gethostbyname2);
_CO_DEF_SYS_API(gethostbyname_r);
_CO_DEF_SYS_API(gethostbyname2_r);
_CO_DEF_SYS_API(gethostbyaddr_r);
#else
_CO_DEF_SYS_API(kevent);
#endif

#ifdef __APPLE__
#define _hook(f) hook_##f
#define _hook_api(f)
#define hook_api(f) \
    if (!__sys_api(f)) { \
        void* origin = 0;   \
        rebind_symbols((rebinding[1]){{#f, (void*)::_hook(f), (void**)&origin}}, 1); \
        atomic_store(&__sys_api(f), origin, mo_relaxed); \
    }
#else
#define _hook(f) f
#define _hook_api(f) \
    if (!__sys_api(f)) atomic_store(&__sys_api(f), dlsym(RTLD_NEXT, #f), mo_relaxed)
#define hook_api(f) _hook_api(f)
#endif

#define do_hook(f, ev, ms) \
    do { \
        r = f; \
        if (r != -1) goto end; \
        if (errno == EWOULDBLOCK || errno == EAGAIN) { \
            if (!ev.wait(ms)) goto end; \
        } else if (errno != EINTR) { \
            goto end; \
        } \
    } while (true)

inline void set_non_blocking(int fd, int x) { __builtin_trap() /* STUB: not implemented */; }

int _hook(socket)(int domain, int type, int protocol) { __builtin_trap() /* STUB: not implemented */; }

int _hook(socketpair)(int domain, int type, int protocol, int sv[2]) { __builtin_trap() /* STUB: not implemented */; }

int _hook(pipe)(int fds[2]) { __builtin_trap() /* STUB: not implemented */; }

int _hook(pipe2)(int fds[2], int flags) { __builtin_trap() /* STUB: not implemented */; }

#ifndef F_DUPFD_CLOEXEC
#define F_DUPFD_CLOEXEC F_DUPFD 
#endif

int _hook(fcntl)(int fd, int cmd, ... /* arg */) { __builtin_trap() /* STUB: not implemented */; }

// A dirty hack to get the variadic arguments of ioctl.
//   - As we do not know how many args does ioctl have, we use 8 pointers, 
//     which should be enough, to cover all the variadic args.
// TODO: better solution?
#define VARG_8_GET(args) \
    intptr_t a1,a2,a3,a4,a5,a6,a7,a8; { \
        a1=va_arg(args,intptr_t); a2=va_arg(args,intptr_t); \
        a3=va_arg(args,intptr_t); a4=va_arg(args,intptr_t); \
        a5=va_arg(args,intptr_t); a6=va_arg(args,intptr_t); \
        a7=va_arg(args,intptr_t); a8=va_arg(args,intptr_t); \
    }

#define VARG_8_PARAMS a1,a2,a3,a4,a5,a6,a7,a8

int _hook(ioctl)(int fd, co::ioctl_param<ioctl_fp_t>::type request, ...) { __builtin_trap() /* STUB: not implemented */; }

int _hook(dup)(int oldfd) { __builtin_trap() /* STUB: not implemented */; }

// if oldfd == newfd, dup2 does nothing and returns newfd
int _hook(dup2)(int oldfd, int newfd) { __builtin_trap() /* STUB: not implemented */; }

// if oldfd == newfd, dup3 failes with EINVAL
int _hook(dup3)(int oldfd, int newfd, int flags) { __builtin_trap() /* STUB: not implemented */; }

int _hook(setsockopt)(int fd, int level, int optname, const void* optval, socklen_t optlen) { __builtin_trap() /* STUB: not implemented */; }

int _hook(close)(int fd) { __builtin_trap() /* STUB: not implemented */; }

int _hook(shutdown)(int fd, int how) { __builtin_trap() /* STUB: not implemented */; }

/*
 * From man-pages socket(7):  (man 7 socket)
 * SO_RCVTIMEO and SO_SNDTIMEO
 *     Specify the receiving or sending timeouts until reporting an error. The
 *     argument is a struct timeval. If an input or output function blocks for
 *     this period of time, and data has been sent or received, the return value
 *     of that function will be the amount of data transferred; if no data has
 *     been transferred and the timeout has been reached, then -1 is returned
 *     with errno set to EAGAIN or EWOULDBLOCK, or EINPROGRESS (for connect(2))
 *     just as if the socket was specified to be nonblocking.
 */
int _hook(connect)(int fd, const struct sockaddr* addr, socklen_t addrlen) { __builtin_trap() /* STUB: not implemented */; }

int _hook(accept)(int fd, struct sockaddr* addr, socklen_t* addrlen) { __builtin_trap() /* STUB: not implemented */; }

ssize_t _hook(read)(int fd, void* buf, size_t count) { __builtin_trap() /* STUB: not implemented */; }

ssize_t _hook(readv)(int fd, const struct iovec* iov, int iovcnt) { __builtin_trap() /* STUB: not implemented */; }

ssize_t _hook(recv)(int fd, void* buf, size_t len, int flags) { __builtin_trap() /* STUB: not implemented */; }

ssize_t _hook(recvfrom)(int fd, void* buf, size_t len, int flags, struct sockaddr* addr, socklen_t* addrlen) { __builtin_trap() /* STUB: not implemented */; }

ssize_t _hook(recvmsg)(int fd, struct msghdr* msg, int flags) { __builtin_trap() /* STUB: not implemented */; }

ssize_t _hook(write)(int fd, const void* buf, size_t count) { __builtin_trap() /* STUB: not implemented */; }

ssize_t _hook(writev)(int fd, const struct iovec* iov, int iovcnt) { __builtin_trap() /* STUB: not implemented */; }

ssize_t _hook(send)(int fd, const void* buf, size_t len, int flags) { __builtin_trap() /* STUB: not implemented */; }

ssize_t _hook(sendto)(int fd, const void* buf, size_t len, int flags, const struct sockaddr* addr, socklen_t addrlen) { __builtin_trap() /* STUB: not implemented */; }

ssize_t _hook(sendmsg)(int fd, const struct msghdr* msg, int flags) { __builtin_trap() /* STUB: not implemented */; }

int _hook(poll)(struct pollfd* fds, nfds_t nfds, int ms) { __builtin_trap() /* STUB: not implemented */; }

int _hook(select)(int nfds, fd_set* rs, fd_set* ws, fd_set* es, struct timeval* tv) { __builtin_trap() /* STUB: not implemented */; }

unsigned int _hook(sleep)(unsigned int n) { __builtin_trap() /* STUB: not implemented */; }

int _hook(usleep)(useconds_t us) { __builtin_trap() /* STUB: not implemented */; }

int _hook(nanosleep)(const struct timespec* req, struct timespec* rem) { __builtin_trap() /* STUB: not implemented */; }

#ifdef __linux__
int _hook(epoll_wait)(int epfd, struct epoll_event* events, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

#ifdef SOCK_NONBLOCK
int _hook(accept4)(int fd, struct sockaddr* addr, socklen_t* addrlen, int flags) { __builtin_trap() /* STUB: not implemented */; }
#endif

int _hook(gethostbyname_r)(
    const char* name,
    struct hostent* ret, char* buf, size_t len,
    struct hostent** res, int* err)
{ __builtin_trap() /* STUB: not implemented */; }

int _hook(gethostbyname2_r)(
    const char* name, int af,
    struct hostent* ret, char* buf, size_t len,
    struct hostent** res, int* err)
{ __builtin_trap() /* STUB: not implemented */; }

int _hook(gethostbyaddr_r)(
    const void* addr, socklen_t addrlen, int type,
    struct hostent* ret, char* buf, size_t len,
    struct hostent** res, int* err)
{ __builtin_trap() /* STUB: not implemented */; }

#ifdef NETDB_INTERNAL
struct hostent* _hook(gethostbyname2)(const char* name, int af) { __builtin_trap() /* STUB: not implemented */; }
#endif

#else
int _hook(kevent)(int kq, const struct kevent* c, int nc, struct kevent* e, int ne, const struct timespec* ts) { __builtin_trap() /* STUB: not implemented */; }
#endif

struct hostent* _hook(gethostbyname)(const char* name) { __builtin_trap() /* STUB: not implemented */; }

struct hostent* _hook(gethostbyaddr)(const void* addr, socklen_t len, int type) { __builtin_trap() /* STUB: not implemented */; }

} // "C"

namespace co {

// DO NOT call _init_hook() from outside on Linux.
static bool _init_hook() { __builtin_trap() /* STUB: not implemented */; }

static bool _dummy = _init_hook();

void init_hook() { __builtin_trap() /* STUB: not implemented */; }

void hook_sleep(bool x) { __builtin_trap() /* STUB: not implemented */; }

} // co

static int g_nifty_counter;
HookInitializer::HookInitializer() { __builtin_trap() /* STUB: not implemented */; }

HookInitializer::~HookInitializer() { __builtin_trap() /* STUB: not implemented */; }

#undef do_hook
#undef _hook
#undef _hook_api
#undef hook_api
#undef HOOKLOG

#endif
#endif
