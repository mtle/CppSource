# C++ practice source

## C++ Special member functions

[cpp faq](https://isocpp.org/wiki/faq)
<br>
[microsoft](https://learn.microsoft.com/en-us/cpp/cpp/special-member-functions?view=msvc-160)


| Member function | typical form for class C|
|---|---|
|Default constructor | C::C();|
|Destructor | C::~C();|
|Copy constructor |C::C (const C&);|
|Copy assignment | C& operator= (const C&);|
|Move constructor | C::C (C&&);|
|Move assignment | C& operator= (C&&);|

<p>The six special members functions described above are members implicitly declared on classes under certain circumstances:</p>

|Member function | implicitly defined | default definition|
|---|---|---|
|Default constructor | if no other constructors	| does nothing|
|Destructor | if no destructor | does nothing|
|Copy constructor | if no move constructor and no move assignment | copies all members|
|Copy assignment | if no move constructor and no move assignment | copies all members|
|Move constructor | if no destructor, no copy constructor and no copy nor move assignment | moves all members|
|Move assignment | if no destructor, no copy constructor and no copy nor move assignment | moves all members|

<!> NOTE
> not all special member functions are implicitly defined in the same cases.
> This is mostly due to backwards compatibility with C structures and earlier
> C++ versions, and in fact some include deprecated cases. Fortunately, each
> class can select explicitly which of these members exist with their default
> definition or which are deleted by using the keywords default and delete,
> respectively. The syntax is either one of:

<pre>
function_declaration = default;
function_declaration = delete;
</pre>


## Operator Overloading

[SO: what-are-the-basic-rules-and-idioms-for-operator-overloading?](https://stackoverflow.com/questions/4421706/what-are-the-basic-rules-and-idioms-for-operator-overloading)

### Common Operators to Overload

#### Assignment Operator
<pre>
struct X {
  X& operator=(const X&) = default;     // copy assignment operator
  X& operator=(X&&) noexcept = default; // move assignment operator
};

X& X::operator=(X rhs)
{
  swap(rhs);
  return *this;
}
</pre>

#### Stream Insertion 
<pre>
std::ostream& operator<<(std::ostream& os, const T& obj)
{
  // Write obj to stream
  return os;
}
</pre>

#### Stream Extraction 
<pre>
std::istream& operator>>(std::istream& is, T& obj)
{
  // Read obj from stream
  if( /* no valid object of T found in stream */ )
    is.setstate(std::ios::failbit);
  return is;
}
</pre>

#### Function Call Operator 
<pre>
struct X {
    // Overloaded call operator
    int operator()(const std::string& y) {
        return /* ... */;
    }
};
</pre>

#### Comparison Operators - pre C++20
<pre>
#include <compare> // for comparison categories

struct X {
  friend auto operator<=>(const X&, const X&) = default; // defaulted three-way comparison
  friend std::strong_ordering<=>(const X&, const X&);    // manual three-way comparison

  friend bool operator==(const X&, const X&) = default;  // equality comparisons
  friend bool operator!=(const X&, const X&) = default;  // defaultable since C++20

  friend bool operator<(const X&, const X&) = default;   // relational comparisons
  friend bool operator>(const X&, const X&) = default;   // defaultable since C++20
  friend bool operator<=(const X&, const X&) = default;
  friend bool operator>=(const X&, const X&) = default;
};
</pre>

#### Comparison Operators - C++20

[Guidelines on SO](https://stackoverflow.com/questions/4421706/what-are-the-basic-rules-and-idioms-for-operator-overloading/77055231#77055231)

<pre>
#include <compare>
#include <tuple>

struct X {
  // defines ==, !=, <, >, <=, >=, <=>
  friend auto operator<=>(const X&, const X&) = default;
};
</pre>

Manual implementation of spaceship-operator 
<pre>

struct X {
  // defines ==, !=, <, >, <=, >=, <=>
  friend constexpr auto operator<=>(const X&, const X&) noexcept;
private:
  T x, y;
};

constexpr auto operator<=>(const X& l, const X& r) noexcept
{
    return std::tie(l.x, l.y) <=> std::tie(r.x, r.y);
}

</pre>

Usage:
<pre>
int main() {
    Point a{1,1};
    Point b{-1,-1};

    auto cmp = a <=> b;
    // cmp is of type std::strong_ordering
    if (cmp == std::strong_ordering::equal) {
        std::cout << "Points are indistinguishable\n";
    }
    else if (cmp == std::strong_ordering::less) {
        std::cout << "a is less\n";
    }
    else {
        std::cout << "a is greater\n";
    }
    
    return 0;
}
</pre>
#### Logical Operators
<p>The unary prefix negation `!` should be implemented as a member function. It is usually not a good idea to overload it because of how rare and surprising it is.</p>

<pre>
struct X {
  X operator!() const { return /* ... */; }
};
</pre>

#### Arithmetic Operators 

<pre>
struct X {
  friend X operator+(const X&, const X&); // binary plus
  friend X operator*(const X&, const X&); // binary multiplication
  friend X operator-(const X&, const X&); // binary minus
  friend X operator/(const X&, const X&); // binary division
  friend X operator%(const X&, const X&); // binary remainder

  X operator+() const;                    // unary plus
  X operator-() const;                    // unary minus

  X& operator++();                        // prefix increment
  X& operator--();                        // prefix decrement
  X  operator++(int);                     // postfix increment
  X  operator--(int);                     // postfix decrement

  X& operator+=(const X&);                // compound arithmetic assignment
  X& operator-=(const X&);
  X& operator*(const X&);
  X& operator/=(const X&);
  X& operator%=(const X&);
};
</pre>

1. Unary
<pre>
struct X {
  X& operator++()
  {
    // Do actual increment
    return *this;
  }
  X operator++(int)
  {
    X tmp(*this);
    operator++();
    return tmp;
  }
};
</pre>

2. Binary
<pre>
struct X {
  X& operator+=(const X& rhs)
  {
    // actual addition of rhs to *this
    return *this;
  }
};

inline X operator+(const X& lhs, const X& rhs)
{
  X result = lhs;
  result += rhs;
  return result;
}
</pre>

#### Subscript Operator 
<p>The subscript operator is a binary operator which must be implemented as a class member.</p>
<pre>
struct X {
  value_type& operator[](index_type idx);
  const value_type& operator[](index_type idx) const;
  // ...
};
</pre>



### Command to build
1.  With `preset`
<pre>
cmake --build .\build --config Release --target practice --
</pre>

2.  With `googletest` and `ctest`
<pre>
#!/usr/local/bin/zsh

cmake -S . -B build
cmake --build build

ctest --test-dir build/gtests --output-on-failure

# vi: set ts=4 sw=4 :
</pre>


