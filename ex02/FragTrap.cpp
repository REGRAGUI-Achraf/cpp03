#include "FragTrap.hpp"
#include <iostream>

// Default constructor
FragTrap::FragTrap() : ClapTrap()
{
	this->hitpoints = 100;
	this->energypoints = 100;
	this->attackdamage = 30;
	std::cout << "FragTrap default constructor called" << std::endl;
}

// Parametric constructor
FragTrap::FragTrap(const std::string& name) : ClapTrap(name)
{
	this->hitpoints = 100;
	this->energypoints = 100;
	this->attackdamage = 30;
	std::cout << "FragTrap " << this->name << " is ready for battle!" << std::endl;
}

// Copy constructor
FragTrap::FragTrap(const FragTrap& other) : ClapTrap(other)
{
	std::cout << "FragTrap copy constructor called" << std::endl;
	*this = other;
}

// Destructor
FragTrap::~FragTrap()
{
	std::cout << "FragTrap " << this->name << " has been dismantled!" << std::endl;
}

// Assignment operator
FragTrap& FragTrap::operator=(const FragTrap& other)
{
	std::cout << "FragTrap assignment operator called" << std::endl;
	if (this != &other)
	{
		ClapTrap::operator=(other);
	}
	return *this;
}

// Special ability
void FragTrap::highFivesGuys(void)
{
	if (this->hitpoints == 0)
	{
		std::cout << "FragTrap " << this->name << " is destroyed and cannot high-five!" << std::endl;
		return;
	}
	std::cout << "FragTrap " << this->name << " requests a positive high-five! ✋" << std::endl;
}
