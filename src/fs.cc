#ifndef _WIN32

#include "co/fs.h"
#include "co/mem.h"
#include "./co/close.h"
#include <assert.h>
#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <fcntl.h>

namespace fs {

bool exists(const char* path) { __builtin_trap() /* STUB: not implemented */; }

bool isdir(const char* path) { __builtin_trap() /* STUB: not implemented */; }

int64 mtime(const char* path) { __builtin_trap() /* STUB: not implemented */; }

int64 fsize(const char* path) { __builtin_trap() /* STUB: not implemented */; }

bool mkdir(const char* path, bool p) { __builtin_trap() /* STUB: not implemented */; }

bool mkdir(char* path, bool p) { __builtin_trap() /* STUB: not implemented */; }

inline bool is_dot_or_dotdot(const char* p) { __builtin_trap() /* STUB: not implemented */; }

bool _rmdir(fastring& s) { __builtin_trap() /* STUB: not implemented */; }

bool remove(const char* path, bool r) { __builtin_trap() /* STUB: not implemented */; }

bool mv(const char* from, const char* to) { __builtin_trap() /* STUB: not implemented */; }

bool rename(const char* from, const char* to) { __builtin_trap() /* STUB: not implemented */; }

bool symlink(const char* dst, const char* lnk) { __builtin_trap() /* STUB: not implemented */; }

#define nullfd -1

namespace xx {
int open(const char* path, char mode) { __builtin_trap() /* STUB: not implemented */; }
} // xx

struct fctx {
    uint32 n;
    int fd;
};

file::file(size_t n) : _p(0) { __builtin_trap() /* STUB: not implemented */; }

file::~file() { __builtin_trap() /* STUB: not implemented */; }

file::operator bool() const { __builtin_trap() /* STUB: not implemented */; }

const char* file::path() const { __builtin_trap() /* STUB: not implemented */; }

bool file::open(const char* path, char mode) { __builtin_trap() /* STUB: not implemented */; }

void file::close() { __builtin_trap() /* STUB: not implemented */; }

static int g_seekfrom[3] = { SEEK_SET, SEEK_CUR, SEEK_END };

void file::seek(int64 off, int whence) { __builtin_trap() /* STUB: not implemented */; }

size_t file::read(void* s, size_t n) { __builtin_trap() /* STUB: not implemented */; }

fastring file::read(size_t n) { __builtin_trap() /* STUB: not implemented */; }

size_t file::write(const void* s, size_t n) { __builtin_trap() /* STUB: not implemented */; }

#undef nullfd

struct dctx {
    size_t n;
    DIR* d;
    struct dirent* e;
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
