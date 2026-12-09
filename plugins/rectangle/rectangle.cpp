
#include "../../include/plugin_interface.h"

#include <iostream>
#include <cstring>

class Rectangle : public Shape {
private:
    double width = 10;
    double height = 5;

public:
    void draw() override {
        std::cout << "Drawing Rectangle\n";
    }

    double area() override {
        return width * height;
    }
};

class RectanglePlugin : public PluginInterface {
public:
    const char* getPluginName() override {
        return "Rectangle Plugin";
    }

    Shape* createShape(const char* name) override {
        if (std::strcmp(name, "Rectangle") == 0) {
            return new Rectangle();
        }

        return nullptr;
    }

};

extern "C" PLUGIN_API PluginInterface* createPlugin() {
    return new RectanglePlugin();
}

extern "C" PLUGIN_API void destroyPlugin(PluginInterface* plugin) {
    delete plugin;
}
