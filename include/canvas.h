
#pragma once

#include "shape.h"
#include <vector>

class Canvas {
private:
    std::vector<Shape*> shapes;
    static const int MAX_SHAPES = 100;

public:
    bool addShape(Shape* shape);
    void drawAll();
    void clear();
    std::size_t size() const;
};
