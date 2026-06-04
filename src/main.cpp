#include "http/http_client.hpp"
#include "llm/llm_provider.hpp"
#include "conversation/conversation.hpp"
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

    Conversation conversation;
    std::string question;
    while (std::getline(std::cin, question))
    {
        if (question == "exit" || question == "quit")
            break;
        conversation.addUser(question);
        std::string answer = llm.chat(conversation);
        conversation.addAssist(answer);
        std::cout << answer << '\n';
    }
    return 0;
}
