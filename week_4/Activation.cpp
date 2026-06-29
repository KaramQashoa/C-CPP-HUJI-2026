#include "Activation.h"
#include <cmath>

namespace activation {
    Matrix relu(const Matrix& m) {
        Matrix result(m.get_rows(), m.get_cols());
        for (int i = 0; i < m.get_rows() * m.get_cols(); i++) {
            if (m[i] >= 0.0f) {
                result[i] = m[i];
            }else {
                result[i] = 0.0f;
            }
        }
        return result;
    }

    Matrix softmax(const Matrix& m) {
        Matrix result(m.get_rows(), m.get_cols());
        float sum = 0.0f;

        for (int i = 0; i < m.get_rows() * m.get_cols(); i++) {
            result[i] = std::exp(m[i]);
            sum += result[i];
        }

        float inv_sum = 1.0f / sum;
        return result * inv_sum;
    }

}