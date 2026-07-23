#include "co/fastring.h"

#include <limits.h>
#include <stdint.h>

namespace str {

inline bool _has_null(size_t x) { __builtin_trap() /* STUB: not implemented */; }

char* memrchr(const char* s, char c, size_t n) { __builtin_trap() /* STUB: not implemented */; }

#define RETURN_TYPE void*
#define AVAILABLE(h, h_l, j, n_l) ((j) <= (h_l) - (n_l))
#include "two_way.h"

char* memmem(const char* s, size_t n, const char* p, size_t m) { __builtin_trap() /* STUB: not implemented */; }

static int _memicmp(const void* s, const void* t, size_t n) { __builtin_trap() /* STUB: not implemented */; }

#define RETURN_TYPE void*
#define AVAILABLE(h, h_l, j, n_l) ((j) <= (h_l) - (n_l))
#define FN_NAME(x) x##_i
#define CANON_ELEMENT(c) ::tolower(c)
#define CMP_FUNC _memicmp
#include "two_way.h"

char* memimem(const char* s, size_t n, const char* p, size_t m) { __builtin_trap() /* STUB: not implemented */; }

char* memrmem(const char* s, size_t n, const char* p, size_t m) { __builtin_trap() /* STUB: not implemented */; }

bool match(const char* s, size_t n, const char* p, size_t m) { __builtin_trap() /* STUB: not implemented */; }

} // str

fastring& fastring::trim(char c, char d) { __builtin_trap() /* STUB: not implemented */; }

fastring& fastring::trim(const char* x, char d) { __builtin_trap() /* STUB: not implemented */; }

fastring& fastring::trim(size_t n, char d) { __builtin_trap() /* STUB: not implemented */; }

fastring& fastring::replace(const char* sub, size_t n, const char* to, size_t m, size_t maxreplace) { __builtin_trap() /* STUB: not implemented */; }

fastring& fastring::toupper() { __builtin_trap() /* STUB: not implemented */; }

fastring& fastring::tolower() { __builtin_trap() /* STUB: not implemented */; }

size_t fastring::find_first_of(const char* s, size_t pos, size_t n) const { __builtin_trap() /* STUB: not implemented */; }

size_t fastring::find_first_not_of(const char* s, size_t pos, size_t n) const { __builtin_trap() /* STUB: not implemented */; }

size_t fastring::find_first_not_of(char c, size_t pos) const { __builtin_trap() /* STUB: not implemented */; }

size_t fastring::find_last_of(const char* s, size_t pos, size_t n) const { __builtin_trap() /* STUB: not implemented */; }

size_t fastring::find_last_not_of(const char* s, size_t pos, size_t n) const { __builtin_trap() /* STUB: not implemented */; }

size_t fastring::find_last_not_of(char c, size_t pos) const { __builtin_trap() /* STUB: not implemented */; }
