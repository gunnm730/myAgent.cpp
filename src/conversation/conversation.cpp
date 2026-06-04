#include "conversation.hpp"

void Conversation::addUser(const std::string &content)
{
    Message new_message{
        .role = "user",
        .content = content};

    messages.push_back(new_message);
}

void Conversation::addAssist(const std::string &content)
{
    Message new_message{
        .role = "assistant",
        .content = content};

    messages.push_back(new_message);
}
