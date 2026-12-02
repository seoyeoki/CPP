#include "WrongCat.hpp"
#include <iostream>

WrongCat::WrongCat() : WrongAnimal("WrongCat")
{
    std::cout << "WrongCat default constructor of " << type << " type called" << std::endl;
}

WrongCat::WrongCat(const WrongCat &other) : WrongAnimal(other)
{
    std::cout << "WrongCat copy constructor of " << type << " type called" << std::endl;
}

WrongCat &WrongCat::operator=(const WrongCat &other)
{
    WrongAnimal::operator=(other);

    return *this;
}

WrongCat::~WrongCat()
{
    std::cout << "WrongCat destructor of " << type << " type called" << std::endl;
}

void WrongCat::makeSound() const
{
    std::cout << type << " meows." << std::endl;
}
