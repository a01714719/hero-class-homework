#include <iostream>
#include <string>
 
class GameObject {
protected:
   std::string name;
public:
   GameObject(const std::string& n) : name(n) {}
   virtual ~GameObject() {}
   virtual void draw() const {
       std::cout << "Drawing entity: " << name << "\n";
   }
   std::string getName() const { return name; }
};
 
class Stats {
   int health;
   int mana;
public:
   Stats(int h, int m) : health(h), mana(m) {}
   ~Stats() { std::cout << "  Stats destroyed.\n"; }
 
   int getHealth() const { return health; }
   void heal(int amount) { health += amount; }
   void takeDamage(int dmg) {
       health -= dmg;
       if (health < 0) health = 0;
   }
};
 
class SoulMark {
   std::string symbol;
public:
   SoulMark(const std::string& s) : symbol(s) {}
   ~SoulMark() { std::cout << "  SoulMark '" << symbol << "' fades away.\n"; }
};
 
class Guild {
   std::string guildName;
   int members;
public:
   Guild(const std::string& n) : guildName(n), members(0) {
       std::cout << "Guild '" << guildName << "' created.\n";
   }
   ~Guild() { std::cout << "Guild '" << guildName << "' disbanded.\n"; }
 
   void addMember() { members++; }
   void removeMember() { if (members > 0) members--; }
   std::string getName() const { return guildName; }
   int getMembers() const { return members; }
};
 
class Weapon {
protected:
   std::string name;
   int baseDamage;
public:
   Weapon(const std::string& n, int dmg) : name(n), baseDamage(dmg) {}
   virtual ~Weapon() { std::cout << "Weapon '" << name << "' destroyed.\n"; }
 
   virtual void attack() const {
       std::cout << "Attacked with " << name << " for " << baseDamage << " damage!\n";
   }
   std::string getName() const { return name; }
};
 
class Sword : public Weapon {
   int sharpness;
public:
   Sword(const std::string& n, int dmg, int sharp)
       : Weapon(n, dmg), sharpness(sharp) {}
 
   void attack() const override {
       int total = baseDamage + sharpness;
       std::cout << "Slashed with " << name << " dealing " << total << " damage!\n";
   }
};
 
class Potion {
   std::string type;
   int potency;
public:
   Potion(const std::string& t, int p) : type(t), potency(p) {}
   ~Potion() { std::cout << "Potion '" << type << "' vanished.\n"; }
 
   std::string getType() const { return type; }
   int getPotency() const { return potency; }
};
 
class Hero : public GameObject {
   Stats stats;
   SoulMark soulMark;
   Guild* guild;
   Weapon* weapon;
public:
   Hero(const std::string& heroName, const std::string& mark)
       : GameObject(heroName), stats(100, 50), soulMark(mark),
         guild(nullptr), weapon(nullptr) {
       std::cout << "Hero '" << name << "' created.\n";
   }
 
   ~Hero() override {
       std::cout << "Hero '" << name << "' has died.\n";
       if (guild) {
           guild->removeMember();
           std::cout << "  Left the guild (guild keeps living).\n";
       }
   }
 
   void draw() const override {
       std::cout << "Drawing Hero: " << name << " (HP=" << stats.getHealth() << ")\n";
   }
 
   void joinGuild(Guild* g) {
       guild = g;
       guild->addMember();
       std::cout << name << " joined guild '" << guild->getName() << "'.\n";
   }
 
   void equip(Weapon* w) {
       weapon = w;
       std::cout << name << " equipped " << weapon->getName() << ".\n";
   }
 
   void attack() const {
       if (weapon) weapon->attack();
   }
 
   void usePotion(Potion* p) {
       std::cout << name << " drinks a " << p->getType() << " potion.\n";
       stats.heal(p->getPotency());
       std::cout << "  HP is now " << stats.getHealth() << ".\n";
   }
 
   void takeDamage(int dmg) {
       stats.takeDamage(dmg);
       std::cout << name << " took " << dmg << " damage. HP=" << stats.getHealth() << "\n";
   }
};
 
int main() {
   std::cout << " GAME START \n\n";
 
   Guild* guild = new Guild("Iron Wolves");
   Weapon* sword = new Sword("Excalibur", 25, 15);
 
   Hero* hero = new Hero("Aragorn", "Wolf Sigil");
 
   hero->joinGuild(guild);
   hero->equip(sword);
   hero->draw();
 
   std::cout << "\n";
   hero->attack();
   hero->takeDamage(40);
 
   std::cout << "\n";
   {
       Potion healing("Healing", 30);
       hero->usePotion(&healing);
   }
 
   std::cout << "\n";
   delete hero;
   hero = nullptr;
 
   std::cout << "\nGuild '" << guild->getName() << "' still has "
             << guild->getMembers() << " member(s) and survived.\n";
   std::cout << "Weapon '" << sword->getName() << "' is still on the ground.\n\n";
 
   delete sword;
   delete guild;
 
   std::cout << "\n GAME OVER \n";
   return 0;
}

