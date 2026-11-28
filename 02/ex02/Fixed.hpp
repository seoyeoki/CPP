#ifndef FIXED_HPP
#define FIXED_HPP

#include <iostream>

class Fixed
{
public:
    // Constructors & Destructor
    Fixed();
    Fixed(const int &input);
    Fixed(const float &input);
    Fixed(const Fixed &other);
    ~Fixed();

    // Min/Max Functions
    static Fixed &min(Fixed &a, Fixed &b);
    static const Fixed &min(const Fixed &a, const Fixed &b);
    static Fixed &max(Fixed &a, Fixed &b);
    static const Fixed &max(const Fixed &a, const Fixed &b);

    // Operators
    Fixed &operator=(const Fixed &other);
    // comparison operators
    bool operator>(const Fixed &other) const;
    bool operator<(const Fixed &other) const;
    bool operator>=(const Fixed &other) const;
    bool operator<=(const Fixed &other) const;
    bool operator==(const Fixed &other) const;
    bool operator!=(const Fixed &other) const;
    // arithmetic operators
    Fixed operator+(const Fixed &other) const;
    Fixed operator-(const Fixed &other) const;
    Fixed operator*(const Fixed &other) const;
    Fixed operator/(const Fixed &other) const;
    // increment/decrement operators
    Fixed &operator++();
    Fixed  operator++(int);
    Fixed &operator--();
    Fixed  operator--(int);

    // Accessors
    int getRawBits( void ) const;
    void setRawBits( int const raw );

    // Conversions
    float toFloat( void ) const;
    int toInt( void ) const;

private:
    int _value;
    static const int _fractionalBits = 8;

};

// Stream insertion operator (non-member)
std::ostream &operator<<(std::ostream &out, const Fixed &fixed);

#endif