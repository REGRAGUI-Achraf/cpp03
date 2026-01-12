# C++ Module 03 - Exercise 00: ClapTrap

## 📋 Table des matières
1. [Vue d'ensemble](#vue-densemble)
2. [Structure du projet](#structure-du-projet)
3. [Description détaillée de la classe ClapTrap](#description-détaillée-de-la-classe-claptrap)
4. [Attributs privés](#attributs-privés)
5. [Méthodes publiques](#méthodes-publiques)
6. [Compilation et exécution](#compilation-et-exécution)
7. [Tests implémentés](#tests-implémentés)
8. [Règles de fonctionnement](#règles-de-fonctionnement)
9. [Concepts C++ utilisés](#concepts-c-utilisés)

---

## 🎯 Vue d'ensemble

Ce projet implémente la classe **ClapTrap**, un robot simple avec des points de vie, des points d'énergie et la capacité d'attaquer, de subir des dégâts et de se réparer. C'est une introduction à la programmation orientée objet en C++ et sert de base pour les exercices suivants du module 03 qui explorent l'héritage.

**Fichiers requis:**
- `Makefile`
- `main.cpp`
- `ClapTrap.hpp`
- `ClapTrap.cpp`

---

## 📁 Structure du projet

```
ex00/
├── Makefile          # Fichier de compilation
├── main.cpp          # Tests et fonction main
├── ClapTrap.hpp      # Déclaration de la classe
├── ClapTrap.cpp      # Implémentation de la classe
└── README.md         # Ce fichier
```

---

## 🤖 Description détaillée de la classe ClapTrap

La classe `ClapTrap` représente un robot simple avec des capacités limitées de combat et de réparation.

### Diagramme conceptuel:
```
┌─────────────────────────────────┐
│         ClapTrap                │
├─────────────────────────────────┤
│ - _name: string                 │
│ - _hitPoints: unsigned int      │
│ - _energyPoints: unsigned int   │
│ - _attackDamage: unsigned int   │
├─────────────────────────────────┤
│ + ClapTrap()                    │
│ + ClapTrap(name)                │
│ + ~ClapTrap()                   │
│ + attack(target)                │
│ + takeDamage(amount)            │
│ + beRepaired(amount)            │
└─────────────────────────────────┘
```

---

## 🔒 Attributs privés

Tous les attributs sont **privés** pour respecter l'encapsulation:

| Attribut | Type | Valeur initiale | Description |
|----------|------|-----------------|-------------|
| `_name` | `std::string` | Paramètre constructeur | Nom du ClapTrap |
| `_hitPoints` | `unsigned int` | **10** | Points de vie (santé) |
| `_energyPoints` | `unsigned int` | **10** | Points d'énergie |
| `_attackDamage` | `unsigned int` | **0** | Dégâts d'attaque |

### Détails:
- **_name**: Identifiant unique du ClapTrap, passé au constructeur
- **_hitPoints**: Représente la santé. À 0, le ClapTrap est détruit et ne peut plus agir
- **_energyPoints**: Nécessaire pour attaquer ou se réparer. Chaque action coûte 1 point
- **_attackDamage**: Dégâts infligés lors d'une attaque (0 par défaut dans cet exercice)

---

## 🛠️ Méthodes publiques

### Constructeurs et destructeur

#### 1. **Constructeur par défaut**
```cpp
ClapTrap();
```
- Crée un ClapTrap avec le nom "Default"
- Initialise tous les attributs aux valeurs par défaut
- **Affiche**: "ClapTrap default constructor called"

#### 2. **Constructeur paramétré**
```cpp
ClapTrap(const std::string& name);
```
- Crée un ClapTrap avec un nom personnalisé
- Initialise: HP=10, Energy=10, Damage=0
- **Affiche**: "ClapTrap [name] has been created!"

#### 3. **Constructeur de copie**
```cpp
ClapTrap(const ClapTrap& other);
```
- Crée une copie d'un ClapTrap existant
- Copie tous les attributs
- **Affiche**: "ClapTrap copy constructor called"

#### 4. **Opérateur d'affectation**
```cpp
ClapTrap& operator=(const ClapTrap& other);
```
- Permet l'affectation entre ClapTraps
- Protégé contre l'auto-affectation
- **Affiche**: "ClapTrap assignment operator called"

#### 5. **Destructeur**
```cpp
~ClapTrap();
```
- Appelé à la destruction de l'objet
- **Affiche**: "ClapTrap [name] has been destroyed!"

---

### Méthodes d'action

#### 1. **attack(const std::string& target)**
```cpp
void attack(const std::string& target);
```

**Fonction**: Attaque une cible en infligeant des dégâts

**Conditions de fonctionnement**:
- ✅ Nécessite au moins 1 point d'énergie
- ✅ Nécessite au moins 1 point de vie
- ⚡ Coûte 1 point d'énergie

**Comportement**:
- Si énergie = 0: Affiche "ClapTrap [name] has no energy points left and cannot attack!"
- Si HP = 0: Affiche "ClapTrap [name] has no hit points left and cannot attack!"
- Si succès: Affiche "ClapTrap [name] attacks [target], causing [damage] points of damage!"

**Exemple**:
```
ClapTrap Warrior attacks Enemy1, causing 0 points of damage!
```

---

#### 2. **takeDamage(unsigned int amount)**
```cpp
void takeDamage(unsigned int amount);
```

**Fonction**: Fait subir des dégâts au ClapTrap

**Comportement**:
- Si déjà mort (HP = 0): Affiche "ClapTrap [name] is already destroyed!"
- Si dégâts ≥ HP actuels: HP devient 0, affiche destruction
- Sinon: Réduit les HP et affiche les HP restants

**Exemples**:
```
ClapTrap Tank takes 3 points of damage! (7 HP remaining)
ClapTrap Tank takes 10 points of damage and is destroyed!
```

**Note importante**: Cette méthode NE coûte PAS d'énergie (c'est une action subie, pas volontaire)

---

#### 3. **beRepaired(unsigned int amount)**
```cpp
void beRepaired(unsigned int amount);
```

**Fonction**: Répare le ClapTrap en regagnant des points de vie

**Conditions de fonctionnement**:
- ✅ Nécessite au moins 1 point d'énergie
- ✅ Nécessite au moins 1 point de vie
- ⚡ Coûte 1 point d'énergie

**Comportement**:
- Si énergie = 0: Affiche "ClapTrap [name] has no energy points left and cannot be repaired!"
- Si HP = 0: Affiche "ClapTrap [name] has no hit points left and cannot be repaired!"
- Si succès: Ajoute les HP et affiche le total

**Exemple**:
```
ClapTrap Healer is repaired for 3 hit points! (13 HP total)
```

**Note**: Les HP peuvent dépasser 10 après réparation (pas de limite supérieure)

---

### Getters (méthodes accesseurs)

Ces méthodes permettent de consulter l'état interne du ClapTrap:

```cpp
std::string getName() const;           // Retourne le nom
unsigned int getHitPoints() const;     // Retourne les HP actuels
unsigned int getEnergyPoints() const;  // Retourne l'énergie actuelle
unsigned int getAttackDamage() const;  // Retourne les dégâts d'attaque
```

**Note**: Marquées `const` car elles ne modifient pas l'objet

---

## ⚙️ Compilation et exécution

### Compilation
```bash
make
```

Cette commande:
1. Compile `ClapTrap.cpp` et `main.cpp`
2. Crée l'exécutable `claptrap`
3. Utilise les flags: `-Wall -Wextra -Werror -std=c++98`

### Exécution
```bash
./claptrap
```

### Autres commandes Makefile
```bash
make clean   # Supprime les fichiers objets (.o)
make fclean  # Supprime les .o et l'exécutable
make re      # Recompile tout (fclean + all)
```

---

## 🧪 Tests implémentés

Le fichier `main.cpp` contient **8 suites de tests** complètes:

### Test 1: Construction et destruction basiques
- Vérifie que les constructeurs/destructeurs affichent les messages appropriés
- Teste la portée des objets (scope)

### Test 2: Fonction d'attaque
- Teste plusieurs attaques successives
- Vérifie la déduction d'énergie

### Test 3: Réception de dégâts
- Teste différentes quantités de dégâts
- Vérifie la destruction à 0 HP
- Teste l'impossibilité d'endommager un ClapTrap déjà détruit

### Test 4: Fonction de réparation
- Teste la réparation après avoir subi des dégâts
- Vérifie l'augmentation des HP
- Vérifie la déduction d'énergie

### Test 5: Épuisement d'énergie
- Effectue 11 actions (10 possibles + 1 impossible)
- Alterne entre attaques et réparations
- Vérifie que l'action 11 échoue par manque d'énergie

### Test 6: Impossibilité d'agir en étant mort
- Détruit le ClapTrap (0 HP)
- Tente d'attaquer → doit échouer
- Tente de se réparer → doit échouer

### Test 7: Constructeur de copie et opérateur d'affectation
- Teste le constructeur de copie
- Teste l'opérateur d'affectation
- Vérifie que tous les attributs sont copiés

### Test 8: Tests des getters
- Affiche tous les attributs initiaux
- Modifie l'état du ClapTrap
- Réaffiche les attributs modifiés

---

## 📏 Règles de fonctionnement

### Matrice de disponibilité des actions

| État du ClapTrap | attack() | beRepaired() | takeDamage() |
|-----------------|----------|--------------|--------------|
| HP > 0, Energy > 0 | ✅ Possible | ✅ Possible | ✅ Toujours possible |
| HP > 0, Energy = 0 | ❌ Impossible | ❌ Impossible | ✅ Toujours possible |
| HP = 0, Energy > 0 | ❌ Impossible | ❌ Impossible | ⚠️ Message "already destroyed" |
| HP = 0, Energy = 0 | ❌ Impossible | ❌ Impossible | ⚠️ Message "already destroyed" |

### Coûts en énergie
- `attack()`: **-1 énergie** par utilisation
- `beRepaired()`: **-1 énergie** par utilisation
- `takeDamage()`: **Aucun coût** (action subie)

### Règles importantes
1. **Pas d'énergie négative**: L'énergie ne peut pas descendre en dessous de 0
2. **HP peuvent augmenter**: Pas de limite supérieure après réparation
3. **Actions atomiques**: Une action réussie consomme l'énergie même si l'effet est minimal
4. **Mort permanente**: Un ClapTrap à 0 HP ne peut plus agir (sauf recevoir des dégâts)

---

## 💡 Concepts C++ utilisés

### 1. **Encapsulation**
- Attributs privés (`private`)
- Accès contrôlé via getters publics
- Protection des données internes

### 2. **Constructeurs multiples**
- Constructeur par défaut
- Constructeur paramétré
- Constructeur de copie
- Liste d'initialisation (`:` syntax)

### 3. **Règle du Coplien (Form canonique)**
```cpp
class ClapTrap {
    ClapTrap();                              // Constructeur par défaut
    ClapTrap(const ClapTrap& other);         // Constructeur de copie
    ClapTrap& operator=(const ClapTrap&);    // Opérateur d'affectation
    ~ClapTrap();                             // Destructeur
};
```

### 4. **Const correctness**
- Méthodes `const` pour les getters
- Paramètres `const` par référence pour éviter les copies

### 5. **unsigned int**
- Utilisé pour les valeurs qui ne peuvent pas être négatives
- HP, énergie, dégâts sont toujours ≥ 0

### 6. **Gestion de la mémoire**
- Destructeur pour le nettoyage
- Protection contre l'auto-affectation dans `operator=`

### 7. **Streams de sortie**
- `std::cout` pour afficher les messages
- `std::endl` pour les sauts de ligne avec flush

---

## 📊 Diagrammes de flux des fonctions principales

### 1. Diagramme de flux: attack(target)

Ce diagramme montre le processus complet d'une attaque, avec toutes les validations nécessaires.

```
                    ┌─────────────────────────────┐
                    │  attack(target) appelée     │
                    │  Paramètre: string target   │
                    └──────────────┬──────────────┘
                                   │
                                   ▼
                    ┌──────────────────────────────┐
                    │ Vérification #1:             │
                    │ _energyPoints == 0 ?         │
                    └──────┬────────────────┬──────┘
                           │                │
                      OUI  │                │ NON
                           ▼                │
        ┌──────────────────────────────┐   │
        │ Message d'erreur:            │   │
        │ "ClapTrap [name] has no      │   │
        │ energy points left and       │   │
        │ cannot attack!"              │   │
        └──────────────┬───────────────┘   │
                       │                   │
                       ▼                   ▼
                  ┌────────┐    ┌──────────────────────────────┐
                  │ return │    │ Vérification #2:             │
                  └────────┘    │ _hitPoints == 0 ?            │
                                └──────┬────────────────┬──────┘
                                       │                │
                                  OUI  │                │ NON
                                       ▼                │
                    ┌──────────────────────────────┐   │
                    │ Message d'erreur:            │   │
                    │ "ClapTrap [name] has no      │   │
                    │ hit points left and          │   │
                    │ cannot attack!"              │   │
                    └──────────────┬───────────────┘   │
                                   │                   │
                                   ▼                   ▼
                              ┌────────┐    ┌─────────────────────┐
                              │ return │    │ Toutes vérifications│
                              └────────┘    │ passées ✓           │
                                            └──────────┬──────────┘
                                                       │
                                                       ▼
                                            ┌─────────────────────┐
                                            │ Action effectuée:   │
                                            │ _energyPoints--     │
                                            │ (diminue de 1)      │
                                            └──────────┬──────────┘
                                                       │
                                                       ▼
                                            ┌─────────────────────────────────┐
                                            │ Message de succès:              │
                                            │ "ClapTrap [name] attacks        │
                                            │ [target], causing               │
                                            │ [_attackDamage] points of       │
                                            │ damage!"                        │
                                            └──────────────┬──────────────────┘
                                                           │
                                                           ▼
                                                    ┌──────────┐
                                                    │   FIN    │
                                                    └──────────┘
```

**Explication détaillée:**

1. **Entrée**: La méthode reçoit le nom de la cible (`target`)

2. **Première validation (énergie)**:
   - Si `_energyPoints == 0` → Échec immédiat
   - Message: "has no energy points left and cannot attack!"
   - L'attaque est annulée, pas de modification d'état

3. **Deuxième validation (points de vie)**:
   - Si `_hitPoints == 0` → Échec (ClapTrap mort)
   - Message: "has no hit points left and cannot attack!"
   - L'attaque est annulée

4. **Exécution de l'attaque**:
   - Déduction de 1 point d'énergie
   - Affichage du message avec les dégâts (`_attackDamage`)
   - Aucun effet sur la cible (pas d'interaction directe entre instances)

5. **Sortie**: La fonction se termine

---

### 2. Diagramme de flux: takeDamage(amount)

```
                    ┌─────────────────────────────┐
                    │  takeDamage(amount)         │
                    │  Paramètre: unsigned int    │
                    └──────────────┬──────────────┘
                                   │
                                   ▼
                    ┌──────────────────────────────┐
                    │ Vérification:                │
                    │ _hitPoints == 0 ?            │
                    │ (déjà mort?)                 │
                    └──────┬────────────────┬──────┘
                           │                │
                      OUI  │                │ NON
                           ▼                │
        ┌──────────────────────────────┐   │
        │ Message:                     │   │
        │ "ClapTrap [name] is          │   │
        │ already destroyed!"          │   │
        └──────────────┬───────────────┘   │
                       │                   │
                       ▼                   ▼
                  ┌────────┐    ┌──────────────────────────────┐
                  │ return │    │ Comparaison:                 │
                  └────────┘    │ amount >= _hitPoints ?       │
                                └──────┬────────────────┬──────┘
                                       │                │
                                  OUI  │                │ NON
                          (Dégâts      │                │ (Dégâts
                           mortels)    │                │  partiels)
                                       ▼                ▼
                    ┌─────────────────────────┐  ┌──────────────────────┐
                    │ _hitPoints = 0          │  │ _hitPoints -= amount │
                    │ (Destruction totale)    │  │ (Survit aux dégâts)  │
                    └──────────┬──────────────┘  └──────────┬───────────┘
                               │                            │
                               ▼                            ▼
                ┌────────────────────────────┐  ┌─────────────────────────┐
                │ Message:                   │  │ Message:                │
                │ "ClapTrap [name] takes     │  │ "ClapTrap [name] takes  │
                │ [amount] points of damage  │  │ [amount] points of      │
                │ and is destroyed!"         │  │ damage! ([_hitPoints]   │
                │                            │  │ HP remaining)"          │
                └─────────────┬──────────────┘  └──────────┬──────────────┘
                              │                            │
                              └──────────┬─────────────────┘
                                         ▼
                                  ┌──────────┐
                                  │   FIN    │
                                  └──────────┘
```

**Explication détaillée:**

1. **Vérification initiale**: Si le ClapTrap est déjà à 0 HP, affiche un message et termine

2. **Calcul des dégâts**:
   - Si `amount >= _hitPoints` → Mort (HP = 0)
   - Sinon → HP diminuent de `amount`

3. **Messages différenciés**:
   - Mort: "...is destroyed!"
   - Survie: "...([X] HP remaining)"

4. **Note importante**: Cette fonction NE consomme PAS d'énergie (c'est une action subie)

---

### 3. Diagramme de flux: beRepaired(amount)

```
                    ┌─────────────────────────────┐
                    │  beRepaired(amount)         │
                    │  Paramètre: unsigned int    │
                    └──────────────┬──────────────┘
                                   │
                                   ▼
                    ┌──────────────────────────────┐
                    │ Vérification #1:             │
                    │ _energyPoints == 0 ?         │
                    └──────┬────────────────┬──────┘
                           │                │
                      OUI  │                │ NON
                           ▼                │
        ┌──────────────────────────────┐   │
        │ Message d'erreur:            │   │
        │ "ClapTrap [name] has no      │   │
        │ energy points left and       │   │
        │ cannot be repaired!"         │   │
        └──────────────┬───────────────┘   │
                       │                   │
                       ▼                   ▼
                  ┌────────┐    ┌──────────────────────────────┐
                  │ return │    │ Vérification #2:             │
                  └────────┘    │ _hitPoints == 0 ?            │
                                └──────┬────────────────┬──────┘
                                       │                │
                                  OUI  │                │ NON
                                       ▼                │
                    ┌──────────────────────────────┐   │
                    │ Message d'erreur:            │   │
                    │ "ClapTrap [name] has no      │   │
                    │ hit points left and          │   │
                    │ cannot be repaired!"         │   │
                    └──────────────┬───────────────┘   │
                                   │                   │
                                   ▼                   ▼
                              ┌────────┐    ┌─────────────────────┐
                              │ return │    │ Toutes vérifications│
                              └────────┘    │ passées ✓           │
                                            └──────────┬──────────┘
                                                       │
                                                       ▼
                                            ┌─────────────────────┐
                                            │ Actions effectuées: │
                                            │ 1. _energyPoints--  │
                                            │ 2. _hitPoints +=    │
                                            │    amount           │
                                            └──────────┬──────────┘
                                                       │
                                                       ▼
                                            ┌─────────────────────────────────┐
                                            │ Message de succès:              │
                                            │ "ClapTrap [name] is repaired    │
                                            │ for [amount] hit points!        │
                                            │ ([_hitPoints] HP total)"        │
                                            └──────────────┬──────────────────┘
                                                           │
                                                           ▼
                                                    ┌──────────┐
                                                    │   FIN    │
                                                    └──────────┘
```

**Explication détaillée:**

1. **Validations identiques à attack()**:
   - Vérifie l'énergie disponible
   - Vérifie que le ClapTrap n'est pas mort

2. **Actions de réparation**:
   - Consomme 1 point d'énergie
   - Ajoute `amount` aux HP (pas de limite max!)

3. **Message**: Affiche les HP totaux après réparation

4. **Note**: Les HP peuvent dépasser 10 (valeur initiale)

---

## 🔄 Table de comparaison des trois fonctions

| Critère | attack() | takeDamage() | beRepaired() |
|---------|----------|--------------|--------------|
| **Vérifie énergie** | ✅ Oui | ❌ Non | ✅ Oui |
| **Vérifie HP** | ✅ Oui | ⚠️ Oui (différent) | ✅ Oui |
| **Consomme énergie** | ✅ -1 | ❌ 0 | ✅ -1 |
| **Modifie HP** | ❌ Non* | ✅ Diminue | ✅ Augmente |
| **Peut échouer** | ✅ Oui | ❌ Non** | ✅ Oui |
| **Type d'action** | Volontaire | Subie | Volontaire |

*L'attaque ne modifie pas les HP du ClapTrap qui attaque, seulement de la cible (non implémentée)  
**takeDamage() affiche un message si déjà mort, mais ne "rate" pas techniquement

---

## 🎯 Séquence typique d'utilisation

Voici un exemple de scénario complet avec l'état du ClapTrap à chaque étape:

```
État initial: HP=10, Energy=10, Damage=0

1. attack("Enemy")
   → Coût: -1 Energy
   → État: HP=10, Energy=9
   → Message: "ClapTrap attacks Enemy, causing 0 points of damage!"

2. takeDamage(3)
   → Coût: Aucun
   → État: HP=7, Energy=9
   → Message: "ClapTrap takes 3 points of damage! (7 HP remaining)"

3. beRepaired(2)
   → Coût: -1 Energy
   → État: HP=9, Energy=8
   → Message: "ClapTrap is repaired for 2 hit points! (9 HP total)"

4. attack("Boss") × 8 fois
   → Coût: -8 Energy
   → État: HP=9, Energy=0
   → Messages: 8 attaques réussies

5. attack("LastEnemy")
   → Impossible! (Energy=0)
   → État: HP=9, Energy=0 (inchangé)
   → Message: "ClapTrap has no energy points left and cannot attack!"

6. takeDamage(9)
   → Coût: Aucun
   → État: HP=0, Energy=0
   → Message: "ClapTrap takes 9 points of damage and is destroyed!"

7. beRepaired(5)
   → Impossible! (HP=0)
   → État: HP=0, Energy=0 (inchangé)
   → Message: "ClapTrap has no hit points left and cannot be repaired!"
```

---

## 🎓 Points pédagogiques

### Ce que cet exercice enseigne:

1. **Conception de classe simple**
   - Attributs privés avec comportements publics
   - Séparation interface (.hpp) / implémentation (.cpp)

2. **Gestion d'état**
   - Un objet a un état qui évolue
   - Les actions dépendent de l'état actuel

3. **Validation des conditions**
   - Vérifier avant d'agir
   - Messages d'erreur descriptifs

4. **Préparation à l'héritage**
   - Cette classe servira de base dans ex01, ex02, ex03
   - Structure extensible

---

## 🚀 Améliorations possibles (non requises)

- Ajouter un système de niveau
- Implémenter différents types d'attaques
- Créer un système d'expérience
- Ajouter des buffs/debuffs temporaires

---

## 📝 Notes de conformité

✅ **Conforme à C++98**
- Pas d'auto, nullptr, range-based loops
- Utilise `std::string` (pas de string_view)
- Pas de move semantics

✅ **Flags de compilation respectés**
- `-Wall -Wextra -Werror`
- Aucun warning lors de la compilation

✅ **Forme canonique orthodoxe**
- Les 4 méthodes requises sont implémentées

---

## 📖 Exemples de sortie

```
=== Test 2: Attack Function ===
ClapTrap Warrior has been created!
ClapTrap Warrior attacks Enemy1, causing 0 points of damage!
ClapTrap Warrior attacks Enemy2, causing 0 points of damage!
ClapTrap Warrior attacks Enemy3, causing 0 points of damage!
ClapTrap Warrior has been destroyed!

=== Test 6: Cannot Act When Dead ===
ClapTrap Mortal has been created!
ClapTrap Mortal takes 10 points of damage and is destroyed!
ClapTrap Mortal has no hit points left and cannot attack!
ClapTrap Mortal has no hit points left and cannot be repaired!
ClapTrap Mortal has been destroyed!
```

---

## 🔗 Liens avec les exercices suivants

- **ex01**: ScavTrap hérite de ClapTrap
- **ex02**: FragTrap hérite de ClapTrap
- **ex03**: DiamondTrap utilise l'héritage multiple

Cette base solide permet de comprendre comment l'héritage modifie et étend les comportements.

---

**Auteur**: Module C++ 03 - Exercise 00  
**Date**: Janvier 2026  
**Standard**: C++98
