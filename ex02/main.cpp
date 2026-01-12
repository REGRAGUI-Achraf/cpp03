#include "FragTrap.hpp"
#include "ClapTrap.hpp"
#include <iostream>

int main()
{
	std::cout << "╔═══════════════════════════════════════════════════════════╗" << std::endl;
	std::cout << "║         FRAGTRAP - INHERITANCE TEST SUITE                ║" << std::endl;
	std::cout << "╚═══════════════════════════════════════════════════════════╝" << std::endl;
	std::cout << std::endl;

	std::cout << "=== Test 1: Construction/Destruction Chain ===" << std::endl;
	std::cout << "Creating FragTrap 'Destructor'..." << std::endl;
	{
		FragTrap frag("Destructor");
		std::cout << "\n--- FragTrap is about to be destroyed ---" << std::endl;
	}
	std::cout << "Notice: ClapTrap destructor called AFTER FragTrap destructor" << std::endl;
	std::cout << std::endl;

	std::cout << "=== Test 2: Initial Stats Verification ===" << std::endl;
	{
		FragTrap frag("Stats");
		std::cout << "Name: " << frag.getName() << std::endl;
		std::cout << "Hit Points: " << frag.getHitPoints() << " (should be 100)" << std::endl;
		std::cout << "Energy Points: " << frag.getEnergyPoints() << " (should be 100)" << std::endl;
		std::cout << "Attack Damage: " << frag.getAttackDamage() << " (should be 30)" << std::endl;
	}
	std::cout << std::endl;

	std::cout << "=== Test 3: High Five Special Ability ===" << std::endl;
	{
		FragTrap frag("HighFiver");
		frag.highFivesGuys();
		frag.highFivesGuys();
		frag.highFivesGuys();
	}
	std::cout << std::endl;

	std::cout << "=== Test 4: FragTrap Attack (inherited) ===" << std::endl;
	{
		FragTrap frag("Attacker");
		std::cout << "FragTrap attacks deal " << frag.getAttackDamage() << " damage!" << std::endl;
		frag.attack("Enemy1");
		frag.attack("Enemy2");
		frag.attack("Boss");
		std::cout << "Energy remaining: " << frag.getEnergyPoints() << std::endl;
	}
	std::cout << std::endl;

	std::cout << "=== Test 5: Taking Massive Damage ===" << std::endl;
	{
		FragTrap frag("Tank");
		std::cout << "Initial HP: " << frag.getHitPoints() << std::endl;
		frag.takeDamage(30);
		frag.takeDamage(40);
		frag.takeDamage(25);
		std::cout << "HP after 95 damage: " << frag.getHitPoints() << std::endl;
		frag.takeDamage(10);  // Dies
		std::cout << "Trying to high-five while dead:" << std::endl;
		frag.highFivesGuys();  // Should fail
	}
	std::cout << std::endl;

	std::cout << "=== Test 6: Repair Function ===" << std::endl;
	{
		FragTrap frag("Medic");
		frag.takeDamage(50);
		std::cout << "HP after damage: " << frag.getHitPoints() << std::endl;
		frag.beRepaired(30);
		std::cout << "HP after repair: " << frag.getHitPoints() << std::endl;
		frag.beRepaired(20);
		std::cout << "HP after second repair: " << frag.getHitPoints() << std::endl;
	}
	std::cout << std::endl;

	std::cout << "=== Test 7: Energy Depletion (Partial) ===" << std::endl;
	{
		FragTrap frag("Energetic");
		std::cout << "Performing 10 actions..." << std::endl;
		for (int i = 0; i < 10; i++)
		{
			if (i % 3 == 0)
				frag.attack("Target");
			else if (i % 3 == 1)
				frag.beRepaired(5);
			else
				frag.highFivesGuys();
		}
		std::cout << "Energy after 10 actions: " << frag.getEnergyPoints() << "/100" << std::endl;
	}
	std::cout << std::endl;

	std::cout << "=== Test 8: Copy Constructor ===" << std::endl;
	{
		FragTrap frag1("Original");
		frag1.takeDamage(20);
		frag1.attack("Dummy");
		
		std::cout << "\n--- Creating copy ---" << std::endl;
		FragTrap frag2(frag1);
		
		std::cout << "\nOriginal stats: HP=" << frag1.getHitPoints() 
				  << " Energy=" << frag1.getEnergyPoints() << std::endl;
		std::cout << "Copy stats: HP=" << frag2.getHitPoints() 
				  << " Energy=" << frag2.getEnergyPoints() << std::endl;
	}
	std::cout << std::endl;

	std::cout << "=== Test 9: Assignment Operator ===" << std::endl;
	{
		FragTrap frag1("Source");
		frag1.takeDamage(30);
		
		FragTrap frag2("Destination");
		std::cout << "\n--- Before assignment ---" << std::endl;
		std::cout << "frag2 name: " << frag2.getName() << std::endl;
		
		std::cout << "\n--- Performing assignment ---" << std::endl;
		frag2 = frag1;
		
		std::cout << "\n--- After assignment ---" << std::endl;
		std::cout << "frag2 name: " << frag2.getName() << std::endl;
		std::cout << "frag2 HP: " << frag2.getHitPoints() << std::endl;
	}
	std::cout << std::endl;

	std::cout << "=== Test 10: ClapTrap vs FragTrap Comparison ===" << std::endl;
	{
		std::cout << "Creating ClapTrap..." << std::endl;
		ClapTrap clap("BasicBot");
		std::cout << "ClapTrap stats: HP=" << clap.getHitPoints() 
				  << " Energy=" << clap.getEnergyPoints()
				  << " Damage=" << clap.getAttackDamage() << std::endl;
		
		std::cout << "\nCreating FragTrap..." << std::endl;
		FragTrap frag("PowerBot");
		std::cout << "FragTrap stats: HP=" << frag.getHitPoints() 
				  << " Energy=" << frag.getEnergyPoints()
				  << " Damage=" << frag.getAttackDamage() << std::endl;
		
		std::cout << "\nClapTrap attack:" << std::endl;
		clap.attack("Target");
		
		std::cout << "\nFragTrap attack:" << std::endl;
		frag.attack("Target");
		
		std::cout << "\nFragTrap special ability:" << std::endl;
		frag.highFivesGuys();
	}
	std::cout << std::endl;

	std::cout << "=== Test 11: Stress Test - Multiple FragTraps ===" << std::endl;
	{
		FragTrap squad[3] = {
			FragTrap("Alpha"),
			FragTrap("Beta"),
			FragTrap("Gamma")
		};
		
		std::cout << "\n--- Squad assembled! ---" << std::endl;
		for (int i = 0; i < 3; i++)
		{
			std::cout << squad[i].getName() << " says: ";
			squad[i].highFivesGuys();
		}
		
		std::cout << "\n--- Squad attacking! ---" << std::endl;
		squad[0].attack("Enemy");
		squad[1].attack("Enemy");
		squad[2].attack("Enemy");
		
		std::cout << "\n--- Squad will be destroyed ---" << std::endl;
	}
	std::cout << std::endl;

	std::cout << "╔═══════════════════════════════════════════════════════════╗" << std::endl;
	std::cout << "║              ALL TESTS COMPLETED SUCCESSFULLY             ║" << std::endl;
	std::cout << "╚═══════════════════════════════════════════════════════════╝" << std::endl;

	return 0;
}
