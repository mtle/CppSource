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

<code>
function_declaration = default;
function_declaration = delete;
</code>


## Operator Overloading

[SO: what-are-the-basic-rules-and-idioms-for-operator-overloading?](https://stackoverflow.com/questions/4421706/what-are-the-basic-rules-and-idioms-for-operator-overloading)

### Common Operators to Overload

#### Assignment Operator
<pre>
X& X::operator=(X rhs)
{
  swap(rhs);
  return *this;
}
</pre>

#### Stream Insertion 
<code>
std::ostream& operator<<(std::ostream& os, const T& obj)
{
  // Write obj to stream
  return os;
}
</code>

#### Stream Extraction 
<code>
std::istream& operator>>(std::istream& is, T& obj)
{
  // Read obj from stream
  if( /* no valid object of T found in stream */ )
    is.setstate(std::ios::failbit);
  return is;
}
</code>

#### Function Call Operator 
<code>
struct X {
    // Overloaded call operator
    int operator()(const std::string& y) {
        return /* ... */;
    }
};
</code>

#### Comparison Operators - C++20

[Guidelines on SO](https://stackoverflow.com/questions/4421706/what-are-the-basic-rules-and-idioms-for-operator-overloading/77055231#77055231)

<code>
#include <compare>

struct X {
  // defines ==, !=, <, >, <=, >=, <=>
  friend auto operator<=>(const X&, const X&) = default;
};
</code>

#### Logical Operators
<p>The unary prefix negation `!` should be implemented as a member function. It is usually not a good idea to overload it because of how rare and surprising it is.</p>

<code>
struct X {
  X operator!() const { return /* ... */; }
};
</code>

#### Arithmetic Operators 
1. Unary
<code>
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
</code>

2. Binary
<code>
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
</code>

#### Subscript Operator 
<p>The subscript operator is a binary operator which must be implemented as a class member.</p>
<code>
struct X {
  value_type& operator[](index_type idx);
  const value_type& operator[](index_type idx) const;
  // ...
};
</code>



### Command to build

<code>
cmake --build .\build --config Release --target practice --
</code>


