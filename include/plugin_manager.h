

#pragma once

#include "plugin_interface.h"

#include <string>
#include <vector>
#include <windows.h>

class PluginManager {
private:
    using CreatePluginFunction = PluginInterface* (*)();
    using DestroyPluginFunction = void (*)(PluginInterface*);

    struct LoadedPlugin {
        HMODULE module;
        PluginInterface* instance;
        DestroyPluginFunction destroy;
    };

    std::vector<LoadedPlugin> plugins;

public:
    bool loadPlugins(const std::string& folder);
    Shape* createShape(const char* shapeName);
    void unloadPlugins();

    ~PluginManager();
};

