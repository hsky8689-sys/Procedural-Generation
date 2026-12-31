//#include <mpi.h>

#include <cstdio>
#include <exception>
#include <iostream>
#include <string>

#include "config.h"
#include "display.h"
#include "generator.h"
#include "matrix.h"

// Utilizare: Procedural_Generation [threads|mpi]   (implicit: threads)
int main(int argc, char **argv) {
    //MPI_Init(&argc, &argv);
    int rank=0;
    //MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    const std::string mode = argc > 1 ? argv[1] : "threads";
    if (mode != "threads" && mode != "mpi") {
        if (rank == 0) std::cerr << "Utilizare: Procedural_Generation [threads|mpi]\n";
        //MPI_Finalize();
        return 1;
    }

    //Matrix matrix(Matrix::MAX_SIZE, Matrix::MAX_SIZE);
    Matrix matrix(20, 20);
    if (mode == "mpi")
        generateMpi(matrix);
    else if (rank == 0)
        generateThreads(matrix);

    if (verbose) {
        for (int i=0;i<matrix.rows;i++) {
            for (int j=0;j<matrix.cols;j++)
                printf("%d ",matrix.at(i,j));
            printf("\n");
        }
    }

    //MPI_Finalize();

    if (rank == 0) {
        try {
            display(matrix);
        } catch (const std::exception &e) {
            std::cerr << e.what() << '\n';
            return 1;
        }
    }
    return 0;
}
