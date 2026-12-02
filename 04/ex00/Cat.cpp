#include "Cat.hpp"
#include <iostream>

Cat::Cat() : Animal("Cat")
{
    std::cout << "Cat default constructor of " << type << " type called" << std::endl;
}

Cat::Cat(const Cat &other) : Animal(other)
{
    std::cout << "Cat copy constructor of " << type << " type called" << std::endl;
}

Cat &Cat::operator=(const Cat &other)
{
    Animal::operator=(other);

    return *this;
}

Cat::~Cat()
{
    std::cout << "Cat destructor of " << type << " type called" << std::endl;
}

void Cat::makeSound() const
{
    std::cout << type << " meows." << std::endl;
}