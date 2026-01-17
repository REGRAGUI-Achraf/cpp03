#ifndef CLAPTRAP_HPP
#define CLAPTRAP_HPP

#include <string>
#include <iostream>

class ClapTrap 
{
protected:
	std::string		name;
	unsigned int	hitpoints;
	unsigned int	energypoints;
	unsigned int	attackdamage;

public:
	ClapTrap();
	ClapTrap(const std::string& name);
	ClapTrap(const ClapTrap& other);
	
	~ClapTrap();
	
	ClapTrap& operator=(const ClapTrap& other);
	
	void attack(const std::string& target);
	void takeDamage(unsigned int amount);
	void beRepaired(unsigned int amount);
	
};

#endif
