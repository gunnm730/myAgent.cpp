#pragma once

#include "message.hpp"
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

class Conversation
{
public:
    Conversation() = default;

    void addMessage(const Message &message)
    {
        messages_.push_back(message);
    }

    const std::vector<Message> &getMessages() const
    {
        return messages_;
    }

    /// @brief 将对话 + 工具序列化为 API 请求 JSON
    nlohmann::json toRequestJson(const std::string &model,
                                 const nlohmann::json &tools) const
    {
        nlohmann::json body;
        body["model"] = model;
        body["messages"] = nlohmann::json::array();

        for (const auto &msg : messages_)
        {
            nlohmann::json m;

            switch (msg.role)
            {
            case Message::ROLE::user:
            {
                m["role"] = "user";
                for (const auto &block : msg.content)
                    if (auto *text = std::get_if<TextBlock>(&block))
                        m["content"] = text->text;
                break;
            }
            case Message::ROLE::assistant:
            {
                m["role"] = "assistant";
                nlohmann::json tc_arr = nlohmann::json::array();
                bool has_text = false;

                for (const auto &block : msg.content)
                {
                    if (auto *text = std::get_if<TextBlock>(&block))
                    {
                        m["content"] = text->text;
                        has_text = true;
                    }
                    else if (auto *tool_use = std::get_if<ToolUseBlock>(&block))
                    {
                        tc_arr.push_back({{"id", tool_use->id},
                                          {"type", "function"},
                                          {"function", {{"name", tool_use->name}, {"arguments", tool_use->arguments}}}});
                    }
                }

                if (!has_text)
                    m["content"] = nlohmann::json(nullptr);
                if (!tc_arr.empty())
                    m["tool_calls"] = tc_arr;
                break;
            }
            case Message::ROLE::tool:
            {
                m["role"] = "tool";
                for (const auto &block : msg.content)
                    if (auto *tool_result = std::get_if<ToolResultBlock>(&block))
                    {
                        m["tool_call_id"] = tool_result->tool_call_id;
                        m["content"] = tool_result->content;
                    }
                break;
            }
            }
            body["messages"].push_back(m);
        }

        if (!tools.empty())
            body["tools"] = tools;

        return body;
    }

    void trim(size_t max_messages)
    {
        if (messages_.size() > max_messages)
            messages_.erase(messages_.begin(), messages_.begin() + (messages_.size() - max_messages));
    }

private:
    std::vector<Message> messages_;
};
