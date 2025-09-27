//final denemesi ugur
class Player{
public:
    Player(int hp = 300) : health(hp), selectedWeapon(0) {} // consturctor ile initilize ettik en basta bu onemli 
    
    void attack(Enemy& enemy) {
        if (selectedWeapon == 0) {
            std::cout << "Player attacks with Sword!" << std::endl;
            sword.attack(enemy);
        } else {
            std::cout << "Player attacks with Dagger!" << std::endl;
            dagger.attack(enemy);
        }
    }
    
    bool isAlive(){
        return health>0;
    }
    
    void selectWeapon(bool selection) {
        selectedWeapon = selection;
        std::cout << "Selected weapon: " << (selection ? "Dagger" : "Sword") << std::endl;
    }

    virtual void defend(int damage) =0; // aslinda bu class icin gerek yok da iste concrete edicez ya o yuzden yazdik okey
protected:
    
    int health; // 300 default
    
    Sword sword;
    
    Dagger dagger;
    
    bool selectedWeapon;
    
    void updateHealth(int amount){
        health += amount
    }
private:
};

class ArmoredPlayer : public Player {
public:
    ArmoredPlayer() : Player(), isFirstDefence(true) {}

    void defend(int damage) override {}
protected:
private:

};

class HealerPlayer : public Player {
public:
protected:
private:
};























class Enemy{
    private:
     int baseDamage // 40 by default
    protected:
     int health // protected, 300 default
     void updateHealth(int amount)
    public: 
     void defend(int damage);
     bool isAlive(int health){
        if health>0
        return true
        else
        return false

    };


};