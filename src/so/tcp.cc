#include "co/co.h"
#include "co/god.h"
#include "co/mem.h"
#include "co/tcp.h"
#include "co/ssl.h"
#include "co/log.h"
#include "co/str.h"
#include "co/time.h"
#include "co/defer.h"

DEF_int32(ssl_handshake_timeout, 3000, ">>#2 ssl handshake timeout in ms");

namespace tcp {

class Conn {
  public:
    Conn() = default;
    virtual ~Conn() = default;

    virtual int recv(void* buf, int n, int ms) = 0;
    virtual int recvn(void* buf, int n, int ms) = 0;
    virtual int send(const void* buf, int n, int ms) = 0;

    virtual int close(int ms) = 0;
    virtual int reset(int ms) = 0;

    virtual int socket() = 0;
    virtual const char* strerror() = 0;
};

class TcpConn : public Conn {
  public:
    TcpConn(int sock) : _sock(sock) { __builtin_trap() /* STUB: not implemented */; }
    virtual ~TcpConn() { __builtin_trap() /* STUB: not implemented */; }

    virtual int recv(void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

    virtual int recvn(void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

    virtual int send(const void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

    virtual int close(int ms) { __builtin_trap() /* STUB: not implemented */; }

    virtual int reset(int ms) { __builtin_trap() /* STUB: not implemented */; }

    virtual int socket() { __builtin_trap() /* STUB: not implemented */; }

    virtual const char* strerror() { __builtin_trap() /* STUB: not implemented */; }

  private:
    int _sock;
};

class SSLConn : public Conn {
  public:
    SSLConn(ssl::S* s) : _s(s) { __builtin_trap() /* STUB: not implemented */; }
    virtual ~SSLConn() { __builtin_trap() /* STUB: not implemented */; }

    virtual int recv(void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

    virtual int recvn(void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

    virtual int send(const void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

    virtual int close(int ms) { __builtin_trap() /* STUB: not implemented */; }

    virtual int reset(int ms) { __builtin_trap() /* STUB: not implemented */; }

    virtual int socket() { __builtin_trap() /* STUB: not implemented */; }

    virtual const char* strerror() { __builtin_trap() /* STUB: not implemented */; }

  private:
    ssl::S* _s;
};

Connection::Connection(int sock) { __builtin_trap() /* STUB: not implemented */; }

Connection::Connection(void* s) { __builtin_trap() /* STUB: not implemented */; }

int Connection::socket() const { __builtin_trap() /* STUB: not implemented */; }

int Connection::recv(void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

int Connection::recvn(void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

int Connection::send(const void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

int Connection::close(int ms) { __builtin_trap() /* STUB: not implemented */; }

int Connection::reset(int ms) { __builtin_trap() /* STUB: not implemented */; }

const char* Connection::strerror() const { __builtin_trap() /* STUB: not implemented */; }

class ServerImpl {
  public:
    ServerImpl()
        : _started(false), _count(0), _fd((sock_t)-1), _connfd((sock_t)-1),
          _ssl_ctx(0), _status(0) { __builtin_trap() /* STUB: not implemented */; }

    ~ServerImpl() { __builtin_trap() /* STUB: not implemented */; }

    void on_connection(std::function<void(Connection)>&& cb) { __builtin_trap() /* STUB: not implemented */; }

    void on_exit(std::function<void()>&& cb) { __builtin_trap() /* STUB: not implemented */; }

    void start(const char* ip, int port, const char* key, const char* ca);
    void exit();
    bool started() const { __builtin_trap() /* STUB: not implemented */; }

    uint32 conn_num() const { __builtin_trap() /* STUB: not implemented */; }
    uint32 ref() { __builtin_trap() /* STUB: not implemented */; }

    void unref() { __builtin_trap() /* STUB: not implemented */; }

  private:
    void loop();
    void stop();
    void on_tcp_connection(sock_t sock);
    void on_ssl_connection(sock_t sock);

  private:
    fastring _ip;
    uint16 _port;
    bool _started;
    uint32 _count; // refcount
    sock_t _fd;
    sock_t _connfd;
    std::function<void(Connection)> _conn_cb;
    std::function<void()> _exit_cb;
    std::function<void(sock_t)> _on_sock;
    void* _ssl_ctx;
    int _status;
    int _addrlen;
    union {
        struct sockaddr_in  v4;
        struct sockaddr_in6 v6;
    } _addr;
};

void ServerImpl::start(const char* ip, int port, const char* key, const char* ca) { __builtin_trap() /* STUB: not implemented */; }

void ServerImpl::exit() { __builtin_trap() /* STUB: not implemented */; }

void ServerImpl::stop() { __builtin_trap() /* STUB: not implemented */; }

/**
 * the server loop 
 *   - It listens on a port and waits for connections. 
 *   - When a connection is accepted, it will start a new coroutine and call 
 *     the connection callback to handle the connection. 
 */
void ServerImpl::loop() { __builtin_trap() /* STUB: not implemented */; }

void ServerImpl::on_tcp_connection(sock_t fd) { __builtin_trap() /* STUB: not implemented */; }

void ServerImpl::on_ssl_connection(sock_t fd) { __builtin_trap() /* STUB: not implemented */; }

Server::Server() { __builtin_trap() /* STUB: not implemented */; }

Server::~Server() { __builtin_trap() /* STUB: not implemented */; }

Server& Server::on_connection(std::function<void(Connection)>&& f) { __builtin_trap() /* STUB: not implemented */; }

Server& Server::on_exit(std::function<void()>&& cb) { __builtin_trap() /* STUB: not implemented */; }

uint32 Server::conn_num() const { __builtin_trap() /* STUB: not implemented */; }

void Server::start(const char* ip, int port, const char* key, const char* ca) { __builtin_trap() /* STUB: not implemented */; }

void Server::exit() { __builtin_trap() /* STUB: not implemented */; }

// |ref(4)|len(4)|port(8)|ip|
// |ssl_ctx(void*)|ssl(void*)|ref(4)|len(4)|port(8)|ip|
Client::Client(const char* ip, int port, bool use_ssl)
    : _fd(-1), _use_ssl(use_ssl), _connected(false) { __builtin_trap() /* STUB: not implemented */; }

Client::Client(const Client& c)
    : _u(c._u), _fd(-1), _use_ssl(c._use_ssl), _connected(false) { __builtin_trap() /* STUB: not implemented */; }

Client::~Client() { __builtin_trap() /* STUB: not implemented */; }

int Client::recv(void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

int Client::recvn(void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

int Client::send(const void* buf, int n, int ms) { __builtin_trap() /* STUB: not implemented */; }

bool Client::bind(const char* ip, int port) { __builtin_trap() /* STUB: not implemented */; }

bool Client::connect(int ms) { __builtin_trap() /* STUB: not implemented */; }

void Client::disconnect() { __builtin_trap() /* STUB: not implemented */; }

const char* Client::strerror() const { __builtin_trap() /* STUB: not implemented */; }

} // tcp
