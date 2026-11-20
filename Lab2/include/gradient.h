#pragma once
// Градиенты для секции <defs>. Координаты задаются в процентах.
#include <string>
#include <vector>

using namespace std;

struct GradientStop {
    double offset;        // 0.0 ... 1.0
    string color;
    double opacity;       // 0.0 ... 1.0
};

class Gradient {
public:
    Gradient() = default;
    virtual ~Gradient() = default;

    // проверяет id и запоминает его (вызывается из конструкторов наследников)
    void setId(const string& id);

    // offset должен быть от 0 до 1 и не меньше предыдущего
    void addStop(double offset, const string& color, double opacity = 1.0);

    const string& getId() const { return id; }
    size_t stopCount() const { return stops.size(); }

    virtual string render(size_t indent = 0) const = 0;

protected:
    string renderStops(size_t indent) const;

    string id;
    vector<GradientStop> stops;
};

class LinearGradient : public Gradient {
public:
    LinearGradient(const string& id, double x1, double y1, double x2, double y2);
    string render(size_t indent = 0) const override;

private:
    double x1, y1, x2, y2;   // в процентах
};

class RadialGradient : public Gradient {
public:
    // (cx, cy) и r — окружность градиента, (fx, fy) — фокус, всё в процентах
    RadialGradient(const string& id, double cx, double cy, double r, double fx, double fy);
    string render(size_t indent = 0) const override;

private:
    double cx, cy, r, fx, fy;
};
