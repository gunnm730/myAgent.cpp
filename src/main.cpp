#include "http/http_client.hpp"
#include "llm/llm_provider.hpp"
#include "tool/registry.hpp"
#include "tool/builtin/cmd_tools.hpp"
#include "tool/builtin/file_tools.hpp"
#include "memory/memory.hpp"
#include "agent/agent.hpp"
#include <cstdlib>
#include <curl/curl.h>
#include <filesystem>
#include <iostream>

// ANSI 样式
static const char *DIM = "\033[2m";
static const char *YELLOW = "\033[33m";
static const char *CYAN = "\033[36m";
static const char *RESET = "\033[0m";

int main()
{
    curl_global_init(CURL_GLOBAL_ALL);

    const char *api_key = std::getenv("DEEPSEEK_API_KEY");
    if (!api_key || api_key[0] == '\0')
    {
        std::cerr << "错误：请设置环境变量 DEEPSEEK_API_KEY" << std::endl;
        return 1;
    }

    std::filesystem::path workspace = "workspace";
    std::filesystem::create_directories(workspace);

    const char *home = std::getenv("HOME");
    std::string dict_dir = std::string(home ? home : ".") + "/opt/cppjieba/dict";

    HttpClient http;
    LlmProvider llm({api_key, "deepseek-v4-pro", "https://api.deepseek.com"}, http);

    ToolRegistry reg;
    registerFileTools(reg, workspace.string());
    registerCmdTool(reg, workspace.string());

    MemoryStore memory("workspace/memory", dict_dir);

    Agent agent(llm, reg);

    // 事件回调 —— 彩色终端输出
    agent.events.onThinking = [](const std::string &text) {
        std::cout << DIM << "[思考] " << text << RESET << "\n";
    };
    agent.events.onToolCall = [](const std::string &name, const std::string &args) {
        std::cout << YELLOW << "[调用] " << name
                  << "(" << args << ")" << RESET << "\n";
    };
    agent.events.onToolResult = [](const std::string &name, const std::string &result) {
        std::cout << CYAN << "[结果] " << name << " → "
                  << result << RESET << "\n";
    };

    std::cout << "Agent 已就绪 (输入 exit 退出)\n";
    std::string input;
    while (std::getline(std::cin, input))
    {
        if (input == "exit" || input == "quit") break;
        if (input.empty()) continue;

        std::string context = memory.recall(input);
        std::string augmented = context.empty()
            ? input
            : "以下是相关的历史记忆，请参考回答:\n" + context + "\n当前问题: " + input;

        try
        {
            std::string answer = agent.process(augmented);
            std::cout << answer << std::endl;
            memory.save(input, answer);
        }
        catch (const std::exception &e)
        {
            std::cerr << "错误: " << e.what() << std::endl;
        }
    }

    curl_global_cleanup();
    return 0;
}
