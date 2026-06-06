#pragma once

#include "tool.hpp"
#include "nlohmann/json.hpp"
#include <map>
#include <vector>
#include <algorithm>
#include <string>

using json = nlohmann::json;

class ToolRegistry
{
public:
    ToolRegistry() = default;

    void add(Tool tool)
    {
        tools_.insert({tool.name, tool});
    }

    const Tool *find(const std::string &name)
    {
        return &tools_.at(name);
    }

    std::vector<Tool> allTools() const
    {
        std::vector<Tool> out(tools_.size());
        std::transform(tools_.begin(), tools_.end(), std::back_inserter(out),
                       [](const auto &pair)
                       { return pair.second; });
        return out;
    }

    json toJson()
    {
        json tools_json = json::array();

        for (const auto &[name, tool] : tools_)
        {
            tools_json.push_back({{"type", "function"},
                                  {"function", {{"name", tool.name}, {"description", tool.description}, {"parameters", json::parse(tool.parameters)}}}});
        }

        return tools_json;
    }

private:
    std::map<std::string, Tool> tools_;
};
