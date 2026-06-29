// Dense.h
#ifndef DENSE_H
#define DENSE_H

#include "Activation.h"
#include "Matrix.h"

typedef Matrix (*ActFunc)(const Matrix&);

// Insert Dense class here...

class Dense {

    Matrix m_weights;
    Matrix m_bias;
    ActFunc m_act_func;

    public:

    // Constructors
    Dense(Matrix weights, Matrix biases, ActFunc act_func);
    Dense();

    // Getters
    Matrix get_weights() const;
    Matrix get_bias() const;
    ActFunc get_activation() const;

    Matrix operator()(const Matrix& m) const;

};

#endif //DENSE_H
