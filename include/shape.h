
#pragma once

class Shape {
public:
    virtual void draw() = 0;
    virtual double area() = 0;

    virtual ~Shape() = default;
};
