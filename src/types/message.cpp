#include "message.hpp"
#include <nlohmann/json.hpp>

Message Message::fromResponse(const std::string &response_body)
{
    nlohmann::json r = nlohmann::json::parse(response_body);
    auto &msg = r["choices"][0]["message"];

    Message result;
    result.role = ROLE::assistant;

    // reasoning_content (DeepSeek 思考)
    if (msg.contains("reasoning_content") && !msg["reasoning_content"].is_null())
        result.reasoning = msg["reasoning_content"];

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
