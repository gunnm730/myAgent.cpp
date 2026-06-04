#pragma once

#include <string>
#include <vector>

class HttpClient;
class Conversation;

class LlmProvider
{
public:
    struct Config
    {
        std::string api_key;
        std::string model;
        std::string base_url; // "https://api.deepseek.com"
    };

    LlmProvider(const Config &config, HttpClient &http);

    /// @brief 发送消息，返回 AI 的文本回复
    std::string chat(Conversation &conversation);

private:
    Config config_;
    HttpClient &http_;

    /// @brief 把 conversation 转换成 API 请求 JSON
    std::string buildRequestBody(const Conversation &conversation);

    /// @brief 从 API 返回的 JSON 中提取 content
    std::string parseResponse(const std::string &response_body);
};
