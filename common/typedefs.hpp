#ifndef TYPEDEFS_HPP
#define TYPEDEFS_HPP

#include <functional>
#include <algorithm>
#include <numeric>
#include <utility>
#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <queue>
#include <stack>
#include <tuple>

using namespace std;

using vs = std::vector<std::string>;
using vi = std::vector<int>;
using vu = std::vector<unsigned>;
using vvs = std::vector<std::vector<std::string>>;
using vvi = std::vector<std::vector<int>>;
using vvu = std::vector<std::vector<unsigned>>;

using vsit = vs::iterator;
using vscit = vs::const_iterator;
using viit = vi::iterator;
using vicit = vi::const_iterator;
using vuit = vu::iterator;
using vucit = vu::const_iterator;

typedef signed char         INT8, *PINT8;
typedef unsigned char       UINT8, *PUINT8;

typedef signed short        INT16, *PINT16;
typedef unsigned short      UINT16, *PUINT16;

typedef unsigned int        UINT32, *PUINT32;
typedef signed int          INT32, *PINT32;

#if defined (_WIN64) || defined (_WIN32)
typedef signed __int64      INT64, *PINT64;
typedef unsigned __int64    UINT64, *PUINT64;
#else
typedef int64_t      INT64, *PINT64;
typedef uint64_t    UINT64, *PUINT64;
#endif

#define ONE64 (UINT64(1))

template <typename TExp, typename T>
bool isOneOf(TExp expression, const std::initializer_list<T>& arr)
{
	static_assert(std::is_integral<TExp>::value || std::is_enum<TExp>::value, "isOneOf: wrong type TExp, only integral or enum is accepted");
	static_assert(std::is_integral<T>::value || std::is_enum<T>::value, "isOneOf: wrong type T, only integral or enum is accepted");
	for (T val : arr)
	{
		if (expression == val)
			return true;
	}
	return false;
}


#if DEBUG
// Base case to stop recursion
void debug_print()
{
    //std::cout << std::endl;
}

// Recursive variadic template function
template <typename T, typename... Args>
void debug_print(const T &first_arg, const Args &...args)
{
    std::cout << first_arg; // << " ";
    debug_print(args...); // Recursive call
}

// Macro to automatically add file and line info
#define DBG_PRINT(...) debug_print(__VA_ARGS__)
//#define DBG_PRINT(...) debug_print(__FILE__, ":", __LINE__, ":", __VA_ARGS__)
#else
#define DBG_PRINT(...) do { } while (0) // Expands to nothing in release builds
#endif

/* C version
#include <cstdarg>
#include <cstdio>
#if DEBUG
void debug_print(const char *format, ...)
{
    va_list args;
    va_start(args, format); // Start processing variable arguments after 'format'

    // Use vsnprintf to safely format the message into a buffer
    char buffer[256];
    vsnprintf(buffer, sizeof(buffer), format, args);

    va_end(args); // Clean up the va_list

    std::cerr << "DEBUG: " << buffer << std::endl;
}

// Macro for convenience, automatically adding location data
#define DBG_PRINT(format, ...) debug_print("[%s:%d] " format, __FILE__, __LINE__, __VA_ARGS__)
#else
#define DBG_PRINT(format, ...) do { } while (0) // Expands to nothing in release builds
#endif
*/

#endif
