#include "llm_provider.hpp"
#include "http/http_client.hpp"
#include <map>
#include <stdexcept>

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
    auto response = http_.post(url, request_body, headers);

    if (response.status_code != 200)
    {
        throw std::runtime_error(
            "API error (HTTP " + std::to_string(response.status_code) + "): " +
            response.body);
    }

    return response.body;
}
