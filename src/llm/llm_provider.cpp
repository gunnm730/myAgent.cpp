#include "llm_provider.hpp"
#include "http/http_client.hpp"
#include <chrono>
#include <map>
#include <stdexcept>
#include <thread>

LlmProvider::LlmProvider(const Config &config, HttpClient &http)
    : config_(config), http_(http)
{
}

std::string LlmProvider::chat(const std::string &request_body)
{
    std::map<std::string, std::string> headers = {
        {"Content-Type", "application/json"},
        {"Authorization", "Bearer " + config_.api_key}};

    std::string url = config_.base_url + "/chat/completions";

    const int max_retries = 3;
    for (int i = 0; i < max_retries; i++)
    {
        auto response = http_.post(url, request_body, headers);

        if (response.status_code == 200)
            return response.body;

        // 4xx 客户端错误 —— 不重试
        if (response.status_code >= 400 && response.status_code < 500 &&
            response.status_code != 429)
        {
            throw std::runtime_error(
                "API error (HTTP " + std::to_string(response.status_code) + "): " +
                response.body);
        }

        // 5xx / 429 —— 等 1 秒后重试
        if (i < max_retries - 1)
            std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    throw std::runtime_error(
        "API 请求重试 " + std::to_string(max_retries) + " 次后仍然失败");
}
