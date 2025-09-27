#ifndef ACTIVATION_H
#define ACTIVATION_H

#include <cmath>
#include <string>
#include <stdexcept>

class Activation {
private:
    std::string type;

public:
    Activation(const std::string& type) : type(type) {}

    float operator()(float value) const {
        if (type == "relu") {
            return relu(value);
        } else if (type == "sigmoid") {
            return sigmoid(value);
        } else {
            throw std::invalid_argument("Unknown activation type");
        }
    }

private:
    static float relu(float value) {
        return std::max(0.0f, value);
    }

    static float sigmoid(float value) {
        return 1.0f / (1.0f + std::exp(-value));
    }
};

#endif // ACTIVATION_H