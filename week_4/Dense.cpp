#include "Dense.h"

Dense::Dense(Matrix weights, Matrix biases, ActFunc act_func) {

    m_weights = weights;
    m_bias = biases;
    m_act_func = act_func;
}

Dense::Dense() {

    m_act_func = nullptr;
}

Matrix Dense::get_weights() const {
    return m_weights;
}

Matrix Dense::get_bias() const {
    return m_bias;
}

ActFunc Dense::get_activation() const {
    return m_act_func;
}

Matrix Dense::operator()(const Matrix& m) const {
    Matrix result = (m_weights * m) + m_bias;
    return m_act_func(result);
}


