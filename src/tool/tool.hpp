#pragma once

#include "param_schema.hpp"
#include <functional>
#include <string>

struct Tool
{
    std::string name;
    std::string description;
    std::string parameters;
    std::function<std::string(const std::string &)> execute;

    template <typename Params, typename Func>
    static Tool makeTool(const std::string &name, const std::string &description, Func func)
    {
        return Tool{
            .name = name,
            .description = description,
            .parameters = ParamSchema<Params>::schema().dump(),
            .execute = [func](const std::string &args) -> std::string
            {
                nlohmann::json j = nlohmann::json::parse(args);
                Params p = j.get<Params>();
                return func(p);
            }};
    }
};
