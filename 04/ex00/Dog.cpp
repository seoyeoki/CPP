#include "Dog.hpp"
#include <iostream>

Dog::Dog() : Animal("Dog")
{
    std::cout << "Dog default constructor of " << type << " type called" << std::endl;
}

Dog::Dog(const Dog &other) : Animal(other)
{
    std::cout << "Dog copy constructor of " << type << " type called" << std::endl;
}

Dog &Dog::operator=(const Dog &other)
{
    Animal::operator=(other);

    return *this;
}

Dog::~Dog()
{
    std::cout << "Dog destructor of " << type << " type called" << std::endl;
}

void Dog::makeSound() const
{
    std::cout << type << " barks." << std::endl;
}