#pragma once
#include <cstdint>
#include <vector>

// Matrice de 0/1, stocata contiguu pe linii, ca sa poata fi trimisa direct prin MPI.
struct Matrix {
    static constexpr int MAX_SIZE = 1000;

    int rows = 0;
    int cols = 0;
    std::vector<std::uint8_t> data;

    Matrix(int rows, int cols)
        : rows(rows), cols(cols), data(static_cast<std::size_t>(rows) * cols, 0) {}

    std::uint8_t &at(int r, int c) { return data[static_cast<std::size_t>(r) * cols + c]; }
    std::uint8_t at(int r, int c) const { return data[static_cast<std::size_t>(r) * cols + c]; }
};
