#pragma once
#include <string>
#include <variant>

struct TextBlock
{
    std::string text;
};

struct ToolUseBlock
{
    std::string id;
    std::string name;
    std::string arguments; // API 返回的 arguments 字段
};

struct ToolResultBlock
{
    std::string tool_call_id;
    std::string content;
};

using ContentBlock = std::variant<TextBlock, ToolUseBlock, ToolResultBlock>;
