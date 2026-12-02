#ifndef BRAIN_HPP
#define BRAIN_HPP

#include <string>

class Brain {

public:
    Brain();
    Brain(const Brain &other);
    Brain &operator=(const Brain &other);
    ~Brain();

    void setIdea(int ideaIndex, const std::string &idea);
    std::string getIdea(int ideaIndex) const;

private:
    std::string ideas[100];
};

#endif