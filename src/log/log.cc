#include "co/log.h"
#include "co/fs.h"
#include "co/os.h"
#include "co/mem.h"
#include "co/str.h"
#include "co/time.h"
#include "co/co.h"
#include "../co/hook.h"

#ifdef _WIN32
#include "StackWalker.hpp"
#else
#include <unistd.h>
#include <sys/select.h>
#ifdef HAS_BACKTRACE_H
#include <backtrace.h>
#include <cxxabi.h>
#endif
#endif
#include <time.h>

#ifdef _MSC_VER
#pragma warning (disable:4722)
#endif

static fastring* g_log_dir;
static fastring* g_log_file_name;
static void _at_mod_init() { __builtin_trap() /* STUB: not implemented */; }
DEF_int32(min_log_level, 0, ">>#0 write logs at or above this level, 0-4 (debug|info|warning|error|fatal)");
DEF_int32(max_log_size, 4096, ">>#0 max size of a single log");
DEF_int64(max_log_file_size, 256 << 20, ">>#0 max size of log file, default: 256MB");
DEF_uint32(max_log_file_num, 8, ">>#0 max number of log files");
DEF_uint32(max_log_buffer_size, 32 << 20, ">>#0 max size of log buffer, default: 32MB");
DEF_uint32(log_flush_ms, 128, ">>#0 flush the log buffer every n ms");
DEF_bool(cout, false, ">>#0 also logging to terminal");
DEF_bool(log_daily, false, ">>#0 if true, enable daily log rotation");
DEF_bool(log_compress, false, ">>#0 if true, compress rotated log files with xz");

// When this value is true, the above flags should have been initialized, 
// and we are safe to start the logging thread.
static bool g_init_done;
static bool g_dummy = []() {
    atomic_store(&g_init_done, true, mo_release);
    return *co::_make_static<bool>(false);
}();

namespace _xx {
namespace log {
namespace xx {

class LogTime;
class LogFile;
class Logger;
class ExceptHandler;

struct Mod {
    Mod();
    ~Mod() = default;
    fastring* exename;
    fastring* stream;
    LogTime* log_time;
    LogFile* log_file;
    LogFile* log_fatal;
    Logger* logger;
    ExceptHandler* except_handler;
    bool check_failed;
};

static Mod* g_mod;
inline Mod& mod() { __builtin_trap() /* STUB: not implemented */; }

inline void log2stderr(const char* s, size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline void log2stderr(const char* s) { __builtin_trap() /* STUB: not implemented */; }

inline void signal_safe_sleep(int ms) { __builtin_trap() /* STUB: not implemented */; }

// time for logs: "0723 17:00:00.123"
class LogTime {
  public:
    enum {
        t_len = 17, // length of time 
        t_min = 8,  // position of minute
        t_sec = t_min + 3,
        t_ms = t_sec + 3,
    };

    LogTime() : _start(0) { __builtin_trap() /* STUB: not implemented */; }

    void update();
    const char* get() const { __builtin_trap() /* STUB: not implemented */; }
    uint32 day() const { __builtin_trap() /* STUB: not implemented */; }
    int64 sec() const { __builtin_trap() /* STUB: not implemented */; }

  private:
    time_t _start;
    struct tm _tm;
    int16 _tb[64];
    char _buf[24]; // save the time string
};

void LogTime::update() { __builtin_trap() /* STUB: not implemented */; }

// the local file that logs will be written to
class LogFile {
  public:
    LogFile()
        : _file(256), _path(256), _path_base(256), _day(0), _checked(false) { __builtin_trap() /* STUB: not implemented */; }

    fs::file& open(const char* topic, int level);
    void write(const char* p, size_t n);
    void write(const char* topic, const char* p, size_t n);
    void close() { __builtin_trap() /* STUB: not implemented */; }

  private:
    bool check_config(const char* topic, int level);

  private:
    fs::file _file;
    fastring _path;
    fastring _path_base; // prefix of the log path: log_dir/log_file_name 
    co::deque<fastring> _old_paths; // paths of old log files
    uint32 _day;
    bool _checked;
};

bool LogFile::check_config(const char* topic, int level) { __builtin_trap() /* STUB: not implemented */; }

// get day from xx_0808_15_30_08.123.log
inline uint32 get_day_from_path(const fastring& path) { __builtin_trap() /* STUB: not implemented */; }

// compress log file with the xz command
inline void compress_file(const fastring& path) { __builtin_trap() /* STUB: not implemented */; }

fs::file& LogFile::open(const char* topic, int level) { __builtin_trap() /* STUB: not implemented */; }

void LogFile::write(const char* p, size_t n) { __builtin_trap() /* STUB: not implemented */; }

void LogFile::write(const char* topic, const char* p, size_t n) { __builtin_trap() /* STUB: not implemented */; }

class Logger {
  public:
    static const uint32 N = 128 * 1024;
    static const int A = 8; // array size

    Logger(LogTime* t, LogFile* f);
    ~Logger() { __builtin_trap() /* STUB: not implemented */; }

    bool start();
    void stop(bool signal_safe=false);

    void push_level_log(char* s, size_t n);
    void push_topic_log(const char* topic, char* s, size_t n);
    void push_fatal_log(char* s, size_t n);

    void set_write_cb(const std::function<void(const void*, size_t)>& cb, int flags) { __builtin_trap() /* STUB: not implemented */; }

    void set_write_cb(const std::function<void(const char*, const void*, size_t)>& cb, int flags) { __builtin_trap() /* STUB: not implemented */; }

  private:
    struct alignas(64) LevelLog {
        LevelLog() : x(), buf(), sec(0), bytes(0), write_cb(), write_flags(0) { __builtin_trap() /* STUB: not implemented */; }
        struct alignas(64) X {
            std::mutex m;
            fastream buf;      // logs will be pushed to this buffer
            char time_str[24]; // "0723 17:00:00.123"
        };
        X x;
        fastream buf; // to swap out logs
        int64 sec;
        size_t bytes;
        std::function<void(const void*, size_t)> write_cb;
        int write_flags;
    };

    struct PerTopic {
        PerTopic() : file(), sec(0), bytes(0) { __builtin_trap() /* STUB: not implemented */; }
        LogFile file;
        int64 sec;
        size_t bytes; // write bytes
    };

    typedef const char* Key;

    struct alignas(64) TopicLog {
        TopicLog() : write_flags(0) { __builtin_trap() /* STUB: not implemented */; }
        struct alignas(64) X {
            std::mutex m;
            co::hash_map<Key, fastream> buf;
            char time_str[24];
        };
        X x[A];
        co::hash_map<Key, fastream> buf[A];
        co::hash_map<Key, PerTopic> pts;
        std::function<void(const char*, const void*, size_t)> write_cb;
        int write_flags;
    };

    void write_level_logs(const char* p, size_t n);
    void write_topic_logs(LogFile& f, const char* topic, const char* p, size_t n);
    void thread_fun();

  private:
    LevelLog _llog;
    TopicLog _tlog;
    co::sync_event _log_event;
    LogTime& _time;
    LogFile& _file;
    int _stop; // -2: init, -1: starting, 0: running, 1: stopping, 2: stopped, 3: final
};

Logger::Logger(LogTime* t, LogFile* f)
    : _llog(), _tlog(), _log_event(true, false), _time(*t), _file(*f), _stop(-2) { __builtin_trap() /* STUB: not implemented */; }

bool Logger::start() { __builtin_trap() /* STUB: not implemented */; }

// if signal_safe is true, try to call only async-signal-safe api in this function 
// according to:  http://man7.org/linux/man-pages/man7/signal-safety.7.html
void Logger::stop(bool signal_safe) { __builtin_trap() /* STUB: not implemented */; }

std::once_flag g_flag;
static bool g_thread_started;

void Logger::push_level_log(char* s, size_t n) { __builtin_trap() /* STUB: not implemented */; }

void Logger::push_topic_log(const char* topic, char* s, size_t n) { __builtin_trap() /* STUB: not implemented */; }

void Logger::push_fatal_log(char* s, size_t n) { __builtin_trap() /* STUB: not implemented */; }

void Logger::write_level_logs(const char* p, size_t n) { __builtin_trap() /* STUB: not implemented */; }

void Logger::write_topic_logs(LogFile& f, const char* topic, const char* p, size_t n) { __builtin_trap() /* STUB: not implemented */; }

void Logger::thread_fun() { __builtin_trap() /* STUB: not implemented */; }

#ifdef _WIN32
class StackTrace : public StackWalker {
  public:
    typedef void (*write_cb_t)(const char*, size_t);
    static const int kOptions =
        StackWalker::SymUseSymSrv |
        StackWalker::RetrieveSymbol |
        StackWalker::RetrieveLine |
        StackWalker::RetrieveModuleInfo;

    StackTrace() : StackWalker(kOptions), _f(0), _skip(0) { __builtin_trap() /* STUB: not implemented */; }

    virtual ~StackTrace() = default;

    void dump_stack(void* f, int skip) { __builtin_trap() /* STUB: not implemented */; }

  private:
    virtual void OnOutput(LPCSTR s) { __builtin_trap() /* STUB: not implemented */; }

    virtual void OnSymInit(LPCSTR, DWORD, LPCSTR) { __builtin_trap() /* STUB: not implemented */; }
    virtual void OnLoadModule(LPCSTR, LPCSTR, DWORD64, DWORD, DWORD, LPCSTR, LPCSTR, ULONGLONG) { __builtin_trap() /* STUB: not implemented */; }
    virtual void OnDbgHelpErr(LPCSTR, DWORD, DWORD64) { __builtin_trap() /* STUB: not implemented */; }

  private:
    write_cb_t _f;
    int _skip;
};

#else 

class StackTrace{
  public:
    typedef void (*write_cb_t)(const char*, size_t);
    StackTrace()
        : _f(0), _buf((char*)::malloc(4096)), _size(4096), _s(4096), _exe(os::exepath()) { __builtin_trap() /* STUB: not implemented */; }

    ~StackTrace() { __builtin_trap() /* STUB: not implemented */; }

    void dump_stack(void* f, int skip);
    char* demangle(const char* name);
    int backtrace(const char* file, int line, const char* func, int& count);

  private:
    write_cb_t _f;
    char* _buf;    // for demangle
    size_t _size;  // buf size
    fastream _s;   // for stack trace
    fastring _exe; // exe path
};

#ifdef HAS_BACKTRACE_H
// https://gcc.gnu.org/onlinedocs/libstdc++/libstdc++-html-USERS-4.3/a01696.html
char* StackTrace::demangle(const char* name) { __builtin_trap() /* STUB: not implemented */; }

struct user_data_t {
    StackTrace* st;
    int count;
};

void error_cb(void* data, const char* msg, int errnum) { __builtin_trap() /* STUB: not implemented */; }

int backtrace_cb(void* data, uintptr_t /*pc*/, const char* file, int line, const char* func) { __builtin_trap() /* STUB: not implemented */; }

void StackTrace::dump_stack(void* f, int skip) { __builtin_trap() /* STUB: not implemented */; }

int StackTrace::backtrace(const char* file, int line, const char* func, int& count) { __builtin_trap() /* STUB: not implemented */; }

#else
char* StackTrace::demangle(const char*) { __builtin_trap() /* STUB: not implemented */; }
void StackTrace::dump_stack(void*, int) { __builtin_trap() /* STUB: not implemented */; }
#endif // HAS_BACKTRACE_H

#endif // _WIN32

class ExceptHandler {
  public:
    ExceptHandler();
    ~ExceptHandler();

    void handle_signal(int sig);
    int handle_exception(void* e); // for windows only

    static void write_fatal_message(const char* p, size_t n) { __builtin_trap() /* STUB: not implemented */; }

  private:
    StackTrace* _stack_trace;
    co::map<int, os::sig_handler_t> _old_handlers;
};

void on_signal(int sig) { __builtin_trap() /* STUB: not implemented */; }

#ifdef _WIN32
LONG WINAPI on_except(PEXCEPTION_POINTERS p) { __builtin_trap() /* STUB: not implemented */; }
#endif

ExceptHandler::ExceptHandler() { __builtin_trap() /* STUB: not implemented */; }

ExceptHandler::~ExceptHandler() { __builtin_trap() /* STUB: not implemented */; }

#if defined(_WIN32) && !defined(SIGQUIT)
#define SIGQUIT SIGTERM
#endif

void ExceptHandler::handle_signal(int sig) { __builtin_trap() /* STUB: not implemented */; }

#ifdef _WIN32
int ExceptHandler::handle_exception(void* e) { __builtin_trap() /* STUB: not implemented */; }

#else
int ExceptHandler::handle_exception(void*) { __builtin_trap() /* STUB: not implemented */; }
#endif // _WIN32

Mod::Mod() { __builtin_trap() /* STUB: not implemented */; }

static int g_nifty_counter;
Initializer::Initializer() { __builtin_trap() /* STUB: not implemented */; }

static __thread fastream* g_s;

inline fastream& log_stream() { __builtin_trap() /* STUB: not implemented */; }

LevelLogSaver::LevelLogSaver(const char* fname, unsigned fnlen, unsigned line, int level)
    : _s(log_stream()) { __builtin_trap() /* STUB: not implemented */; }

LevelLogSaver::~LevelLogSaver() { __builtin_trap() /* STUB: not implemented */; }

FatalLogSaver::FatalLogSaver(const char* fname, unsigned fnlen, unsigned line)
    : _s(log_stream()) { __builtin_trap() /* STUB: not implemented */; }

FatalLogSaver::~FatalLogSaver() { __builtin_trap() /* STUB: not implemented */; }

TLogSaver::TLogSaver(const char* fname, unsigned fnlen, unsigned line, const char* topic)
    : _s(log_stream()), _topic(topic) { __builtin_trap() /* STUB: not implemented */; }

TLogSaver::~TLogSaver() { __builtin_trap() /* STUB: not implemented */; }

} // xx

void exit() { __builtin_trap() /* STUB: not implemented */; }

void set_write_cb(const std::function<void(const void*, size_t)>& cb, int flags) { __builtin_trap() /* STUB: not implemented */; }

void set_write_cb(const std::function<void(const char*, const void*, size_t)>& cb, int flags) { __builtin_trap() /* STUB: not implemented */; }

} // log
} // _xx

#ifdef _WIN32
LONG WINAPI _co_on_exception(PEXCEPTION_POINTERS p) { __builtin_trap() /* STUB: not implemented */; }
#endif
