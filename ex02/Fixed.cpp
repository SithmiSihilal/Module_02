#include "Fixed.hpp"

Fixed::Fixed()
	: _fixedPointValue(0)
{
}

Fixed::Fixed(const int integer)
{
	_fixedPointValue = integer << _fractionalBits;
}

Fixed::Fixed(const float floatingPoint)
{
	_fixedPointValue = roundf(floatingPoint * (1 << _fractionalBits));
}

Fixed::Fixed(const Fixed& source)
{
	*this = source;
}

Fixed::~Fixed()
{
}

Fixed& Fixed::operator=(const Fixed& source)
{
	if (this != &source)
	{
		_fixedPointValue = source._fixedPointValue;
	}

	return *this;
}

int Fixed::getRawBits() const
{
	return _fixedPointValue;
}

void Fixed::setRawBits(int const rawBits)
{
	_fixedPointValue = rawBits;
}


float Fixed::toFloat() const
{
	return ((float)_fixedPointValue / (1 << _fractionalBits));
}


int Fixed::toInt() const
{
	return (_fixedPointValue >> _fractionalBits);
}


std::ostream& operator<<(std::ostream& output, const Fixed& fixed)
{
	output << fixed.toFloat();
	return output;
}


bool Fixed::operator>(const Fixed& rhs) const
{
	return _fixedPointValue > rhs._fixedPointValue;
}

bool Fixed::operator<(const Fixed& rhs) const
{
	return _fixedPointValue < rhs._fixedPointValue;
}

bool Fixed::operator>=(const Fixed& rhs) const
{
	return _fixedPointValue >= rhs._fixedPointValue;
}

bool Fixed::operator<=(const Fixed& rhs) const
{
	return _fixedPointValue <= rhs._fixedPointValue;
}

bool Fixed::operator==(const Fixed& rhs) const
{
	return _fixedPointValue == rhs._fixedPointValue;
}

bool Fixed::operator!=(const Fixed& rhs) const
{
	return _fixedPointValue != rhs._fixedPointValue;
}

Fixed Fixed::operator+(const Fixed& rhs) const
{
	Fixed output;

	output.setRawBits(_fixedPointValue + rhs._fixedPointValue);

	return output;
}

Fixed Fixed::operator-(const Fixed& rhs) const
{
	Fixed output;

	output.setRawBits(_fixedPointValue - rhs._fixedPointValue);

	return output;
}

Fixed Fixed::operator*(const Fixed& rhs) const
{
	Fixed output;

	output.setRawBits(
		(_fixedPointValue * rhs._fixedPointValue) >> _fractionalBits
	);

	return output;
}

Fixed Fixed::operator/(const Fixed& rhs) const
{
	Fixed output;

	output.setRawBits(
		(_fixedPointValue << _fractionalBits) / rhs._fixedPointValue
	);

	return output;
}

Fixed& Fixed::operator++()
{
	_fixedPointValue++;
	return *this;
}

Fixed Fixed::operator++(int)
{
	Fixed oldValue(*this);

	_fixedPointValue++;

	return oldValue;
}

Fixed& Fixed::operator--()
{
	_fixedPointValue--;
	return *this;
}

Fixed Fixed::operator--(int)
{
	Fixed oldValue(*this);

	_fixedPointValue--;

	return oldValue;
}

Fixed& Fixed::min(Fixed& first, Fixed& second)
{
	if (first < second)
		return first;

	return second;
}

const Fixed& Fixed::min(const Fixed& first, const Fixed& second)
{
	if (first < second)
		return first;

	return second;
}

Fixed& Fixed::max(Fixed& first, Fixed& second)
{
	if (first > second)
		return first;

	return second;
}

const Fixed& Fixed::max(const Fixed& first, const Fixed& second)
{
	if (first > second)
		return first;

	return second;
}