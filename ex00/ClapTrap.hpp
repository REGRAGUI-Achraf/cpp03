#ifndef CLAPTRAP_HPP
#define CLAPTRAP_HPP

#include <string>

class ClapTrap 
{
private:
	std::string		name;
	unsigned int	hitpoints;
	unsigned int	energypoints;
	unsigned int	attackdamage;

public:
	// Constructors
	ClapTrap();
	ClapTrap(const std::string& name);
	ClapTrap(const ClapTrap& other);
	
	// Destructor
	~ClapTrap();
	
	// Assignment operator
	ClapTrap& operator=(const ClapTrap& other);
	
	// Member functions
	void attack(const std::string& target);
	void takeDamage(unsigned int amount);
	void beRepaired(unsigned int amount);
	
	// Getters (for testing purposes)
	std::string getName() const;
	unsigned int getHitPoints() const;
	unsigned int getEnergyPoints() const;
	unsigned int getAttackDamage() const;
};

#endif
