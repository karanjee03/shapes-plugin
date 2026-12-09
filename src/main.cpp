
#include "../include/canvas.h"
#include "../include/plugin_manager.h"

#include <iostream>

int main() {
    Canvas canvas;
    PluginManager manager;
    manager.loadPlugins("plugins");
    Shape* circle = manager.createShape("Circle");
    Shape* rectangle = manager.createShape("Rectangle");
    Shape* triangle = manager.createShape("Triangle");

    if (circle)
        canvas.addShape(circle);
    else
        std::cout << "Circle not available\n";

    if (rectangle)
        canvas.addShape(rectangle);
    else
        std::cout << "Rectangle not available\n";

    if (triangle)
        canvas.addShape(triangle);
    else
        std::cout << "Triangle not available\n";

    std::cout << "\nTotal shapes: "
              << canvas.size() << "\n\n";

    canvas.drawAll();

    canvas.clear();
    manager.unloadPlugins();

    return 0;
}
