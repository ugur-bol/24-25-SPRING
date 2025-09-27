#include <iostream>
#include <cstdlib>
#include <ctime>

class Player {
public:
    Player(int hp = 300) : health(hp), selectedWeapon(0) {}
    
    void attack(Enemy& enemy) {
        if (selectedWeapon == 0) {
            std::cout << "Player attacks with Sword!" << std::endl;
            sword.attack(enemy);
        } else {
            std::cout << "Player attacks with Dagger!" << std::endl;
            dagger.attack(enemy);
        }
    }

    bool isAlive() const {
        return health > 0;
    }
    
    void selectWeapon(bool selection) {
        selectedWeapon = selection;
        std::cout << "Selected weapon: " << (selection ? "Dagger" : "Sword") << std::endl;
    }
    
    virtual void defend(int damage) = 0;
    
    int getHealth() const {
        return health;
    }

protected:
    int health;
    Sword sword;
    Dagger dagger;
    bool selectedWeapon;
    void updateHealth(int amount){
        health += amount
    }
};

class ArmoredPlayer : public Player {
public:
    ArmoredPlayer() : Player(), isFirstDefence(true) {}
    
    void defend(int damage) override{
        if (isFirstDefence) {
            std::cout << "Armored Player blocks the first attack completely!" << std::endl;
            isFirstDefence = false;
        } else {
            int reducedDamage = static_cast<int>(damage * 0.8); // 20% less damage
            updateHealth(-reducedDamage);
            std::cout << "Armored Player takes " << reducedDamage << " damage (20% reduced)! Player health: " << health << std::endl;
        }
    }

protected:
    bool isFirstDefence;

};

class HealerPlayer : public Player {
public:
    HealerPlayer() : Player() {}
        
    void defend(int damage) override {
        // 5% chance to heal instead of taking damage
        if (rand() % 100 < 5) {
            int healAmount = damage / 2;
            updateHealth(healAmount);
            std::cout << "Healer Player heals for " << healAmount << " instead of taking damage! Player health: " << health << std::endl;
            } else {
            updateHealth(-damage);
            std::cout << "Healer Player takes " << damage << " damage! Player health: " << health << std::endl;
            }
        }
};

class Enemy {
protected:
    int health;
    int baseDamage;
        
    void updateHealth(int amount) {
        health += amount;
    }
        
public:
    Enemy(int hp = 300, int dmg = 40) : health(hp), baseDamage(dmg) {}
        
    void defend(int damage) {
        updateHealth(-damage);
        std::cout << "Enemy takes " << damage << " damage! Enemy health: " << health << std::endl;
    }
        
    bool isAlive() const {
        return health > 0;
    }
        
    int getBaseDamage() const {
        return baseDamage;
    }
        
    int getHealth() const {
        return health;
    }
};

class Weapon {
protected:
    int damage;
        
    void updateDamage(int amount) {
        damage += amount;
    }
        
public:
    Weapon(int dmg = 40) : damage(dmg) {}
    virtual void attack(Enemy& enemy) = 0;
};
     
class Sword : public Weapon {
public:
    Sword() : Weapon(60) {}
        
    void attack(Enemy& enemy) override;
};
    
class Dagger : public Weapon {
public:
    Dagger() : Weapon(30) {}
        
    void attack(Enemy& enemy) override;
};

void Sword::attack(Enemy& enemy) {
    enemy.defend(damage);
    
    // Reduce damage by 5 until it reaches 30
    if (damage > 30) {
        updateDamage(-5);
        std::cout << "Sword damage decreased to " << damage << std::endl;
    }
}

// Implementation of Dagger's attack method
void Dagger::attack(Enemy& enemy) {
    enemy.defend(damage);
    
    // 50% chance to hit twice
    if (rand() % 2 == 0) {
        std::cout << "Dagger hits twice!" << std::endl;
        enemy.defend(damage);
    }
}

class Game {
private:
    ArmoredPlayer armoredPlayer;
    HealerPlayer healerPlayer;
    bool selectedPlayer; // 0 for armored, 1 for healer
    Enemy enemy;
    
public:
    bool gameEnded;
        
    Game() : selectedPlayer(0), gameEnded(false) {}
        
    void selectPlayer(bool selection) {
        selectedPlayer = selection;
        std::cout << "Selected player: " << (selection ? "Healer" : "Armored") << std::endl;
    }
        
    void playTurn() {
        if (selectedPlayer == 0) {
            armoredPlayer.attack(enemy);
        } else {
            healerPlayer.attack(enemy);
        }
        
        if (!enemy.isAlive()) {
            std::cout << "Enemy defeated! You win!" << std::endl;
            gameEnded = true;
            return;
        }
            
        int enemyDamage = enemy.getBaseDamage();
        std::cout << "Enemy attacks for " << enemyDamage << " damage!" << std::endl;
            
        if (selectedPlayer == 0) {
            armoredPlayer.defend(enemyDamage);
            if (!armoredPlayer.isAlive()) {
                std::cout << "Player defeated! Game over." << std::endl;
                gameEnded = true;
            }
        } else {
            healerPlayer.defend(enemyDamage);
            if (!healerPlayer.isAlive()) {
                std::cout << "Player defeated! Game over." << std::endl;
                gameEnded = true;
            }
        }
    }
};

int main() {
    // Seed for random number generation
    srand(static_cast<unsigned int>(time(nullptr)));
    
    bool weaponChoice, playerChoice;
    
    std::cout << "Select weapon (0 for Sword, 1 for Dagger): ";
    std::cin >> weaponChoice;
    
    ArmoredPlayer armoredPlayer;
    HealerPlayer healerPlayer;
    
    armoredPlayer.selectWeapon(weaponChoice);
    healerPlayer.selectWeapon(weaponChoice);
    
    Enemy enemy;
    
    Game game;
    
    std::cout << "Select player (0 for Armored, 1 for Healer): ";
    std::cin >> playerChoice;
    
    game.selectPlayer(playerChoice);
    
    while (true) {
        game.playTurn();
        
        std::cout << "Press Enter to continue...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();
        
        if (game.gameEnded)
            break;
    }
    
    return 0;
}