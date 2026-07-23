#ifdef HAS_OPENSSL
#include "co/ssl.h"
#include "co/co.h"
#include "co/log.h"
#include "co/fastream.h"
#include <openssl/ssl.h>
#include <openssl/err.h>

namespace ssl {

static int errcb(const char* p, size_t n, void* u) { __builtin_trap() /* STUB: not implemented */; }

static __thread fastream* g_fs;

const char* strerror(S* s) { __builtin_trap() /* STUB: not implemented */; }

std::once_flag g_flag;

C* new_ctx(char c) { __builtin_trap() /* STUB: not implemented */; }

void free_ctx(C* c) { __builtin_trap() /* STUB: not implemented */; }

void* new_ssl(C* c) { __builtin_trap() /* STUB: not implemented */; }

void free_ssl(S* s) { __builtin_trap() /* STUB: not implemented */; }

int set_fd(S* s, int fd) { __builtin_trap() /* STUB: not implemented */; }

int get_fd(const S* s) { __builtin_trap() /* STUB: not implemented */; }

int use_private_key_file(C* c, const char* path) { __builtin_trap() /* STUB: not implemented */; }

int use_certificate_file(C* c, const char* path) { __builtin_trap() /* STUB: not implemented */; }

int check_private_key(const C* c) { __builtin_trap() /* STUB: not implemented */; }

int shutdown(S* s, int ms) { __builtin_trap() /* STUB: not implemented */; }

int accept(S* s, int ms) { __builtin_trap() /* STUB: not implemented */; }

int connect(S* s, int ms) { __builtin_trap() /* STUB: not implemented */; }

int recv(S* s, void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

int recvn(S* s, void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

int send(S* s, const void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

bool timeout() { __builtin_trap() /* STUB: not implemented */; }

} // ssl

#else

#include "co/ssl.h"
#include "co/log.h"

namespace ssl {

const char* strerror(S*) { __builtin_trap() /* STUB: not implemented */; }

C* new_ctx(char) { __builtin_trap() /* STUB: not implemented */; }

void free_ctx(C*) { __builtin_trap() /* STUB: not implemented */; }
S* new_ssl(C*) { __builtin_trap() /* STUB: not implemented */; }
void free_ssl(S*) { __builtin_trap() /* STUB: not implemented */; }
int set_fd(S*, int) { __builtin_trap() /* STUB: not implemented */; }
int get_fd(const S*) { __builtin_trap() /* STUB: not implemented */; }
int use_private_key_file(C*, const char*) { __builtin_trap() /* STUB: not implemented */; }
int use_certificate_file(C*, const char*) { __builtin_trap() /* STUB: not implemented */; }
int check_private_key(const C*) { __builtin_trap() /* STUB: not implemented */; }
int shutdown(S*, int) { __builtin_trap() /* STUB: not implemented */; }
int accept(S*, int) { __builtin_trap() /* STUB: not implemented */; }
int connect(S*, int) { __builtin_trap() /* STUB: not implemented */; }
int recv(S*, void*, int, int) { __builtin_trap() /* STUB: not implemented */; }
int recvn(S*, void*, int, int) { __builtin_trap() /* STUB: not implemented */; }
int send(S*, const void*, int, int) { __builtin_trap() /* STUB: not implemented */; }
bool timeout() { __builtin_trap() /* STUB: not implemented */; }

} // ssl

#endif
