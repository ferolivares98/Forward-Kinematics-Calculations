#define _USE_MATH_DEFINES
#include <cmath>
#include <iostream>
#include <array>

constexpr int A1 = 76;
constexpr int A2 = 125;
constexpr int A3 = 125;
constexpr int A4 = 60;
constexpr int A5 = 132;
constexpr int MATRIX_SIZE = 4;

using Matrix = std::array<std::array<double, MATRIX_SIZE>, MATRIX_SIZE>;

static double toRad(double degrees) {
    return degrees * M_PI / 180.0; 
}

Matrix generateIdentityMatrix() {
    Matrix rMat = { {} };
    for (double i = 0; i < MATRIX_SIZE; ++i)
        rMat[i][i] = 1.0;
    return rMat;
}

Matrix matrixMultiplication(Matrix a, Matrix b) {
    Matrix rMat = { 0 };
    for (int i = 0; i < MATRIX_SIZE; ++i)
        for (int j = 0; j < MATRIX_SIZE; ++j)
            for (int k = 0; k < MATRIX_SIZE; ++k)
                rMat[i][j] += a[i][k] * b[k][j];
    return rMat;
}

//Rotación en Y
Matrix Ry(double degrees) {
    double rad = toRad(degrees);
    return { {
        {  std::cos(rad),   0, std::sin(rad),   0},
        {  0,               1, 0,               0 },
        { -std::sin(rad),   0, std::cos(rad),   0},
        {  0,               0, 0,               1 }
    } };
}

// Rotación en Z
Matrix Rz(double degrees) {
    double rad = toRad(degrees);
    return { {
        { std::cos(rad),    -std::sin(rad), 0, 0 },
        { std::sin(rad),    std::cos(rad),  0, 0 },
        { 0,                0,              1, 0 },
        { 0,                0,              0, 1 }
    } };
}

// Traslación en Z
Matrix Tz(double distance) {
    Matrix identity = generateIdentityMatrix();
    identity[2][3] = distance;
    return identity;
}

int main()
{
    std::cout << "Matrix multiplication\n";
    double q1 = 0;
    double q2 = 0;
    double q3 = 0;
    double q4 = 0;
    double q5 = 0;

    Matrix mainMatrix = Rz(q1);
    mainMatrix = matrixMultiplication(mainMatrix, Tz(A1));
    mainMatrix = matrixMultiplication(mainMatrix, Ry(q2));
    mainMatrix = matrixMultiplication(mainMatrix, Tz(A2));
    mainMatrix = matrixMultiplication(mainMatrix, Ry(q3));
    mainMatrix = matrixMultiplication(mainMatrix, Tz(A3));
    mainMatrix = matrixMultiplication(mainMatrix, Ry(q4));
    mainMatrix = matrixMultiplication(mainMatrix, Tz(A4));
    mainMatrix = matrixMultiplication(mainMatrix, Rz(q5));
    mainMatrix = matrixMultiplication(mainMatrix, Tz(A5));

    for (int i = 0; i < MATRIX_SIZE; ++i) {
        for (int j = 0; j < MATRIX_SIZE; ++j) {
            /*if(j == MATRIX_SIZE - 1)*/
                std::cout << mainMatrix[i][j] << " ";
        }
        std::cout << "\n";
    }
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
