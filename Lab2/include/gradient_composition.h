#pragma once
// Вариант 1: композиция из нескольких замкнутых кривых Безье
// с линейным градиентом и общей матрицей преобразования.
#include <memory>
#include <string>
#include "group.h"

using namespace std;

// Строит группу из 5 контуров Path. Все контуры залиты градиентом url(#gradientId).
// К группе применяется matrix(a, b, c, d, e, f).
unique_ptr<Group> createGradientComposition(double canvasWidth, double canvasHeight,
                                                 const string& gradientId,
                                                 double a, double b, double c,
                                                 double d, double e, double f);
