#include "ScavTrap.hpp"

ScavTrap::ScavTrap() : ClapTrap()
{
	this->hitpoints = 100;
	this->energypoints = 50;
	this->attackdamage = 20;
	std::cout << "ScavTrap default constructor called" << std::endl;
}

ScavTrap::ScavTrap(const std::string& name) : ClapTrap(name)
{
	this->hitpoints = 100;
	this->energypoints = 50;
	this->attackdamage = 20;
	std::cout << "ScavTrap " << this->name << " is ready to guard!" << std::endl;
}

ScavTrap::ScavTrap(const ScavTrap& other) : ClapTrap(other)
{
	std::cout << "ScavTrap copy constructor called" << std::endl;
	*this = other;
}

ScavTrap::~ScavTrap()
{
	std::cout << "ScavTrap " << this->name << " has been deactivated!" << std::endl;
}

ScavTrap& ScavTrap::operator=(const ScavTrap& other)
{
	std::cout << "ScavTrap assignment operator called" << std::endl;
	if (this != &other)
	{
		ClapTrap::operator=(other);
	}
	return *this;
}

void ScavTrap::attack(const std::string& target)
{
	if (this->energypoints == 0) 
    {
		std::cout << "ScavTrap " << this->name << " has no energy points left and cannot attack!" << std::endl;
		return;
	}
	if (this->hitpoints == 0) 
    {
		std::cout << "ScavTrap " << this->name << " has no hit points left and cannot attack!" << std::endl;
		return;
	}
	
	this->energypoints--;
	std::cout << "ScavTrap " << this->name << " savagely attacks " << target 
			  << ", causing " << this->attackdamage << " points of damage!" << std::endl;
}

void ScavTrap::guardGate()
{
	if (this->hitpoints == 0)
	{
		std::cout << "ScavTrap " << this->name << " is destroyed and cannot guard!" << std::endl;
		return;
	}
	std::cout << "ScavTrap " << this->name << " is now in Gate keeper mode! 🚪🛡️" << std::endl;
}
