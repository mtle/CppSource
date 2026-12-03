#ifndef OPENSSL_COMMON_H
#define OPENSSL_COMMON_H

#include <iostream>
#include <string>
#include <cassert>
#include <memory>
#include <exception>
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
#define GETERRORCODE() (WSAGetLastError())
#define WSACLEANUP() WSACleanup()
#else // linux/unix
#define SOCKET int
#ifndef INVALID_SOCKET
#define INVALID_SOCKET -1
#endif
#define ISVALIDSOCKET(s) ((s) >= 0)
#define CLOSESOCKET(s) close(s)
#define GETERRORCODE() (errno)
#define WSACLEANUP() void()
#endif

using EVP_CIPHER_CTX_uptr = std::unique_ptr<EVP_CIPHER_CTX, decltype(&EVP_CIPHER_CTX_free)>;
using SSL_CTX_uptr = std::unique_ptr<SSL_CTX, decltype(&SSL_CTX_free)>;
using X509_uptr = std::unique_ptr<X509, decltype(&X509_free)>;
using SSL_uptr = std::unique_ptr<SSL, decltype(&SSL_free)>;
using EVP_PKEY_uptr = std::unique_ptr<EVP_PKEY, decltype(&EVP_PKEY_free)>;
using BIO_uptr = std::unique_ptr<BIO, decltype(&BIO_free)>;

//
// Custom exceptions
//
class SSLEx: public std::exception
{
public:
	SSLEx(int ec, const char* str) : code(ec), estr(str) { }
	const char* what() const noexcept override
	{
		return estr.c_str();
	}
	int ecode() const { return code; }
private:
	const std::string estr;
	const int code = 0;
};

class HostAddrInfoException : public std::exception
{
public:
	HostAddrInfoException(int ec, const char* str) : code(ec), estr(str) {}

	const char* what() const noexcept override
	{
		return estr.c_str();
	}
	int ecode() const { return code; }
private:
	const std::string estr;
	const int code = 0;
};

//#if defined (_WIN64) || defined (_WIN32)
class WSAException : public std::exception
{
public:
	WSAException(int ec, const char* str) : code(ec), estr(str) { }
	const char* what() const noexcept override
	{
		return estr.c_str();
	}
	int ecode() const { return code; }
private:
	const std::string estr;
	const int code = 0;
};
//#endif

namespace
{
void log_ssl()
{
	for (int err = ERR_get_error(); err != 0; err = ERR_get_error())
	{
		const char* str = ERR_error_string(err, 0);
		if (!str)
			return;
		std::cerr << str << std::endl;
	}
}

void print_addr_info(const struct addrinfo *ptr)
{
	const unsigned int ipbufferlength = 46;
	char ipstringbuffer[ipbufferlength];
	sockaddr_in* sockaddr_ipv4;
	sockaddr_in6* sockaddr_ipv6;
	// Retrieve each address and print out the hex bytes
	std::cout << "getaddrinfo response \n";
	std::cout << "\tFlags: 0x" << std::hex << ptr->ai_flags << '\n';
	std::cout << "\tFamily: ";
	switch (ptr->ai_family)
	{
		case AF_UNSPEC:
			std::cout << "Unspecified\n";
			break;
		case AF_INET:
			std::cout << "AF_INET (IPv4)\n";
			sockaddr_ipv4 = (sockaddr_in*) ptr->ai_addr;
			std::cout << "\tIPv4 address " << inet_ntoa(sockaddr_ipv4->sin_addr) << '\n';
			std::cout << "\tIPv4 address " << inet_ntop(AF_INET, &sockaddr_ipv4->sin_addr, ipstringbuffer, ipbufferlength) << '\n';
			break;
		case AF_INET6:
			std::cout << "AF_INET6 (IPv6)\n";
			sockaddr_ipv6 = (sockaddr_in6*) ptr->ai_addr;
			std::cout << "\tIPv6 address " << inet_ntop(AF_INET6, &sockaddr_ipv6->sin6_addr, ipstringbuffer, ipbufferlength) << '\n';
			break;
		//case AF_NETBIOS:
		//	std::cout << "AF_NETBIOS (NetBIOS)\n");
		//	break;
		default:
			std::cout << "Other " << ptr->ai_family << '\n';
			break;
	}

	std::cout << "\tSocket type: ";
	switch (ptr->ai_socktype)
	{
		case 0:
			std::cout << "Unspecified\n";
			break;
		case SOCK_STREAM:
			std::cout << "SOCK_STREAM (stream)\n";
			break;
		case SOCK_DGRAM:
			std::cout << "SOCK_DGRAM (datagram) \n";
			break;
		case SOCK_RAW:
			std::cout << "SOCK_RAW (raw) \n";
			break;
		case SOCK_RDM:
			std::cout << "SOCK_RDM (reliable message datagram)\n";
			break;
		case SOCK_SEQPACKET:
			std::cout << "SOCK_SEQPACKET (pseudo-stream packet)\n";
			break;
		default:
			std::cout << "Other " << ptr->ai_socktype << '\n';
			break;
	}
	std::cout << "\tProtocol: ";
	switch (ptr->ai_protocol)
	{
		case 0:
			std::cout << "Unspecified\n";
			break;
		case IPPROTO_TCP:
			std::cout << "IPPROTO_TCP (TCP)\n";
			break;
		case IPPROTO_UDP:
			std::cout << "IPPROTO_UDP (UDP) \n";
			break;
		default:
			std::cout << "Other " << ptr->ai_protocol << '\n';
			break;
	}
	std::cout << "\tLength of this sockaddr: " << ptr->ai_addrlen << '\n';
	std::cout << "\tCanonical name: " << ptr->ai_canonname << '\n';
}

SOCKET openConnection(const char* hostname, const char* port)
{
	addrinfo *addrs = nullptr;
	addrinfo hints;
	memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;

#if DEBUG
	std::cout < < < < "Connecting to " << hostname << ":" << port << '\n';
#endif
	const int status = getaddrinfo(hostname, port, &hints, &addrs);
	if (status != 0)
	{
		throw(HostAddrInfoException(status, gai_strerror(status)));
	}

#if defined(_WIN64) || defined(_WIN32)
	// Initialize WSA variables
	WSADATA wsaData;
	WORD wVersionRequested = MAKEWORD(2, 2);
	const int wsae = WSAStartup(wVersionRequested, &wsaData);
	if (wsae != 0)
	{
		throw WSAException(wsae, "WSAStartup failed.");
	}

	// Check for initialization success
	std::cout << "Winsock dll found; status: [" << wsaData.szSystemStatus << ']' << std::endl;
#endif

	SOCKET sockfd;
	int ec = 0;
	for (const addrinfo *addr = addrs; addr != nullptr; addr = addr->ai_next)
	{
#if DEBUG
		print_addr_info(addr);
#endif

#if defined(_WIN64) || defined(_WIN32)
		sockfd = WSASocket(addrs->ai_family, addrs->ai_socktype, addrs->ai_protocol, NULL, 0, 0);
#else
		sockfd = socket(addrs->ai_family, addrs->ai_socktype, addrs->ai_protocol);
#endif
		if (!ISVALIDSOCKET(sockfd))
		{
			ec = GETERRORCODE();
			continue;
		}

		if (connect(sockfd, addr->ai_addr, addr->ai_addrlen) == 0)
		{
			std::cout << "Connected to '" << addr->ai_addr << "'\n";
			break;
		}

		close(sockfd);
		ec = GETERRORCODE();
		sockfd = INVALID_SOCKET;
#if DEBUG
		std::cerr << "Connection error(" << ec << "), addr '" << addr->ai_addr << "'\n";
#endif
	}
	freeaddrinfo(addrs);

	if (!ISVALIDSOCKET(sockfd))
	{
        WSACLEANUP();
		throw SSLEx(static_cast<int>(sockfd), "SSL: cannot create socket");
	}
	return sockfd;
}

} // namespace

#endif
