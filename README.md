# C++ Module 02
### Ad-hoc Polymorphism, Operator Overloading and the Orthodox Canonical Form

# Author siellage

This module is part of the **42 School Common Core** C++ curriculum.

The goal of this module is to understand:

- Orthodox Canonical Form
- Fixed-point numbers
- Operator overloading
- Ad-hoc polymorphism
- Static member functions
- Copy semantics in C++

All code follows the **C++98** standard.

---

# Compilation

Compile with:

```bash
c++ -Wall -Wextra -Werror -std=c++98
```

Each exercise contains its own Makefile.

Available rules:

```bash
make
make clean
make fclean
make re
```

---

# Project Structure

```
cpp_module_02/
│
├── ex00/
├── ex01/
├── ex02/
└── README.md
```

Each exercise is independent.

---

# Orthodox Canonical Form

Every class implements:

- Default constructor
- Copy constructor
- Copy assignment operator
- Destructor

Example:

```cpp
class Fixed
{
private:
    int _value;
    static const int _fractionalBits = 8;

public:
    Fixed();
    Fixed(const Fixed&);
    Fixed& operator=(const Fixed&);
    ~Fixed();
};
```

---

# Fixed-Point Numbers

Instead of storing floating-point values directly, the class stores an integer representing the fixed-point value.

With **8 fractional bits**:

```
Stored Value = Real Value × 256
```

Examples

| Real Value | Stored Integer |
|------------|---------------:|
| 1.0 | 256 |
| 2.5 | 640 |
| 42.42 | 10860 |

Conversions:

```cpp
float = raw / 256.0f
int   = raw >> 8
```

---

# Exercise 00

## Objective

Implement the Orthodox Canonical Form.

### Features

- private raw value
- 8 fractional bits
- default constructor
- copy constructor
- copy assignment operator
- destructor
- getRawBits()
- setRawBits()

This exercise introduces copy semantics and object lifetime.

---

# Exercise 01

## Objective

Make the fixed-point class actually useful.

### Added features

Constructors:

```cpp
Fixed(int);
Fixed(float);
```

Conversion functions:

```cpp
toFloat();
toInt();
```

Operator overload:

```cpp
std::ostream& operator<<(std::ostream&, const Fixed&);
```

Floating-point values are converted using:

```cpp
roundf(number * 256)
```

---

# Exercise 02

## Objective

Add operator overloading.

### Comparison operators

```cpp
>
<
>=
<=
==
!=
```

### Arithmetic operators

```cpp
+
-
*
/
```

### Increment / Decrement

```cpp
++
--
```

Both prefix and postfix versions are implemented.

Incrementing changes the raw value by **1**, which equals:

```
1 / 256 = 0.00390625
```

---

## Static Functions

```cpp
Fixed::min()
Fixed::max()
```

Both const and non-const overloads are required.

---

# Concepts Learned

- Orthodox Canonical Form
- Copy constructors
- Assignment operators
- Fixed-point arithmetic
- Bit shifting
- Operator overloading
- Static member functions
- Const correctness
- Stream insertion operator

---

# Notes

- Uses **8 fractional bits**
- Uses `roundf()` for float conversion
- Compatible with **C++98**
- No STL containers
- No `using namespace std`
- No `friend`
- No memory leaks

---

# Example

```cpp
Fixed a;
Fixed b(10);
Fixed c(42.42f);

std::cout << a << std::endl;
std::cout << b << std::endl;
std::cout << c << std::endl;

std::cout << ++a << std::endl;
std::cout << a++ << std::endl;
std::cout << Fixed::max(a, c) << std::endl;
```

Example output:

```
0
10
42.4219
0.00390625
0.00390625
42.4219
```

---

# Build

Inside any exercise:

```bash
cd ex00
make
./fixed
```


---


42 School — C++ Module 02