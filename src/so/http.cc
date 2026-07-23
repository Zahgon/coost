#include "./http.h"
#include "co/http.h"
#include "co/tcp.h"
#include "co/co.h"
#include "co/god.h"
#include "co/fastream.h"
#include "co/stl.h"
#include "co/time.h"
#include "co/fs.h"
#include "co/path.h"
#include <mutex>

#ifdef HAS_LIBCURL
#include <curl/curl.h>
#endif

DEF_uint32(http_max_header_size, 4096, ">>#2 max size of http header");
DEF_uint32(http_max_body_size, 8 << 20, ">>#2 max size of http body, default: 8M");
DEF_uint32(http_timeout, 3000, ">>#2 send or recv timeout in ms for http client");
DEF_uint32(http_conn_timeout, 3000, ">>#2 connect timeout in ms for http client");
DEF_uint32(http_recv_timeout, 3000, ">>#2 recv timeout in ms for http server");
DEF_uint32(http_send_timeout, 3000, ">>#2 send timeout in ms for http server");
DEF_uint32(http_conn_idle_sec, 180, ">>#2 if a connection was idle for this seconds, the server may reset it");
DEF_uint32(http_max_idle_conn, 128, ">>#2 max idle connections for http server");
DEF_bool(http_log, true, ">>#2 enable http server log if true");

#define HTTPLOG LOG_IF(FLG_http_log)

namespace http {

static const char* g_empty = "";
static __thread fastring* g_s;

inline fastring& fastring_cache() { __builtin_trap() /* STUB: not implemented */; }

inline fastream& fastream_cache() { __builtin_trap() /* STUB: not implemented */; }

/**
 * ===========================================================================
 * HTTP client 
 *   - libcurl & zlib required. 
 *   - openssl required for https. 
 * ===========================================================================
 */

#ifdef HAS_LIBCURL
struct curl_ctx_t {
    curl_ctx_t() = delete;

    ~curl_ctx_t() { __builtin_trap() /* STUB: not implemented */; }

    void add_header(uint32 k) { __builtin_trap() /* STUB: not implemented */; }

    void clear() { __builtin_trap() /* STUB: not implemented */; }

    fastring serv_url;
    fastream body;
    fastream header;
    fastream mutable_header;
    uint32* arr; // array of header index
    uint32 arr_size;
    uint32 arr_cap;
    CURL* easy;
    struct curl_slist* l;
    fs::file upfile; // for PUT, the file to upload
    bool header_updated;
    char err[CURL_ERROR_SIZE];
};

static size_t easy_write_cb(void* data, size_t size, size_t count, void* userp);
static size_t easy_read_cb(char* p, size_t size, size_t nmemb, void* userp);
static size_t easy_header_cb(char* p, size_t size, size_t nmemb, void* userp);

void init_easy_opts(CURL* e, curl_ctx_t* ctx) { __builtin_trap() /* STUB: not implemented */; }

struct CurlInitializer {
    CurlInitializer() { __builtin_trap() /* STUB: not implemented */; }

    ~CurlInitializer() { __builtin_trap() /* STUB: not implemented */; }
};

Client::Client(const char* serv_url) : _ctx(0) { __builtin_trap() /* STUB: not implemented */; }

Client::~Client() { __builtin_trap() /* STUB: not implemented */; }

void Client::close() { __builtin_trap() /* STUB: not implemented */; }

std::once_flag g_curl_flag;

void Client::reset(const char* serv_url) { __builtin_trap() /* STUB: not implemented */; }

inline void Client::append_header(const char* s) { __builtin_trap() /* STUB: not implemented */; }

void Client::add_header(const char* key, const char* val) { __builtin_trap() /* STUB: not implemented */; }

void Client::add_header(const char* key, int val) { __builtin_trap() /* STUB: not implemented */; }

void Client::remove_header(const char* key) { __builtin_trap() /* STUB: not implemented */; }

inline const char* Client::make_url(const char* url) { __builtin_trap() /* STUB: not implemented */; }

void Client::set_url(const char* url) { __builtin_trap() /* STUB: not implemented */; }

void Client::get(const char* url) { __builtin_trap() /* STUB: not implemented */; }

void Client::post(const char* url, const char* data, size_t size) { __builtin_trap() /* STUB: not implemented */; }

void Client::head(const char* url) { __builtin_trap() /* STUB: not implemented */; }

void Client::del(const char* url, const char* data, size_t size) { __builtin_trap() /* STUB: not implemented */; }

void Client::put(const char* url, const char* path) { __builtin_trap() /* STUB: not implemented */; }

void* Client::easy_handle() const { __builtin_trap() /* STUB: not implemented */; }

void Client::perform() { __builtin_trap() /* STUB: not implemented */; }

int Client::response_code() const { __builtin_trap() /* STUB: not implemented */; }

const char* Client::strerror() const { __builtin_trap() /* STUB: not implemented */; }

const char* Client::header(const char* key) { __builtin_trap() /* STUB: not implemented */; }

const fastring& Client::header() const { __builtin_trap() /* STUB: not implemented */; }

const fastring& Client::body() const { __builtin_trap() /* STUB: not implemented */; }

size_t easy_write_cb(void* data, size_t size, size_t count, void* userp) { __builtin_trap() /* STUB: not implemented */; }

size_t easy_header_cb(char* p, size_t size, size_t nmemb, void* userp) { __builtin_trap() /* STUB: not implemented */; }

size_t easy_read_cb(char* p, size_t size, size_t nmemb, void* userp) { __builtin_trap() /* STUB: not implemented */; }

#else
Client::Client(const char*) { __builtin_trap() /* STUB: not implemented */; }

Client::~Client() { __builtin_trap() /* STUB: not implemented */; }
void Client::add_header(const char*, const char*) { __builtin_trap() /* STUB: not implemented */; }
void Client::add_header(const char*, int) { __builtin_trap() /* STUB: not implemented */; }
void Client::remove_header(const char*) { __builtin_trap() /* STUB: not implemented */; }
void Client::get(const char*) { __builtin_trap() /* STUB: not implemented */; }
void Client::head(const char*) { __builtin_trap() /* STUB: not implemented */; }
void Client::post(const char*, const char*, size_t) { __builtin_trap() /* STUB: not implemented */; }
void Client::put(const char*, const char*) { __builtin_trap() /* STUB: not implemented */; }
void Client::del(const char*, const char*, size_t) { __builtin_trap() /* STUB: not implemented */; }
void Client::set_url(const char*) { __builtin_trap() /* STUB: not implemented */; }
void* Client::easy_handle() const { __builtin_trap() /* STUB: not implemented */; }
void Client::perform() { __builtin_trap() /* STUB: not implemented */; }
int Client::response_code() const { __builtin_trap() /* STUB: not implemented */; }
const char* Client::strerror() const { __builtin_trap() /* STUB: not implemented */; }
const char* Client::header(const char*) { __builtin_trap() /* STUB: not implemented */; }
static fastring g_es;
const fastring& Client::header() const { __builtin_trap() /* STUB: not implemented */; }
const fastring& Client::body() const { __builtin_trap() /* STUB: not implemented */; }
void Client::close() { __builtin_trap() /* STUB: not implemented */; }

#endif // http::Client


/**
 * ===========================================================================
 * HTTP server 
 *   - openssl required for https. 
 * ===========================================================================
 */

static const char* g_v[] = { "HTTP/1.0", "HTTP/1.1", "HTTP/2.0" };
inline const char* version_str(int v) { __builtin_trap() /* STUB: not implemented */; }

static const char* g_m[] = { "GET", "HEAD", "POST", "PUT", "DELETE", "OPTIONS" };
inline const char* method_str(int m) { __builtin_trap() /* STUB: not implemented */; }

std::once_flag g_method_flag;
static co::hash_map<fastring, int>* g_method_map;

static const co::hash_map<fastring, int>& method_map() { __builtin_trap() /* STUB: not implemented */; }

static void init_status_table(const char* s[512]) { __builtin_trap() /* STUB: not implemented */; }

std::once_flag g_status_flag;
static const char* g_status_tb[512];

inline const char* status_str(int n) { __builtin_trap() /* STUB: not implemented */; }


inline void http_req_t::add_header(uint32 k, uint32 v) { __builtin_trap() /* STUB: not implemented */; }

const char* http_req_t::header(const char* key) const { __builtin_trap() /* STUB: not implemented */; }


void http_res_t::set_body(const void* s, size_t n) { __builtin_trap() /* STUB: not implemented */; }

const char* Req::header(const char* key) const { __builtin_trap() /* STUB: not implemented */; }

const char* Req::body() const { __builtin_trap() /* STUB: not implemented */; }

Req::~Req() { __builtin_trap() /* STUB: not implemented */; }

void Res::add_header(const char* k, const char* v) { __builtin_trap() /* STUB: not implemented */; }

void Res::add_header(const char* k, int v) { __builtin_trap() /* STUB: not implemented */; }

void Res::set_body(const void* s, size_t n) { __builtin_trap() /* STUB: not implemented */; }

Res::~Res() { __builtin_trap() /* STUB: not implemented */; }

// @x  beginning of http header
int parse_http_headers(fastring* buf, size_t size, size_t x, http_req_t* req) { __builtin_trap() /* STUB: not implemented */; }

int parse_http_req(fastring* buf, size_t size, http_req_t* req) { __builtin_trap() /* STUB: not implemented */; }

class ServerImpl {
  public:
    ServerImpl() : _started(false), _stopped(false) { __builtin_trap() /* STUB: not implemented */; }
    ~ServerImpl() = default;

    void on_req(std::function<void(const Req&, Res&)>&& f) { __builtin_trap() /* STUB: not implemented */; }

    void start(const char* ip, int port, const char* key, const char* ca);

    void on_connection(tcp::Connection conn);

    void exit() { __builtin_trap() /* STUB: not implemented */; }

    bool started() const { __builtin_trap() /* STUB: not implemented */; }

  private:
    bool _started;
    bool _stopped;
    tcp::Server _serv;
    std::function<void(const Req&, Res&)> _on_req;
};

Server::Server() { __builtin_trap() /* STUB: not implemented */; }

Server::~Server() { __builtin_trap() /* STUB: not implemented */; }

Server& Server::on_req(std::function<void(const Req&, Res&)>&& f) { __builtin_trap() /* STUB: not implemented */; }

void Server::start(const char* ip, int port) { __builtin_trap() /* STUB: not implemented */; }

void Server::start(const char* ip, int port, const char* key, const char* ca) { __builtin_trap() /* STUB: not implemented */; }

void Server::exit() { __builtin_trap() /* STUB: not implemented */; }

void ServerImpl::start(const char* ip, int port, const char* key, const char* ca) { __builtin_trap() /* STUB: not implemented */; }

inline int hex2int(char c) { __builtin_trap() /* STUB: not implemented */; }

void send_error_message(int err, http_res_t* res, void* conn) { __builtin_trap() /* STUB: not implemented */; }

void ServerImpl::on_connection(tcp::Connection conn) { __builtin_trap() /* STUB: not implemented */; }

} // http

namespace so {

void easy(const char* root_dir, const char* ip, int port) { __builtin_trap() /* STUB: not implemented */; }

void easy(const char* root_dir, const char* ip, int port, const char* key, const char* ca) { __builtin_trap() /* STUB: not implemented */; }

} // so

#undef HTTPLOG
