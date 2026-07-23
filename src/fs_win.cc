#ifdef _WIN32
#include "co/fs.h"
#include "co/mem.h"

#ifdef _MSC_VER
#pragma warning (disable:4800)
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

namespace fs {

__thread fastring* g_s;

inline fastring& cache() { __builtin_trap() /* STUB: not implemented */; }

const int W = sizeof(wchar_t);
typedef wchar_t* PWC;

inline int nwc(const char* p) { __builtin_trap() /* STUB: not implemented */; }

inline void utf82wc(const char* p, wchar_t* w, int n) { __builtin_trap() /* STUB: not implemented */; }

static wchar_t* widen(const char* p) { __builtin_trap() /* STUB: not implemented */; }

static void widen(const char* p, const char* q, PWC* x, PWC* y) { __builtin_trap() /* STUB: not implemented */; }

static fastring narrow(const wchar_t* p) { __builtin_trap() /* STUB: not implemented */; }

const DWORD g_bad_attr = INVALID_FILE_ATTRIBUTES;
const DWORD g_attr_dir = FILE_ATTRIBUTE_DIRECTORY;
const DWORD g_attr_lnk = FILE_ATTRIBUTE_REPARSE_POINT;

inline DWORD _getattr(const wchar_t* path) { __builtin_trap() /* STUB: not implemented */; }

inline bool _isdir(const wchar_t* path) { __builtin_trap() /* STUB: not implemented */; }

inline bool _mkdir(const wchar_t* path) { __builtin_trap() /* STUB: not implemented */; }

bool exists(const char* path) { __builtin_trap() /* STUB: not implemented */; }

bool isdir(const char* path) { __builtin_trap() /* STUB: not implemented */; }

int64 mtime(const char* path) { __builtin_trap() /* STUB: not implemented */; }

int64 fsize(const char* path) { __builtin_trap() /* STUB: not implemented */; }

bool mkdir(const char* path, bool p) { __builtin_trap() /* STUB: not implemented */; }

bool mkdir(char* path, bool p) { __builtin_trap() /* STUB: not implemented */; }

inline void pathcat(fastring& s, wchar_t c, const wchar_t* p) { __builtin_trap() /* STUB: not implemented */; }

inline bool is_dot_or_dotdot(const wchar_t* p) { __builtin_trap() /* STUB: not implemented */; }

static bool _rmdir(fastring& s, wchar_t c) { __builtin_trap() /* STUB: not implemented */; }

bool remove(const char* path, bool r) { __builtin_trap() /* STUB: not implemented */; }

bool mv(const char* from, const char* to) { __builtin_trap() /* STUB: not implemented */; }

bool rename(const char* from, const char* to) { __builtin_trap() /* STUB: not implemented */; }

bool symlink(const char* dst, const char* lnk) { __builtin_trap() /* STUB: not implemented */; }

#define nullfd INVALID_HANDLE_VALUE

namespace xx {
HANDLE open(const char* path, char mode) { __builtin_trap() /* STUB: not implemented */; }
} // xx

struct fctx {
    union {
        uint32 n;
        HANDLE _;
    };
    HANDLE fd;
};

file::file(size_t n) : _p(0) { __builtin_trap() /* STUB: not implemented */; }

file::~file() { __builtin_trap() /* STUB: not implemented */; }

file::operator bool() const { __builtin_trap() /* STUB: not implemented */; }

const char* file::path() const { __builtin_trap() /* STUB: not implemented */; }

bool file::open(const char* path, char mode) { __builtin_trap() /* STUB: not implemented */; }

void file::close() { __builtin_trap() /* STUB: not implemented */; }

static int g_seekfrom[3] = { FILE_BEGIN, FILE_CURRENT, FILE_END };

void file::seek(int64 off, int whence) { __builtin_trap() /* STUB: not implemented */; }

size_t file::read(void* s, size_t n) { __builtin_trap() /* STUB: not implemented */; }

fastring file::read(size_t n) { __builtin_trap() /* STUB: not implemented */; }

size_t file::write(const void* s, size_t n) { __builtin_trap() /* STUB: not implemented */; }

#undef nullfd

struct dctx {
    size_t n;
    HANDLE d;
    WIN32_FIND_DATAW e;
};

dir::~dir() { __builtin_trap() /* STUB: not implemented */; }

bool dir::open(const char* path) { __builtin_trap() /* STUB: not implemented */; }

void dir::close() { __builtin_trap() /* STUB: not implemented */; }

const char* dir::path() const { __builtin_trap() /* STUB: not implemented */; }

co::vector<fastring> dir::all() const { __builtin_trap() /* STUB: not implemented */; }

fastring dir::iterator::operator*() const { __builtin_trap() /* STUB: not implemented */; }

dir::iterator& dir::iterator::operator++() { __builtin_trap() /* STUB: not implemented */; }

dir::iterator dir::begin() const { __builtin_trap() /* STUB: not implemented */; }

} // namespace fs

#endif
