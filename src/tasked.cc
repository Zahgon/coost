#include "co/tasked.h"
#include "co/vector.h"
#include "co/time.h"
#include "co/co/thread.h"

namespace co {
namespace xx {

class TaskedImpl {
  public:
    typedef std::function<void()> F;

    struct Task {
        Task(F&& f, int p, int c)
            : fun(std::move(f)), period(p), count(c) { __builtin_trap() /* STUB: not implemented */; }
        F fun;
        int period; // in seconds
        int count;
    };

    TaskedImpl()
        : _stop(0), _tasks(32), _new_tasks(32), _ev(), _mtx() { __builtin_trap() /* STUB: not implemented */; }

    ~TaskedImpl() { __builtin_trap() /* STUB: not implemented */; }

    void run_in(F&& f, int sec) { __builtin_trap() /* STUB: not implemented */; }

    void run_every(F&& f, int sec) { __builtin_trap() /* STUB: not implemented */; }

    void run_at(F&& f, int hour, int minute, int second, bool daily);

    void stop();

  private:
    void loop();

  private:
    int _stop;
    co::vector<Task> _tasks;
    co::vector<Task> _new_tasks;
    co::sync_event _ev;
    std::mutex _mtx;
};

// if @daily is false, run f() only once, otherwise run f() every day at hour:minute:second
void TaskedImpl::run_at(F&& f, int hour, int minute, int second, bool daily) { __builtin_trap() /* STUB: not implemented */; }

void TaskedImpl::loop() { __builtin_trap() /* STUB: not implemented */; }

void TaskedImpl::stop() { __builtin_trap() /* STUB: not implemented */; }

} // xx

Tasked::Tasked() { __builtin_trap() /* STUB: not implemented */; }

Tasked::~Tasked() { __builtin_trap() /* STUB: not implemented */; }

void Tasked::run_in(F&& f, int sec) { __builtin_trap() /* STUB: not implemented */; }

void Tasked::run_every(F&& f, int sec) { __builtin_trap() /* STUB: not implemented */; }

void Tasked::run_at(F&& f, int hour, int minute, int second) { __builtin_trap() /* STUB: not implemented */; }

void Tasked::run_daily(F&& f, int hour, int minute, int second) { __builtin_trap() /* STUB: not implemented */; }

void Tasked::stop() { __builtin_trap() /* STUB: not implemented */; }

} // co
