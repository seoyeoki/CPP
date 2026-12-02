#include "Animal.hpp"
#include <iostream>

Animal::Animal() : type("Animal")
{
    std::cout << "Animal default constructor of " << type << " type called" << std::endl;
}

Animal::Animal(const std::string &type) : type(type)
{
    std::cout << "Animal constructor of " << type << " type called" << std::endl;
}

Animal::Animal(const Animal &other) : type(other.type)
{
    std::cout << "Animal copy constructor of " << type << " type called" << std::endl;
}

Animal &Animal::operator=(const Animal &other)
{
    type = other.type;

    return *this;
}

Animal::~Animal()
{
    std::cout << "Animal destructor of " << type << " type called" << std::endl;
}

std::string Animal::getType() const
{
    return type;
}

void Animal::makeSound() const
{
    std::cout << type << " makes a sound." << std::endl;
}