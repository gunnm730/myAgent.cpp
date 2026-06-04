#include "llm_provider.hpp"
#include "http/http_client.hpp"
#include "conversation/conversation.hpp"
#include <nlohmann/json.hpp>
#include <stdexcept>

using json = nlohmann::json;

LlmProvider::LlmProvider(const Config &config, HttpClient &http)
    : config_(config), http_(http)
{
}

std::string LlmProvider::chat(Conversation &conversation)
{
    // 1. 构造请求 JSON
    std::string body = buildRequestBody(conversation);

    // 2. 构造请求头
    std::map<std::string, std::string> headers = {
        {"Content-Type", "application/json"},
        {"Authorization", "Bearer " + config_.api_key}};

    // 3. 发送 HTTP 请求
    std::string url = config_.base_url + "/chat/completions";
    auto response = http_.post(url, body, headers);

    // 4. 检查状态码
    if (response.status_code != 200)
    {
        throw std::runtime_error(
            "API error (HTTP " + std::to_string(response.status_code) + "): " +
            response.body);
    }

    std::string responseContent = parseResponse(response.body);

    // 5. 解析响应
    return responseContent;
}

std::string LlmProvider::buildRequestBody(const Conversation &conversation)
{
    json body;
    body["model"] = config_.model;
    body["messages"] = json::array();

    for (const auto &msg : conversation.getMessages())
    {
        json m;
        m["role"] = msg.role;
        m["content"] = msg.content;
        body["messages"].push_back(m);
    }

    return body.dump(); // JSON → 字符串
}

std::string LlmProvider::parseResponse(const std::string &response_body)
{
    json response = json::parse(response_body);
    return response["choices"][0]["message"]["content"];
}
