#include "co/json.h"
#include <algorithm>

namespace json {
namespace xx {

class Alloc {
  public:
    static const uint32 R = Array::R;
    static const uint32 N = 8192;
    Alloc() : _stack(), _ustack(32), _fs(256) { __builtin_trap() /* STUB: not implemented */; }

    void* alloc() { __builtin_trap() /* STUB: not implemented */; }

    void free(void* p) { __builtin_trap() /* STUB: not implemented */; }

    void* alloc(uint32 n) { __builtin_trap() /* STUB: not implemented */; }

    void free(void* p, uint32 n) { __builtin_trap() /* STUB: not implemented */; }

    Array& stack() { __builtin_trap() /* STUB: not implemented */; }
    Array& ustack() { __builtin_trap() /* STUB: not implemented */; }
    fastream& stream() { __builtin_trap() /* STUB: not implemented */; }
    Json& null() { __builtin_trap() /* STUB: not implemented */; }

  private:
    Array _a[4];
    Array _stack;
    Array _ustack;
    fastream _fs;
    Json _null;
};

static __thread Alloc* g_a;

inline Alloc& jalloc() { __builtin_trap() /* STUB: not implemented */; }

void* alloc() { __builtin_trap() /* STUB: not implemented */; }

char* alloc_string(const void* p, size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline void* alloc_array(void** p, uint32 n) { __builtin_trap() /* STUB: not implemented */; }

} // xx

using _H = Json::_H;
using _A = xx::Alloc;
typedef const char* S;
typedef void* void_ptr_t;
inline S find_quote(S b, S e) { __builtin_trap() /* STUB: not implemented */; }
inline S find_slash(S b, S e) { __builtin_trap() /* STUB: not implemented */; }

inline char* make_key(_A& a, const void* p, size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline char* make_key(_A& a, const char* p) { __builtin_trap() /* STUB: not implemented */; }

inline _H* make_string(_A& a, const void* p, size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline _H* make_bool(_A& a, bool v) { __builtin_trap() /* STUB: not implemented */; }
inline _H* make_int(_A& a, int64 v) { __builtin_trap() /* STUB: not implemented */; }
inline _H* make_double(_A& a, double v) { __builtin_trap() /* STUB: not implemented */; }
inline _H* make_object(_A& a) { __builtin_trap() /* STUB: not implemented */; }
inline _H* make_array(_A& a)  { __builtin_trap() /* STUB: not implemented */; }

// json parser
//   @b: beginning of the string
//   @e: end of the string
// return the current position, or NULL on any error
class Parser {
  public:
    Parser() : _a(xx::jalloc()) { __builtin_trap() /* STUB: not implemented */; }
    ~Parser() = default;

    bool parse(S b, S e, void_ptr_t& v);
    S parse_string(S b, S e, void_ptr_t& v);
    S parse_unicode(S b, S e, fastream& s);
    S parse_number(S b, S e, void_ptr_t& v);
    S parse_key(S b, S e, void_ptr_t& k);
    S parse_false(S b, S e, void_ptr_t& v);
    S parse_true(S b, S e, void_ptr_t& v);
    S parse_null(S b, S e, void_ptr_t& v);

  private:
    xx::Alloc& _a;
};

inline S Parser::parse_key(S b, S e, void_ptr_t& key) { __builtin_trap() /* STUB: not implemented */; }

inline S Parser::parse_false(S b, S e, void_ptr_t& v) { __builtin_trap() /* STUB: not implemented */; }

inline S Parser::parse_true(S b, S e, void_ptr_t& v) { __builtin_trap() /* STUB: not implemented */; }

inline S Parser::parse_null(S b, S e, void_ptr_t& v) { __builtin_trap() /* STUB: not implemented */; }

inline bool is_white_space(char c) { __builtin_trap() /* STUB: not implemented */; }

#if 1
#define skip_white_space(b, e) \
    if (++b < e && is_white_space(*b)) { \
        for (++b;;) { \
            if (b + 8 <= e) { \
                if (!is_white_space(b[0])) break; \
                if (!is_white_space(b[1])) { b += 1; break; } \
                if (!is_white_space(b[2])) { b += 2; break; } \
                if (!is_white_space(b[3])) { b += 3; break; } \
                if (!is_white_space(b[4])) { b += 4; break; } \
                if (!is_white_space(b[5])) { b += 5; break; } \
                if (!is_white_space(b[6])) { b += 6; break; } \
                if (!is_white_space(b[7])) { b += 7; break; } \
                b += 8; \
            } else { \
                if (b + 4 <= e) {\
                    if (!is_white_space(b[0])) break; \
                    if (!is_white_space(b[1])) { b += 1; break; } \
                    if (!is_white_space(b[2])) { b += 2; break; } \
                    if (!is_white_space(b[3])) { b += 3; break; } \
                    b += 4; \
                } \
                if (b == e || !is_white_space(b[0])) break; \
                if (b + 1 == e || !is_white_space(b[1])) { b += 1; break; } \
                if (b + 2 == e || !is_white_space(b[2])) { b += 2; break; } \
                b = e; break; \
            } \
        } \
    }
#else
#define skip_white_space(b, e) \
    while (++b < e && is_white_space(*b));
#endif

// This is a non-recursive implement of json parser.
// stack: |prev size|prev state|val|....
bool Parser::parse(S b, S e, void_ptr_t& val) { __builtin_trap() /* STUB: not implemented */; }

static int g_nifty_counter;
static char g_s2e_tb[256];
static char g_e2s_tb[256];
static char g_hex_tb[256];

namespace xx {

Initializer::Initializer() { __builtin_trap() /* STUB: not implemented */; }

} // xx

S Parser::parse_string(S b, S e, void_ptr_t& v) { __builtin_trap() /* STUB: not implemented */; }

inline const char* parse_hex(const char* b, const char* e, uint32& u) { __builtin_trap() /* STUB: not implemented */; }

// utf8:
//   0000 - 007F      0xxxxxxx            
//   0080 - 07FF      110xxxxx  10xxxxxx        
//   0800 - FFFF      1110xxxx  10xxxxxx  10xxxxxx    
//  10000 - 10FFFF    11110xxx  10xxxxxx  10xxxxxx  10xxxxxx
//
// \uXXXX
// \uXXXX\uYYYY
//   D800 <= XXXX <= DBFF
//   DC00 <= XXXX <= DFFF
S Parser::parse_unicode(S b, S e, fastream& s) { __builtin_trap() /* STUB: not implemented */; }

inline int64 str2int(S b, S e) { __builtin_trap() /* STUB: not implemented */; }

inline bool str2double(S b, double& d) { __builtin_trap() /* STUB: not implemented */; }

inline bool is_digit(char c) { __builtin_trap() /* STUB: not implemented */; }

S Parser::parse_number(S b, S e, void_ptr_t& v) { __builtin_trap() /* STUB: not implemented */; }

bool Json::parse_from(const char* s, size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline const char* find_escapse(const char* b, const char* e, char& c) { __builtin_trap() /* STUB: not implemented */; }

fastream& Json::_json2str(fastream& fs, bool debug, int mdp) const { __builtin_trap() /* STUB: not implemented */; }

// @indent:  4 spaces by default
// @n:       number of spaces to insert at the beginning for the current line
fastream& Json::_json2pretty(fastream& fs, int indent, int n, int mdp) const { __builtin_trap() /* STUB: not implemented */; }

bool Json::has_member(const char* key) const { __builtin_trap() /* STUB: not implemented */; }

Json& Json::operator[](const char* key) const { __builtin_trap() /* STUB: not implemented */; }

Json& Json::get(uint32 i) const { __builtin_trap() /* STUB: not implemented */; }

Json& Json::get(const char* key) const { __builtin_trap() /* STUB: not implemented */; }

void Json::remove(const char* key) { __builtin_trap() /* STUB: not implemented */; }

void Json::erase(const char* key) { __builtin_trap() /* STUB: not implemented */; }

Json& Json::_set(uint32 i) { __builtin_trap() /* STUB: not implemented */; }

Json& Json::_set(const char* key) { __builtin_trap() /* STUB: not implemented */; }

void Json::reset() { __builtin_trap() /* STUB: not implemented */; }

void* Json::_dup() const { __builtin_trap() /* STUB: not implemented */; }

Json::Json(std::initializer_list<Json> v) { __builtin_trap() /* STUB: not implemented */; }

Json array(std::initializer_list<Json> v) { __builtin_trap() /* STUB: not implemented */; }

Json object(std::initializer_list<Json> v) { __builtin_trap() /* STUB: not implemented */; }

} // json
