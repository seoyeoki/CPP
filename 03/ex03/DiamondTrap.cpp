#include "DiamondTrap.hpp"
#include <iostream>

// ClapTrap은 virtual base라서 DiamondTrap이 직접 생성한다.
// ScavTrap, FragTrap 안의 ClapTrap 호출은 무시된다.
DiamondTrap::DiamondTrap()
    : ClapTrap("Default_clap_name"), ScavTrap(), FragTrap(), _name("Default")
{
    // 마지막에 실행된 FragTrap의 값이 남아 있으므로 에너지만 ScavTrap의 값으로 바꾼다
    _energyPoints = 50;

    std::cout << "DiamondTrap " << _name << " default constructor called" << std::endl;
}

DiamondTrap::DiamondTrap(const std::string &name)
    : ClapTrap(name + "_clap_name"), ScavTrap(name), FragTrap(name), _name(name)
{
    _energyPoints = 50;

    std::cout << "DiamondTrap " << _name << " constructor called" << std::endl;
}

DiamondTrap::DiamondTrap(const DiamondTrap &other)
    : ClapTrap(other), ScavTrap(other), FragTrap(other), _name(other._name)
{
    std::cout << "DiamondTrap " << _name << " copy constructor called" << std::endl;
}

DiamondTrap &DiamondTrap::operator=(const DiamondTrap &other)
{
    std::cout << "DiamondTrap " << other._name << " copy assignment operator called" << std::endl;

    _name = other._name;
    ClapTrap::_name = other.ClapTrap::_name;
    _hitPoints = other._hitPoints;
    _energyPoints = other._energyPoints;
    _attackDamage = other._attackDamage;

    return *this;
}

DiamondTrap::~DiamondTrap()
{
    std::cout << "DiamondTrap " << _name << " destructor called" << std::endl;
}

void DiamondTrap::whoAmI()
{
    std::cout << "I am " << _name << ", and my ClapTrap name is " << ClapTrap::_name << std::endl;
}
