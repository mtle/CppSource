#include <iostream>
#include <cmath>

using namespace std;

/**
 *  Time complexity: in O(log(n)+log(n)).
 *  How? By using a method called exponentiation by squaring.
 *
 *  The basic idea: for any a**b, if b is even we could write it as a**(b/2)**2. 
 *  If b is odd, on the other hand, we could write it as a * (a^(b-1/2))^2.
 *  */

template<typename T, typename U>
class FastPower
{
  T fastPower(T a, U b)
  {
    if ( b==0 ) return 1;

    const bool sign = b<0 ? true : false;

    b = abs(b);

    T result = 1;

    while (b) {
      if (b%2 == 0) result *= a;
      b >>= 1;
      a *= a;
    }

    return (sign==true) ? 1.0/result : result;
  }

  public:
  T test(T a, U b)
  {
    return fastPower(a, b);
  }
};
