#include "ClapTrap.hpp"
#include <iostream>

// Default constructor
ClapTrap::ClapTrap() : name("Default"), hitpoints(10), energypoints(10), attackdamage(0) 
{
	std::cout << "ClapTrap default constructor called" << std::endl;
}

// Parametric constructor
ClapTrap::ClapTrap(const std::string& name) : name(name), hitpoints(10), energypoints(10), attackdamage(0) 
{
	std::cout << "ClapTrap " << name << " has been created!" << std::endl;
}

// Copy constructor
ClapTrap::ClapTrap(const ClapTrap& other) 
{
	std::cout << "ClapTrap copy constructor called" << std::endl;
	*this = other;
}

// Destructor
ClapTrap::~ClapTrap() 
{
	std::cout << "ClapTrap " << name << " has been destroyed!" << std::endl;
}

// Assignment operator
ClapTrap& ClapTrap::operator=(const ClapTrap& other) 
{
	std::cout << "ClapTrap assignment operator called" << std::endl;
	if (this != &other) 
    {
		name = other.name;
		hitpoints = other.hitpoints;
		energypoints = other.energypoints;
		attackdamage = other.attackdamage;
	}
	return *this;
}

// Attack function
void ClapTrap::attack(const std::string& target) 
{
	if (energypoints == 0) 
    {
		std::cout << "ClapTrap " << name << " has no energy points left and cannot attack!" << std::endl;
		return;
	}
	if (hitpoints == 0) 
    {
		std::cout << "ClapTrap " << name << " has no hit points left and cannot attack!" << std::endl;
		return;
	}
	
	energypoints--;
	std::cout << "ClapTrap " << name << " attacks " << target 
			  << ", causing " << attackdamage << " points of damage!" << std::endl;
}

// Take damage function
void ClapTrap::takeDamage(unsigned int amount) 
{
	if (hitpoints == 0) 
    {
		std::cout << "ClapTrap " << name << " is already destroyed!" << std::endl;
		return;
	}
	
	if (amount >= hitpoints) 
    {
		hitpoints = 0;
		std::cout << "ClapTrap " << name << " takes " << amount 
				  << " points of damage and is destroyed!" << std::endl;
	} 
    else 
    {
		hitpoints -= amount;
		std::cout << "ClapTrap " << name << " takes " << amount 
				  << " points of damage! (" << hitpoints << " HP remaining)" << std::endl;
	}
}

// Repair function
void ClapTrap::beRepaired(unsigned int amount) 
{
	if (energypoints == 0) 
    {
		std::cout << "ClapTrap " << name << " has no energy points left and cannot be repaired!" << std::endl;
		return;
	}
	if (hitpoints == 0) 
    {
		std::cout << "ClapTrap " << name << " has no hit points left and cannot be repaired!" << std::endl;
		return;
	}
	
	energypoints--;
	hitpoints += amount;
	std::cout << "ClapTrap " << name << " is repaired for " << amount 
			  << " hit points! (" << hitpoints << " HP total)" << std::endl;
}

// Getters
std::string ClapTrap::getName() const 
{
	return name;
}

unsigned int ClapTrap::getHitPoints() const 
{
	return hitpoints;
}

unsigned int ClapTrap::getEnergyPoints() const 
{
	return energypoints;
}

unsigned int ClapTrap::getAttackDamage() const 
{
	return attackdamage;
}
