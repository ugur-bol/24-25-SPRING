#ifndef NETWORK_H
#define NETWORK_H

#include "Layer.h"

class Network {
private:
    Layer** layers;
    int max_layers;
    int layer_count;

public:
    Network(int max_layers) : max_layers(max_layers), layer_count(0) {
        layers = new Layer*[max_layers];
    }

    ~Network() {
        delete[] layers;
    }

    void addLayer(Layer* layer) {
        if (layer_count >= max_layers) {
            throw std::out_of_range("Exceeded maximum layers");
        }
        layers[layer_count++] = layer;
    }

    Matrix forward(const Matrix& input) const {
        if (layer_count == 0) {
            return input;
        }
        Matrix current_output = layers[0]->forward(input);
        for (int i = 1; i < layer_count; ++i) {
            current_output = layers[i]->forward(current_output);
        }
        return current_output;
    }

    int getLayerCount() const {
        return layer_count;
    }
};

#endif // NETWORK_H