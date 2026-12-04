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
### Common Operators to Overload

#### Assignment Operator
<pre>
X& X::operator=(X rhs) <br>
{ <br>
&nbsp; &nbsp; swap(rhs); <br>
&emsp; $emsp;  return *this; <br>
}
</pre>
<code>
X& X::operator=(X rhs)
{
    swap(rhs);
    return *this;
}
</code>
#### Stream Insertion 
#### Stream Extraction 
#### Function Call Operator 
#### Logical Operators 
#### Arithmetic Operators 
#### Subscript Operator 
#### Operators for Pointer-like Types  


### Command to build

<code>
cmake --build .\build --config Release --target practice --
</code>


