#ifndef OPENSSL_HPP
#define OPENSSL_HPP

#include <iostream>
#include <string>
#include <cassert>
#include <memory>
#include <openssl/pem.h>
#include <openssl/x509.h>
//#include <openssl/x509v3.h>
#include <openssl/asn1.h>
#include <openssl/bio.h>
#include <openssl/conf.h>
#include <openssl/err.h>
#include <openssl/ssl.h>
#include "typedefs.hpp"
#if defined (_WIN64) || defined (_WIN32)
#include <winsock2.h>
#include <ws2tcpip.h>
// Need to link with Ws2_32.lib
#pragma comment(lib,"WS2_32.lib")
#else
#include <netinet/in.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif

#if defined (_WIN64) || defined (_WIN32)
//Windows already defines SOCKET
#define ISVALIDSOCKET(s) ((s) != INVALID_SOCKET)
#define CLOSESOCKET(s) closesocket(s)
#define GETSOCKETERRNO() (WSAGetLastError())
#else
#define SOCKET int
#define ISVALIDSOCKET(s) ((s) >= 0)
#define CLOSESOCKET(s) close(s)
#define GETSOCKETERRNO() (errno)
#endif

using EVP_CIPHER_CTX_uptr = std::unique_ptr<EVP_CIPHER_CTX, decltype(&EVP_CIPHER_CTX_free)>;
using SSL_CTX_uptr = std::unique_ptr<SSL_CTX, decltype(&SSL_CTX_free)>;
using X509_uptr = std::unique_ptr<X509, decltype(&X509_free)>;
using SSL_uptr = std::unique_ptr<SSL, decltype(&SSL_free)>;
using EVP_PKEY_uptr = std::unique_ptr<EVP_PKEY, decltype(&EVP_PKEY_free)>;
using BIO_uptr = std::unique_ptr<BIO, decltype(&BIO_free)>;

namespace
{
void log_ssl()
{
	int err;
	while (err = ERR_get_error())
	{
		char* str = ERR_error_string(err, 0);
		if (!str)
			return;
		printf(str);
		printf("\n");
		fflush(stdout);
	}
}
}

namespace TESTOPENSSL
{
class TestOpenssl
{
public:
	TestOpenssl(std::string& pubcert, std::string& privkey)
		: pubcert_filename(pubcert), privkey_filename(privkey)
		, stdoutbio(BIO_new_fp(stdout, BIO_NOCLOSE), BIO_free)
		, x509(nullptr, X509_free)
		, privkey(nullptr, EVP_PKEY_free)
		, pubkey(nullptr, EVP_PKEY_free)
		, encrypt_private_key_pwd(nullptr)
	{}
	int verify_signature(const char* cert_pem, const char* intermediate_pem)
	{
		BIO_uptr b(BIO_new(BIO_s_mem()), BIO_free);
		BIO_puts(b.get(), intermediate_pem);
		X509_uptr issuer(PEM_read_bio_X509(b.get(), NULL, NULL, NULL), X509_free);
		EVP_PKEY_uptr signing_key(X509_get_pubkey(issuer.get()), EVP_PKEY_free);

		b.reset(BIO_new(BIO_s_mem()));
		BIO_puts(b.get(), cert_pem);
		X509_uptr x509(PEM_read_bio_X509(b.get(), NULL, NULL, NULL), X509_free);

		return X509_verify(x509.get(), signing_key.get());
	}
	void print_private_key() const
	{
		//return print_private_key_impl();
	}
	void print_certificate() const
	{
		return print_certificate_impl();
	}

	void init()
	{
		assert(!pubcert_filename.empty() && !privkey_filename.empty());
		load_certificate();
		load_privatekey();
	}

private:
	void load_certificate()
	{
		BIO_uptr in(BIO_new(BIO_s_file()), BIO_free);
		std::cout << "Loading cert file: " << pubcert_filename << std::endl;
		assert(BIO_read_filename(in.get(), pubcert_filename.c_str()) > 0);

		// Create an openssl certificate from the BIO
		x509.reset(PEM_read_bio_X509(
			in.get(),	// BIO*/FILE* to read from
			NULL,		// pointer to X509 structure - can be null
			NULL,		// password callback - can be NULL
			(void*)encrypt_private_key_pwd // parameter passed to callback or password if callback is NULL
		));
		assert(x509);
		pubkey.reset(X509_get_pubkey(x509.get()));
		assert(pubkey);
	}
	void load_privatekey()
	{
		BIO_uptr in(BIO_new(BIO_s_file()), BIO_free);
		std::cout << "Loading private key file: " << privkey_filename << std::endl;
		assert(BIO_read_filename(in.get(), privkey_filename.c_str()) > 0);
		privkey.reset(PEM_read_bio_PrivateKey(
			in.get(),	// BIO*/FILE* to read from
			NULL,		// pointer to EVP_PKEY structure - can be null
			NULL,		// password callback - can be NULL
			(void*)encrypt_private_key_pwd // parameter passed to callback or password if callback is NULL
		));
		assert(privkey);
	}
	void print_certificate_impl() const
	{
		// Create a BIO to hold info from the cert
		BIO_uptr output_bio(BIO_new(BIO_s_mem()), BIO_free);

		// Get the full human readable representation of the certificate
		X509_print_ex(output_bio.get(), x509.get(), 0, 0);

		// Put the contents of the BIO into a cpp string
		const UINT64 num_write = BIO_number_written(output_bio.get());
		void* cert_details = OPENSSL_zalloc(1 + num_write);
		BIO_read(output_bio.get(), (void*)cert_details, num_write);
		BIO_reset(output_bio.get());

		// send to stdout
		BIO* bOut = stdoutbio.get();
		BIO_printf(bOut, "\n== Certificate details:\n");
		//BIO_printf(bOut, "\n========================================");
		BIO_printf(bOut, static_cast<const char*>(cert_details));
		BIO_printf(bOut, "== END\n");
		OPENSSL_free(cert_details);

		//Subject
		BIO_printf(bOut, "\n== Subject:\n");
		X509_NAME_print(bOut, X509_get_subject_name(x509.get()), 0);
		BIO_printf(bOut, "\n");

		//Issuer
		BIO_printf(bOut, "\n== Issuer:\n");
		X509_NAME_print(bOut, X509_get_issuer_name(x509.get()), 0);
		BIO_printf(bOut, "\n");

		//Public Key
		EVP_PKEY_uptr pkey(X509_get_pubkey(x509.get()), EVP_PKEY_free);
		BIO_printf(bOut, "\n== Public key:\n");
		EVP_PKEY_print_public(bOut, pkey.get(), 0, NULL);
		BIO_printf(bOut, "\n");

		//Signature
		const ASN1_BIT_STRING* psig;
		const X509_ALGOR* alg;
		X509_get0_signature(&psig, &alg, x509.get());
		BIO_printf(bOut, "\n== Signature:\n");
		X509_signature_print(bOut, alg, psig);
		BIO_printf(bOut, "\n");

		BIO_flush(bOut);
	}
	void get_cert_info(const char* cert_pem)
	{
		BIO_uptr bIn(BIO_new(BIO_s_mem()), BIO_free);
		BIO_puts(bIn.get(), cert_pem);
		X509_uptr x509_ptr(PEM_read_bio_X509(bIn.get(), NULL, NULL, NULL), X509_free);
		X509* x509 = x509_ptr.get();
		const UINT64 num_read = BIO_number_read(bIn.get());

		BIO_uptr bio_out(BIO_new_fp(stdout, BIO_NOCLOSE), BIO_free);
		BIO* bOut = bio_out.get();
		const UINT64 num_write = BIO_number_written(bOut);
	}
private:
	const std::string pubcert_filename;
	const std::string privkey_filename;
	BIO_uptr stdoutbio;
	X509_uptr x509;
	EVP_PKEY_uptr privkey;
	EVP_PKEY_uptr pubkey;
	const char* encrypt_private_key_pwd;
};

int test_openssl(int argc, char** argv)
{
    OpenSSL_add_all_algorithms();
    OpenSSL_add_all_ciphers();
    OpenSSL_add_all_digests();
	SSL_load_error_strings();
	SSL_library_init();

    //
    // Read the certificate contents from disk
    //
    if (argc < 3)
    {
        std::cout << "Missing filename(s)" << std::endl;
        return -1;
    }

	std::string cert(argv[1]);
    std::string key(argv[2]);
	std::cout << "\nfile: " << cert << '\n';
	std::cout << "\nfile: " << key << '\n';

	TestOpenssl ssl(cert, key);
	ssl.init();
	ssl.print_certificate();

    std::cout << std::endl;
	return 0;
}

int test_sock()
{
// initialize OpenSSL
	SSLeay_add_ssl_algorithms();
	SSL_load_error_strings();

	SOCKET sockfd;

#if defined (_WIN64) || defined (_WIN32)
	WSADATA wsaData;
	if (WSAStartup(0x0202/*MAKEWORD(2, 2)*/, &wsaData))
	{
		std::cout << "WSAStartup error" << std::endl;
		return 0;
	}

	sockfd = WSASocket(AF_INET, SOCK_STREAM, 0, NULL, 0, 0);
#else
	sockfd = socket(AF_INET, SOCK_STREAM, 0);
#endif
    if (!ISVALIDSOCKET(sockfd))
    {
		std::cout << "Err: can't open socket" << std::endl;
		return 0;
    }

	// Set up server address and port
	sockaddr_in serverAddr;
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_port = htons(27015);
#if defined (_WIN64) || defined (_WIN32)
	serverAddr.sin_addr.S_un.S_addr = inet_addr("127.0.0.1");
#else
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);
#endif

	// Connect to server
#if defined (_WIN64) || defined (_WIN32)
	if (connect(sockfd, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR)
#else
	if (connect(sockfd, (sockaddr*)&serverAddr, sizeof(serverAddr)) < 0)
#endif
    {
		// Handle error
		std::cout << "connect error" << std::endl;
		return 0;
	}

	// Send message to server
	char buffer[] = "Hello, server!";
	send(sockfd, buffer, strlen(buffer), 0);

	// Receive response from server
	char response[1024];
	recv(sockfd, response, 1024, 0);
	printf("Received response: %s\n", response);

	// Close socket
	CLOSESOCKET(sockfd);

	// Clean up
#if defined (_WIN64) || defined (_WIN32)
	WSACleanup();
#endif

	return 0;
}

// OpenSSL client
class SSLClient
{
public:
	SSLClient() : ssl(SSL_new(SSL_CTX_new(TLS_client_method())), SSL_free)
	{
		assert(ssl);
	}
	~SSLClient() noexcept { std::cout << "\n~SSLClient was called\n"; }

	int connect(const char* srv_addr, UINT16 port)
	{
		// Create socket descriptor
		struct sockaddr_in server_addr;
		memset(&server_addr, 0, sizeof(server_addr));
		server_addr.sin_family = AF_INET;
		server_addr.sin_port = htons(port);
		inet_pton(AF_INET, srv_addr, &server_addr.sin_addr);

#if defined (_WIN64) || defined (_WIN32)
		// Initialize WSA variables
		WSADATA wsaData;
		int wsaerr;
		WORD wVersionRequested = MAKEWORD(2, 2);
		assert (0 == WSAStartup(wVersionRequested, &wsaData));
		// Check for initialization success
		std::cout << "The Winsock dll found" << std::endl;
		std::cout << "The status: " << wsaData.szSystemStatus << std::endl;

		//const int sockfd = WSASocket(AF_INET, SOCK_STREAM, IPPROTO_TCP, NULL, 0, 0);
#endif
		const int sockfd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
		if (sockfd <= 0)
		{
			std::cout << "Error creating socket. sockfd=" << sockfd << std::endl;
#if defined (_WIN64) || defined (_WIN32)
			WSACleanup();
#endif
			throw std::runtime_error("can not create a socket");
		}

		// initialize OpenSSL
		SSL_library_init();
		SSLeay_add_ssl_algorithms();
		SSL_load_error_strings();

		SSL_set_fd(ssl.get(), sockfd);
		const int err = SSL_connect(ssl.get());
		if (err < 1) {
			printf("Error creating SSL connection.  err=%x\n", err);
			log_ssl();
			fflush(stdout);
			throw std::runtime_error("can not create a SSL connection");
		}
		return sockfd;
	}
	void send(const char* data)
	{
		sendPacket(data);
		recvPacket();
	}
private:
	int recvPacket() const
	{
		constexpr int max_len = 100;
		int len = 0, num_read;
		char *buf = (char*)OPENSSL_zalloc(max_len);
		while ((num_read = SSL_read(ssl.get(), buf, max_len)) > 0)
		{
			buf[num_read] = '\0';
			printf("%s\n", buf);
			//        fprintf(fp, "%s",buf);
		};
		if (len < 0) {
			int err = SSL_get_error(ssl.get(), len);
			if (err == SSL_ERROR_WANT_READ)
				return 0;
			if (err == SSL_ERROR_WANT_WRITE)
				return 0;
			if (err == SSL_ERROR_ZERO_RETURN || err == SSL_ERROR_SYSCALL || err == SSL_ERROR_SSL)
				return -1;
		}
		OPENSSL_free(buf);
		return len;
	}

	int sendPacket(const char* buf) const
	{
		int len = SSL_write(ssl.get(), buf, strlen(buf));
		if (len < 0) {
			int err = SSL_get_error(ssl.get(), len);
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
private:
	SSL_uptr ssl;
};

} //end namespace TESTOPENSSL
#endif
