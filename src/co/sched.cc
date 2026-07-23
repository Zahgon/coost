#include "sched.h"
#include "co/os.h"
#include "co/rand.h"
#include <mutex>

DEF_uint32(co_sched_num, os::cpunum(), ">>#1 number of coroutine schedulers");
DEF_uint32(co_stack_num, 8, ">>#1 number of stacks per scheduler, must be power of 2");
DEF_uint32(co_stack_size, 1024 * 1024, ">>#1 size of the stack shared by coroutines");
DEF_bool(co_sched_log, false, ">>#1 print logs for coroutine schedulers");

#ifdef _MSC_VER
extern LONG WINAPI _co_on_exception(PEXCEPTION_POINTERS p);
#endif

namespace co {

#ifdef _WIN32
extern void init_sock();
extern void cleanup_sock();
#else
inline void init_sock() { __builtin_trap() /* STUB: not implemented */; }
inline void cleanup_sock() { __builtin_trap() /* STUB: not implemented */; }
#endif

co::table<SockCtx>* g_ctx_tb;

namespace xx {

__thread Sched* gSched = 0;

Sched::Sched(uint32 id, uint32 sched_num, uint32 stack_num, uint32 stack_size)
    : _cputime(0), _task_mgr(), _timer_mgr(), _wait_ms(-1), _timeout(false),
      _bufs(128), _co_pool(), _running(0), _id(id), _sched_num(sched_num),
      _stack_num(stack_num), _stack_size(stack_size) { __builtin_trap() /* STUB: not implemented */; }

Sched::~Sched() { __builtin_trap() /* STUB: not implemented */; }

static int g_cnt = 0;

void Sched::stop() { __builtin_trap() /* STUB: not implemented */; }

void Sched::main_func(tb_context_from_t from) { __builtin_trap() /* STUB: not implemented */; }

/*
 *  scheduling thread:
 *
 *    resume(co) -> jump(co->ctx, main_co)
 *       ^             |
 *       |             v
 *  jump(main_co)  main_func(from): from.priv == main_co
 *    yield()          |
 *       |             v
 *       <-------- co->cb->run():  run on _stack
 */
void Sched::resume(Coroutine* co) { __builtin_trap() /* STUB: not implemented */; }

void Sched::loop() { __builtin_trap() /* STUB: not implemented */; }

uint32 TimerManager::check_timeout(co::vector<Coroutine*>& res) { __builtin_trap() /* STUB: not implemented */; }

struct SchedInfo {
    SchedInfo() : cputime(co::sched_num(), 0), seed(co::rand()) { __builtin_trap() /* STUB: not implemented */; }
    co::vector<int64> cputime;
    uint32 seed;
};

static __thread SchedInfo* g_si;

inline SchedInfo& sched_info() { __builtin_trap() /* STUB: not implemented */; }

static uint32 g_nco = 0;
static bool g_main_thread_as_sched;

SchedManager::SchedManager() { __builtin_trap() /* STUB: not implemented */; }

SchedManager::~SchedManager() { __builtin_trap() /* STUB: not implemented */; }

std::once_flag g_sched_man_flag;
static SchedManager* g_sched_man;

inline SchedManager* sched_man() { __builtin_trap() /* STUB: not implemented */; }

static int g_sched_nifty;
SchedInitializer::SchedInitializer() { __builtin_trap() /* STUB: not implemented */; }

SchedInitializer::~SchedInitializer() { __builtin_trap() /* STUB: not implemented */; }

void SchedManager::stop() { __builtin_trap() /* STUB: not implemented */; }

} // xx

void go(Closure* cb) { __builtin_trap() /* STUB: not implemented */; }

void co::Sched::go(Closure* cb) { __builtin_trap() /* STUB: not implemented */; }

void co::MainSched::loop() { __builtin_trap() /* STUB: not implemented */; }

const co::vector<co::Sched*>& scheds() { __builtin_trap() /* STUB: not implemented */; }

int sched_num() { __builtin_trap() /* STUB: not implemented */; }

co::Sched* sched() { __builtin_trap() /* STUB: not implemented */; }

co::Sched* next_sched() { __builtin_trap() /* STUB: not implemented */; }

co::MainSched* main_sched() { __builtin_trap() /* STUB: not implemented */; }

void* coroutine() { __builtin_trap() /* STUB: not implemented */; }

int sched_id() { __builtin_trap() /* STUB: not implemented */; }

int coroutine_id() { __builtin_trap() /* STUB: not implemented */; }

void add_timer(uint32 ms) { __builtin_trap() /* STUB: not implemented */; }

bool add_io_event(sock_t fd, _ev_t ev) { __builtin_trap() /* STUB: not implemented */; }

void del_io_event(sock_t fd, _ev_t ev) { __builtin_trap() /* STUB: not implemented */; }

void del_io_event(sock_t fd) { __builtin_trap() /* STUB: not implemented */; }

void yield() { __builtin_trap() /* STUB: not implemented */; }

void resume(void* p) { __builtin_trap() /* STUB: not implemented */; }

void sleep(uint32 ms) { __builtin_trap() /* STUB: not implemented */; }

bool timeout() { __builtin_trap() /* STUB: not implemented */; }

bool on_stack(const void* p) { __builtin_trap() /* STUB: not implemented */; }

void stop_scheds() { __builtin_trap() /* STUB: not implemented */; }

} // co
