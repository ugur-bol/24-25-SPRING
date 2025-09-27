#include <iostream>
#include "C:\Users\samet\oop2\include\Matrix.h"
#include "C:\Users\samet\oop2\include\Activation.h"
#include "C:\Users\samet\oop2\include\Layer.h"
#include "C:\Users\samet\oop2\include\Network.h"


int main() {
    // Aktivasyon fonksiyonlarını oluştur
    Activation relu("relu");
    Activation sigmoid("sigmoid");

    // XOR problemi için basit bir sinir ağı oluştur
    // Giriş katmanı: 2 nöron
    // Gizli katman: 3 nöron (ReLU aktivasyonu)
    // Çıkış katmanı: 1 nöron (Sigmoid aktivasyonu)

    // Katmanları oluştur
    Layer hiddenLayer(2, 3, relu);
    Layer outputLayer(3, 1, sigmoid);

    // Ağ oluştur ve katmanları ekle
    Network network(2);
    network.addLayer(&hiddenLayer);
    network.addLayer(&outputLayer);

    std::cout << "Neural Network with " << network.getLayerCount()
              << " layers created." << std::endl;

    // XOR problemi için giriş verisini oluştur
    Matrix input(4, 2);
    input[0][0] = 0.0f; input[0][1] = 0.0f;
    input[1][0] = 0.0f; input[1][1] = 1.0f;
    input[2][0] = 1.0f; input[2][1] = 0.0f;
    input[3][0] = 1.0f; input[3][1] = 1.0f;

    std::cout << "Input data:" << std::endl;
    input.print();

    // İleri yayılım (forward propagation) işlemi
    Matrix output = network.forward(input);

    std::cout << "Network output:" << std::endl;
    output.print();

    std::cout << "Note: Since weights are randomly initialized, the output won't match the XOR truth table yet." << std::endl;
    std::cout << "Training would be needed to adjust weights for correct predictions." << std::endl;

    return 0;
}

