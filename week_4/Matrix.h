// Matrix.h
#ifndef MATRIX_H
#define MATRIX_H
#include <iostream>


//******** Don't touch the next lines! ********
//you may use the struct for your cinviniece, you dont really have to.
typedef struct matrix_dims {
    int rows, cols;
}matrix_dims;
//******** From now-on you can write your code ********

// Insert Matrix class here...

class Matrix {

    int m_rows;
    int m_cols;
    float *m_data;

    public:
    // --- Constructors & Destructor ---

    Matrix(int rows, int cols);
    Matrix();
    Matrix(const Matrix& other);
    ~Matrix();

    // Getters
    int get_rows() const;
    int get_cols() const;

    // --- Operators ---

    Matrix& operator=(const Matrix& other);

    Matrix& operator+=(const Matrix& other);

    Matrix operator+(const Matrix& other) const;

    Matrix operator*(const Matrix& other) const;

    Matrix operator*(float scalar) const;

    friend Matrix operator*(float scalar, const Matrix& matrix);


    float& operator()(int row, int col);

    const float& operator()(int row, int col) const;

    float& operator[](int index);

    const float& operator[](int index) const;

    // --- I/O Methods ---
    void plain_print() const;

    friend std::ostream& operator<<(std::ostream& os, const Matrix& m);

    friend std::istream& operator>>(std::istream& is, Matrix& m);

    // --- Mathematical Methods ---
    Matrix& transpose();

    Matrix& vectorize();

    Matrix dot(const Matrix& other) const;

    float norm() const;

    int argmax() const;

    float sum() const;

    Matrix rref() const;

};


#endif //MATRIX_H