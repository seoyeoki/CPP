#include "Fixed.hpp"
#include <cmath>

// Constructors & Destructor
Fixed::Fixed() : _value(0)
{
    std::cout << "Default constructor called" << std::endl;
}

Fixed::Fixed(const int &input) : _value(input * (1 << _fractionalBits))
{
    std::cout << "Int constructor called" << std::endl;
}

Fixed::Fixed(const float &input) : _value(roundf(input * (1 << _fractionalBits)))
{
    std::cout << "Float constructor called" << std::endl;
}

Fixed::Fixed(const Fixed &other) : _value(other._value)
{
    std::cout << "Copy constructor called" << std::endl;
}

Fixed::~Fixed()
{
    std::cout << "Destructor called" << std::endl;
}

// Min/Max Functions
Fixed &Fixed::min(Fixed &a, Fixed &b)
{
    return a < b ? a : b;
}

const Fixed &Fixed::min(const Fixed &a, const Fixed &b)
{
    return a < b ? a : b;
}

Fixed &Fixed::max(Fixed &a, Fixed &b)
{
    return a > b ? a : b;
}

const Fixed &Fixed::max(const Fixed &a, const Fixed &b)
{
    return a > b ? a : b;
}

// Operators
Fixed& Fixed::operator=(const Fixed &other)
{
    std::cout << "Copy assignment operator called" << std::endl;

    if (this != &other)
        _value = other._value;

    return *this;
}
// comparison operators
bool Fixed::operator>(const Fixed &other) const
{
    return _value > other._value;
}

bool Fixed::operator<(const Fixed &other) const
{
    return _value < other._value;
}

bool Fixed::operator>=(const Fixed &other) const
{
    return _value >= other._value;
}

bool Fixed::operator<=(const Fixed &other) const
{
    return _value <= other._value;
}

bool Fixed::operator==(const Fixed &other) const
{
    return _value == other._value;
}

bool Fixed::operator!=(const Fixed &other) const
{
    return _value != other._value;
}

// arithmetic operators
Fixed Fixed::operator+(const Fixed &other) const
{
    Fixed f;

    f._value = _value + other._value;

    return f;
}

Fixed Fixed::operator-(const Fixed &other) const
{
    Fixed f;

    f._value = _value - other._value;

    return f;
}

Fixed Fixed::operator*(const Fixed &other) const
{
    return Fixed(toFloat() * other.toFloat());
}

Fixed Fixed::operator/(const Fixed &other) const
{
    return Fixed(toFloat() / other.toFloat());
}

// increment/decrement operators
Fixed &Fixed::operator++()
{
    _value += 1;

    return *this;
}

Fixed  Fixed::operator++(int)
{
    Fixed copy(*this);

    _value += 1;

    return copy;
}

Fixed &Fixed::operator--()
{
    _value -= 1;

    return *this;
}

Fixed  Fixed::operator--(int)
{
    Fixed copy(*this);

    _value -= 1;

    return copy;
}

// Accessors
int Fixed::getRawBits( void ) const
{
    return _value;
}

void Fixed::setRawBits( int const raw )
{
    _value = raw;
}


// Conversions
float Fixed::toFloat( void ) const
{
    return (float)_value / (1 << _fractionalBits);
}

int Fixed::toInt( void ) const
{
    return _value / (1 << _fractionalBits);
}

// Stream insertion operator (non-member)
std::ostream &operator<<(std::ostream &out, const Fixed &fixed)
{
    out << fixed.toFloat();

    return out;
}