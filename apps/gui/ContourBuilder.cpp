#include "ContourBuilder.h"
#include <cmath>
#include <stdexcept>

std::vector<ContourSegment> ContourBuilder::build(
    const std::vector<double>& values, std::size_t columns, std::size_t rows,
    double xmin, double ymin, double width, double height,
    const std::vector<double>& levels) {
    if (columns < 2 || rows < 2 || values.size() / columns != rows ||
        values.size() % columns != 0 || !std::isfinite(xmin) || !std::isfinite(ymin) ||
        !std::isfinite(width) || !std::isfinite(height) || width <= 0 || height <= 0)
        throw std::invalid_argument("Invalid contour grid");
    for (double v : values)
        if (!std::isfinite(v)) throw std::invalid_argument("Non-finite grid value");
    std::vector<ContourSegment> result;
    struct Vertex { double x, y, value; };
    auto vertex = [&](std::size_t row, std::size_t col) {
        return Vertex{xmin + width * col / (columns-1),
                      ymin + height - height * row / (rows-1), values[row*columns+col]};
    };
    // Marching triangles: a diagonal divides each cell into two triangles.
    // Linear interpolation avoids the four-edge ambiguity of marching squares.
    for (double level : levels) {
        if (!std::isfinite(level)) throw std::invalid_argument("Invalid contour level");
        auto triangle = [&](Vertex a, Vertex b, Vertex c) {
            Vertex vertices[] = {a,b,c};
            Vertex intersections[2];
            int count = 0;
            for (int edge = 0; edge < 3; ++edge) {
                const Vertex& p = vertices[edge];
                const Vertex& q = vertices[(edge+1)%3];
                if ((p.value < level) == (q.value < level)) continue;
                double t = (level-p.value) / (q.value-p.value);
                intersections[count++] = {p.x+t*(q.x-p.x), p.y+t*(q.y-p.y), level};
            }
            if (count == 2 && (intersections[0].x != intersections[1].x ||
                               intersections[0].y != intersections[1].y))
                result.push_back({intersections[0].x, intersections[0].y,
                                  intersections[1].x, intersections[1].y, level});
        };
        for (std::size_t row = 0; row+1 < rows; ++row)
            for (std::size_t col = 0; col+1 < columns; ++col) {
                auto a=vertex(row,col), b=vertex(row,col+1);
                auto c=vertex(row+1,col+1), d=vertex(row+1,col);
                triangle(a,b,c);
                triangle(a,c,d);
            }
    }
    return result;
}
