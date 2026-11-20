#pragma once
// Класс для атрибута transform. Хранит цепочку преобразований
// и умеет превращать её в строку вида "translate(10, 5) rotate(45)".
#include <string>
#include <vector>

using namespace std;

class Transform {
public:
    Transform& translate(double dx, double dy);
    Transform& rotate(double angleDeg);                          // вокруг (0, 0)
    Transform& rotate(double angleDeg, double cx, double cy);    // вокруг точки (cx, cy)
    Transform& scale(double s);
    Transform& scale(double sx, double sy);
    Transform& matrix(double a, double b, double c, double d, double e, double f);

    bool empty() const;
    string toString() const;

private:
    vector<string> parts;   // каждое преобразование — отдельная строка
};
