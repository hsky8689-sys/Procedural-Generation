#pragma once
#include "matrix.h"

// Implementarile doar scriu rezultatul (0/1) in matrice. Afisarea o face main.
// Matricea vine deja alocata si plina de 0.

// Ruleaza intr-un singur proces.
void generateThreads(Matrix &matrix);

// E apelata de toate procesele. La final, rezultatul complet trebuie sa fie
// in matricea procesului 0, singura care se afiseaza.
void generateMpi(Matrix &matrix);
