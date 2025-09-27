#ifndef ACTIVATION_H
#define ACTIVATION_H

#include <string>

class Activation {
public:
    Activation(const std::string& type);
    
    // Function call operator to apply activation
    float operator()(float x) const;
    
    // Getter
    const std::string& getType() const { return m_type; }

private:
    std::string m_type;
    
    // Individual activation functions
    static float relu(float x);
    static float sigmoid(float x);
};

#endif // ACTIVATION_H 