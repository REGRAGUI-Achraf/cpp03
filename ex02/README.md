# C++ Module 03 - Exercise 02: FragTrap

## 📋 Table des matières
1. [Vue d'ensemble](#vue-densemble)
2. [Structure du projet](#structure-du-projet)
3. [Hiérarchie des classes](#hiérarchie-des-classes)
4. [FragTrap - Classe dérivée](#fragtrap---classe-dérivée)
5. [Chaîne de construction/destruction](#chaîne-de-constructiondestruction)
6. [Comparaison ClapTrap vs FragTrap](#comparaison-claptrap-vs-fragtrap)
7. [Compilation et exécution](#compilation-et-exécution)
8. [Tests implémentés](#tests-implémentés)
9. [Concepts C++ - Héritage](#concepts-c---héritage)
10. [Diagrammes de flux](#diagrammes-de-flux)

---

## 🎯 Vue d'ensemble

Cet exercice introduit l'**héritage** en C++. La classe **FragTrap** hérite de **ClapTrap** et possède des attributs modifiés et une capacité spéciale unique. L'objectif principal est de comprendre:

- La chaîne de construction/destruction
- L'héritage des méthodes
- La modification des attributs dans les classes dérivées
- Le polymorphisme de base

**Fichiers requis:**
- `Makefile`
- `main.cpp`
- `ClapTrap.hpp` + `ClapTrap.cpp` (de l'exercice précédent)
- `FragTrap.hpp` + `FragTrap.cpp` (nouveaux)

---

## 📁 Structure du projet

```
ex02/
├── Makefile          # Fichier de compilation
├── main.cpp          # Tests complets
├── ClapTrap.hpp      # Classe de base (modifiée pour héritage)
├── ClapTrap.cpp      # Implémentation de la classe de base
├── FragTrap.hpp      # Classe dérivée
├── FragTrap.cpp      # Implémentation de la classe dérivée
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
│          FragTrap               │ ← Classe dérivée (child)
│       (Derived Class)           │
├─────────────────────────────────┤
│ (hérite tous les attributs)     │
│ HP = 100 (modifié)              │
│ Energy = 100 (modifié)          │
│ Damage = 30 (modifié)           │
├─────────────────────────────────┤
│ + attack() [inherited]          │ ← Méthodes héritées
│ + takeDamage() [inherited]      │
│ + beRepaired() [inherited]      │
│ + highFivesGuys() [NEW]         │ ← Nouvelle méthode
└─────────────────────────────────┘
```

### Points clés:
- **Attributs protected**: `private` devient `protected` dans ClapTrap pour être accessible aux classes dérivées
- **Héritage public**: `class FragTrap : public ClapTrap`
- **Destructeur virtuel**: `virtual ~ClapTrap()` pour éviter les fuites mémoire

---

## 🤖 FragTrap - Classe dérivée

### Attributs (valeurs modifiées)

| Attribut | ClapTrap | FragTrap | Modification |
|----------|----------|----------|--------------|
| `name` | Paramètre | Paramètre | Identique |
| `hitpoints` | **10** | **100** | ×10 |
| `energypoints` | **10** | **100** | ×10 |
| `attackdamage` | **0** | **30** | +30 |

### Constructeurs et destructeur

#### 1. **Constructeur par défaut**
```cpp
FragTrap();
```
- Appelle d'abord `ClapTrap()`
- Puis modifie les attributs: HP=100, Energy=100, Damage=30
- **Affiche**: "FragTrap default constructor called"

#### 2. **Constructeur paramétré**
```cpp
FragTrap(const std::string& name);
```
- Appelle d'abord `ClapTrap(name)`
- Puis modifie les attributs
- **Affiche**: "FragTrap [name] is ready for battle!"

#### 3. **Constructeur de copie**
```cpp
FragTrap(const FragTrap& other);
```
- Appelle `ClapTrap(other)`
- **Affiche**: "FragTrap copy constructor called"

#### 4. **Destructeur**
```cpp
~FragTrap();
```
- **Affiche**: "FragTrap [name] has been dismantled!"
- Ensuite, le destructeur de ClapTrap est automatiquement appelé

#### 5. **Opérateur d'affectation**
```cpp
FragTrap& operator=(const FragTrap& other);
```
- Appelle `ClapTrap::operator=(other)`
- **Affiche**: "FragTrap assignment operator called"

---

### Méthodes

#### Méthodes héritées (de ClapTrap)
- `void attack(const std::string& target)` - Attaque (coûte 1 énergie)
- `void takeDamage(unsigned int amount)` - Subit des dégâts
- `void beRepaired(unsigned int amount)` - Se répare (coûte 1 énergie)

Ces méthodes fonctionnent exactement comme dans ClapTrap, mais avec les nouvelles valeurs d'attributs.

#### Méthode spéciale (nouvelle)

```cpp
void highFivesGuys(void);
```

**Fonction**: Demande un high-five positif!

**Comportement**:
- Si HP = 0: Affiche "FragTrap [name] is destroyed and cannot high-five!"
- Sinon: Affiche "FragTrap [name] requests a positive high-five! ✋"

**Caractéristiques**:
- NE coûte PAS d'énergie
- NE nécessite PAS d'énergie (seulement des HP > 0)
- Unique à FragTrap (pas disponible dans ClapTrap)

**Exemple**:
```
FragTrap Friendly requests a positive high-five! ✋
```

---

## 🔗 Chaîne de construction/destruction

### Ordre de construction

Lorsqu'on crée un FragTrap, les constructeurs sont appelés dans cet ordre:

```
1. ClapTrap constructor       ← Classe de base d'abord
   ↓
2. FragTrap constructor        ← Classe dérivée ensuite
```

**Exemple de sortie**:
```
ClapTrap Warrior has been created!
FragTrap Warrior is ready for battle!
```

### Ordre de destruction

La destruction se fait dans l'ordre **inverse**:

```
1. FragTrap destructor         ← Classe dérivée d'abord
   ↓
2. ClapTrap destructor         ← Classe de base ensuite
```

**Exemple de sortie**:
```
FragTrap Warrior has been dismantled!
ClapTrap Warrior has been destroyed!
```

### Pourquoi cet ordre?

**Construction (base → dérivée)**:
- La classe dérivée a besoin que la base soit initialisée
- Les attributs hérités doivent exister avant d'être utilisés
- C++ garantit que la base est prête avant d'initialiser la dérivée

**Destruction (dérivée → base)**:
- La classe dérivée peut utiliser les membres de la base pendant sa destruction
- Détruire la base d'abord rendrait les attributs hérités inutilisables
- C'est l'inverse logique de la construction

### Diagramme de vie d'un objet FragTrap

```
      NAISSANCE                    VIE                    MORT
         │                          │                       │
         ▼                          ▼                       ▼
┌────────────────┐         ┌────────────────┐     ┌────────────────┐
│ ClapTrap ctor  │────────>│   Utilisation  │────>│ FragTrap dtor  │
└───────┬────────┘         │   - attack()   │     └───────┬────────┘
        │                  │   - repair()   │             │
        ▼                  │   - highFive() │             ▼
┌────────────────┐         └────────────────┘     ┌────────────────┐
│ FragTrap ctor  │                                │ ClapTrap dtor  │
└────────────────┘                                └────────────────┘
     OBJET PRÊT                                    OBJET DÉTRUIT
```

---

## ⚖️ Comparaison ClapTrap vs FragTrap

### Table comparative complète

| Caractéristique | ClapTrap | FragTrap | Commentaire |
|-----------------|----------|----------|-------------|
| **Hit Points** | 10 | 100 | FragTrap est 10× plus résistant |
| **Energy Points** | 10 | 100 | FragTrap peut agir 100 fois |
| **Attack Damage** | 0 | 30 | FragTrap inflige des dégâts! |
| **Méthode attack()** | ✅ | ✅ (héritée) | Même code, valeurs différentes |
| **Méthode takeDamage()** | ✅ | ✅ (héritée) | Identique |
| **Méthode beRepaired()** | ✅ | ✅ (héritée) | Identique |
| **Méthode highFivesGuys()** | ❌ | ✅ (unique) | Spécifique à FragTrap |
| **Type** | Classe de base | Classe dérivée | Relation d'héritage |

### Exemple comparatif

**Attaque ClapTrap**:
```cpp
ClapTrap clap("Basic");
clap.attack("Enemy");
// Output: "ClapTrap Basic attacks Enemy, causing 0 points of damage!"
```

**Attaque FragTrap**:
```cpp
FragTrap frag("Powerful");
frag.attack("Enemy");
// Output: "ClapTrap Powerful attacks Enemy, causing 30 points of damage!"
```

⚠️ **Note**: Le message dit "ClapTrap" car c'est la méthode héritée de ClapTrap qui est utilisée!

---

## ⚙️ Compilation et exécution

### Compilation
```bash
make
```

Compile 3 fichiers:
1. `ClapTrap.cpp`
2. `FragTrap.cpp`
3. `main.cpp`

Crée l'exécutable: `fragtrap`

### Exécution
```bash
./fragtrap
```

### Commandes utiles
```bash
make clean   # Supprime les .o
make fclean  # Supprime .o + exécutable
make re      # Recompile tout
```

---

## 🧪 Tests implémentés

Le fichier `main.cpp` contient **11 suites de tests** complètes:

### Test 1: Chaîne de construction/destruction
- Vérifie l'ordre d'appel des constructeurs
- Vérifie l'ordre d'appel des destructeurs
- **Objectif**: Comprendre le mécanisme d'héritage

### Test 2: Vérification des stats initiales
- Affiche tous les attributs d'un FragTrap
- Vérifie HP=100, Energy=100, Damage=30
- **Objectif**: Confirmer les valeurs modifiées

### Test 3: Capacité spéciale highFivesGuys()
- Teste la méthode unique à FragTrap
- Appelle highFivesGuys() plusieurs fois
- **Objectif**: Tester la nouvelle fonctionnalité

### Test 4: Attaque héritée
- Teste attack() sur un FragTrap
- Vérifie que les dégâts sont 30
- Vérifie la déduction d'énergie
- **Objectif**: Confirmer l'héritage des méthodes

### Test 5: Dégâts massifs
- Inflige 95 points de dégâts (survit avec 5 HP)
- Puis 10 points supplémentaires (meurt)
- Teste highFivesGuys() après la mort
- **Objectif**: Tester la robustesse du FragTrap

### Test 6: Réparation
- Inflige 50 dégâts puis répare 30, puis 20
- Vérifie l'accumulation des HP
- **Objectif**: Tester beRepaired() hérité

### Test 7: Épuisement partiel d'énergie
- Effectue 10 actions variées
- Alterne attack(), beRepaired(), highFivesGuys()
- Affiche l'énergie restante
- **Objectif**: Tester la consommation d'énergie

### Test 8: Constructeur de copie
- Crée un FragTrap original
- Le modifie (dégâts, attaque)
- Crée une copie
- Vérifie que les attributs sont identiques
- **Objectif**: Tester la copie complète

### Test 9: Opérateur d'affectation
- Crée 2 FragTraps différents
- Affecte l'un à l'autre
- Vérifie que les attributs sont copiés
- **Objectif**: Tester l'affectation

### Test 10: Comparaison ClapTrap vs FragTrap
- Crée un ClapTrap et un FragTrap côte à côte
- Affiche leurs stats
- Les fait attaquer
- Montre la différence de puissance
- **Objectif**: Visualiser les différences

### Test 11: Test de stress - Tableau de FragTraps
- Crée un tableau de 3 FragTraps
- Les fait tous agir (high-five, attaque)
- Vérifie la destruction en masse
- **Objectif**: Tester la gestion de plusieurs instances

---

## 💡 Concepts C++ - Héritage (Explication approfondie)

L'héritage est l'un des piliers fondamentaux de la programmation orientée objet (POO). Il permet de créer des hiérarchies de classes et de réutiliser du code efficacement.

---

### 1. **Héritage public - Comprendre les trois types**

```cpp
class FragTrap : public ClapTrap
//              ^^^^^^ Type d'héritage
```

#### Les trois types d'héritage en C++

**1.1 Héritage PUBLIC** (le plus courant):
```cpp
class Derived : public Base { };
```

**Table de transformation des accès**:

| Membre dans Base | Accès dans Derived | Accès depuis l'extérieur |
|------------------|-------------------|--------------------------|
| `public` | `public` | ✅ Accessible |
| `protected` | `protected` | ❌ Inaccessible |
| `private` | ❌ Inaccessible | ❌ Inaccessible |

**Utilisation**: Relation "est-un" (is-a). Un FragTrap EST un ClapTrap.

---

**1.2 Héritage PROTECTED**:
```cpp
class Derived : protected Base { };
```

**Table de transformation des accès**:

| Membre dans Base | Accès dans Derived | Accès depuis l'extérieur |
|------------------|-------------------|--------------------------|
| `public` | `protected` | ❌ Inaccessible |
| `protected` | `protected` | ❌ Inaccessible |
| `private` | ❌ Inaccessible | ❌ Inaccessible |

**Effet**: Les membres publics de la base deviennent protected dans la dérivée.

**Utilisation**: Implémentation cachée. On veut hériter l'implémentation mais pas l'interface publique.

---

**1.3 Héritage PRIVATE** (par défaut si aucun mot-clé):
```cpp
class Derived : private Base { };
// Équivalent à:
class Derived : Base { };  // private par défaut
```

**Table de transformation des accès**:

| Membre dans Base | Accès dans Derived | Accès depuis l'extérieur |
|------------------|-------------------|--------------------------|
| `public` | `private` | ❌ Inaccessible |
| `protected` | `private` | ❌ Inaccessible |
| `private` | ❌ Inaccessible | ❌ Inaccessible |

**Effet**: Tous les membres accessibles deviennent privés.

**Utilisation**: Composition déguisée. Rarement utilisé, préférer la composition réelle.

---

#### Pourquoi on utilise l'héritage PUBLIC dans FragTrap?

```cpp
// ✅ CORRECT - Héritage public
class FragTrap : public ClapTrap
{
    // attack(), takeDamage(), beRepaired() restent publics
};

FragTrap frag("Robot");
frag.attack("Enemy");  // ✅ Fonctionne! attack() est public
```

Si on utilisait l'héritage privé:
```cpp
// ❌ MAUVAIS pour notre cas
class FragTrap : private ClapTrap
{
    // attack(), takeDamage(), beRepaired() deviennent privés!
};

FragTrap frag("Robot");
frag.attack("Enemy");  // ❌ ERREUR DE COMPILATION! attack() est privé
```

**Règle d'or**: Utilisez l'héritage public quand vous voulez que la classe dérivée conserve toute l'interface publique de la base.

---

### 2. **Attributs protected - Le modificateur intermédiaire**

#### Problème avec private

```cpp
class ClapTrap {
private:
    std::string name;  // Privé!
};

class FragTrap : public ClapTrap {
public:
    void showName() {
        std::cout << name;  // ❌ ERREUR! name est privé dans ClapTrap
    }
};
```

**Erreur de compilation**: `'name' is a private member of 'ClapTrap'`

---

#### Solution avec protected

```cpp
class ClapTrap {
protected:
    std::string name;  // Protected!
};

class FragTrap : public ClapTrap {
public:
    void showName() {
        std::cout << name;  // ✅ OK! name est protected, accessible aux dérivées
    }
};
```

---

#### Règles de visibilité complètes

**Table complète avec exemples**:

| Modificateur | Classe elle-même | Classes dérivées | Monde extérieur | Exemple |
|--------------|------------------|------------------|-----------------|---------|
| `private` | ✅ Oui | ❌ Non | ❌ Non | Détails d'implémentation secrets |
| `protected` | ✅ Oui | ✅ Oui | ❌ Non | Données partagées avec les dérivées |
| `public` | ✅ Oui | ✅ Oui | ✅ Oui | Interface publique de la classe |

---

#### Exemple concret avec nos classes

```cpp
class ClapTrap {
private:
    int secretCounter;        // ❌ Inaccessible partout sauf dans ClapTrap

protected:
    std::string name;         // ✅ Accessible dans ClapTrap ET FragTrap
    unsigned int hitpoints;   // ✅ Accessible dans ClapTrap ET FragTrap

public:
    void attack();            // ✅ Accessible partout
};

class FragTrap : public ClapTrap {
public:
    void highFivesGuys() {
        std::cout << name;          // ✅ OK - protected
        std::cout << hitpoints;     // ✅ OK - protected
        std::cout << secretCounter; // ❌ ERREUR - private
    }
};

int main() {
    FragTrap frag("Bob");
    frag.attack();              // ✅ OK - public
    std::cout << frag.name;     // ❌ ERREUR - protected
    std::cout << frag.hitpoints;// ❌ ERREUR - protected
}
```

---

#### Pourquoi ne pas tout mettre en public?

**Option 1 - Tout public (MAUVAIS)**:
```cpp
class ClapTrap {
public:
    std::string name;
    unsigned int hitpoints;  // ⚠️ Danger!
};

// N'importe qui peut faire n'importe quoi:
ClapTrap clap("Bob");
clap.hitpoints = -50;     // ❌ HP négatifs! Pas de validation!
clap.name = "";           // ❌ Nom vide!
```

**Option 2 - Protected (BON)**:
```cpp
class ClapTrap {
protected:
    std::string name;
    unsigned int hitpoints;  // ✅ Contrôlé
    
public:
    void takeDamage(unsigned int amount) {
        // ✅ Validation avant modification
        if (amount >= hitpoints)
            hitpoints = 0;
        else
            hitpoints -= amount;
    }
};
```

**Avantages de protected**:
1. ✅ Encapsulation préservée (validation possible)
2. ✅ Accessible aux classes dérivées (flexibilité)
3. ✅ Caché au monde extérieur (sécurité)

---

### 3. **Liste d'initialisation du parent - Mécanisme en profondeur**

#### Qu'est-ce qui se passe vraiment?

```cpp
FragTrap::FragTrap(const std::string& name) : ClapTrap(name)
//                                            ^^^^^^^^^^^^^^^^
//                                            Membre initializer list
{
    this->hitpoints = 100;
    this->energypoints = 100;
    this->attackdamage = 30;
}
```

#### Séquence d'exécution détaillée

```
Étape 1: Appel de FragTrap("Robot")
   │
   ├─> Étape 2: AVANT le corps du constructeur
   │      │
   │      └─> ClapTrap(name) est appelé
   │             │
   │             ├─> name = "Robot"
   │             ├─> hitpoints = 10
   │             ├─> energypoints = 10
   │             └─> attackdamage = 0
   │
   ├─> Étape 3: Corps du constructeur FragTrap
   │      │
   │      ├─> hitpoints = 100    (écrase la valeur)
   │      ├─> energypoints = 100 (écrase la valeur)
   │      └─> attackdamage = 30  (écrase la valeur)
   │
   └─> Étape 4: Objet FragTrap prêt
```

---

#### Pourquoi la liste d'initialisation est obligatoire?

**Erreur courante - Sans liste d'initialisation**:
```cpp
FragTrap::FragTrap(const std::string& name)
{
    // ❌ ERREUR DE COMPILATION!
    // ClapTrap n'a pas de constructeur par défaut!
    this->name = name;
}
```

**Erreur**: `no matching constructor for initialization of 'ClapTrap'`

**Pourquoi?** C++ doit construire la partie ClapTrap AVANT le corps du constructeur FragTrap. Sans liste d'initialisation, il cherche `ClapTrap()` qui n'existe pas.

---

#### Différence: Initialisation vs Affectation

**Initialisation (efficace)**:
```cpp
FragTrap::FragTrap(const std::string& name) : ClapTrap(name)
//                                            ^^^^^^^^^^^^^^
//                                            Initialisation directe
{
    // Les attributs sont DÉJÀ initialisés ici
}
```

**Affectation (inefficace)**:
```cpp
FragTrap::FragTrap(const std::string& name)
{
    // 1. ClapTrap() est appelé (initialisation par défaut)
    // 2. Puis affectation:
    this->name = name;  // Double travail!
}
```

**Performance**:
- **Initialisation**: 1 opération (construction directe)
- **Affectation**: 2 opérations (construction par défaut + affectation)

---

#### Ordre d'initialisation (IMPORTANT!)

L'ordre dans la liste d'initialisation N'A PAS D'IMPORTANCE. C'est l'ordre de **déclaration** qui compte!

```cpp
class Test {
    int a;
    int b;
    int c;
    
public:
    // ⚠️ Ordre d'initialisation: a, b, c (ordre de déclaration)
    Test() : c(3), a(1), b(2)  // Écrit dans le désordre
    {
        // Réellement initialisé: a=1, b=2, c=3
    }
};
```

**Pour l'héritage**:
```cpp
FragTrap::FragTrap(const std::string& name) 
    : ClapTrap(name)  // ✅ TOUJOURS initialisé en premier (classe de base)
{
    // Puis les attributs propres à FragTrap (s'il y en avait)
}
```

**Ordre garanti**:
1. Classe de base (ClapTrap)
2. Attributs membres dans l'ordre de déclaration
3. Corps du constructeur

---

### 4. **Destructeur virtuel - Comprendre le polymorphisme**

#### Le problème sans virtual

**Code problématique**:
```cpp
class ClapTrap {
public:
    ~ClapTrap() { /* nettoyage ClapTrap */ }
    //  ^
    //  Pas de virtual!
};

class FragTrap : public ClapTrap {
private:
    int* largeArray;  // Ressource dynamique
    
public:
    FragTrap() {
        largeArray = new int[1000000];  // Allocation mémoire
    }
    
    ~FragTrap() {
        delete[] largeArray;  // Libération mémoire
        std::cout << "FragTrap destroyed" << std::endl;
    }
};

// Utilisation:
ClapTrap* ptr = new FragTrap("Robot");
delete ptr;  // ⚠️ PROBLÈME!
```

**Ce qui se passe**:
```
1. Appel de ~ClapTrap() seulement
2. ~FragTrap() N'EST JAMAIS APPELÉ!
3. largeArray N'EST JAMAIS LIBÉRÉ
4. → FUITE MÉMOIRE!
```

---

#### La solution avec virtual

**Code correct**:
```cpp
class ClapTrap {
public:
    virtual ~ClapTrap() { /* nettoyage ClapTrap */ }
    //^^^^^^
    //Mot-clé magique!
};

class FragTrap : public ClapTrap {
private:
    int* largeArray;
    
public:
    FragTrap() {
        largeArray = new int[1000000];
    }
    
    ~FragTrap() {  // Automatiquement virtuel aussi
        delete[] largeArray;
        std::cout << "FragTrap destroyed" << std::endl;
    }
};

// Utilisation:
ClapTrap* ptr = new FragTrap("Robot");
delete ptr;  // ✅ CORRECT!
```

**Ce qui se passe maintenant**:
```
1. Appel de ~FragTrap() d'abord (grâce à virtual)
2. Libération de largeArray ✅
3. Puis appel de ~ClapTrap()
4. → Pas de fuite mémoire!
```

---

#### Comment fonctionne virtual?

**Concept: Table des fonctions virtuelles (vtable)**

```
Sans virtual:
┌─────────────────┐
│ ClapTrap* ptr   │ ──> Regarde le TYPE du pointeur
└─────────────────┘     └─> Appelle ~ClapTrap()
        │
        ▼
   ┌─────────────┐
   │ FragTrap    │     ~FragTrap() jamais appelé ❌
   │ object      │
   └─────────────┘

Avec virtual:
┌─────────────────┐
│ ClapTrap* ptr   │ ──> Regarde la vtable
└─────────────────┘     └─> Trouve ~FragTrap()
        │
        ▼
   ┌─────────────┐
   │ FragTrap    │────> vtable
   │ object      │       ├─ ~FragTrap() ✅
   └─────────────┘       └─ autres méthodes virtuelles
```

**vtable (Virtual Table)**:
- Chaque classe avec fonctions virtuelles a une vtable
- Chaque objet a un pointeur caché vers sa vtable (vptr)
- La vtable contient les adresses des bonnes fonctions à appeler

---

#### Coût de virtual

**Coût en mémoire**:
- Chaque objet: +8 bytes (pointeur vtable sur 64-bit)
- Chaque classe: une vtable (tableau de pointeurs)

**Coût en performance**:
- Appel de fonction: indirection supplémentaire (chercher dans vtable)
- Très faible dans la plupart des cas (quelques nanosecondes)

**Notre cas**:
```cpp
virtual ~ClapTrap();
```
- Coût négligeable
- Sécurité énorme (évite fuites mémoire)
- ✅ **TOUJOURS utiliser virtual pour destructeurs de classes de base!**

---

#### Règle complète du destructeur virtuel

```cpp
// ✅ BON - Classe de base
class Base {
public:
    virtual ~Base() { }
};

// ✅ BON - Classe dérivée (virtual automatiquement)
class Derived : public Base {
public:
    ~Derived() { }  // Déjà virtuel (hérité)
};

// ✅ BON - Peut écrire virtual explicitement pour clarté
class Derived2 : public Base {
public:
    virtual ~Derived2() { }  // Explicite mais redondant
};
```

**Quand NE PAS utiliser virtual**:
- Classe finale qui ne sera JAMAIS une base
- Pas d'allocation dynamique ni héritage prévu
- Performance critique (très rare)

---

### 5. **Appel explicite de méthodes parentes - Résolution de portée**

#### L'opérateur de résolution de portée `::`

```cpp
FragTrap& FragTrap::operator=(const FragTrap& other)
{
    if (this != &other)
    {
        ClapTrap::operator=(other);
        //       ^^
        //       Dit: "Appelle operator= de ClapTrap"
    }
    return *this;
}
```

---

#### Pourquoi c'est nécessaire?

**Sans appel explicite (ERREUR)**:
```cpp
FragTrap& FragTrap::operator=(const FragTrap& other)
{
    if (this != &other)
    {
        // ❌ Les attributs de ClapTrap ne sont PAS copiés!
        // On copie seulement les attributs propres à FragTrap (il n'y en a pas)
    }
    return *this;
}
```

**Résultat**:
```cpp
FragTrap f1("Alpha");
f1.takeDamage(30);  // HP = 70

FragTrap f2("Beta");
f2 = f1;  // Copie

std::cout << f2.getName();       // ❌ "Beta" (pas changé!)
std::cout << f2.getHitPoints();  // ❌ 100 (pas copié!)
```

---

#### Avec appel explicite (CORRECT)

```cpp
FragTrap& FragTrap::operator=(const FragTrap& other)
{
    if (this != &other)
    {
        ClapTrap::operator=(other);  // ✅ Copie name, hitpoints, etc.
    }
    return *this;
}
```

**Résultat**:
```cpp
FragTrap f1("Alpha");
f1.takeDamage(30);  // HP = 70

FragTrap f2("Beta");
f2 = f1;  // Copie

std::cout << f2.getName();       // ✅ "Alpha"
std::cout << f2.getHitPoints();  // ✅ 70
```

---

#### Autres utilisations de `::`

**1. Appeler une méthode spécifique dans une hiérarchie**:
```cpp
class Base {
public:
    void show() { std::cout << "Base" << std::endl; }
};

class Derived : public Base {
public:
    void show() { std::cout << "Derived" << std::endl; }
    
    void showBoth() {
        Base::show();    // Affiche "Base"
        show();          // Affiche "Derived" (ou this->show())
    }
};
```

**2. Accéder à des membres cachés**:
```cpp
class ClapTrap {
protected:
    int damage = 10;
};

class FragTrap : public ClapTrap {
private:
    int damage = 30;  // Cache ClapTrap::damage
    
public:
    void showDamages() {
        std::cout << damage;               // 30 (FragTrap)
        std::cout << ClapTrap::damage;     // 10 (ClapTrap)
        std::cout << this->damage;         // 30 (FragTrap)
    }
};
```

---

### 6. **Relation "est-un" (is-a) - Principe de substitution de Liskov**

#### Le principe fondamental

```cpp
FragTrap frag("Robot");
ClapTrap* ptr = &frag;  // ✅ Valide! Un FragTrap EST un ClapTrap
```

**Principe de Liskov (LSP)**:
> "Si S est un sous-type de T, alors les objets de type T peuvent être remplacés par des objets de type S sans altérer les propriétés désirables du programme."

En français: **Un FragTrap peut être utilisé partout où on attend un ClapTrap.**

---

#### Conversions de types avec l'héritage

**1. Upcasting (conversion ascendante) - TOUJOURS SÛRE**:
```cpp
FragTrap frag("Robot");

// ✅ Implicite et sûr
ClapTrap* ptr1 = &frag;           // Pointeur
ClapTrap& ref1 = frag;            // Référence
ClapTrap  copy = frag;            // Copie (slicing!)

void processClap(ClapTrap& clap) { }
processClap(frag);  // ✅ OK
```

**2. Downcasting (conversion descendante) - POTENTIELLEMENT DANGEREUX**:
```cpp
ClapTrap* ptr = getSomeClap();

// ❌ Dangereux - ptr pointe peut-être vers un vrai ClapTrap!
FragTrap* fptr = static_cast<FragTrap*>(ptr);

// ✅ Sûr avec dynamic_cast (C++, nécessite RTTI)
FragTrap* fptr = dynamic_cast<FragTrap*>(ptr);
if (fptr != nullptr) {
    // C'est vraiment un FragTrap
}
```

---

#### Slicing - Piège courant!

**Problème du slicing**:
```cpp
FragTrap frag("Robot");
frag.takeDamage(30);  // HP = 70

// ⚠️ ATTENTION - Copie par valeur!
ClapTrap clap = frag;  // "Tranche" l'objet

std::cout << clap.getHitPoints();  // 70 (copié)
clap.highFivesGuys();  // ❌ ERREUR! highFivesGuys() n'existe pas dans ClapTrap!
```

**Ce qui se passe**:
```
FragTrap frag (mémoire):          ClapTrap clap (mémoire):
┌──────────────────────┐          ┌──────────────────────┐
│ Partie ClapTrap:     │   COPIE  │ Partie ClapTrap:     │
│  - name: "Robot"     │ ───────> │  - name: "Robot"     │
│  - hitpoints: 70     │          │  - hitpoints: 70     │
│  - energy: 100       │          │  - energy: 100       │
│  - damage: 30        │          │  - damage: 30        │
├──────────────────────┤          └──────────────────────┘
│ Partie FragTrap:     │
│  - (pas d'attributs) │  PERDU!
│  - vtable ptr        │  ❌
└──────────────────────┘
```

**Solution - Utiliser des pointeurs/références**:
```cpp
FragTrap frag("Robot");
ClapTrap* ptr = &frag;    // ✅ Pas de slicing
ClapTrap& ref = frag;     // ✅ Pas de slicing

// Les deux gardent le type réel (FragTrap)
```

---

#### Test de la relation "est-un"

**Questions à se poser**:

✅ **BON** - "Un FragTrap EST un ClapTrap"
- Un FragTrap peut faire tout ce qu'un ClapTrap fait
- Un FragTrap peut être utilisé comme un ClapTrap
- La relation a du sens sémantiquement

❌ **MAUVAIS** - "Un ClapTrap EST un FragTrap"
- Un ClapTrap ne peut pas faire highFivesGuys()
- La relation inverse n'a pas de sens
- On ne peut pas convertir ClapTrap → FragTrap sans danger

---

#### Polymorphisme en action

**Code polymorphique**:
```cpp
void healRobot(ClapTrap& robot) {
    robot.beRepaired(20);
    // Fonctionne pour ClapTrap, FragTrap, ScavTrap, etc.
}

int main() {
    ClapTrap clap("C1");
    FragTrap frag("F1");
    
    healRobot(clap);  // ✅ OK
    healRobot(frag);  // ✅ OK - polymorphisme!
}
```

**Tableau polymorphique**:
```cpp
ClapTrap* robots[3];
robots[0] = new ClapTrap("Basic");
robots[1] = new FragTrap("Frag");
robots[2] = new ScavTrap("Scav");

for (int i = 0; i < 3; i++) {
    robots[i]->attack("Enemy");  // Chacun attaque à sa manière
    delete robots[i];  // ✅ Destructeurs virtuels nécessaires!
}
```

---

### 7. **Concepts avancés - Pour aller plus loin**

#### 7.1 Override et surcharge

**Surcharge (Overload)** - Même nom, signatures différentes:
```cpp
class ClapTrap {
public:
    void attack(std::string target);
    void attack(std::string target, int times);  // Surcharge
};
```

**Redéfinition (Override)** - Même signature, classe dérivée:
```cpp
class FragTrap : public ClapTrap {
public:
    // Redéfinition (même signature que ClapTrap::attack)
    void attack(std::string target);
};
```

---

#### 7.2 Classe abstraite (introduction)

**Méthode virtuelle pure**:
```cpp
class AbstractRobot {
public:
    virtual void specialAbility() = 0;  // = 0 rend la méthode "pure"
    //                            ^^^^
    //                            Virtuelle pure
    virtual ~AbstractRobot() { }
};

// ❌ ERREUR - Impossible d'instancier
AbstractRobot robot;  // Classe abstraite!

// ✅ OK - Classe dérivée implémente la méthode pure
class ConcreteRobot : public AbstractRobot {
public:
    void specialAbility() { /* implémentation */ }
};
```

---

#### 7.3 Héritage multiple (aperçu)

**C++ permet l'héritage de plusieurs classes**:
```cpp
class A { };
class B { };
class C : public A, public B {  // Hérite de A ET B
};
```

**Problème du diamant**:
```
      A
     / \
    B   C
     \ /
      D    ← D hérite de B et C, qui héritent tous deux de A
```

**Solution**: Héritage virtuel (ex03 du module!)

---

### 📚 Résumé des meilleures pratiques

| Pratique | ✅ Faire | ❌ Éviter |
|----------|----------|-----------|
| **Type d'héritage** | `public` pour "est-un" | `private` par défaut |
| **Attributs** | `protected` pour partager | `private` si héritage prévu |
| **Destructeur** | TOUJOURS `virtual` | Oublier `virtual` |
| **Constructeurs** | Liste d'initialisation | Affectation dans corps |
| **Copie** | Appeler parent avec `::` | Oublier de copier la base |
| **Polymorphisme** | Pointeurs/références | Copie par valeur (slicing) |

---

### 🎯 Exercices de compréhension

**Question 1**: Que se passe-t-il?
```cpp
class Base {
    int x;
};
class Derived : public Base {
    void f() { x = 10; }  // ❓
};
```
<details>
<summary>Réponse</summary>
❌ ERREUR! `x` est privé dans Base, inaccessible dans Derived.
Solution: Déclarer `x` comme `protected`.
</details>

**Question 2**: Quelle est la sortie?
```cpp
class A {
public:
    A() { std::cout << "A"; }
    ~A() { std::cout << "~A"; }
};
class B : public A {
public:
    B() { std::cout << "B"; }
    ~B() { std::cout << "~B"; }
};
B obj;  // Création puis destruction
```
<details>
<summary>Réponse</summary>
Construction: "AB"
Destruction: "~B~A"
(Construction: base→dérivée, Destruction: dérivée→base)
</details>

---

**Ces concepts forment la base solide de la POO en C++. Maîtrisez-les avant de passer aux concepts plus avancés comme l'héritage multiple et le polymorphisme virtuel pur!**

---

## 📊 Diagrammes de flux

### 1. Flux de construction d'un FragTrap

```
    main()
      │
      ▼
┌──────────────────────────┐
│ FragTrap frag("Name");   │
└──────────┬───────────────┘
           │
           ▼
    ┌─────────────────────────────────┐
    │ Appel: ClapTrap("Name")         │
    └──────────┬──────────────────────┘
               │
               ▼
    ┌─────────────────────────────────┐
    │ Initialisation:                 │
    │ - name = "Name"                 │
    │ - hitpoints = 10                │
    │ - energypoints = 10             │
    │ - attackdamage = 0              │
    └──────────┬──────────────────────┘
               │
               ▼
    ┌─────────────────────────────────┐
    │ Affiche:                        │
    │ "ClapTrap Name has been         │
    │  created!"                      │
    └──────────┬──────────────────────┘
               │
               ▼
    ┌─────────────────────────────────┐
    │ Corps FragTrap::FragTrap()      │
    │ Modification des attributs:     │
    │ - hitpoints = 100               │
    │ - energypoints = 100            │
    │ - attackdamage = 30             │
    └──────────┬──────────────────────┘
               │
               ▼
    ┌─────────────────────────────────┐
    │ Affiche:                        │
    │ "FragTrap Name is ready for     │
    │  battle!"                       │
    └──────────┬──────────────────────┘
               │
               ▼
         OBJET PRÊT
    FragTrap avec:
    - HP = 100
    - Energy = 100
    - Damage = 30
```

---

### 2. Flux de destruction d'un FragTrap

```
    Fin de scope ou delete
           │
           ▼
    ┌─────────────────────────────────┐
    │ Appel: ~FragTrap()              │
    └──────────┬──────────────────────┘
               │
               ▼
    ┌─────────────────────────────────┐
    │ Affiche:                        │
    │ "FragTrap Name has been         │
    │  dismantled!"                   │
    └──────────┬──────────────────────┘
               │
               ▼
    ┌─────────────────────────────────┐
    │ Appel automatique: ~ClapTrap()  │
    └──────────┬──────────────────────┘
               │
               ▼
    ┌─────────────────────────────────┐
    │ Affiche:                        │
    │ "ClapTrap Name has been         │
    │  destroyed!"                    │
    └──────────┬──────────────────────┘
               │
               ▼
       OBJET DÉTRUIT
      Mémoire libérée
```

---

### 3. Flux de highFivesGuys()

```
                ┌─────────────────────────────┐
                │  highFivesGuys() appelée    │
                └──────────────┬──────────────┘
                               │
                               ▼
                ┌──────────────────────────────┐
                │ Vérification:                │
                │ this->hitpoints == 0 ?       │
                └──────┬────────────────┬──────┘
                       │                │
                  OUI  │                │ NON
                       ▼                │
    ┌──────────────────────────────┐   │
    │ Message:                     │   │
    │ "FragTrap [name] is          │   │
    │ destroyed and cannot         │   │
    │ high-five!"                  │   │
    └──────────────┬───────────────┘   │
                   │                   │
                   ▼                   ▼
              ┌────────┐    ┌─────────────────────────────────┐
              │ return │    │ Message:                        │
              └────────┘    │ "FragTrap [name] requests a     │
                            │ positive high-five! ✋"          │
                            └──────────────┬──────────────────┘
                                           │
                                           ▼
                                      ┌────────┐
                                      │  FIN   │
                                      └────────┘

Note: Cette fonction ne consomme PAS d'énergie!
```

---

## 🎯 Séquence d'utilisation typique

```
État initial: HP=100, Energy=100, Damage=30

1. attack("Boss")
   → Coût: -1 Energy
   → État: HP=100, Energy=99
   → Message: "ClapTrap attacks Boss, causing 30 points of damage!"

2. highFivesGuys()
   → Coût: 0 (gratuit!)
   → État: HP=100, Energy=99 (inchangé)
   → Message: "FragTrap requests a positive high-five! ✋"

3. takeDamage(40)
   → Coût: 0
   → État: HP=60, Energy=99
   → Message: "ClapTrap takes 40 points of damage! (60 HP remaining)"

4. beRepaired(20)
   → Coût: -1 Energy
   → État: HP=80, Energy=98
   → Message: "ClapTrap is repaired for 20 hit points! (80 HP total)"

5. Effectuer 98 attaques
   → Coût: -98 Energy
   → État: HP=80, Energy=0
   → Messages: 98 attaques réussies

6. attack("LastEnemy")
   → Impossible! (Energy=0)
   → État: HP=80, Energy=0 (inchangé)
   → Message: "ClapTrap has no energy points left and cannot attack!"

7. highFivesGuys()
   → Possible! (ne nécessite pas d'énergie)
   → État: HP=80, Energy=0 (inchangé)
   → Message: "FragTrap requests a positive high-five! ✋"

8. takeDamage(80)
   → Coût: 0
   → État: HP=0, Energy=0
   → Message: "ClapTrap takes 80 points of damage and is destroyed!"

9. highFivesGuys()
   → Impossible! (HP=0)
   → État: HP=0, Energy=0 (inchangé)
   → Message: "FragTrap is destroyed and cannot high-five!"
```

---

## 🔍 Points importants à retenir

### ✅ À faire
1. Utiliser `protected` pour les attributs à hériter
2. Déclarer le destructeur `virtual` dans la classe de base
3. Appeler le constructeur parent dans la liste d'initialisation
4. Tester la chaîne de construction/destruction
5. Réutiliser les méthodes héritées (DRY - Don't Repeat Yourself)

### ❌ À éviter
1. Laisser les attributs `private` (inaccessibles aux dérivées)
2. Oublier le mot-clé `virtual` sur le destructeur
3. Dupliquer le code (utiliser l'héritage correctement)
4. Oublier d'appeler les méthodes parentes dans les opérateurs

---

## 📈 Évolution du module

```
ex00: ClapTrap (Base)
  └─> Classe simple, pas d'héritage

ex01: ScavTrap (Dérivée)
  └─> Premier exercice d'héritage

ex02: FragTrap (Dérivée) ← VOUS ÊTES ICI
  └─> Deuxième exercice d'héritage

ex03: DiamondTrap (Héritage multiple)
  └─> Combine ScavTrap et FragTrap
```

---

## 🎓 Concepts pédagogiques

### Ce que cet exercice enseigne:

1. **Héritage simple**
   - Relation parent-enfant
   - Réutilisation du code

2. **Modificateurs d'accès**
   - Différence private/protected/public
   - Impact sur l'héritage

3. **Chaînage des constructeurs**
   - Ordre d'appel
   - Liste d'initialisation

4. **Polymorphisme de base**
   - Destructeur virtuel
   - Préparation au polymorphisme avancé

5. **Extension de fonctionnalités**
   - Ajouter des méthodes (highFivesGuys)
   - Modifier des comportements (attributs)

---

## 📝 Notes de conformité

✅ **Conforme à C++98**
- Pas de fonctionnalités C++11/14/17
- Syntaxe classique d'héritage

✅ **Flags de compilation respectés**
- `-Wall -Wextra -Werror`
- Pas de warnings

✅ **Forme canonique orthodoxe**
- Constructeurs requis
- Destructeur virtuel
- Opérateur d'affectation

✅ **Héritage correct**
- Protected pour les attributs
- Public pour l'héritage
- Virtual pour le destructeur

---

## 📚 Exemples de sortie

### Construction/Destruction
```
=== Test 1: Construction/Destruction Chain ===
Creating FragTrap 'Destructor'...
ClapTrap Destructor has been created!
FragTrap Destructor is ready for battle!

--- FragTrap is about to be destroyed ---
FragTrap Destructor has been dismantled!
ClapTrap Destructor has been destroyed!
```

### Utilisation complète
```
=== Test 10: ClapTrap vs FragTrap Comparison ===
Creating ClapTrap...
ClapTrap BasicBot has been created!
ClapTrap stats: HP=10 Energy=10 Damage=0

Creating FragTrap...
ClapTrap PowerBot has been created!
FragTrap PowerBot is ready for battle!
FragTrap stats: HP=100 Energy=100 Damage=30

ClapTrap attack:
ClapTrap BasicBot attacks Target, causing 0 points of damage!

FragTrap attack:
ClapTrap PowerBot attacks Target, causing 30 points of damage!

FragTrap special ability:
FragTrap PowerBot requests a positive high-five! ✋
```

---

**Auteur**: Module C++ 03 - Exercise 02  
**Date**: Janvier 2026  
**Standard**: C++98  
**Concept**: Héritage simple en C++
