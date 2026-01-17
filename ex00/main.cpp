#include "ClapTrap.hpp"

int main()
{
	ClapTrap clap("Bob");
	
	clap.attack("target");
	clap.takeDamage(5);
	clap.beRepaired(3);
	clap.takeDamage(20);
	clap.attack("another target");
	
	return 0;
}
