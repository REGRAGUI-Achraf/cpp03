#include "FragTrap.hpp"

int main()
{
	FragTrap frag("Destroyer");
	
	frag.attack("target");
	frag.takeDamage(40);
	frag.beRepaired(20);
	frag.highFivesGuys();
	
	return 0;
}