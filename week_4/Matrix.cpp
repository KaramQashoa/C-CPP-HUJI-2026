#include "Matrix.h"
#include <stdexcept>
#include <cmath>
const float PRINT_THRESHOLD = 0.1f;

Matrix::Matrix(int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        throw std::length_error("Matrix dimensions must be positive.");
    }
    m_rows = rows;
    m_cols = cols;
    m_data = new float[rows * cols];

    for (int i = 0; i < rows * cols; i++) {
        m_data[i] = 0.0f;
    }
}

Matrix::Matrix() {
    m_rows = 1;
    m_cols = 1;
    m_data = new float[1];
    m_data[0] = 0.0f;
}

Matrix::Matrix(const Matrix& other) {
    m_rows = other.m_rows;
    m_cols = other.m_cols;
    m_data = new float[m_rows * m_cols];

    for (int i = 0; i < m_rows * m_cols; i++) {
        m_data[i] = other.m_data[i];
    }
}

Matrix::~Matrix() {
    delete[] m_data;
}

int Matrix::get_rows() const {
    return m_rows;
}

int Matrix::get_cols() const {
    return m_cols;
}

Matrix& Matrix::operator=(const Matrix& other) {

    if (this != &other) {
        delete[] m_data;

        m_rows = other.m_rows;
        m_cols = other.m_cols;
        m_data = new float[m_rows * m_cols];

        for (int i = 0; i < m_rows * m_cols; i++) {
            m_data[i] = other.m_data[i];
        }
    }
    return *this;
}

Matrix& Matrix::operator+=(const Matrix& other) {
    if (m_rows != other.m_rows || m_cols != other.m_cols) {
        throw std::length_error("Matrices dimensions must agree for addition.");
    }

    for (int i = 0; i < m_rows * m_cols; i++) {
        m_data[i] += other.m_data[i];
    }
    return *this;
}

Matrix Matrix::operator+(const Matrix& other) const {
    if (m_rows != other.m_rows || m_cols != other.m_cols) {
        throw std::length_error("Matrices dimensions must agree for addition.");
    }
    Matrix result(m_rows, m_cols);
    for (int i = 0; i < m_rows * m_cols; i++) {
        result.m_data[i] = m_data[i] + other.m_data[i];
    }
    return result;
}

Matrix Matrix::operator*(const Matrix& other) const {
    if (m_cols != other.m_rows) {
        throw std::length_error("Matrix multiplication requires first matrix columns to equal second matrix rows.");
    }

    Matrix result(m_rows, other.m_cols);

    for (int i = 0; i < m_rows; i++) {
        for (int j = 0; j < other.m_cols; j++) {
            float sum = 0.0f;
            for (int k = 0; k < m_cols; k++) {
                sum += m_data[i * m_cols + k] * other.m_data[k * other.m_cols + j];
            }
            result.m_data[i * result.m_cols + j] = sum;
        }
    }
    return result;
}

Matrix Matrix::operator*(float scalar) const {
    Matrix result(m_rows, m_cols);
    for (int i = 0; i < m_rows * m_cols; i++) {
        result.m_data[i] = m_data[i] * scalar;
    }
    return result;
}

Matrix operator*(float scalar, const Matrix& matrix) {
    return matrix * scalar;
}

float& Matrix::operator()(int row, int col) {
    if (row < 0 || row >= m_rows || col < 0 || col >= m_cols) {
        throw std::out_of_range("Matrix indices out of range.");
    }
    return m_data[row * m_cols + col];
}

const float& Matrix::operator()(int row, int col) const {
    if (row < 0 || row >= m_rows || col < 0 || col >= m_cols) {
        throw std::out_of_range("Matrix indices out of range.");
    }
    return m_data[row * m_cols + col];
}

float& Matrix::operator[](int index) {
    if (index < 0 || index >= m_rows * m_cols) {
        throw std::out_of_range("Matrix index out of range.");
    }
    return m_data[index];
}

const float& Matrix::operator[](int index) const {
    if (index < 0 || index >= m_rows * m_cols) {
        throw std::out_of_range("Matrix index out of range.");
    }
    return m_data[index];
}

void Matrix::plain_print() const {
    for (int i = 0; i < m_rows; i++) {
        for (int j = 0; j < m_cols; j++) {
            std::cout << m_data[i * m_cols + j] << " ";
        }
        std::cout << std::endl;
    }
}

std::ostream& operator<<(std::ostream& os, const Matrix& m) {
    for (int i = 0; i < m.m_rows; i++) {
        for (int j = 0; j < m.m_cols; j++) {
            if (m.m_data[i * m.m_cols + j] > PRINT_THRESHOLD) {
                os << "**";
            }else {
                os << "  ";
            }
        }
        os << std::endl;
    }
    return os;
}

std::istream& operator>>(std::istream& is, Matrix& m) {
    is.read(reinterpret_cast<char*>(m.m_data), m.m_rows * m.m_cols * sizeof(float));

    if (!is.good()) {
        throw std::runtime_error("Error reading data from stream.");
    }
    return is;
}

Matrix& Matrix::transpose() {
    float* new_data = new float[m_rows * m_cols];

    for (int i = 0; i < m_rows ; i++) {
        for (int j = 0; j < m_cols; j++) {
            new_data[j * m_rows + i] = m_data[i * m_cols + j];
        }
    }

    delete[] m_data;
    m_data = new_data;

    int temp = m_rows;
    m_rows = m_cols;
    m_cols = temp;

    return *this;
}

Matrix& Matrix::vectorize() {
    m_rows = m_rows * m_cols;
    m_cols = 1;
    return *this;
}

Matrix Matrix::dot(const Matrix& other) const {
    if (m_rows != other.m_rows || m_cols != other.m_cols) {
        throw std::length_error("Matrices dimensions must agree for dot product.");
    }
    Matrix result(m_rows, m_cols);

    for (int i = 0; i < m_rows * m_cols; i++) {
        result.m_data[i] = m_data[i] * other.m_data[i];
    }
    return result;
}

float Matrix::norm() const {
    float sum = 0.0f;
    for (int i = 0; i < m_rows * m_cols; i++) {
        sum += m_data[i] * m_data[i];
    }
    return std::sqrt(sum);
}


int Matrix::argmax() const {
    if (m_rows * m_cols == 0) return 0;
    int max_index = 0;
    float max_val = m_data[0];
    for (int i = 1; i < m_rows * m_cols; i++) {
        if (m_data[i] > max_val) {
            max_val = m_data[i];
            max_index = i;
        }
    }
    return max_index;
}

float Matrix::sum() const {
    float total = 0.0f;
    for (int i = 0; i < m_rows * m_cols; i++) {
        total += m_data[i];
    }
    return total;
}

Matrix Matrix::rref() const {
    Matrix res(*this);
    int lead = 0;
    for (int r = 0; r < res.m_rows; r++) {
        if (res.m_cols <= lead) {
            break;
        }
        int i = r;
        while (res.m_data[i * res.m_cols + lead] == 0.0f) {
            i++;
            if (res.m_rows == i) {
                i = r;
                lead++;
                if (res.m_cols == lead) {
                    return res;
                }
            }
        }

        for (int j = 0; j < res.m_cols; j++) {
            float temp = res.m_data[i * res.m_cols + j];
            res.m_data[i * res.m_cols + j] = res.m_data[r * res.m_cols + j];
            res.m_data[r * res.m_cols + j] = temp;
        }

        float val = res.m_data[r * res.m_cols + lead];
        for (int j = 0; j < res.m_cols; j++) {
            res.m_data[r * res.m_cols + j] /= val;
        }

        for (int i = 0; i < res.m_rows; i++) {
            if (i != r) {
                float mult = res.m_data[i * res.m_cols + lead];
                for (int j = 0; j < res.m_cols; j++) {
                    res.m_data[i * res.m_cols + j] -= mult * res.m_data[r * res.m_cols + j];
                }
            }
        }
        lead++;
    }
    return res;
}




