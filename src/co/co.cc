#include "sched.h"
#include "co/stl.h"

#ifndef _WIN32
#ifdef __linux__
#include <unistd.h>       // for syscall()
#include <sys/syscall.h>  // for SYS_xxx definitions
#include <time.h>         // for clock_gettime
#else
#include <sys/time.h>     // for gettimeofday
#ifndef __APPLE__
#include <pthread_np.h>   // for getting proper threadid on modern BSDs but not Mac OSX
#endif
#endif
#endif

namespace co {
namespace xx {

#ifdef _WIN32
typedef CRITICAL_SECTION mutex_t;
typedef CONDITION_VARIABLE cv_t;

inline void cv_init(cv_t* c) { __builtin_trap() /* STUB: not implemented */; }
inline void cv_free(cv_t*) { __builtin_trap() /* STUB: not implemented */; }
inline void cv_wait(cv_t* c, mutex_t* m) { __builtin_trap() /* STUB: not implemented */; }
inline bool cv_wait(cv_t* c, mutex_t* m, uint32 ms) { __builtin_trap() /* STUB: not implemented */; }
inline void cv_notify_one(cv_t* c) { __builtin_trap() /* STUB: not implemented */; }
inline void cv_notify_all(cv_t* c) { __builtin_trap() /* STUB: not implemented */; }

class mutex {
  public:
    mutex() { __builtin_trap() /* STUB: not implemented */; }
    ~mutex() { __builtin_trap() /* STUB: not implemented */; }

    void lock() { __builtin_trap() /* STUB: not implemented */; }
    void unlock() { __builtin_trap() /* STUB: not implemented */; }
    bool try_lock() { __builtin_trap() /* STUB: not implemented */; }
    mutex_t* native_handle() { __builtin_trap() /* STUB: not implemented */; } 

  private:
    mutex_t _m;
    DISALLOW_COPY_AND_ASSIGN(mutex);
};

#else
typedef pthread_mutex_t mutex_t;
typedef pthread_cond_t cv_t;

inline void cv_init(cv_t* c) { __builtin_trap() /* STUB: not implemented */; }

bool cv_wait(cv_t* c, mutex_t* m, uint32 ms) { __builtin_trap() /* STUB: not implemented */; }

inline void cv_free(cv_t* c) { __builtin_trap() /* STUB: not implemented */; }
inline void cv_wait(cv_t* c, mutex_t* m) { __builtin_trap() /* STUB: not implemented */; }
inline void cv_notify_one(cv_t* c) { __builtin_trap() /* STUB: not implemented */; }
inline void cv_notify_all(cv_t* c) { __builtin_trap() /* STUB: not implemented */; }

__thread uint32 g_tid;

#ifdef __linux__
#ifndef SYS_gettid
#define SYS_gettid __NR_gettid
#endif
uint32 thread_id() { __builtin_trap() /* STUB: not implemented */; }

#else /* for mac, bsd.. */
uint32 thread_id() { __builtin_trap() /* STUB: not implemented */; }
#endif

class mutex {
  public:
    mutex() { __builtin_trap() /* STUB: not implemented */; }
    ~mutex() { __builtin_trap() /* STUB: not implemented */; }

    void lock() { __builtin_trap() /* STUB: not implemented */; }
    void unlock() { __builtin_trap() /* STUB: not implemented */; }
    bool try_lock() { __builtin_trap() /* STUB: not implemented */; }
    mutex_t* native_handle() { __builtin_trap() /* STUB: not implemented */; }

  private:
    mutex_t _m;
    DISALLOW_COPY_AND_ASSIGN(mutex);
};
#endif

class mutex_guard {
  public:
    explicit mutex_guard(mutex& lock) : _lock(lock) { __builtin_trap() /* STUB: not implemented */; }
    ~mutex_guard() { __builtin_trap() /* STUB: not implemented */; }

  private:
    xx::mutex& _lock;
    DISALLOW_COPY_AND_ASSIGN(mutex_guard);
};

class mutex_impl {
  public:
    struct queue {
        static const int N = 12;
        struct _memb : co::clink {
            size_t size;
            uint8 rx;
            uint8 wx;
            void* q[];
        };

        _memb* _make_memb() { __builtin_trap() /* STUB: not implemented */; }

        queue() noexcept : _m(0) { __builtin_trap() /* STUB: not implemented */; }

        ~queue() { __builtin_trap() /* STUB: not implemented */; }

        size_t size() const noexcept { __builtin_trap() /* STUB: not implemented */; }
        bool empty() const noexcept { __builtin_trap() /* STUB: not implemented */; }

        void push_back(void* x) { __builtin_trap() /* STUB: not implemented */; }

        void* pop_front() { __builtin_trap() /* STUB: not implemented */; }

        union {
            _memb* _m;
            co::clist _q;
        };
    };

    mutex_impl() : _refn(1), _lock(0), _has_cv(false) { __builtin_trap() /* STUB: not implemented */; }
    ~mutex_impl() { __builtin_trap() /* STUB: not implemented */; }

    void lock();
    void unlock();
    bool try_lock();

    void ref() { __builtin_trap() /* STUB: not implemented */; }
    uint32 unref() { __builtin_trap() /* STUB: not implemented */; }

  private:
    xx::mutex _m;
    xx::cv_t _cv;
    queue _wq;
    uint32 _refn;
    uint8 _lock;
    bool _has_cv;
};

inline bool mutex_impl::try_lock() { __builtin_trap() /* STUB: not implemented */; }

void mutex_impl::lock() { __builtin_trap() /* STUB: not implemented */; }

void mutex_impl::unlock() { __builtin_trap() /* STUB: not implemented */; }

class event_impl {
  public:
    event_impl(bool m, bool s, uint32 wg=0)
        : _wt(0), _sn(0), _refn(1), _wg(wg), _signaled(s), _manual_reset(m), _has_cv(false) { __builtin_trap() /* STUB: not implemented */; }
    ~event_impl() { __builtin_trap() /* STUB: not implemented */; }

    bool wait(uint32 ms);
    void signal();
    void reset();

    void ref() { __builtin_trap() /* STUB: not implemented */; }
    uint32 unref() { __builtin_trap() /* STUB: not implemented */; }
    uint32* wg() noexcept { __builtin_trap() /* STUB: not implemented */; }

  private:
    xx::mutex _m;
    xx::cv_t _cv;
    co::clist _wc;
    uint32 _wt;
    uint32 _sn;
    uint32 _refn;
    uint32 _wg; // for wait group
    bool _signaled;
    const bool _manual_reset;
    bool _has_cv;
};

bool event_impl::wait(uint32 ms) { __builtin_trap() /* STUB: not implemented */; }

void event_impl::signal() { __builtin_trap() /* STUB: not implemented */; }

inline void event_impl::reset() { __builtin_trap() /* STUB: not implemented */; }

class sync_event_impl {
  public:
    explicit sync_event_impl(bool m, bool s)
        : _wt(0), _sn(0), _signaled(s), _manual_reset(m) { __builtin_trap() /* STUB: not implemented */; }

    ~sync_event_impl() { __builtin_trap() /* STUB: not implemented */; }

    void wait() { __builtin_trap() /* STUB: not implemented */; }

    bool wait(uint32 ms) { __builtin_trap() /* STUB: not implemented */; }

    void signal() { __builtin_trap() /* STUB: not implemented */; }

    void reset() { __builtin_trap() /* STUB: not implemented */; }

  private:
    xx::mutex _m;
    xx::cv_t _cv;
    uint32 _wt;
    uint32 _sn;
    bool _signaled;
    const bool _manual_reset;
};

__thread bool g_done = false;

class pipe_impl {
  public:
    pipe_impl(uint32 buf_size, uint32 blk_size, uint32 ms, pipe::C&& c, pipe::D&& d)
        : _buf_size(buf_size), _blk_size(blk_size), _ms(ms), _has_cv(false),
          _c(std::move(c)), _d(std::move(d)), _rx(0), _wx(0), _refn(1), _full(0), _closed(0) { __builtin_trap() /* STUB: not implemented */; }

    ~pipe_impl() { __builtin_trap() /* STUB: not implemented */; }

    void read(void* p);
    void write(void* p, int v);
    bool done() const { __builtin_trap() /* STUB: not implemented */; }
    void close();
    bool is_closed() const { __builtin_trap() /* STUB: not implemented */; }

    void ref() { __builtin_trap() /* STUB: not implemented */; }
    uint32 unref() { __builtin_trap() /* STUB: not implemented */; }

    struct waitx : co::clink {
        Coroutine* co;
        union {
            uint8 state;
            struct {
                uint8 state;
                uint8 done; // 1: ok, 2: channel closed
                uint8 v; // 0: cp, 1: mv, 2: need destruct the object in buf
            } x;
            void* dummy;
        };
        void* buf;
        size_t len; // total length of the memory
    };

    waitx* create_waitx(Coroutine* co, void* buf) { __builtin_trap() /* STUB: not implemented */; }

  private:
    void _read_block(void* p);
    void _write_block(void* p, int v);

  private:
    char* _buf;       // buffer
    uint32 _buf_size; // buffer size
    uint32 _blk_size; // block size
    uint32 _ms;       // timeout in milliseconds
    bool _has_cv;
    xx::pipe::C _c;
    xx::pipe::D _d;

    xx::mutex _m;
    xx::cv_t _cv;
    co::clist _wq;
    uint32 _rx; // read pos
    uint32 _wx; // write pos
    uint32 _refn;
    uint8 _full;
    uint8 _closed;
};

inline void pipe_impl::_read_block(void* p) { __builtin_trap() /* STUB: not implemented */; }

inline void pipe_impl::_write_block(void* p, int v) { __builtin_trap() /* STUB: not implemented */; }

void pipe_impl::read(void* p) { __builtin_trap() /* STUB: not implemented */; }

void pipe_impl::write(void* p, int v) { __builtin_trap() /* STUB: not implemented */; }

void pipe_impl::close() { __builtin_trap() /* STUB: not implemented */; }

pipe::pipe(uint32 buf_size, uint32 blk_size, uint32 ms, pipe::C&& c, pipe::D&& d) { __builtin_trap() /* STUB: not implemented */; }

pipe::pipe(const pipe& p) : _p(p._p) { __builtin_trap() /* STUB: not implemented */; }

pipe::~pipe() { __builtin_trap() /* STUB: not implemented */; }

void pipe::read(void* p) const { __builtin_trap() /* STUB: not implemented */; }

void pipe::write(void* p, int v) const { __builtin_trap() /* STUB: not implemented */; }

bool pipe::done() const { __builtin_trap() /* STUB: not implemented */; }

void pipe::close() const { __builtin_trap() /* STUB: not implemented */; }

bool pipe::is_closed() const { __builtin_trap() /* STUB: not implemented */; }

class pool_impl {
  public:
    typedef co::vector<void*> V;

    pool_impl()
        : _maxcap((size_t)-1), _refn(1) { __builtin_trap() /* STUB: not implemented */; }

    pool_impl(std::function<void*()>&& ccb, std::function<void(void*)>&& dcb, size_t cap)
        : _maxcap(cap), _refn(1), _ccb(std::move(ccb)), _dcb(std::move(dcb)) { __builtin_trap() /* STUB: not implemented */; }

    ~pool_impl() { __builtin_trap() /* STUB: not implemented */; }

    void* pop();
    void push(void* p);
    void clear();
    size_t size() const;

    void _make_pools() { __builtin_trap() /* STUB: not implemented */; }

    void _free_pools() { __builtin_trap() /* STUB: not implemented */; }

    void ref() { __builtin_trap() /* STUB: not implemented */; }
    uint32 unref() { __builtin_trap() /* STUB: not implemented */; }

  private:
    V* _pools;
    size_t _size;
    size_t _maxcap;
    uint32 _refn;
    std::function<void*()> _ccb;
    std::function<void(void*)> _dcb;
};

inline void* pool_impl::pop() { __builtin_trap() /* STUB: not implemented */; }

inline void pool_impl::push(void* p) { __builtin_trap() /* STUB: not implemented */; }

// Create n coroutines to clear all the pools, n is number of schedulers.
// clear() blocks untils all the coroutines are done.
void pool_impl::clear() { __builtin_trap() /* STUB: not implemented */; }

inline size_t pool_impl::size() const { __builtin_trap() /* STUB: not implemented */; }

} // xx

mutex::mutex() { __builtin_trap() /* STUB: not implemented */; }

mutex::mutex(const mutex& m) : _p(m._p) { __builtin_trap() /* STUB: not implemented */; }

mutex::~mutex() { __builtin_trap() /* STUB: not implemented */; }

void mutex::lock() const { __builtin_trap() /* STUB: not implemented */; }

void mutex::unlock() const { __builtin_trap() /* STUB: not implemented */; }

bool mutex::try_lock() const { __builtin_trap() /* STUB: not implemented */; }


event::event(bool manual_reset, bool signaled) { __builtin_trap() /* STUB: not implemented */; }

event::event(const event& e) : _p(e._p) { __builtin_trap() /* STUB: not implemented */; }

event::~event() { __builtin_trap() /* STUB: not implemented */; }

bool event::wait(uint32 ms) const { __builtin_trap() /* STUB: not implemented */; }

void event::signal() const { __builtin_trap() /* STUB: not implemented */; }

void event::reset() const { __builtin_trap() /* STUB: not implemented */; }


sync_event::sync_event(bool manual_reset, bool signaled) { __builtin_trap() /* STUB: not implemented */; }

sync_event::~sync_event() { __builtin_trap() /* STUB: not implemented */; }

void sync_event::signal() { __builtin_trap() /* STUB: not implemented */; }

void sync_event::reset() { __builtin_trap() /* STUB: not implemented */; }

void sync_event::wait() { __builtin_trap() /* STUB: not implemented */; }

bool sync_event::wait(uint32 ms) { __builtin_trap() /* STUB: not implemented */; }


wait_group::wait_group(uint32 n) { __builtin_trap() /* STUB: not implemented */; }

wait_group::wait_group(const wait_group& wg) : _p(wg._p) { __builtin_trap() /* STUB: not implemented */; }

wait_group::~wait_group() { __builtin_trap() /* STUB: not implemented */; }

void wait_group::add(uint32 n) const { __builtin_trap() /* STUB: not implemented */; }

void wait_group::done() const { __builtin_trap() /* STUB: not implemented */; }

void wait_group::wait() const { __builtin_trap() /* STUB: not implemented */; }


pool::pool() { __builtin_trap() /* STUB: not implemented */; }

pool::pool(const pool& p) : _p(p._p) { __builtin_trap() /* STUB: not implemented */; }

pool::~pool() { __builtin_trap() /* STUB: not implemented */; }

pool::pool(std::function<void*()>&& ccb, std::function<void(void*)>&& dcb, size_t cap) { __builtin_trap() /* STUB: not implemented */; }

void* pool::pop() const { __builtin_trap() /* STUB: not implemented */; }

void pool::push(void* p) const { __builtin_trap() /* STUB: not implemented */; }

void pool::clear() const { __builtin_trap() /* STUB: not implemented */; }

size_t pool::size() const { __builtin_trap() /* STUB: not implemented */; }

} // co
