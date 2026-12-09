#include "../include/plugin_manager.h"

#include <filesystem>
#include <iostream>

bool PluginManager::loadPlugins(const std::string& folder) {
    std::error_code error;
    std::filesystem::directory_iterator entry(folder, error);
    if (error) {
        std::cerr << "Unable to open plugin directory '" << folder
                  << "': " << error.message() << '\n';
        return false;
    }

    bool loadedAny = false;
    const std::filesystem::directory_iterator end;
    for (; entry != end; entry.increment(error)) {
        if (error) {
            std::cerr << "Error reading plugin directory '" << folder
                      << "': " << error.message() << '\n';
            return loadedAny;
        }

        if (!entry->is_regular_file(error) || error) {
            error.clear();
            continue;
        }

        const std::filesystem::path path = entry->path();
        if (path.extension() != ".dll") {
            continue;
        }

        HMODULE module = LoadLibraryW(path.c_str());
        if (module == nullptr) {
            std::cerr << "Unable to load plugin '" << path.string() << "'\n";
            continue;
        }

        const auto createPlugin = reinterpret_cast<CreatePluginFunction>(
            GetProcAddress(module, "createPlugin"));
        const auto destroyPlugin = reinterpret_cast<DestroyPluginFunction>(
            GetProcAddress(module, "destroyPlugin"));
        if (createPlugin == nullptr) {
            std::cerr << "Plugin '" << path.string()
                      << "' does not export createPlugin\n";
            FreeLibrary(module);
            continue;
        }

        PluginInterface* instance = createPlugin();
        if (instance == nullptr) {
            std::cerr << "Plugin '" << path.string()
                      << "' returned a null instance\n";
            FreeLibrary(module);
            continue;
        }

        plugins.push_back({module, instance, destroyPlugin});
        loadedAny = true;
    }

    return loadedAny;
}

Shape* PluginManager::createShape(const char* shapeName) {
    if (shapeName == nullptr) {
        return nullptr;
    }

    for (const LoadedPlugin& plugin : plugins) {
        Shape* shape = plugin.instance->createShape(shapeName);
        if (shape != nullptr) {
            return shape;
        }
    }

    return nullptr;
}

void PluginManager::unloadPlugins() {
    for (const LoadedPlugin& plugin : plugins) {
        if (plugin.destroy != nullptr) {
            plugin.destroy(plugin.instance);
        } else {
            delete plugin.instance;
        }
        FreeLibrary(plugin.module);
    }

    plugins.clear();
}

PluginManager::~PluginManager() {
    unloadPlugins();
}