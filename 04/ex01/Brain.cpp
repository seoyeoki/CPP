#include "Brain.hpp"
#include <string>
#include <iostream>

Brain::Brain()
{
    std::cout << "Brain default constructor called" << std::endl;
}

Brain::Brain(const Brain &other)
{
    std::cout << "Brain copy constructor called" << std::endl;

    for (int i = 0; i < 100; i++)
        ideas[i] = other.ideas[i];
}

Brain &Brain::operator=(const Brain &other)
{
    for (int i = 0; i < 100; i++)
        ideas[i] = other.ideas[i];

    return *this;
}

Brain::~Brain()
{
    std::cout << "Brain destructor called" << std::endl;
}

void Brain::setIdea(int ideaIndex, const std::string &idea)
{
    if (0 <= ideaIndex && ideaIndex < 100)
        ideas[ideaIndex] = idea;
}

std::string Brain::getIdea(int ideaIndex) const
{
    if (0 <= ideaIndex && ideaIndex < 100)
        return ideas[ideaIndex];

    return std::string();
}