#pragma once

#include "shape.h"

class PluginInterface {
public:
    virtual const char* getPluginName() = 0;
    virtual Shape* createShape(const char* shapeName) = 0;
    virtual ~PluginInterface() = default;
};

#ifdef BUILDING_PLUGIN
#define PLUGIN_API __declspec(dllexport)
#else
#define PLUGIN_API
#endif

extern "C" PLUGIN_API PluginInterface* createPlugin();
