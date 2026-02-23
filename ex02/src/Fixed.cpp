/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danslav1e <danslav1e@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/19 18:00:19 by danslav1e         #+#    #+#             */
/*   Updated: 2026/02/22 13:42:17 by danslav1e        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Fixed.hpp"

Fixed::Fixed( void ) {
	_rawValue = 0;
	std::cout << "Default constructor called" << std::endl;
}

Fixed::Fixed( int const intValue ) {
	this->_rawValue = intValue << fractionalBits;
	std::cout << "Int constructor called" << std::endl;
}

Fixed::Fixed( float const floatValue ) {
	this->_rawValue = roundf(floatValue * (1 << fractionalBits));
	std::cout << "Float constructor called" << std::endl;
}

Fixed::Fixed( const Fixed& other ) {
	std::cout << "Copy constructor called" << std::endl;
	*this = other;
}

Fixed::~Fixed( void ) {
	std::cout << "Destructor called" << std::endl;
}

Fixed& Fixed::operator=(const Fixed& other) {
	std::cout << "Copy assignment operator called" << std::endl;
	if (this == &other)
		return *this;
	this->_rawValue = other.getRawBits();
	return (*this);
}

int Fixed::getRawBits( void ) const {
	std::cout << "getRawBits member function called" << std::endl;
	return this->_rawValue;
}

void Fixed::setRawBits( int const raw) {
	this->_rawValue = raw;
}

int Fixed::toInt( void ) const {
	return (this->_rawValue >> fractionalBits);
}

float Fixed::toFloat( void ) const {
	return ((float)this->_rawValue / (float)(1 << fractionalBits));
}

std::ostream& operator<<(std::ostream& os, const Fixed& fixed) {
	os << fixed.toFloat();
	return os;
}

bool Fixed::operator>(const Fixed& other) const {
	return this->_rawValue > other._rawValue;
}

bool Fixed::operator<(const Fixed& other) const {
	return this->_rawValue < other._rawValue;
}

bool Fixed::operator>=(const Fixed& other) const {
	return this->_rawValue >= other._rawValue;
}

bool Fixed::operator<=(const Fixed& other) const {
	return this->_rawValue <= other._rawValue;
}

bool Fixed::operator==(const Fixed& other) const {
	return this->_rawValue == other._rawValue;
}

bool Fixed::operator!=(const Fixed& other) const {
	return this->_rawValue != other._rawValue;
}

Fixed Fixed::operator+(const Fixed& other) const {
	Fixed result;
	result.setRawBits(this->_rawValue + other._rawValue);
	return (result);
}

Fixed Fixed::operator-(const Fixed& other) const {
	Fixed result;
	result.setRawBits(this->_rawValue - other._rawValue);
	return (result);
}

Fixed Fixed::operator*(const Fixed& other) const {
	return (Fixed(this->toFloat() * other.toFloat()));
}

Fixed Fixed::operator/(const Fixed& other) const {
	return (Fixed(this->toFloat() / other.toFloat()));
}

Fixed& Fixed::operator++( void ) {
	this->_rawValue++;
	return (*this);
}

Fixed Fixed::operator++(int) {
	Fixed tmp(*this);
	this->_rawValue++;
	return (tmp);
}

Fixed& Fixed::operator--( void ) {
	this->_rawValue--;
	return (*this);
}

Fixed Fixed::operator--(int) {
	Fixed tmp(*this);
	this->_rawValue--;
	return (tmp);
}

Fixed& Fixed::min(Fixed& a, Fixed& b) {
	return (a < b ? a : b);
}

const Fixed& Fixed::min(const Fixed& a, const Fixed& b) {
	return (a < b ? a : b);
}

Fixed& Fixed::max(Fixed& a, Fixed& b) {
	return (a > b ? a : b);
}

const Fixed& Fixed::max(const Fixed& a, const Fixed& b) {
	return (a > b ? a : b);
}