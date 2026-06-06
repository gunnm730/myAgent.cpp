#pragma once

#include "content.hpp"
#include <nlohmann/json.hpp>
#include <vector>

struct Message
{
    enum class ROLE
    {
        user,
        assistant,
        tool
    };

    ROLE role;
    std::vector<ContentBlock> content;

    /// @brief 判断回复中是否有工具调用
    bool hasTool() const
    {
        for (const auto &block : content)
            if (std::holds_alternative<ToolUseBlock>(block))
                return true;
        return false;
    }

    /// @brief 从 API 原始响应 JSON 中解析 assistant 消息
    static Message fromResponse(const std::string &response_body)
    {
        nlohmann::json r = nlohmann::json::parse(response_body);
        auto &msg = r["choices"][0]["message"];

        Message result;
        result.role = ROLE::assistant;

        if (!msg["content"].is_null())
            result.content.push_back(TextBlock{msg["content"]});

        if (msg.contains("tool_calls"))
        {
            for (auto &tc : msg["tool_calls"])
            {
                result.content.push_back(ToolUseBlock{
                    tc["id"],
                    tc["function"]["name"],
                    tc["function"]["arguments"]});
            }
        }

        return result;
    }
};
