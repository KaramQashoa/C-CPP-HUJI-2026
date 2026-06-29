#include "MlpNetwork.h"


MlpNetwork::MlpNetwork(Matrix weights[], Matrix biases[], ActFunc acts[]) {

    for (int i = 0; i < MLP_SIZE; i++) {
        m_layers[i] = Dense(weights[i], biases[i], acts[i]);
    }
}

digit MlpNetwork::operator()(const Matrix& img) const {

    Matrix output = img;

    for (int i = 0; i < MLP_SIZE; i++) {
        output = m_layers[i](output);
    }

    digit result;
    result.value = output.argmax();
    result.probability = output[result.value];

    return result;
}









