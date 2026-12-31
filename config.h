#pragma once

// Flag global: true = afiseaza mesajele de depanare. Erorile de index apar mereu.
// "inline" face ca toate fisierele care includ headerul sa foloseasca aceeasi variabila.
// Cu MPI, fiecare proces are copia lui.
inline bool verbose = false;
inline int maxCellsPerComponent = 20;
