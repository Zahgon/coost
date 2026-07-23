#include "./http.h"
#include "co/http.h"
#include "co/rpc.h"
#include "co/tcp.h"
#include "co/co.h"
#include "co/mem.h"
#include "co/fastring.h"
#include "co/fastream.h"
#include "co/str.h"
#include "co/time.h"
#include "co/hash.h"

DEF_int32(rpc_max_msg_size, 8 << 20, ">>#2 max size of rpc message, default: 8M");
DEF_int32(rpc_recv_timeout, 3000, ">>#2 recv timeout in ms");
DEF_int32(rpc_send_timeout, 3000, ">>#2 send timeout in ms");
DEF_int32(rpc_conn_timeout, 3000, ">>#2 connect timeout in ms");
DEF_int32(rpc_conn_idle_sec, 180, ">>#2 connection may be closed if no data was recieved for n seconds");
DEF_int32(rpc_max_idle_conn, 128, ">>#2 max idle connections");
DEF_bool(rpc_log, true, ">>#2 enable rpc log if true");
DEC_uint32(http_max_header_size);

#define RPCLOG LOG_IF(FLG_rpc_log)

namespace rpc {

struct Header {
    uint16 flags; // reserved, 0
    uint16 magic; // 0x7777
    uint32 len;   // body len
}; // 8 bytes

static const uint16 kMagic = 0x7777;

inline void set_header(const void* header, uint32 msg_len) { __builtin_trap() /* STUB: not implemented */; }

class ServerImpl {
  public:
    static void ping(json::Json&, json::Json& res) { __builtin_trap() /* STUB: not implemented */; }

    ServerImpl() : _started(false), _stopped(false) { __builtin_trap() /* STUB: not implemented */; }

    ~ServerImpl() = default;

    void add_service(const std::shared_ptr<Service>& s) { __builtin_trap() /* STUB: not implemented */; }

    Service::Fun* find_method(const char* name) { __builtin_trap() /* STUB: not implemented */; }

    void on_connection(tcp::Connection conn);

    void start(const char* ip, int port, const char* url, const char* key, const char* ca) { __builtin_trap() /* STUB: not implemented */; }

    bool started() const { __builtin_trap() /* STUB: not implemented */; }

    void exit() { __builtin_trap() /* STUB: not implemented */; }

    void process(json::Json& req, json::Json& res);

  private:
    tcp::Server _tcp_serv;
    bool _started;
    bool _stopped;
    co::hash_map<const char*, std::shared_ptr<Service>> _services;
    co::hash_map<const char*, Service::Fun> _methods;
    fastring _url;
};

Server::Server() { __builtin_trap() /* STUB: not implemented */; }

Server::~Server() { __builtin_trap() /* STUB: not implemented */; }

Server& Server::add_service(const std::shared_ptr<Service>& s) { __builtin_trap() /* STUB: not implemented */; }

void Server::start(const char* ip, int port, const char* url, const char* key, const char* ca) { __builtin_trap() /* STUB: not implemented */; }

void Server::exit() { __builtin_trap() /* STUB: not implemented */; }

void ServerImpl::process(json::Json& req, json::Json& res) { __builtin_trap() /* STUB: not implemented */; }

using http::http_req_t;
using http::http_res_t;

void ServerImpl::on_connection(tcp::Connection conn) { __builtin_trap() /* STUB: not implemented */; }

class ClientImpl {
  public:
    ClientImpl(const char* ip, int port, bool use_ssl)
        : _tcp_cli(ip, port, use_ssl) { __builtin_trap() /* STUB: not implemented */; }

    ClientImpl(const ClientImpl& c)
        : _tcp_cli(c._tcp_cli) { __builtin_trap() /* STUB: not implemented */; }

    ~ClientImpl() = default;

    void call(const json::Json& req, json::Json& res);

    void close() { __builtin_trap() /* STUB: not implemented */; }

  private:
    tcp::Client _tcp_cli;
    fastream _fs;

    bool connect();
};

Client::Client(const char* ip, int port, bool use_ssl) { __builtin_trap() /* STUB: not implemented */; }

Client::Client(const Client& c) { __builtin_trap() /* STUB: not implemented */; }

Client::~Client() { __builtin_trap() /* STUB: not implemented */; }

void Client::call(const json::Json& req, json::Json& res) { __builtin_trap() /* STUB: not implemented */; }

void Client::close() { __builtin_trap() /* STUB: not implemented */; }

void Client::ping() { __builtin_trap() /* STUB: not implemented */; }

bool ClientImpl::connect() { __builtin_trap() /* STUB: not implemented */; }

void ClientImpl::call(const json::Json& req, json::Json& res) { __builtin_trap() /* STUB: not implemented */; }

} // rpc
