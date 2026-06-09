#include "registry.hpp"
#include <nlohmann/json.hpp>

void ToolRegistry::add(Tool tool)
{
    tools_.insert({tool.name, tool});
}

const Tool *ToolRegistry::find(const std::string &name) const
{
    auto it = tools_.find(name);
    return it != tools_.end() ? &it->second : nullptr;
}

nlohmann::json ToolRegistry::toJson()
{
    nlohmann::json tools_json = nlohmann::json::array();

    for (const auto &[name, tool] : tools_)
    {
        tools_json.push_back({{"type", "function"},
                              {"function", {{"name", tool.name}, {"description", tool.description}, {"parameters", nlohmann::json::parse(tool.parameters)}}}});
    }

    return tools_json;
}
