#include "Dog.hpp"
#include <iostream>

Dog::Dog() : Animal("Dog"), brain(new Brain())
{
    std::cout << "Dog default constructor of " << type << " type called" << std::endl;
}

Dog::Dog(const Dog &other) : Animal(other), brain(new Brain(*other.brain))
{
    std::cout << "Dog copy constructor of " << type << " type called" << std::endl;
}

Dog &Dog::operator=(const Dog &other)
{
    Animal::operator=(other);
    *brain = *other.brain;

    return *this;
}

Dog::~Dog()
{
    std::cout << "Dog destructor of " << type << " type called" << std::endl;

    delete brain;
}

void Dog::makeSound() const
{
    std::cout << type << " barks." << std::endl;
}

void Dog::setIdea(int index, const std::string &idea)
{
    brain->setIdea(index, idea);
}

std::string Dog::getIdea(int index) const
{
    return brain->getIdea(index);
}