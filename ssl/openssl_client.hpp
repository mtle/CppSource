// OpenSSL client
#ifndef OPENSSL_CLIENT_HPP
#define OPENSSL_CLIENT_HPP

#include "openssl_common.hpp"
#include "typedefs.hpp"

class SSLClient
{
  public:
    SSLClient();
    SSLClient(const char* hn, const char* pt);
    ~SSLClient() noexcept;

    void connect();
    void send(const char* data);

  private:
    int recvPacket() const;
    int sendPacket(const char* buf) const;

  private:
    SSL_uptr ssl;
    SOCKET sockfd = INVALID_SOCKET;
    const char* hostname;
    const char* port;
};


SSLClient::SSLClient() : ssl(SSL_new(SSL_CTX_new(TLS_client_method())), SSL_free)
{
  assert(ssl);
}
SSLClient::SSLClient(const char* hn, const char* pt)
    : ssl(SSL_new(SSL_CTX_new(TLS_client_method())), SSL_free)
      , hostname(hn), port(pt)
{
  assert(ssl);
}
SSLClient::~SSLClient() noexcept
{
  std::cout << "\n~SSLClient was called\n";
  if (sockfd != INVALID_SOCKET)
    CLOSESOCKET(sockfd);
}

void SSLClient::connect()
{
  try
  {
    sockfd = openConnection(hostname, port);

    // initialize OpenSSL
    SSL_library_init();
    SSLeay_add_ssl_algorithms();
    SSL_load_error_strings();

    SSL_set_fd(ssl.get(), sockfd);
    const int ec = SSL_connect(ssl.get());
    if (ec < 1)
    {
      std::cerr << "Error creating SSL connection.  err=0x" << std::hex << ec << std::endl;
      log_ssl();
      throw std::runtime_error("SSL: cannot create a SSL connection");
    }

  }
  catch (const HostAddrInfoException& e)
  {
    std::cerr << "\n\n== HostAddrInfoEx: " << e.what() << ", ec=" << e.ecode() << std::endl;
    throw;
  }
  catch (const WSAException& e)
  {
    std::cerr << "\n\n== WSAEx: " << e.what() << ", ec=" << e.ecode() << std::endl;
    throw;
  }
  catch (const SSLEx& e)
  {
    std::cerr << "\nSSLEx: " << e.what() << ", ec=" << e.ecode() << std::endl;
    throw;
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    throw;
  }
}

void SSLClient::send(const char* data)
{
	sendPacket(data);
	recvPacket();
}

int SSLClient::recvPacket() const
{
	constexpr int max_len = 100;
	int len = 0, num_read;
	char* buf = (char*)OPENSSL_zalloc(max_len);
	while ((num_read = SSL_read(ssl.get(), buf, max_len)) > 0)
	{
		buf[num_read] = '\0';
		std::cout << buf << '\n';
	};
	if (len < 0) {
		int err = SSL_get_error(ssl.get(), len);
		switch (err)
		{
			case SSL_ERROR_WANT_READ:
				return 0;
			case SSL_ERROR_WANT_WRITE:
				return 0;
			case SSL_ERROR_ZERO_RETURN:
			case SSL_ERROR_SYSCALL :
			case SSL_ERROR_SSL:
			default:
				return -1;
		}
	}
	OPENSSL_free(buf);
	return len;
}

int SSLClient::sendPacket(const char* buf) const
{
	const int len = SSL_write(ssl.get(), buf, strlen(buf));
	if (len < 0) {
		const int err = SSL_get_error(ssl.get(), len);
		switch (err) {
			case SSL_ERROR_WANT_WRITE:
				return 0;
			case SSL_ERROR_WANT_READ:
				return 0;
			case SSL_ERROR_ZERO_RETURN:
			case SSL_ERROR_SYSCALL:
			case SSL_ERROR_SSL:
			default:
				return -1;
		}
	}
	return len;
}

void test_client(const char* hostname, const char* port)
{
  try
  {
    SSLClient sslCli(hostname, port);
    sslCli.connect();
    // Send message to server
    char buffer[] = "Hello, server!";
  }
  catch (const std::exception &e)
  {
    std::cerr << e.what() << '\n';
  }
}

/*
void test_client(const char* hostname, const char* port)
{
    try
    {
        SSLClient sslCli(hostname, port);
        sslCli.connect();
        // Send message to server
        char buffer[] = "Hello, server!";
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
    }
}
*/

#endif // ifndef OPENSSL_CLIENT_HPP
