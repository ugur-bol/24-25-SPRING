#ifndef NETWORK_H
#define NETWORK_H

#include "Layer.h"

class Network {
public:
    Network(int maxLayers);
    ~Network();
    
    // Add a layer to the network
    bool addLayer(Layer* layer);
    
    // Forward pass through all layers
    Matrix forward(const Matrix& input) const;
    
    // Getter
    int getLayerCount() const { return m_layer_count; }

private:
    Layer** m_layers;
    int m_layer_count;
    int m_max_layers;
};

#endif // NETWORK_H 