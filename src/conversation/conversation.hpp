#pragma once

#include <vector>
#include <string>

class Conversation
{
public:
    struct Message
    {
        std::string role;
        std::string content;
    };

    Conversation() = default;

    void addUser(const std::string &content);

    void addAssist(const std::string &content);

    const std::vector<Message> &getMessages() const
    {
        return messages;
    }

private:
    std::vector<Message> messages;
};