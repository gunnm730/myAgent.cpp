#pragma once

#include <string>

class HttpClient;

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

    /// @brief 发送 JSON 请求体，返回原始 JSON 响应
    std::string chat(const std::string &request_body);

    /// @brief 当前使用的模型名
    const std::string &model() const { return config_.model; }

private:
    Config config_;
    HttpClient &http_;
};
