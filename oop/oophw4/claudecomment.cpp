#include <iostream>  // Giriş çıkış işlemleri için gerekli kütüphane
#include <cstdlib>   // rand() fonksiyonu için C standart kütüphanesi
#include <ctime>     // time() fonksiyonu için gerekli, rastgele sayı üretecine tohum sağlamak için kullanılır

// Player Sınıfı - abstract base class (soyut temel sınıf)
class Player {
public:
    // public constructor: dışarıdan erişim gerekli çünkü nesneler main içinde oluşturuluyor
    // default parametreli constructor: hp değeri verilmezse 300 ile başlatılır
    // initializer list (:) kullanımı: üye değişkenlerin constructor gövdesinden önce başlatılması için
    Player(int hp = 300) : health(hp), selectedWeapon(0) {}
    
    // public metod: saldırı mantığı diğer sınıfların erişimine açık olmalı
    // Enemy& parametresi: referans kullanarak kopya oluşturmadan enemy nesnesine erişim sağlar
    void attack(Enemy& enemy) {
        if (selectedWeapon == 0) {
            std::cout << "Player attacks with Sword!" << std::endl;
            sword.attack(enemy);  // Çokbiçimlilik (polimorfizm) - sword bir Weapon nesnesi
        } else {
            std::cout << "Player attacks with Dagger!" << std::endl;
            dagger.attack(enemy);  // Çokbiçimlilik (polimorfizm) - dagger bir Weapon nesnesi
        }
    }

    // const anahtar kelimesi: fonksiyonun sınıfın durumunu değiştirmediğini belirtir
    // sadece okuma yapan metodlar const olarak işaretlenir
    bool isAlive() const {
        return health > 0;
    }
    
    // public metod: dışarıdan silah seçiminin yapılması gerekli
    void selectWeapon(bool selection) {
        selectedWeapon = selection;  // 0=kılıç, 1=hançer
        std::cout << "Selected weapon: " << (selection ? "Dagger" : "Sword") << std::endl;
    }
    
    // virtual anahtar kelimesi: bu metodun alt sınıflar tarafından geçersiz kılınabileceğini belirtir
    // = 0 ifadesi: pure virtual function, bu metodun bu sınıfta bir implementasyonu olmadığını
    // ve bu sınıftan türetilen sınıfların bu metodu uygulaması gerektiğini belirtir
    // Bu tanımlama Player sınıfını abstract yapar - direkt olarak bu sınıftan nesne oluşturulamaz
    virtual void defend(int damage) = 0;
    
    // const getter metodu: sınıfın durumunu değiştirmeden can değerini okumak için
    int getHealth() const {
        return health;
    }

protected:
    // protected erişim belirteci: bu değişkenlere sadece bu sınıf ve alt sınıfları erişebilir
    // alt sınıfların erişmesi gerektiği için private yerine protected kullanıldı
    int health;  // Oyuncunun can değeri
    Sword sword;  // composition - bir Player nesnesi bir Sword nesnesine sahiptir
    Dagger dagger;  // composition - bir Player nesnesi bir Dagger nesnesine sahiptir
    bool selectedWeapon;  // Hangi silahın seçili olduğu bilgisi
    
    // protected yardımcı metod: alt sınıfların can değerini güncellemesi için erişim sağlar
    // private olsaydı alt sınıflar erişemezdi, public olsa gereksiz erişim izni verilmiş olurdu
    void updateHealth(int amount){
        health += amount;  // Sağlık değerini güncelle (pozitif=iyileşme, negatif=hasar)
    }
};

// ArmoredPlayer sınıfı - Player sınıfından türetilmiştir (miras/inheritance)
// public kalıtım: temel sınıfın public üyeleri bu sınıfta da public, protected üyeleri de protected kalır
class ArmoredPlayer : public Player {
public:
    // constructor: base class constructor'ını çağırır ve isFirstDefence'ı başlatır
    // initializer list kullanımı (:): base class constructor'ı ve kendi üye değişkeni için
    ArmoredPlayer() : Player(), isFirstDefence(true) {}
    
    // override anahtar kelimesi: bu metodun temel sınıftaki sanal bir metodu geçersiz kıldığını belirtir
    // bu sayede compile zamanında hata kontrolü sağlanır, hatalı override durumları yakalanır
    void defend(int damage) override{
        if (isFirstDefence) {
            std::cout << "Armored Player blocks the first attack completely!" << std::endl;
            isFirstDefence = false;  // İlk savunma yapıldı, bayrağı false yap
        } else {
            int reducedDamage = static_cast<int>(damage * 0.8);  // static_cast: tür dönüşümü için güvenli C++ yöntemi
            updateHealth(-reducedDamage);  // Base class'ın protected metoduna erişim
            std::cout << "Armored Player takes " << reducedDamage << " damage (20% reduced)! Player health: " << health << std::endl;
        }
    }

protected:
    // protected üye değişken: sadece bu sınıf ve alt sınıfları erişebilir
    // bu sınıfta özel bir durum olduğu için (ilk savunma) takip edilmesi gerekli
    bool isFirstDefence;
};

// HealerPlayer sınıfı - Player sınıfından türetilmiştir (miras/inheritance)
class HealerPlayer : public Player {
public:
    // constructor: sadece base class constructor'ını çağırır
    HealerPlayer() : Player() {}
        
    // override anahtar kelimesi: base class'taki pure virtual metodu uygulama (implement etme)
    void defend(int damage) override {
        // rand() % 100: 0-99 arası rastgele sayı üretir
        if (rand() % 100 < 5) {  // %5 şans
            int healAmount = damage / 2;
            updateHealth(healAmount);  // Base class'ın protected metoduna erişim - can artışı
            std::cout << "Healer Player heals for " << healAmount << " instead of taking damage! Player health: " << health << std::endl;
            } else {
            updateHealth(-damage);  // Base class'ın protected metoduna erişim - can azalışı
            std::cout << "Healer Player takes " << damage << " damage! Player health: " << health << std::endl;
            }
        }
};

// Enemy Sınıfı
class Enemy {
protected:
    // protected üyeler: sadece bu sınıf ve alt sınıfları erişebilir
    int health;
    int baseDamage;
        
    // protected yardımcı metod: can değerini güncellemek için, sadece sınıf içi ve türetilen sınıflar için
    void updateHealth(int amount) {
        health += amount;
    }
        
public:
    // public constructor: dışarıdan nesne oluşturmaya izin verir
    // default parametreler: çağrı sırasında değer verilmezse belirtilen değerlerle başlatılır
    Enemy(int hp = 300, int dmg = 40) : health(hp), baseDamage(dmg) {}
        
    // public metod: diğer sınıfların düşmana hasar vermesi için gerekli
    void defend(int damage) {
        updateHealth(-damage);  // Kendi protected metodunu çağırır
        std::cout << "Enemy takes " << damage << " damage! Enemy health: " << health << std::endl;
    }
        
    // const metod: sınıf durumunu değiştirmez, sadece okuma yapar
    bool isAlive() const {
        return health > 0;
    }
        
    // const getter metod: sınıf durumunu değiştirmeden dışarıya değer döndürür
    int getBaseDamage() const {
        return baseDamage;
    }
        
    // const getter metod: sınıf durumunu değiştirmeden dışarıya değer döndürür
    int getHealth() const {
        return health;
    }
};

// Weapon Sınıfı - abstract base class (soyut temel sınıf)
class Weapon {
protected:
    // protected üye: alt sınıfların değiştirebilmesi için erişim sağlar
    int damage;
        
    // protected yardımcı metod: hasar değerini güncellemek için, sadece alt sınıflar erişebilir
    void updateDamage(int amount) {
        damage += amount;
    }
        
public:
    // public constructor: dışarıdan nesne oluşturmaya izin verir (türetilmiş sınıflar için gerekli)
    Weapon(int dmg = 40) : damage(dmg) {}
    
    // pure virtual function (= 0): bu sınıftan nesne oluşturulamaz
    // bu metodu tüm alt sınıfların uygulaması zorunludur
    virtual void attack(Enemy& enemy) = 0;
};
     
// Sword Sınıfı - Weapon sınıfından türetilmiştir
class Sword : public Weapon {
public:
    // public constructor: dışarıdan nesne oluşturulabilir
    Sword() : Weapon(60) {}  // Base class constructor'ına 60 değerini gönderir
        
    // override: base class'taki pure virtual fonksiyonu uygulama
    void attack(Enemy& enemy) override;  // İleri tanımlama (forward declaration)
};
    
// Dagger Sınıfı - Weapon sınıfından türetilmiştir
class Dagger : public Weapon {
public:
    // public constructor: dışarıdan nesne oluşturulabilir
    Dagger() : Weapon(30) {}  // Base class constructor'ına 30 değerini gönderir
        
    // override: base class'taki pure virtual fonksiyonu uygulama
    void attack(Enemy& enemy) override;  // İleri tanımlama (forward declaration)
};

// Sword::attack implementasyonu - sınıf dışında tanımlanmış metod
// :: (scope resolution operator): metodun hangi sınıfa ait olduğunu belirtir
void Sword::attack(Enemy& enemy) {
    enemy.defend(damage);  // Düşmana hasar ver
    
    // Kılıç her kullanışta hasar değerini 5 azaltır, minimum 30'a kadar
    if (damage > 30) {
        updateDamage(-5);  // Base class'ın protected metoduna erişim
        std::cout << "Sword damage decreased to " << damage << std::endl;
    }
}

// Dagger::attack implementasyonu - sınıf dışında tanımlanmış metod
void Dagger::attack(Enemy& enemy) {
    enemy.defend(damage);  // Düşmana hasar ver
    
    // %50 şansla ikinci bir saldırı
    if (rand() % 2 == 0) {  // 0 veya 1 döndürür, 0 ise (%50 şans)
        std::cout << "Dagger hits twice!" << std::endl;
        enemy.defend(damage);  // Düşmana ikinci kez hasar ver
    }
}

// Game Sınıfı - oyun mantığını kontrol eden ana sınıf
class Game {
private:
    // private üyeler: sadece sınıf içinden erişilebilir
    // composition: Game sınıfı diğer sınıf nesnelerine sahiptir (HAS-A ilişkisi)
    ArmoredPlayer armoredPlayer;
    HealerPlayer healerPlayer;
    bool selectedPlayer;  // 0=ArmoredPlayer, 1=HealerPlayer
    Enemy enemy;
    
public:
    // public üye: dışarıdan (main fonksiyonu) erişilebilir
    bool gameEnded;
        
    // public constructor: dışarıdan nesne oluşturulabilir
    Game() : selectedPlayer(0), gameEnded(false) {}
        
    // public metod: oyuncu seçimini dışarıdan ayarlamak için
    void selectPlayer(bool selection) {
        selectedPlayer = selection;
        std::cout << "Selected player: " << (selection ? "Healer" : "Armored") << std::endl;
    }
        
    // public metod: oyun turunun dışarıdan çağrılabilmesi için
    void playTurn() {
        // Burada polimorfizm kullanılıyor - hangi oyuncu seçiliyse onun attack metodu çağrılıyor
        if (selectedPlayer == 0) {
            armoredPlayer.attack(enemy);
        } else {
            healerPlayer.attack(enemy);
        }
        
        // Düşmanın durumunu kontrol et
        if (!enemy.isAlive()) {
            std::cout << "Enemy defeated! You win!" << std::endl;
            gameEnded = true;  // Oyun sonlandı
            return;
        }
            
        // Düşman saldırısı
        int enemyDamage = enemy.getBaseDamage();
        std::cout << "Enemy attacks for " << enemyDamage << " damage!" << std::endl;
            
        // Polimorfizm - hangi oyuncu seçiliyse onun defend metodu çağrılıyor
        if (selectedPlayer == 0) {
            armoredPlayer.defend(enemyDamage);  // Virtual method call - runtime'da doğru metodu çağırır
            if (!armoredPlayer.isAlive()) {
                std::cout << "Player defeated! Game over." << std::endl;
                gameEnded = true;
            }
        } else {
            healerPlayer.defend(enemyDamage);  // Virtual method call - runtime'da doğru metodu çağırır
            if (!healerPlayer.isAlive()) {
                std::cout << "Player defeated! Game over." << std::endl;
                gameEnded = true;
            }
        }
    }
};

// main fonksiyonu - programın başlangıç noktası
int main() {
    // random sayı üreteci için tohum (seed) ayarla - her çalıştırmada farklı sonuçlar için
    // static_cast<unsigned int>: C++ tarz tür dönüşümü, daha güvenli ve okunabilir
    srand(static_cast<unsigned int>(time(nullptr)));
    
    bool weaponChoice, playerChoice;  // Kullanıcı seçimleri için değişkenler
    
    // Kullanıcıdan silah seçimi al
    std::cout << "Select weapon (0 for Sword, 1 for Dagger): ";
    std::cin >> weaponChoice;
    
    // Oyuncu nesneleri oluştur - stack üzerinde otomatik nesne olarak
    ArmoredPlayer armoredPlayer;
    HealerPlayer healerPlayer;
    
    // Her iki oyuncuya da seçilen silahı ayarla
    armoredPlayer.selectWeapon(weaponChoice);
    healerPlayer.selectWeapon(weaponChoice);
    
    // Düşman nesnesi oluştur
    Enemy enemy;
    
    // Oyun nesnesi oluştur
    Game game;
    
    // Kullanıcıdan oyuncu türü seçimi al
    std::cout << "Select player (0 for Armored, 1 for Healer): ";
    std::cin >> playerChoice;
    
    // Oyun nesnesine seçilen oyuncu türünü bildir
    game.selectPlayer(playerChoice);
    
    // Ana oyun döngüsü
    while (true) {
        game.playTurn();  // Bir tur oyna
        
        // Kullanıcıdan devam etmek için Enter'a basmasını iste
        std::cout << "Press Enter to continue...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  // Giriş arabelleğini temizle
        std::cin.get();  // Bir karakter bekle (Enter tuşu)
        
        // Oyun bittiyse döngüden çık
        if (game.gameEnded)
            break;
    }
    
    return 0;  // Program başarıyla tamamlandı
}