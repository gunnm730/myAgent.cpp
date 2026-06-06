#pragma once

#include <functional>
#include <string>

struct Tool
{
    std::string name;
    std::string description;
    std::string parameters;
    std::function<std::string(const std::string &)> execute;
};
