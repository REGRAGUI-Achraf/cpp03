# C++ Module 03 - Exercise 01: ScavTrap

## 📋 Table des matières
1. [Vue d'ensemble](#vue-densemble)
2. [Structure du projet](#structure-du-projet)
3. [Hiérarchie des classes](#hiérarchie-des-classes)
4. [ScavTrap - Classe dérivée](#scavtrap---classe-dérivée)
5. [Chaîne de construction/destruction](#chaîne-de-constructiondestruction)
6. [Comparaison ClapTrap vs ScavTrap](#comparaison-claptrap-vs-scavtrap)
7. [Compilation et exécution](#compilation-et-exécution)
8. [Tests implémentés](#tests-implémentés)
9. [Concepts C++ - Héritage](#concepts-c---héritage)
10. [Diagrammes de flux](#diagrammes-de-flux)
11. [Explications détaillées](#explications-détaillées)

---

## 🎯 Vue d'ensemble

Cet exercice introduit l'**héritage** en C++. La classe **ScavTrap** hérite de **ClapTrap** et possède des attributs modifiés, une méthode `attack()` redéfinie et une capacité spéciale unique. L'objectif principal est de comprendre:

- La chaîne de construction/destruction dans l'héritage
- L'héritage des méthodes et attributs
- La redéfinition (override) de méthodes
- La modification des attributs dans les classes dérivées
- Le polymorphisme de base

**Fichiers requis:**
- `Makefile`
- `main.cpp`
- `ClapTrap.hpp` + `ClapTrap.cpp` (de l'exercice précédent, **modifiés**)
- `ScavTrap.hpp` + `ScavTrap.cpp` (nouveaux)

---

## 📁 Structure du projet

```
ex01/
├── Makefile          # Fichier de compilation
├── main.cpp          # Tests complets (10 scénarios)
├── ClapTrap.hpp      # Classe de base (modifiée pour héritage)
├── ClapTrap.cpp      # Implémentation de la classe de base
├── ScavTrap.hpp      # Classe dérivée
├── ScavTrap.cpp      # Implémentation de la classe dérivée
└── README.md         # Ce fichier
```

---

## 🏗️ Hiérarchie des classes

```
┌─────────────────────────────────┐
│          ClapTrap               │ ← Classe de base (parent)
│         (Base Class)            │
├─────────────────────────────────┤
│ # name: string                  │ ← protected (pas private!)
│ # hitpoints: unsigned int       │
│ # energypoints: unsigned int    │
│ # attackdamage: unsigned int    │
├─────────────────────────────────┤
│ + attack(target)                │
│ + takeDamage(amount)            │
│ + beRepaired(amount)            │
└────────────┬────────────────────┘
             │
             │ inherits from
             │
             ▼
┌─────────────────────────────────┐
│          ScavTrap               │ ← Classe dérivée (child)
│       (Derived Class)           │
├─────────────────────────────────┤
│ (hérite tous les attributs)     │
│ HP = 100 (modifié)              │
│ Energy = 50 (modifié)           │
│ Damage = 20 (modifié)           │
├─────────────────────────────────┤
│ + attack() [OVERRIDDEN]         │ ← Méthode redéfinie
│ + takeDamage() [inherited]      │ ← Méthodes héritées
│ + beRepaired() [inherited]      │
│ + guardGate() [NEW]             │ ← Nouvelle méthode
└─────────────────────────────────┘
```

### Points clés:
- **Attributs protected**: `private` devient `protected` dans ClapTrap pour être accessible aux classes dérivées
- **Héritage public**: `class ScavTrap : public ClapTrap`
- **Redéfinition de attack()**: ScavTrap implémente sa propre version

---

## 🤖 ScavTrap - Classe dérivée

### Attributs (valeurs modifiées)

| Attribut | ClapTrap | ScavTrap | Modification |
|----------|----------|----------|--------------|
| `name` | Paramètre | Paramètre | Identique |
| `hitpoints` | **10** | **100** | ×10 |
| `energypoints` | **10** | **50** | ×5 |
| `attackdamage` | **0** | **20** | +20 |

### Constructeurs et destructeur

#### 1. **Constructeur par défaut**
```cpp
ScavTrap();
```
- Appelle d'abord `ClapTrap()` (constructeur de la classe de base)
- Puis modifie les attributs: HP=100, Energy=50, Damage=20
- **Affiche**: "ScavTrap default constructor called"

**Ordre d'exécution:**
```
1. ClapTrap default constructor called
2. ScavTrap default constructor called
```

#### 2. **Constructeur paramétré**
```cpp
ScavTrap(const std::string& name);
```
- Appelle d'abord `ClapTrap(name)`
- Puis modifie les attributs
- **Affiche**: "ScavTrap [name] is ready to guard!"

**Ordre d'exécution:**
```
1. ClapTrap [name] has been created!
2. ScavTrap [name] is ready to guard!
```

#### 3. **Constructeur de copie**
```cpp
ScavTrap(const ScavTrap& other);
```
- Appelle `ClapTrap(other)` (constructeur de copie de la classe de base)
- **Affiche**: "ScavTrap copy constructor called"

#### 4. **Destructeur**
```cpp
~ScavTrap();
```
- **Affiche**: "ScavTrap [name] has been deactivated!"
- Ensuite, le destructeur de ClapTrap est **automatiquement** appelé

**Ordre d'exécution (inverse de la construction):**
```
1. ScavTrap [name] has been deactivated!
2. ClapTrap [name] has been destroyed!
```

#### 5. **Opérateur d'affectation**
```cpp
ScavTrap& operator=(const ScavTrap& other);
```
- Appelle `ClapTrap::operator=(other)`
- **Affiche**: "ScavTrap assignment operator called"

---

### Méthodes

#### Méthode redéfinie (overridden)

##### `void attack(const std::string& target)` [OVERRIDDEN]
```cpp
void ScavTrap::attack(const std::string& target);
```

**Différence avec ClapTrap:**
- ClapTrap: "ClapTrap [name] attacks [target]..."
- ScavTrap: "ScavTrap [name] **savagely attacks** [target]..."

**Comportement:**
- Vérifie l'énergie et les HP (comme ClapTrap)
- Utilise les attributs de ScavTrap (20 de dégâts au lieu de 0)
- Message différent pour montrer l'individualité du ScavTrap

**Code:**
```cpp
void ScavTrap::attack(const std::string& target)
{
    if (this->energypoints == 0) 
    {
        std::cout << "ScavTrap " << this->name 
                  << " has no energy points left and cannot attack!" << std::endl;
        return;
    }
    if (this->hitpoints == 0) 
    {
        std::cout << "ScavTrap " << this->name 
                  << " has no hit points left and cannot attack!" << std::endl;
        return;
    }
    
    this->energypoints--;
    std::cout << "ScavTrap " << this->name << " savagely attacks " << target 
              << ", causing " << this->attackdamage << " points of damage!" << std::endl;
}
```

#### Méthodes héritées (de ClapTrap)
- `void takeDamage(unsigned int amount)` - Subit des dégâts
- `void beRepaired(unsigned int amount)` - Se répare (coûte 1 énergie)

Ces méthodes fonctionnent exactement comme dans ClapTrap, mais utilisent les attributs modifiés de ScavTrap (100 HP, 50 Energy).

#### Nouvelle méthode spéciale

##### `void guardGate()` [NEW]
```cpp
void ScavTrap::guardGate();
```

**Fonction:** Active le mode Gate keeper (gardien de porte)

**Conditions:**
- ✅ Nécessite au moins 1 point de vie
- ⚡ Ne coûte pas d'énergie

**Comportement:**
- Si HP = 0: "ScavTrap [name] is destroyed and cannot guard!"
- Si succès: "ScavTrap [name] is now in Gate keeper mode! 🚪🛡️"

**Exemple:**
```cpp
ScavTrap guardian("Guardian");
guardian.guardGate();
// Output: ScavTrap Guardian is now in Gate keeper mode! 🚪🛡️
```

---

## 🔄 Chaîne de construction/destruction

### Pourquoi cet ordre?

L'ordre de construction/destruction suit une règle logique:

```
CONSTRUCTION (de la base vers la dérivée):
┌─────────────────────────────────────────────┐
│  1. Base Class (ClapTrap)                   │
│     └─> Initialise les attributs de base    │
│                                              │
│  2. Derived Class (ScavTrap)                │
│     └─> Modifie/ajoute ses attributs        │
└─────────────────────────────────────────────┘

DESTRUCTION (inverse: de la dérivée vers la base):
┌─────────────────────────────────────────────┐
│  1. Derived Class (ScavTrap)                │
│     └─> Nettoie ses ressources spécifiques  │
│                                              │
│  2. Base Class (ClapTrap)                   │
│     └─> Nettoie les ressources de base      │
└─────────────────────────────────────────────┘
```

### Exemple concret:

```cpp
ScavTrap guardian("Guardian");
// Construction:
// 1. ClapTrap Guardian has been created!
// 2. ScavTrap Guardian is ready to guard!

// ... utilisation ...

// Destruction automatique (fin de scope):
// 1. ScavTrap Guardian has been deactivated!
// 2. ClapTrap Guardian has been destroyed!
```

### Raison technique:
- **Construction**: La classe dérivée a besoin que la classe de base soit initialisée en premier car elle en dépend
- **Destruction**: La classe dérivée doit être détruite en premier car elle utilise les ressources de la base
- C'est comme construire une maison: d'abord les fondations (base), puis les murs (dérivée)
- Et démolir: d'abord les murs, puis les fondations

---

## ⚔️ Comparaison ClapTrap vs ScavTrap

### Tableau comparatif complet

| Caractéristique | ClapTrap | ScavTrap | Différence |
|-----------------|----------|----------|------------|
| **Type** | Classe de base | Classe dérivée | Hérite de ClapTrap |
| **Hit Points** | 10 | 100 | 10× plus résistant |
| **Energy Points** | 10 | 50 | 5× plus d'énergie |
| **Attack Damage** | 0 | 20 | Vraiment dangereux! |
| **attack()** | Message basique | Message "savagely" | Redéfinie |
| **takeDamage()** | ✓ | ✓ Héritée | Identique |
| **beRepaired()** | ✓ | ✓ Héritée | Identique |
| **guardGate()** | ✗ | ✓ Unique | Exclusive |

### Exemple de combat:

```cpp
ClapTrap clap("Weakling");
ScavTrap scav("Warrior");

// Attack comparison
clap.attack("Enemy");  
// Output: ClapTrap Weakling attacks Enemy, causing 0 points of damage!

scav.attack("Enemy");  
// Output: ScavTrap Warrior savagely attacks Enemy, causing 20 points of damage!

// Special ability (only ScavTrap)
scav.guardGate();
// Output: ScavTrap Warrior is now in Gate keeper mode! 🚪🛡️
```

---

## 🔨 Compilation et exécution

### Compilation

Le Makefile compile automatiquement tous les fichiers nécessaires:

```bash
make
```

**Commandes disponibles:**
- `make` ou `make all` - Compile le programme
- `make clean` - Supprime les fichiers objets (.o)
- `make fclean` - Supprime les objets et l'exécutable
- `make re` - Recompile tout (fclean + all)

### Exécution

```bash
./scavtrap
```

### Flags de compilation

```makefile
CXXFLAGS = -Wall -Wextra -Werror -std=c++98
```

- `-Wall -Wextra`: Tous les warnings
- `-Werror`: Les warnings deviennent des erreurs
- `-std=c++98`: Standard C++98 (pour l'école 42)

---

## 🧪 Tests implémentés

Le fichier `main.cpp` contient **10 tests complets** qui vérifient tous les aspects de ScavTrap:

### TEST 1: Construction/Destruction Chain
**Objectif:** Vérifier la chaîne de construction/destruction

```
Output attendu:
ClapTrap Guardian has been created!
ScavTrap Guardian is ready to guard!

ScavTrap Guardian has been deactivated!
ClapTrap Guardian has been destroyed!
```

**Vérification:** 
- ✅ ClapTrap construit en premier
- ✅ ScavTrap détruit en premier

---

### TEST 2: ScavTrap Special Attack
**Objectif:** Tester la méthode `attack()` redéfinie

```cpp
ScavTrap scav("Warrior");
scav.attack("Enemy");
scav.attack("Another Enemy");
```

**Vérification:**
- ✅ Message "savagely attacks"
- ✅ 20 points de dégâts
- ✅ Consomme de l'énergie

---

### TEST 3: Gate Keeper Mode
**Objectif:** Tester la capacité spéciale `guardGate()`

```cpp
ScavTrap scav("Sentinel");
scav.guardGate();
scav.guardGate();  // Peut être appelé plusieurs fois
```

**Vérification:**
- ✅ Message de Gate keeper affiché
- ✅ Fonctionne tant que HP > 0

---

### TEST 4: Taking Damage and Repair
**Objectif:** Tester les méthodes héritées avec les nouveaux attributs

```cpp
ScavTrap scav("Tank");
scav.takeDamage(30);   // 100 -> 70 HP
scav.takeDamage(40);   // 70 -> 30 HP
scav.beRepaired(25);   // 30 -> 55 HP
scav.attack("Bandit"); // Fonctionne toujours
```

**Vérification:**
- ✅ Peut encaisser 100 HP de dégâts
- ✅ Réparation fonctionne
- ✅ Toujours opérationnel après réparation

---

### TEST 5: Energy Depletion
**Objectif:** Vérifier l'épuisement de l'énergie (50 points)

```cpp
ScavTrap scav("Exhausted");
for (int i = 0; i < 51; i++)
    scav.attack("Target");  // 50 attaques OK, 51e échoue
scav.beRepaired(10);        // Impossible sans énergie
```

**Vérification:**
- ✅ 50 attaques réussies
- ✅ 51e attaque échoue (no energy)
- ✅ Réparation impossible sans énergie

---

### TEST 6: Complete Destruction
**Objectif:** Tester le comportement avec 0 HP

```cpp
ScavTrap scav("Doomed");
scav.takeDamage(100);    // HP -> 0
scav.attack("Ghost");    // Impossible
scav.beRepaired(50);     // Impossible
scav.guardGate();        // Impossible
```

**Vérification:**
- ✅ Toutes les actions échouent avec HP = 0
- ✅ Messages d'erreur appropriés

---

### TEST 7: Copy Constructor
**Objectif:** Tester le constructeur de copie

```cpp
ScavTrap original("Original");
ScavTrap copy(original);  // Copie

original.attack("Enemy1");
copy.attack("Enemy2");
```

**Vérification:**
- ✅ Chaîne de construction correcte
- ✅ Copie indépendante
- ✅ Destruction dans l'ordre inverse

---

### TEST 8: Assignment Operator
**Objectif:** Tester l'opérateur d'affectation

```cpp
ScavTrap scav1("First");
ScavTrap scav2("Second");
scav2 = scav1;  // Affectation

scav1.guardGate();
scav2.guardGate();
```

**Vérification:**
- ✅ Opérateur d'affectation appelé
- ✅ Valeurs copiées correctement
- ✅ Pas d'auto-affectation

---

### TEST 9: Polymorphism - ClapTrap vs ScavTrap
**Objectif:** Comparer les deux classes côte à côte

```cpp
ClapTrap clap("BasicClap");
ScavTrap scav("AdvancedScav");

clap.attack("Target");  // Message ClapTrap
scav.attack("Target");  // Message ScavTrap

scav.guardGate();  // Exclusive à ScavTrap
```

**Vérification:**
- ✅ Messages d'attaque différents
- ✅ Attributs différents (0 vs 20 dégâts)
- ✅ ScavTrap a des capacités exclusives

---

### TEST 10: Default Constructor
**Objectif:** Tester le constructeur par défaut

```cpp
ScavTrap defaultScav;  // Sans paramètre
defaultScav.attack("Enemy");
defaultScav.guardGate();
```

**Vérification:**
- ✅ Construction avec nom "Default"
- ✅ Attributs corrects (100/50/20)
- ✅ Toutes les fonctionnalités opérationnelles

---

## 📚 Concepts C++ - Héritage

### 1. Héritage public

```cpp
class ScavTrap : public ClapTrap
                 ^^^^^^
```

**Signification:**
- ScavTrap **hérite** de ClapTrap
- Les membres `public` de ClapTrap restent `public` dans ScavTrap
- Les membres `protected` de ClapTrap restent `protected` dans ScavTrap

### 2. Modificateur `protected`

```cpp
class ClapTrap 
{
protected:  // ← Pas private!
    std::string name;
    unsigned int hitpoints;
    // ...
};
```

**Pourquoi `protected` au lieu de `private`?**
- `private`: Inaccessible aux classes dérivées ❌
- `protected`: Accessible aux classes dérivées ✅
- `public`: Accessible partout (brise l'encapsulation) ❌

**Règle:** Utilisez `protected` quand vous prévoyez l'héritage.

### 3. Redéfinition de méthode (Override)

```cpp
// Dans ClapTrap
void attack(const std::string& target);

// Dans ScavTrap (redéfinie)
void attack(const std::string& target);
```

**Comment ça marche:**
- ScavTrap a sa **propre implémentation** de `attack()`
- Masque (override) la version de ClapTrap
- Utilise les attributs de ScavTrap

**Note:** Ce n'est **pas** du polymorphisme virtuel (pas de `virtual` ici).

### 4. Appel du constructeur de la classe de base

```cpp
ScavTrap::ScavTrap(const std::string& name) : ClapTrap(name)
                                               ^^^^^^^^^^^^^^^
                                               Liste d'initialisation
{
    this->hitpoints = 100;
    // ...
}
```

**Ordre d'exécution:**
1. `ClapTrap(name)` est appelé
2. Les attributs sont initialisés (HP=10, Energy=10, Damage=0)
3. Le corps du constructeur ScavTrap s'exécute
4. Les attributs sont modifiés (HP=100, Energy=50, Damage=20)

### 5. Destructeur automatique

```cpp
ScavTrap::~ScavTrap()
{
    std::cout << "ScavTrap deactivated!" << std::endl;
    // Le destructeur de ClapTrap est appelé AUTOMATIQUEMENT
}
```

**Pas besoin de:**
- Appeler explicitement `~ClapTrap()`
- C++ le fait automatiquement
- Toujours dans l'ordre inverse de la construction

---

## 📊 Diagrammes de flux

### Flux de construction (avec paramètre)

```
┌──────────────────────────────────────────────────┐
│  ScavTrap guardian("Guardian");                  │
└──────────────────┬───────────────────────────────┘
                   │
                   ▼
┌──────────────────────────────────────────────────┐
│  1. Appel ClapTrap::ClapTrap("Guardian")         │
│     ├─> name = "Guardian"                        │
│     ├─> hitpoints = 10                           │
│     ├─> energypoints = 10                        │
│     └─> attackdamage = 0                         │
│     Output: "ClapTrap Guardian has been created!"│
└──────────────────┬───────────────────────────────┘
                   │
                   ▼
┌──────────────────────────────────────────────────┐
│  2. Corps du constructeur ScavTrap               │
│     ├─> hitpoints = 100 (modifié)                │
│     ├─> energypoints = 50 (modifié)              │
│     └─> attackdamage = 20 (modifié)              │
│     Output: "ScavTrap Guardian is ready to guard"│
└──────────────────┬───────────────────────────────┘
                   │
                   ▼
┌──────────────────────────────────────────────────┐
│  Objet ScavTrap complètement construit           │
│  name="Guardian", HP=100, Energy=50, Damage=20   │
└──────────────────────────────────────────────────┘
```

### Flux de destruction

```
┌──────────────────────────────────────────────────┐
│  Fin du scope / delete                           │
└──────────────────┬───────────────────────────────┘
                   │
                   ▼
┌──────────────────────────────────────────────────┐
│  1. Appel ScavTrap::~ScavTrap()                  │
│     Output: "ScavTrap Guardian has been          │
│              deactivated!"                       │
└──────────────────┬───────────────────────────────┘
                   │
                   ▼
┌──────────────────────────────────────────────────┐
│  2. Appel automatique ClapTrap::~ClapTrap()      │
│     Output: "ClapTrap Guardian has been          │
│              destroyed!"                         │
└──────────────────┬───────────────────────────────┘
                   │
                   ▼
┌──────────────────────────────────────────────────┐
│  Objet complètement détruit                      │
└──────────────────────────────────────────────────┘
```

---

## 🔍 Explications détaillées

### Pourquoi modifier ClapTrap.hpp?

**Dans ex00:**
```cpp
class ClapTrap 
{
private:  // ← Problème pour l'héritage
    std::string name;
    // ...
};
```

**Dans ex01 (modifié):**
```cpp
class ClapTrap 
{
protected:  // ← Solution
    std::string name;
    // ...
};
```

**Raison:**
- Les membres `private` ne sont **pas accessibles** aux classes dérivées
- ScavTrap a besoin d'accéder à `name`, `hitpoints`, etc.
- `protected` permet l'accès aux classes dérivées tout en gardant l'encapsulation

### Pourquoi ScavTrap redéfinit attack()?

**Objectif:** Montrer que "ClapTraps are aware of their individuality"

```cpp
// ClapTrap
"ClapTrap Warrior attacks Enemy, causing 0 points of damage!"

// ScavTrap
"ScavTrap Warrior savagely attacks Enemy, causing 20 points of damage!"
              ^^^^^^^^^                               ^^
              Différent                          Différent
```

**Individualité:**
- Chaque type de robot a son propre style
- ClapTrap: basique, faible
- ScavTrap: agressif, fort
- Prépare pour le polymorphisme (exercices suivants)

---

## 🎓 Ce que vous devez retenir

### Concepts clés:
1. ✅ **Héritage**: `class Derived : public Base`
2. ✅ **Protected**: Accessible aux classes dérivées
3. ✅ **Construction**: Base → Dérivée
4. ✅ **Destruction**: Dérivée → Base (inverse)
5. ✅ **Redéfinition**: Même signature, nouvelle implémentation
6. ✅ **Héritage de méthodes**: ScavTrap utilise `takeDamage()` de ClapTrap
7. ✅ **Modification d'attributs**: Changer les valeurs dans le constructeur
8. ✅ **Appel constructeur base**: Liste d'initialisation

### Pièges à éviter:
- ❌ Ne pas mettre `protected` dans la classe de base
- ❌ Oublier d'appeler le constructeur de base
- ❌ Ne pas tester la chaîne de construction/destruction
- ❌ Utiliser `private` au lieu de `protected`

### Bonnes pratiques:
- ✅ Toujours afficher les messages de construction/destruction
- ✅ Tester tous les cas (énergie, HP, copie, affectation)
- ✅ Vérifier l'ordre de construction/destruction
- ✅ Documenter les différences entre base et dérivée

---

**Auteur:** Module C++ 03 - Exercise 01  
**Date:** Janvier 2026  
**Norme:** C++98  
