#include "ClapTrap.hpp"
#include <iostream>

int main() {
	std::cout << "=== Test 1: Basic Construction and Destruction ===" << std::endl;
	{
		ClapTrap clap1("Robot1");
	}
	std::cout << std::endl;

	std::cout << "=== Test 2: Attack Function ===" << std::endl;
	{
		ClapTrap clap2("Warrior");
		clap2.attack("Enemy1");
		clap2.attack("Enemy2");
		clap2.attack("Enemy3");
	}
	std::cout << std::endl;

	std::cout << "=== Test 3: Take Damage ===" << std::endl;
	{
		ClapTrap clap3("Tank");
		clap3.takeDamage(3);
		clap3.takeDamage(5);
		clap3.takeDamage(2);  // Should be destroyed
		clap3.takeDamage(1);  // Already destroyed
	}
	std::cout << std::endl;

	std::cout << "=== Test 4: Repair Function ===" << std::endl;
	{
		ClapTrap clap4("Healer");
		clap4.takeDamage(5);
		clap4.beRepaired(3);
		clap4.beRepaired(2);
	}
	std::cout << std::endl;

	std::cout << "=== Test 5: Energy Depletion ===" << std::endl;
	{
		ClapTrap clap5("Energetic");
		// Use up all 10 energy points
		for (int i = 0; i < 11; i++) {
			std::cout << "Action " << i + 1 << ": ";
			if (i % 2 == 0)
				clap5.attack("Target");
			else
				clap5.beRepaired(1);
		}
	}
	std::cout << std::endl;

	std::cout << "=== Test 6: Cannot Act When Dead ===" << std::endl;
	{
		ClapTrap clap6("Mortal");
		clap6.takeDamage(10);  // Dies
		clap6.attack("Ghost");  // Cannot attack
		clap6.beRepaired(5);    // Cannot repair
	}
	std::cout << std::endl;

	std::cout << "=== Test 7: Copy Constructor and Assignment ===" << std::endl;
	{
		ClapTrap clap7("Original");
		clap7.takeDamage(3);
		clap7.attack("Target");
		
		std::cout << "\n--- Copy constructor ---" << std::endl;
		ClapTrap clap7_copy(clap7);
		
		std::cout << "\n--- Assignment operator ---" << std::endl;
		ClapTrap clap7_assigned("Temp");
		clap7_assigned = clap7;
	}
	std::cout << std::endl;

	std::cout << "=== Test 8: Getters Test ===" << std::endl;
	{
		ClapTrap clap8("Inspector");
		std::cout << "Name: " << clap8.getName() << std::endl;
		std::cout << "Hit Points: " << clap8.getHitPoints() << std::endl;
		std::cout << "Energy Points: " << clap8.getEnergyPoints() << std::endl;
		std::cout << "Attack Damage: " << clap8.getAttackDamage() << std::endl;
		
		clap8.takeDamage(4);
		clap8.attack("Dummy");
		
		std::cout << "\nAfter damage and attack:" << std::endl;
		std::cout << "Hit Points: " << clap8.getHitPoints() << std::endl;
		std::cout << "Energy Points: " << clap8.getEnergyPoints() << std::endl;
	}
	std::cout << std::endl;

	std::cout << "=== All tests completed ===" << std::endl;
	return 0;
}
