#pragma once
#include "matrix.h"

// Deschide o fereastra OpenGL si deseneaza matricea: rosu = 1, negru = 0.
// Se afiseaza doar zona dintre prima si ultima linie/coloana care contin rosu:
//   latime patrat   = latime viewport   / (ultima coloana rosie - prima + 1)
//   inaltime patrat = inaltime viewport / (ultima linie rosie   - prima + 1)
// Blocheaza pana la inchiderea ferestrei (X sau Esc).
// Arunca std::invalid_argument daca matricea nu are intre 1x1 si 1000x1000.
void display(const Matrix &matrix, int windowWidth = 1000, int windowHeight = 1000);
