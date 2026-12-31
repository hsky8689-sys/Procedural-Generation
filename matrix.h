#pragma once
#include <cstdint>
#include <cstdio>
#include <stdexcept>
#include <vector>

#include "config.h"

// Matrice de 0/1, stocata contiguu pe linii, ca sa poata fi trimisa direct prin MPI.
struct Matrix {
    static constexpr int MAX_SIZE = 1000;

    int rows = 0;
    int cols = 0;
    std::vector<std::uint8_t> data;

    Matrix(int rows, int cols)
        : rows(rows), cols(cols), data(static_cast<std::size_t>(rows) * cols + 1, 0) {
        if (verbose) printf("Matricea initializata cu %d linii si %d coloane\n",rows,cols);
    }
    void set(int r, int c,int val) {
        data[index(r,c)] = val;
    }
    [[nodiscard]] std::uint8_t at(int r, int c) const {
        return data[index(r,c)];
    }
private:
    unsigned long long index(int r,int c) const {
        if (r<0)r=0;
        if (r>=rows)r=rows-1;
        if (c<0)c=0;
        if (c>=cols)c=cols-1;
        auto res = static_cast<std::size_t>(r) * cols + c;
        if (res < 0 || res >= data.size()) {
            printf("Index invalid cerut %llu\n",res);
            //throw std::runtime_error("Index invalid cerut "+res);
            return data.size()-1;
        }
        return res;
    }
};
