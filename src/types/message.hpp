#pragma once

#include "content.hpp"
#include <optional>
#include <string>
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

    /// @brief 提取第一个文本块的内容
    std::optional<std::string> text() const
    {
        for (const auto &block : content)
            if (auto *t = std::get_if<TextBlock>(&block))
                return t->text;
        return std::nullopt;
    }

    std::string reasoning; // DeepSeek 思考内容

    /// @brief 从 API 原始响应 JSON 中解析 assistant 消息
    static Message fromResponse(const std::string &response_body);
};
