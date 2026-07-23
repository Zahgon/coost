#ifdef _WIN32
#include "hook.h"

#ifdef _CO_DISABLE_HOOK
namespace co {
void init_hook() { __builtin_trap() /* STUB: not implemented */; }
void hook_sleep(bool) { __builtin_trap() /* STUB: not implemented */; }
} // co

#else
#include "sched.h"
#include "co/co.h"
#include "co/defer.h"
#include "co/flag.h"
#include "co/log.h"
#include "co/table.h"
#include "detours/detours.h"
#include <Mswsock.h>

DEF_bool(co_hook_log, false, ">>#1 enable log for hook if true");

#define HOOKLOG DLOG_IF(FLG_co_hook_log)

namespace co {
extern bool can_skip_iocp_on_success;

class HookCtx {
  public:
    HookCtx() : _v(0) { __builtin_trap() /* STUB: not implemented */; }
    HookCtx(const HookCtx& s) { __builtin_trap() /* STUB: not implemented */; }
    ~HookCtx() = default;

    // set blocking or non-blocking mode for the socket.
    void set_non_blocking(int v) { __builtin_trap() /* STUB: not implemented */; }

    bool is_non_blocking() const { __builtin_trap() /* STUB: not implemented */; }
    bool is_blocking() const { __builtin_trap() /* STUB: not implemented */; }

    void set_non_overlapped() { __builtin_trap() /* STUB: not implemented */; }
    bool is_non_overlapped() const { __builtin_trap() /* STUB: not implemented */; }
    bool is_overlapped() const { __builtin_trap() /* STUB: not implemented */; }

    // for blocking and non-overlapped sockets, we modify them to non-blocking, 
    // and set nb_mark to 1.
    void set_nb_mark() { __builtin_trap() /* STUB: not implemented */; }
    bool has_nb_mark() const { __builtin_trap() /* STUB: not implemented */; }

    // if the timeout is greater than 65535 ms, we truncate it to 65535.
    void set_send_timeout(uint32 ms) { __builtin_trap() /* STUB: not implemented */; }
    void set_recv_timeout(uint32 ms) { __builtin_trap() /* STUB: not implemented */; }

    int send_timeout() const { __builtin_trap() /* STUB: not implemented */; }
    int recv_timeout() const { __builtin_trap() /* STUB: not implemented */; }

    void clear() { __builtin_trap() /* STUB: not implemented */; }

    static const uint8 f_shut_read = 1;
    static const uint8 f_shut_write = 2;
    static const uint8 f_skip_iocp = 4;
    static const uint8 f_non_sock_stream = 8;

    void set_shut_read() { __builtin_trap() /* STUB: not implemented */; }

    void set_shut_write() { __builtin_trap() /* STUB: not implemented */; }

    void set_skip_iocp()         { __builtin_trap() /* STUB: not implemented */; }
    bool has_skip_iocp() const   { __builtin_trap() /* STUB: not implemented */; }
    void set_non_sock_stream()   { __builtin_trap() /* STUB: not implemented */; }
    bool is_sock_stream() const  { __builtin_trap() /* STUB: not implemented */; }

  private:
    union {
        uint64 _v;
        struct {
            uint8  nb;      // non-blocking
            uint8  no;      // non-overlapped
            uint8  nb_mark; // non-blocking mark
            uint8  flags;
            uint16 recv_timeout;
            uint16 send_timeout;
        } _s;
    };
};

class Hook {
  public:
    // _tb(14, 17) can hold 2^31=2G sockets
    Hook() : tb(14, 17), hook_sleep(true) { __builtin_trap() /* STUB: not implemented */; }
    ~Hook() = default;

    HookCtx* get_hook_ctx(sock_t s) { __builtin_trap() /* STUB: not implemented */; }

    co::table<HookCtx> tb;
    bool hook_sleep;
};

} // co

static co::Hook* g_hook;

extern "C" {

_CO_DEF_SYS_API(Sleep);
_CO_DEF_SYS_API(socket);
_CO_DEF_SYS_API(WSASocketA);
_CO_DEF_SYS_API(WSASocketW);
_CO_DEF_SYS_API(closesocket);
_CO_DEF_SYS_API(shutdown);
_CO_DEF_SYS_API(setsockopt);
_CO_DEF_SYS_API(ioctlsocket);
_CO_DEF_SYS_API(WSAIoctl);
_CO_DEF_SYS_API(WSAAsyncSelect);
_CO_DEF_SYS_API(WSAEventSelect);
_CO_DEF_SYS_API(accept);
_CO_DEF_SYS_API(WSAAccept);
_CO_DEF_SYS_API(connect);
_CO_DEF_SYS_API(WSAConnect);
_CO_DEF_SYS_API(recv);
_CO_DEF_SYS_API(WSARecv);
_CO_DEF_SYS_API(recvfrom);
_CO_DEF_SYS_API(WSARecvFrom);
_CO_DEF_SYS_API(send);
_CO_DEF_SYS_API(WSASend);
_CO_DEF_SYS_API(sendto);
_CO_DEF_SYS_API(WSASendTo);
_CO_DEF_SYS_API(select);
_CO_DEF_SYS_API(WSAPoll);
_CO_DEF_SYS_API(WSAWaitForMultipleEvents);
_CO_DEF_SYS_API(GetQueuedCompletionStatus);
_CO_DEF_SYS_API(GetQueuedCompletionStatusEx);

WSARecvMsg_fp_t __sys_api(WSARecvMsg);
WSASendMsg_fp_t __sys_api(WSASendMsg);


inline void set_non_blocking(SOCKET s, u_long m) { __builtin_trap() /* STUB: not implemented */; }

inline void set_skip_iocp(sock_t s, co::HookCtx* ctx) { __builtin_trap() /* STUB: not implemented */; }

void WINAPI hook_Sleep(
    DWORD a0
) { __builtin_trap() /* STUB: not implemented */; }

SOCKET WINAPI hook_socket(
    int a0,
    int a1,
    int a2
) { __builtin_trap() /* STUB: not implemented */; }

SOCKET WINAPI hook_WSASocketA(
    int                 a0,
    int                 a1,
    int                 a2,
    LPWSAPROTOCOL_INFOA a3,
    GROUP               a4,
    DWORD               a5
) { __builtin_trap() /* STUB: not implemented */; }

SOCKET WINAPI hook_WSASocketW(
    int                 a0,
    int                 a1,
    int                 a2,
    LPWSAPROTOCOL_INFOW a3,
    GROUP               a4,
    DWORD               a5
) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_closesocket(
    SOCKET s
) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_shutdown(
    SOCKET a0,
    int a1
) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_setsockopt(
    SOCKET      a0,
    int         a1,
    int         a2,
    const char* a3,
    int         a4
) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_ioctlsocket(
    SOCKET  a0,
    long    a1,
    u_long* a2 
) { __builtin_trap() /* STUB: not implemented */; }

const int T = 16;

int WINAPI hook_WSAIoctl(
    SOCKET                             a0,
    DWORD                              a1,
    LPVOID                             a2,
    DWORD                              a3,
    LPVOID                             a4,
    DWORD                              a5,
    LPDWORD                            a6,
    LPWSAOVERLAPPED                    a7,
    LPWSAOVERLAPPED_COMPLETION_ROUTINE a8
) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_WSAAsyncSelect(
    SOCKET a0,
    HWND   a1,
    u_int  a2,
    long   a3
) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_WSAEventSelect(
    SOCKET   a0,
    WSAEVENT a1,
    long     a2
) { __builtin_trap() /* STUB: not implemented */; }

SOCKET WINAPI hook_accept(
    SOCKET a0,
    sockaddr* a1,
    int* a2
) { __builtin_trap() /* STUB: not implemented */; }

SOCKET WINAPI hook_WSAAccept(
    SOCKET a0,
    sockaddr* a1,
    LPINT a2,
    LPCONDITIONPROC a3,
    DWORD_PTR a4
) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_connect(
    SOCKET a0,
    CONST sockaddr* a1,
    int a2
) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_WSAConnect(
    SOCKET a0,
    sockaddr* a1,
    int a2,
    LPWSABUF a3,
    LPWSABUF a4,
    LPQOS a5,
    LPQOS a6
) { __builtin_trap() /* STUB: not implemented */; }

// hook IO operations on blocking and non-overlapped sockets.
// _ctx:   hook context
//   _s:   socket
//   _t:   timeout
//  _ms:   max check timeval
//  _op:   IO operation
#define do_hard_hook(_ctx, _s, _t, _ms, _op) \
do { \
    if (!_ctx->has_nb_mark()) { set_non_blocking(_s, 1); _ctx->set_nb_mark(); } \
    uint32 t = _t, x = 1; \
    while (true) { \
        r = _op; \
        if (r >= 0 || WSAGetLastError() != WSAEWOULDBLOCK) goto end; \
        if (t == 0) { WSASetLastError(WSAETIMEDOUT); goto end; } \
        sched->sleep(t > x ? x : t); \
        if (t != (uint32)-1) t = (t > x ? t - x : 0); \
        if (x < _ms) x <<= 1; \
    } \
} while (0)

// As we use a shared stack for coroutines in the same thread, we MUST NOT pass 
// a buffer on the stack to IOCP.
static LPWSABUF check_wsabufs(LPWSABUF p, DWORD n, int do_memcpy) { __builtin_trap() /* STUB: not implemented */; }

static void clean_wsabufs(LPWSABUF x, LPWSABUF p, DWORD n, int do_memcpy) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_recv(
    SOCKET a0,
    char* a1,
    int a2,
    int a3
) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_WSARecv(
    SOCKET a0,
    LPWSABUF a1,
    DWORD a2,
    LPDWORD a3,
    LPDWORD a4,
    LPWSAOVERLAPPED a5,
    LPWSAOVERLAPPED_COMPLETION_ROUTINE a6
) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_recvfrom(
    SOCKET a0,
    char* a1,
    int a2,
    int a3,
    sockaddr* a4,
    int* a5
) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_WSARecvFrom(
    SOCKET a0,
    LPWSABUF a1,
    DWORD a2,
    LPDWORD a3,
    LPDWORD a4,
    sockaddr* a5,
    LPINT a6,
    LPWSAOVERLAPPED a7,
    LPWSAOVERLAPPED_COMPLETION_ROUTINE a8
) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_send(
    SOCKET a0,
    CONST char* a1,
    int a2,
    int a3
) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_WSASend(
    SOCKET a0,
    LPWSABUF a1,
    DWORD a2,
    LPDWORD a3,
    DWORD a4,
    LPWSAOVERLAPPED a5,
    LPWSAOVERLAPPED_COMPLETION_ROUTINE a6
) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_sendto(
    SOCKET a0,
    CONST char* a1,
    int a2,
    int a3,
    CONST sockaddr* a4,
    int a5
) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_WSASendTo(
    SOCKET a0,
    LPWSABUF a1,
    DWORD a2,
    LPDWORD a3,
    DWORD a4,
    CONST sockaddr* a5,
    int a6,
    LPWSAOVERLAPPED a7,
    LPWSAOVERLAPPED_COMPLETION_ROUTINE a8
) { __builtin_trap() /* STUB: not implemented */; }

// c: 'r' for recv, 's' for send
static LPWSAMSG check_wsamsg(LPWSAMSG p, char c, int do_memcpy) { __builtin_trap() /* STUB: not implemented */; }

static void clean_wsamsg(LPWSAMSG x, LPWSAMSG p, int do_memcpy) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_WSARecvMsg(
    SOCKET                             a0,
    LPWSAMSG                           a1,
    LPDWORD                            a2,
    LPWSAOVERLAPPED                    a3,
    LPWSAOVERLAPPED_COMPLETION_ROUTINE a4
) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_WSASendMsg(
    SOCKET                             a0,
    LPWSAMSG                           a1,
    DWORD                              a2,
    LPDWORD                            a3,
    LPWSAOVERLAPPED                    a4,
    LPWSAOVERLAPPED_COMPLETION_ROUTINE a5
) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_select(
    int a0,
    fd_set* a1,
    fd_set* a2,
    fd_set* a3,
    const timeval* a4
) { __builtin_trap() /* STUB: not implemented */; }

int WINAPI hook_WSAPoll(
    LPWSAPOLLFD a0,
    ULONG a1,
    INT a2
) { __builtin_trap() /* STUB: not implemented */; }

DWORD WINAPI hook_WSAWaitForMultipleEvents(
    DWORD a0,
    CONST HANDLE* a1,
    BOOL a2,
    DWORD a3,
    BOOL a4
) { __builtin_trap() /* STUB: not implemented */; }

BOOL WINAPI hook_GetQueuedCompletionStatus(
    HANDLE        a0,
    LPDWORD       a1,
    PULONG_PTR    a2,
    LPOVERLAPPED* a3,
    DWORD         a4
) { __builtin_trap() /* STUB: not implemented */; }

BOOL WINAPI hook_GetQueuedCompletionStatusEx(
    HANDLE             a0,
    LPOVERLAPPED_ENTRY a1,
    ULONG              a2,
    PULONG             a3,
    DWORD              a4,
    BOOL               a5
) { __builtin_trap() /* STUB: not implemented */; }

WSARecvMsg_fp_t get_WSARecvMsg_fp() { __builtin_trap() /* STUB: not implemented */; }

WSASendMsg_fp_t get_WSASendMsg_fp() { __builtin_trap() /* STUB: not implemented */; }

} // extern "C"

namespace co {

inline void detour_attach(PVOID* ppbReal, PVOID pbMine, PCHAR psz) { __builtin_trap() /* STUB: not implemented */; }

inline void detour_detach(PVOID* ppbReal, PVOID pbMine, PCHAR psz) { __builtin_trap() /* STUB: not implemented */; }

#define attach_hook(x)  detour_attach(&(PVOID&)__sys_api(x), (PVOID)hook_##x, #x)
#define detach_hook(x)  detour_detach(&(PVOID&)__sys_api(x), (PVOID)hook_##x, #x)

// it will be called at initialization of coroutine schedulers
void init_hook() { __builtin_trap() /* STUB: not implemented */; }

#if 0
void cleanup_hook() { __builtin_trap() /* STUB: not implemented */; }
#endif

void hook_sleep(bool x) { __builtin_trap() /* STUB: not implemented */; }

} // co

static int g_nifty_counter;
HookInitializer::HookInitializer() { __builtin_trap() /* STUB: not implemented */; }

HookInitializer::~HookInitializer() { __builtin_trap() /* STUB: not implemented */; }

#undef attach_hook
#undef detach_hook
#undef do_hard_hook
#undef HOOKLOG

#endif // _CO_DISABLE_HOOK
#endif // #ifdef _WIN32
