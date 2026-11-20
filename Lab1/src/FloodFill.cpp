#include "FloodFill.hpp"

#include <stack>
#include <stdexcept>
#include <vector>

#include "Shapes.hpp"   // нужен Point

int FloodFill::fill(Canvas& canvas, int x_seed, int y_seed,
                    const Color& fill_color, double tolerance) {
    if (!canvas.inside(x_seed, y_seed)) {
        throw std::out_of_range("Затравочная точка вне холста");
    }
    if (tolerance < 0.0) {
        throw std::invalid_argument("Допуск не может быть отрицательным");
    }

    int w = canvas.get_width();
    int h = canvas.get_height();
    Color target = canvas.get_pixel(x_seed, y_seed);   // цвет, который заменяем

    std::vector<bool> visited(static_cast<size_t>(w) * static_cast<size_t>(h), false);   // visited[y * w + x]
    std::stack<Point> st;

    st.push({x_seed, y_seed});
    size_t seed_index = static_cast<size_t>(y_seed) * static_cast<size_t>(w) + static_cast<size_t>(x_seed);
    visited[seed_index] = true;
    int count = 0;

    // 4 соседа: вправо, влево, вниз, вверх
    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};

    while (!st.empty()) {
        Point p = st.top();
        st.pop();

        if (color_distance(canvas.get_pixel(p.x, p.y), target) > tolerance) {
            continue;   // цвет не подходит - не закрашиваем и дальше не идём
        }

        canvas.set_pixel(p.x, p.y, fill_color);
        count++;

        for (int i = 0; i < 4; i++) {
            int nx = p.x + dx[i];
            int ny = p.y + dy[i];
            if (!canvas.inside(nx, ny)) {
                continue;
            }
            size_t index = static_cast<size_t>(ny) * static_cast<size_t>(w) + static_cast<size_t>(nx);
            if (visited[index]) {
                continue;
            }
            visited[index] = true;
            st.push({nx, ny});
        }
    }
    return count;
}
