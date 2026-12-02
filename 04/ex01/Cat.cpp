#include "Cat.hpp"

#include <iostream>

Cat::Cat() : Animal("Cat"), brain(new Brain())
{
    std::cout << "Cat default constructor of " << type << " type called" << std::endl;
}

Cat::Cat(const Cat &other) : Animal(other), brain(new Brain(*other.brain))
{
    std::cout << "Cat copy constructor of " << type << " type called" << std::endl;
}

Cat &Cat::operator=(const Cat &other)
{
    Animal::operator=(other);
    *brain = *other.brain;

    return *this;
}

Cat::~Cat()
{
    std::cout << "Cat destructor of " << type << " type called" << std::endl;

    delete brain;
}

void Cat::makeSound() const
{
    std::cout << type << " meows." << std::endl;
}

void Cat::setIdea(int index, const std::string &idea)
{
    brain->setIdea(index, idea);
}

std::string Cat::getIdea(int index) const
{
    return brain->getIdea(index);
}