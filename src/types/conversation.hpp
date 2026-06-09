#pragma once

#include "message.hpp"
#include <nlohmann/json_fwd.hpp>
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
                                 const nlohmann::json &tools) const;

    /// @brief 裁剪旧消息，保留最近 max_messages 条
    void trim(size_t max_messages);

private:
    std::vector<Message> messages_;
};
