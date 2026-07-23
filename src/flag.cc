#include "co/flag.h"
#include "co/cout.h"
#include "co/fs.h"
#include "co/os.h"
#include "co/str.h"
#include "co/stl.h"

DEF_string(help, "", ">>.help info");
DEF_string(config, "", ">>.path of config file", conf);
DEF_string(version, "", ">>.version of the program");
DEF_bool(mkconf, false, ">>.generate config file");
DEF_bool(daemon, false, ">>#0 run program as a daemon");

namespace flag {
namespace xx {

struct Flag;

struct Mod {
    Mod() = default;
    ~Mod() = default;

    void add_flag(
        char iden, const char* name, const char* value, const char* help,
        const char* file, int line, void* addr, const char* alias
    );

    Flag* find_flag(const char* name);

    fastring set_flag_value(const char* name, const fastring& value);
    fastring set_bool_flags(const char* name);
    fastring alias(const char* name, const char* new_name);

    void print_flags();
    void print_all_flags();
    void print_help();

    void make_config(const fastring& exe);
    void parse_config(const fastring& config);
    co::vector<fastring> parse_commandline(int argc, char** argv);
    co::vector<fastring> analyze_args(
        const co::vector<fastring>& args, co::map<fastring, fastring>& kv,
        co::vector<fastring>& bools
    );

    co::map<const char*, Flag*> flags;
};

static Mod* g_mod;

inline Mod& mod() { __builtin_trap() /* STUB: not implemented */; }

struct Flag {
    Flag(char iden, const char* name, const char* alias, const char* value,
         const char* help, const char* file, int line, void* addr);

    fastring set_value(const fastring& v);
    fastring get_value() const;
    void print() const;
    const char* type() const;

    char iden;
    char lv;            // level: 0-9
    bool inco;          // flag inside co (comment starts with >>)
    const char* name;
    const char* alias;  // alias for this flag
    const char* value;  // default value
    const char* help;   // help info
    const char* file;   // file where the flag is defined
    int line;           // line of the file where the flag is defined
    void* addr;         // point to the flag variable
};

Flag::Flag(
    char iden, const char* name, const char* alias, const char* value, 
    const char* help, const char* file, int line, void* addr
) : iden(iden), lv('5'), inco(false), name(name), alias(alias), value(value),
    help(help), file(file), line(line), addr(addr) { __builtin_trap() /* STUB: not implemented */; }

fastring Flag::set_value(const fastring& v) { __builtin_trap() /* STUB: not implemented */; }

template<typename T>
fastring int2str(T t) { __builtin_trap() /* STUB: not implemented */; }

fastring Flag::get_value() const { __builtin_trap() /* STUB: not implemented */; }

inline const char* Flag::type() const { __builtin_trap() /* STUB: not implemented */; }

inline void Flag::print() const { __builtin_trap() /* STUB: not implemented */; }

void Mod::add_flag(
    char iden, const char* name, const char* value, const char* help, 
    const char* file, int line, void* addr, const char* alias) { __builtin_trap() /* STUB: not implemented */; }

inline Flag* Mod::find_flag(const char* name) { __builtin_trap() /* STUB: not implemented */; }

fastring Mod::alias(const char* name, const char* new_name) { __builtin_trap() /* STUB: not implemented */; }

fastring Mod::set_flag_value(const char* name, const fastring& value) { __builtin_trap() /* STUB: not implemented */; }

// set_bool_flags("abc"):  -abc -> true  or  -a, -b, -c -> true
fastring Mod::set_bool_flags(const char* name) { __builtin_trap() /* STUB: not implemented */; }

// print flags not in co
void Mod::print_flags() { __builtin_trap() /* STUB: not implemented */; }

void Mod::print_all_flags() { __builtin_trap() /* STUB: not implemented */; }

inline void Mod::print_help() { __builtin_trap() /* STUB: not implemented */; }

// add quotes to string if necessary
void format_str(fastring& s) { __builtin_trap() /* STUB: not implemented */; }

void Mod::make_config(const fastring& exe) { __builtin_trap() /* STUB: not implemented */; }

// @kv:  for -a=b, or -a b, or a=b
// @k:   for -a, -xyz
// return non-flag elements (etc. hello, -8, -8k, -, --, --- ...)
co::vector<fastring> Mod::analyze_args(
    const co::vector<fastring>& args, co::map<fastring, fastring>& kv, co::vector<fastring>& k 
) { __builtin_trap() /* STUB: not implemented */; }

co::vector<fastring> Mod::parse_commandline(int argc, char** argv) { __builtin_trap() /* STUB: not implemented */; }

void remove_quotes_and_comments(fastring& s) { __builtin_trap() /* STUB: not implemented */; }

fastring getline(co::vector<fastring>& lines, size_t& n) { __builtin_trap() /* STUB: not implemented */; }

void Mod::parse_config(const fastring& config) { __builtin_trap() /* STUB: not implemented */; }

void add_flag(
    char iden, const char* name, const char* value, const char* help, 
    const char* file, int line, void* addr, const char* alias
) { __builtin_trap() /* STUB: not implemented */; }

} // namespace xx

co::vector<fastring> parse(int argc, char** argv) { __builtin_trap() /* STUB: not implemented */; }

void parse(const fastring& path) { __builtin_trap() /* STUB: not implemented */; }

fastring set_value(const char* name, const fastring& value) { __builtin_trap() /* STUB: not implemented */; }

fastring alias(const char* name, const char* new_name) { __builtin_trap() /* STUB: not implemented */; }

} // namespace flag
