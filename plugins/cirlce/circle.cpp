
#include <iostream>
#include <cstring>

#include "../../include/plugin_interface.h"

using namespace std;

class Circle : public Shape {
private:
    double radius;

public:
    Circle() {
        radius = 5;
    }

    void draw() override {
        cout << "Drawing Circle\n";
    }

    double area() override {
        return 3.14159 * radius * radius;
    }
};

class CirclePlugin : public PluginInterface {
public:
    const char* getPluginName() override {
        return "Circle Plugin";
    }

    Shape* createShape(const char* shapeName) override {
        if (strcmp(shapeName, "Circle") == 0) {
            return new Circle();
        }

        return nullptr;
    }
};

extern "C" PLUGIN_API PluginInterface* createPlugin() {
    return new CirclePlugin();
}
