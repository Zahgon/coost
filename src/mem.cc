#include "co/mem.h"
#include "co/atomic.h"
#include "co/clist.h"
#include "co/god.h"
#include "co/log.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <memoryapi.h>
#include <intrin.h>
#else
#include <sys/mman.h>
#endif


#ifdef _WIN32
inline void* _vm_reserve(size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline void _vm_commit(void* p, size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline void _vm_decommit(void* p, size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline void _vm_free(void* p, size_t n) { __builtin_trap() /* STUB: not implemented */; }

#if __arch64
inline int _find_msb(size_t x) { __builtin_trap() /* STUB: not implemented */; }

inline uint32 _find_lsb(size_t x) { __builtin_trap() /* STUB: not implemented */; }

#else
inline int _find_msb(size_t x) { __builtin_trap() /* STUB: not implemented */; }

inline uint32 _find_lsb(size_t x) { __builtin_trap() /* STUB: not implemented */; }
#endif

inline uint32 _pow2_align(uint32 n) { __builtin_trap() /* STUB: not implemented */; }

#else
#include <sys/mman.h>

inline void* _vm_reserve(size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline void _vm_commit(void* p, size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline void _vm_decommit(void* p, size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline void _vm_free(void* p, size_t n) { __builtin_trap() /* STUB: not implemented */; }

#if __arch64
inline int _find_msb(size_t x) { __builtin_trap() /* STUB: not implemented */; }

inline uint32 _find_lsb(size_t x) { __builtin_trap() /* STUB: not implemented */; }

#else
inline int _find_msb(size_t v) { __builtin_trap() /* STUB: not implemented */; }

inline uint32 _find_lsb(size_t x) { __builtin_trap() /* STUB: not implemented */; }
#endif

inline uint32 _pow2_align(uint32 n) { __builtin_trap() /* STUB: not implemented */; }

#endif


namespace co {
namespace xx {

class MemBlocks {
  public:
    explicit MemBlocks(uint32 blk_size)
        : _m(0), _p(0), _blk_size(blk_size) { __builtin_trap() /* STUB: not implemented */; }

    ~MemBlocks() { __builtin_trap() /* STUB: not implemented */; }

    void* alloc(uint32 n, uint32 align=sizeof(void*));
    uint32 size() const { __builtin_trap() /* STUB: not implemented */; }
    uint32 blk_size() const { __builtin_trap() /* STUB: not implemented */; }
    uint32 pos() const { __builtin_trap() /* STUB: not implemented */; }
    char* operator[](uint32 i) const { __builtin_trap() /* STUB: not implemented */; }

  private:
    union {
        char** _m;
        uint32* _u;
    };
    uint32 _p;
    const uint32 _blk_size;
};

void* MemBlocks::alloc(uint32 n, uint32 align) { __builtin_trap() /* STUB: not implemented */; }

class StaticAlloc {
  public:
    StaticAlloc(uint32 m) : _m(m) { __builtin_trap() /* STUB: not implemented */; }
    ~StaticAlloc() = default;

    void* alloc(size_t n) { __builtin_trap() /* STUB: not implemented */; }

  private:
    MemBlocks _m;
};

typedef std::function<void()> F;

class Dealloc {
  public:
    static const uint32 N = sizeof(F);
    Dealloc() : _m(8192) { __builtin_trap() /* STUB: not implemented */; }

    ~Dealloc() { __builtin_trap() /* STUB: not implemented */; }

    void add_destructor(F&& f) { __builtin_trap() /* STUB: not implemented */; }
    
  private:
    MemBlocks _m;
};

class Root {
  public:
    Root() : _mtx(), _sa(8192) { __builtin_trap() /* STUB: not implemented */; }
    ~Root() = default;

    template<typename T, typename... Args>
    T* make(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

    void add_destructor(F&& f, int i) { __builtin_trap() /* STUB: not implemented */; }

  private:
    std::mutex _mtx;
    StaticAlloc _sa; // alloc memory for GlobalAlloc and ThreadAlloc
    Dealloc _da;     // used to destruct GlobalAlloc and ThreadAlloc
    Dealloc _dx[4];  // 0: _rootic, 1: _static, 2: rootic, 3: static 
};

#if __arch64
static const uint32 B = 6;
static const uint32 g_array_size = 32;
#else
static const uint32 B = 5;
static const uint32 g_array_size = 4;
#endif

static const uint32 R = (1 << B) - 1;
static const size_t C = (size_t)1;
static const uint32 g_sb_bits = 15;            // bit size of small block
static const uint32 g_lb_bits = g_sb_bits + B; // bit size of large block
static const uint32 g_hb_bits = g_lb_bits + B; // bit size of huge block
static const size_t g_max_alloc_size = 1u << 17; // 128k

class Bitset {
  public:
    explicit Bitset(void* s) : _s((size_t*)s) { __builtin_trap() /* STUB: not implemented */; }

    void set(uint32 i) { __builtin_trap() /* STUB: not implemented */; }

    void unset(uint32 i) { __builtin_trap() /* STUB: not implemented */; }

    bool test_and_unset(uint32 i) { __builtin_trap() /* STUB: not implemented */; }

    // find for a bit from MSB to LSB, starts from position @i
    int rfind(uint32 i) const { __builtin_trap() /* STUB: not implemented */; }

    void atomic_set(uint32 i) { __builtin_trap() /* STUB: not implemented */; }

  private:
    size_t* _s;
};

// 128M on arch64, or 32M on arch32
// manage and alloc large blocks(2M or 1M)
class HugeBlock : public co::clink {
  public:
    explicit HugeBlock(void* p) : _p((char*)p) { __builtin_trap() /* STUB: not implemented */; }

    void* alloc() { __builtin_trap() /* STUB: not implemented */; }

    bool free(void* p) { __builtin_trap() /* STUB: not implemented */; }

  private:
    char* _p; // beginning address to alloc
    size_t _bits;
    DISALLOW_COPY_AND_ASSIGN(HugeBlock);
};

inline HugeBlock* make_huge_block() { __builtin_trap() /* STUB: not implemented */; }

// 2M on arch64, or 1M on arch32
// manage and alloc small blocks(32K)
class LargeBlock : public co::clink {
  public:
    explicit LargeBlock(HugeBlock* parent)
        : _p((char*)this + (1u << g_sb_bits)), _parent(parent) { __builtin_trap() /* STUB: not implemented */; }

    void* alloc() { __builtin_trap() /* STUB: not implemented */; }

    bool free(void* p) { __builtin_trap() /* STUB: not implemented */; }

    HugeBlock* parent() const { __builtin_trap() /* STUB: not implemented */; }

  private:
    char* _p; // beginning address to alloc
    size_t _bits;
    HugeBlock* _parent;
    DISALLOW_COPY_AND_ASSIGN(LargeBlock);
};

// manage huge blocks, and alloc large blocks
//   - shared by all threads
class GlobalAlloc;

// thread-local allocator
class ThreadAlloc;

// LargeAlloc is a large block, it allocates memory from 4K to 128K(64K) bytes
class LargeAlloc : public co::clink {
  public:
    static const uint32 BS_BITS = 1u << (g_lb_bits - 12);
    static const uint32 LA_SIZE = 64;
    static const uint32 MAX_BIT = BS_BITS - 1;

    explicit LargeAlloc(HugeBlock* parent, ThreadAlloc* ta)
        : _parent(parent), _ta(ta) { __builtin_trap() /* STUB: not implemented */; }

    // alloc n units
    void* alloc(uint32 n) { __builtin_trap() /* STUB: not implemented */; }

    void* try_hard_alloc(uint32 n);

    bool free(void* p) { __builtin_trap() /* STUB: not implemented */; }

    void xfree(void* p) { __builtin_trap() /* STUB: not implemented */; }

    void* realloc(void* p, uint32 o, uint32 n) { __builtin_trap() /* STUB: not implemented */; }

    HugeBlock* parent() const { __builtin_trap() /* STUB: not implemented */; }
    ThreadAlloc* talloc() const { __builtin_trap() /* STUB: not implemented */; }

  private:
    char* _p;    // beginning address to alloc
    uint32 _bit; // current bit
    union {
        Bitset _bs;
        char* _pbs;
    };
    union {
        Bitset _xbs;
        char* _xpbs;
    };
    HugeBlock* _parent;
    ThreadAlloc* _ta;
    DISALLOW_COPY_AND_ASSIGN(LargeAlloc);
};

void* LargeAlloc::try_hard_alloc(uint32 n) { __builtin_trap() /* STUB: not implemented */; }

// SmallAlloc is a small block, it allocates memory from 16 to 2K bytes
class SmallAlloc : public co::clink {
  public:
    static const uint32 BS_BITS = 1u << (g_sb_bits - 4); // 2048
    static const uint32 SA_SIZE = co::cache_line_size < 64 ? 64 : co::cache_line_size;
    static const uint32 MAX_BIT = BS_BITS - ((SA_SIZE + (BS_BITS >> 2)) >> 4);

    explicit SmallAlloc(LargeBlock* parent, ThreadAlloc* ta)
        : _bit(0), _parent(parent), _ta(ta) { __builtin_trap() /* STUB: not implemented */; }

    // alloc n units
    void* alloc(uint32 n) { __builtin_trap() /* STUB: not implemented */; }

    void* alloc(uint32 n, uint32 a) { __builtin_trap() /* STUB: not implemented */; }

    void* try_hard_alloc(uint32 n);

    bool free(void* p) { __builtin_trap() /* STUB: not implemented */; }

    void xfree(void* p) { __builtin_trap() /* STUB: not implemented */; }

    void* realloc(void* p, uint32 o, uint32 n) { __builtin_trap() /* STUB: not implemented */; }

    LargeBlock* parent() const { __builtin_trap() /* STUB: not implemented */; }
    ThreadAlloc* talloc() const { __builtin_trap() /* STUB: not implemented */; }

  private:
    char* _p; // beginning address to alloc
    uint32 _bit;
    union {
        Bitset _bs;
        char* _pbs;
    };
    union {
        Bitset _xbs;
        char* _xpbs;
    };
    LargeBlock* _parent;
    ThreadAlloc* _ta;
    DISALLOW_COPY_AND_ASSIGN(SmallAlloc);
};

void* SmallAlloc::try_hard_alloc(uint32 n) { __builtin_trap() /* STUB: not implemented */; }


class GlobalAlloc {
  public:
    GlobalAlloc() = default;
    ~GlobalAlloc();

    struct alignas(co::cache_line_size) X {
        X() : mtx(), hb(0) { __builtin_trap() /* STUB: not implemented */; }
        std::mutex mtx;
        union {
            HugeBlock* hb;
            co::clist lhb;
        };
    };

    void* alloc(uint32 alloc_id, HugeBlock** parent);
    LargeBlock* make_large_block(uint32 alloc_id);
    LargeAlloc* make_large_alloc(uint32 alloc_id);
    void free(void* p, HugeBlock* hb, uint32 alloc_id);

  private:
    X _x[g_array_size];
};

GlobalAlloc::~GlobalAlloc() { __builtin_trap() /* STUB: not implemented */; }

static uint32 g_talloc_id = (uint32)-1;

class alignas(co::cache_line_size) ThreadAlloc {
  public:
    ThreadAlloc(GlobalAlloc* ga)
        : _lb(0), _la(0), _sa(0), _ga(ga), _s(16 * 1024) { __builtin_trap() /* STUB: not implemented */; }
    ~ThreadAlloc() = default;

    uint32 id() const { __builtin_trap() /* STUB: not implemented */; }
    void* alloc(size_t n);
    void* alloc(size_t n, size_t align);
    void free(void* p, size_t n);
    void* realloc(void* p, size_t o, size_t n);
    void* try_realloc(void* p, size_t o, size_t n);
    void* salloc(size_t n) { __builtin_trap() /* STUB: not implemented */; }

  private:
    union { LargeBlock* _lb; co::clist _llb; };
    union { LargeAlloc* _la; co::clist _lla; };
    union { SmallAlloc* _sa; co::clist _lsa; };
    uint32 _id;
    GlobalAlloc* _ga;
    StaticAlloc _s; 
};


struct alignas(co::cache_line_size) { char _[sizeof(Root)]; } g_root_buf;
Root& g_root = *(Root*)&g_root_buf;
static GlobalAlloc* g_ga;
__thread ThreadAlloc* g_ta;
static int g_nifty_counter;

Initializer::Initializer() { __builtin_trap() /* STUB: not implemented */; }

Initializer::~Initializer() { __builtin_trap() /* STUB: not implemented */; }

inline ThreadAlloc* talloc() { __builtin_trap() /* STUB: not implemented */; }

#define _try_alloc(l, n, k) \
    const auto h = l.front(); \
    auto k = h->next; \
    l.move_back(h); \
    for (int i = 0; i < n && k != h; k = k->next, ++i)

inline void* GlobalAlloc::alloc(uint32 alloc_id, HugeBlock** parent) { __builtin_trap() /* STUB: not implemented */; }

inline void GlobalAlloc::free(void* p, HugeBlock* hb, uint32 alloc_id) { __builtin_trap() /* STUB: not implemented */; }

inline LargeBlock* GlobalAlloc::make_large_block(uint32 alloc_id) { __builtin_trap() /* STUB: not implemented */; }

inline LargeAlloc* GlobalAlloc::make_large_alloc(uint32 alloc_id) { __builtin_trap() /* STUB: not implemented */; }

inline SmallAlloc* make_small_alloc(LargeBlock* lb, ThreadAlloc* ta) { __builtin_trap() /* STUB: not implemented */; }

inline void* ThreadAlloc::alloc(size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline void* ThreadAlloc::alloc(size_t n, size_t align) { __builtin_trap() /* STUB: not implemented */; }

inline void ThreadAlloc::free(void* p, size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline void* ThreadAlloc::realloc(void* p, size_t o, size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline void* ThreadAlloc::try_realloc(void* p, size_t o, size_t n) { __builtin_trap() /* STUB: not implemented */; }

} // xx

void* _salloc(size_t n) { __builtin_trap() /* STUB: not implemented */; }

void _dealloc(std::function<void()>&& f, int x) { __builtin_trap() /* STUB: not implemented */; }

#ifndef CO_USE_SYS_MALLOC
void* alloc(size_t n) { __builtin_trap() /* STUB: not implemented */; }

void* alloc(size_t n, size_t align) { __builtin_trap() /* STUB: not implemented */; }

void free(void* p, size_t n) { __builtin_trap() /* STUB: not implemented */; }

void* realloc(void* p, size_t o, size_t n) { __builtin_trap() /* STUB: not implemented */; }

void* try_realloc(void* p, size_t o, size_t n) { __builtin_trap() /* STUB: not implemented */; }

#else
void* alloc(size_t n) { __builtin_trap() /* STUB: not implemented */; }
void* alloc(size_t n, size_t) { __builtin_trap() /* STUB: not implemented */; }
void free(void* p, size_t) { __builtin_trap() /* STUB: not implemented */; }
void* realloc(void* p, size_t, size_t n) { __builtin_trap() /* STUB: not implemented */; }
void* try_realloc(void*, size_t, size_t) { __builtin_trap() /* STUB: not implemented */; }
#endif

void* zalloc(size_t size) { __builtin_trap() /* STUB: not implemented */; }

char* strdup(const char* s) { __builtin_trap() /* STUB: not implemented */; }

} // co
