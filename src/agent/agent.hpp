#pragma once

#include "llm/llm_provider.hpp"
#include "tool/registry.hpp"
#include "types/conversation.hpp"
#include <stdexcept>

class Agent
{
public:
    Agent(LlmProvider &llm, ToolRegistry &tools) : llm_(llm), tools_(tools) {}

    /// @brief 执行用户输入，返回最终回答
    std::string run(const std::string &user_input)
    {
        Conversation conv;
        conv.addMessage({Message::ROLE::user, {TextBlock{user_input}}});

        const int max_iterations = 10;
        for (int i = 0; i < max_iterations; i++)
        {
            // 1. 序列化请求
            std::string request =
                conv.toRequestJson(llm_.model(), tools_.toJson()).dump();

            // 2. 发送请求
            std::string response = llm_.chat(request);

            // 3. 解析回复
            Message reply = Message::fromResponse(response);
            conv.addMessage(reply);

            // 4. 没有工具调用 → 返回文本
            if (!reply.hasTool())
            {
                for (auto &block : reply.content)
                    if (auto *text = std::get_if<TextBlock>(&block))
                        return text->text;
                return "";
            }

            // 5. 执行工具
            for (auto &block : reply.content)
            {
                if (auto *tool_use = std::get_if<ToolUseBlock>(&block))
                {
                    auto *tool = tools_.find(tool_use->name);
                    std::string result = tool->execute(tool_use->arguments);
                    conv.addMessage({Message::ROLE::tool,
                                     {ToolResultBlock{tool_use->id, result}}});
                }
            }
        }

        throw std::runtime_error("超过最大迭代次数 (" +
                                 std::to_string(max_iterations) + ")");
    }

private:
    LlmProvider &llm_;
    ToolRegistry &tools_;
};
