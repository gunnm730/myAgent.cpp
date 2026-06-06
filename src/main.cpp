#include "http/http_client.hpp"
#include "llm/llm_provider.hpp"
#include "tool/registry.hpp"
#include "agent/agent.hpp"
#include <cstdlib>
#include <curl/curl.h>
#include <iostream>

int main()
{
    curl_global_init(CURL_GLOBAL_ALL);

    const char *api_key = std::getenv("DEEPSEEK_API_KEY");
    if (!api_key || api_key[0] == '\0')
    {
        std::cerr << "错误：请设置环境变量 DEEPSEEK_API_KEY" << std::endl;
        std::cerr << "  export DEEPSEEK_API_KEY=sk-..." << std::endl;
        return 1;
    }

    HttpClient http;
    LlmProvider::Config config{
        .api_key = api_key,
        .model = "deepseek-v4-pro",
        .base_url = "https://api.deepseek.com"};
    LlmProvider llm(config, http);

    ToolRegistry reg;
    reg.add({.name = "get_time",
             .description = "获取当前北京时间",
             .parameters = R"({"type":"object","properties":{}})",
             .execute = [](const std::string &) -> std::string
             {
                 return "2026-06-06 19:30:00";
             }});

    Agent agent(llm, reg);

    std::string answer = agent.run("现在几点了？");
    std::cout << answer << std::endl;

    curl_global_cleanup();
    return 0;
}
