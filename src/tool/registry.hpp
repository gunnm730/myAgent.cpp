#pragma once

#include "tool.hpp"
#include <nlohmann/json_fwd.hpp>
#include <map>
#include <string>

class ToolRegistry
{
public:
    ToolRegistry() = default;

    void add(Tool tool);

    const Tool *find(const std::string &name) const;

    nlohmann::json toJson();

private:
    std::map<std::string, Tool> tools_;
};
