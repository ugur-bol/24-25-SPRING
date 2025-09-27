#include <iostream>
#include <cstring>
using namespace std;

// Soyut sınıf: Tüm dosya sistemi öğelerinin ortak arayüzünü sağlar
class Node {
protected:
    char* name; // Düğümün adı, dinamik olarak tahsis edilir
public:
    // Constructor: ismi alır ve bellekte yer ayırır
    Node(const char* name) {
        this->name = new char[strlen(name) + 1];
        strcpy(this->name, name);
    }

    // Kopya yapıcı: derin kopyalama yapar (deep copy)
    Node(const Node& other) {
        this->name = new char[strlen(other.name) + 1];
        strcpy(this->name, other.name);
    }

    // Atama operatörü: derin kopyalama ve kendi kendine atama kontrolü
    Node& operator=(const Node& other) {
        if (this != &other) {
            delete[] name; // önce eski belleği temizle
            name = new char[strlen(other.name) + 1];
            strcpy(name, other.name);
        }
        return *this;
    }

    // Sanal yıkıcı: belleği temizler, polimorfizm için sanal olmalı
    virtual ~Node() {
        delete[] name;
    }

    // Düğümün ismini döner
    const char* getName() const {
        return name;
    }

    // Soyut metod: alt sınıflar tarafından override edilmesi gerekir
    virtual void print(int indent) const = 0;

    // Bu düğümün klasör olup olmadığını döner
    virtual bool isDirectory() const = 0;
};

// File sınıfı: Node'dan türeyen somut sınıf, dosyayı temsil eder
class File : public Node {
    char* content; // Dosya içeriği
    size_t size;   // İçeriğin boyutu (byte cinsinden)
public:
    // Constructor: isim ve içerikle dosya oluşturur
    File(const char* name, const char* content) : Node(name) {
        this->size = strlen(content);
        this->content = new char[this->size + 1];
        strcpy(this->content, content);
    }

    // Kopya yapıcı: hem ismi hem içeriği kopyalar
    File(const File& other) : Node(other) {
        this->size = other.size;
        this->content = new char[this->size + 1];
        strcpy(this->content, other.content);
    }

    // Atama operatörü: önce eski içeriği temizler, sonra kopyalar
    File& operator=(const File& other) {
        if (this != &other) {
            Node::operator=(other);
            delete[] content;
            this->size = other.size;
            this->content = new char[this->size + 1];
            strcpy(this->content, other.content);
        }
        return *this;
    }

    // Yıkıcı: içerik belleğini serbest bırakır
    ~File() {
        delete[] content;
    }

    // Dosya bilgilerini yazdırır (indent kadar boşlukla)
    void print(int indent) const override {
        for (int i = 0; i < indent; ++i) cout << ' ';
        cout << "File: " << name << " (size=" << size << " bytes)\n";
    }

    // İçeriği günceller (önce eskiyi sil, sonra yeniyi kopyala)
    void setContent(const char* newContent) {
        delete[] content;
        size = strlen(newContent);
        content = new char[size + 1];
        strcpy(content, newContent);
    }

    // Dosya boyutunu döner
    size_t getSize() const {
        return size;
    }

    // Dosya bir klasör değildir, false döner
    bool isDirectory() const override {
        return false;
    }
};

// Directory sınıfı: alt düğümleri (dosya veya klasör) içeren sınıf
class Directory : public Node {
    Node** children;     // Alt düğümleri tutan gösterici dizisi
    int childCount;      // Şu anki alt düğüm sayısı
    int maxChildren;     // Maksimum alt düğüm kapasitesi
public:
    // Constructor: ad ve kapasiteyle klasör oluşturur
    Directory(const char* name, int maxChildren) : Node(name), maxChildren(maxChildren), childCount(0) {
        children = new Node*[maxChildren]; // gösterici dizisi oluştur
    }

    // Kopya yapıcı: ad ve tüm çocukları derin kopyalar
    Directory(const Directory& other) : Node(other), maxChildren(other.maxChildren), childCount(other.childCount) {
        children = new Node*[maxChildren];
        for (int i = 0; i < childCount; ++i) {
            if (other.children[i]->isDirectory()) {
                children[i] = new Directory(*dynamic_cast<Directory*>(other.children[i]));
            } else {
                children[i] = new File(*dynamic_cast<File*>(other.children[i]));
            }
        }
    }

    // Atama operatörü: eski çocukları temizler, yenilerini kopyalar
    Directory& operator=(const Directory& other) {
        if (this != &other) {
            for (int i = 0; i < childCount; ++i) delete children[i];
            delete[] children;
            Node::operator=(other);
            maxChildren = other.maxChildren;
            childCount = other.childCount;
            children = new Node*[maxChildren];
            for (int i = 0; i < childCount; ++i) {
                if (other.children[i]->isDirectory()) {
                    children[i] = new Directory(*dynamic_cast<Directory*>(other.children[i]));
                } else {
                    children[i] = new File(*dynamic_cast<File*>(other.children[i]));
                }
            }
        }
        return *this;
    }

    // Yıkıcı: tüm alt düğümleri ve gösterici dizisini temizler
    ~Directory() {
        for (int i = 0; i < childCount; ++i) delete children[i];
        delete[] children;
    }

    // Klasör bilgisini ve alt öğeleri yazdırır (recursive olarak)
    void print(int indent) const override {
        for (int i = 0; i < indent; ++i) cout << ' ';
        cout << "Dir: " << name << "/\n";
        for (int i = 0; i < childCount; ++i) {
            children[i]->print(indent + 2); // girintiyi artırarak yazdır
        }
    }

    // Yeni bir düğüm ekler; kapasite doluysa false döner
    bool add(Node* node) {
        if (childCount >= maxChildren) return false;
        children[childCount++] = node;
        return true;
    }

    // Belirtilen ada sahip düğümü siler (varsa)
    bool remove(const char* name) {
        for (int i = 0; i < childCount; ++i) {
            if (strcmp(children[i]->getName(), name) == 0) {
                delete children[i];
                for (int j = i; j < childCount - 1; ++j) children[j] = children[j + 1];
                --childCount;
                return true;
            }
        }
        return false;
    }

    // Şu anki alt düğüm sayısını döner
    int getChildCount() const {
        return childCount;
    }

    // Verilen ada sahip bir düğüm arar (recursive, derinlik öncelikli)
    Node* search(const char* name) const {
        for (int i = 0; i < childCount; ++i) {
            if (strcmp(children[i]->getName(), name) == 0)
                return children[i];
            if (children[i]->isDirectory()) {
                Node* result = dynamic_cast<Directory*>(children[i])->search(name);
                if (result) return result;
            }
        }
        return nullptr; // bulunamadıysa null döner
    }

    // Bu düğüm bir klasördür, true döner
    bool isDirectory() const override {
        return true;
    }
};

int main() {
    // Kök dizin oluşturuluyor
    Directory root{"root", 5};

    // Dosyalar oluşturuluyor
    File* f1 = new File{"readme.txt", "This is a test."};
    File* f2 = new File{"todo.txt", "1. Write code\n2. Test"};

    // Alt klasör oluşturuluyor
    Directory* home = new Directory{"home", 3};

    // Dosyalar alt klasöre ekleniyor
    home->add(f1);
    home->add(f2);

    // Alt klasör kök klasöre ekleniyor
    root.add(home);

    // Başka bir dosya doğrudan kök klasöre ekleniyor
    File* license = new File{"license.md", "MIT License"};
    root.add(license);

    // Ağaç yazdırılıyor
    cout << "Original tree:\n";
    root.print(0);

    // Derin kopyalama test ediliyor
    Directory cpRoot = root;
    cout << "\nCopied tree:\n";
    cpRoot.print(0);

    // Orijinal ağaç üzerinde değişiklik yapılıyor
    home->remove("todo.txt");
    cout << "\nAfter removing todo.txt from original:\n";
    root.print(0);

    // Kopyanın değişmediği gösteriliyor
    cout << "\nCopied tree remains intact:\n";
    cpRoot.print(0);

    // Arama fonksiyonu test ediliyor
    cout << "\nSearching for 'readme.txt':\n";
    Node* found = root.search("readme.txt");
    if (found) {
        cout << "Found: ";
        found->print(0);
    } else {
        cout << "File not found!\n";
    }

    return 0;
}
