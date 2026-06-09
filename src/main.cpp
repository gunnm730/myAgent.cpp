#include "http/http_client.hpp"
#include "llm/llm_provider.hpp"
#include "tool/registry.hpp"
#include "tool/builtin/cmd_tools.hpp"
#include "memory/memory.hpp"
#include "agent/agent.hpp"
#include <cstdlib>
#include <curl/curl.h>
#include <iostream>

// ANSI 样式
static const char *DIM = "\033[2m";
static const char *YELLOW = "\033[33m";
static const char *CYAN = "\033[36m";
static const char *RESET = "\033[0m";

// 截断：最多显示 max_lines 行，超出显示 "...(N行省略)"
static std::string truncate(const std::string &text, int max_lines = 5)
{
    if (max_lines <= 0) return text;

    int lines = 0;
    size_t pos = 0;
    while (pos < text.size() && lines < max_lines)
    {
        size_t nl = text.find('\n', pos);
        if (nl == std::string::npos) { lines++; break; }
        pos = nl + 1;
        lines++;
    }

    if (pos >= text.size()) return text;

    int remaining = 0;
    for (size_t p = pos; p < text.size(); p++)
        if (text[p] == '\n') remaining++;

    return text.substr(0, pos) + "...(" + std::to_string(remaining) + "行省略)";
}

int main()
{
    curl_global_init(CURL_GLOBAL_ALL);

    const char *api_key = std::getenv("DEEPSEEK_API_KEY");
    if (!api_key || api_key[0] == '\0')
    {
        std::cerr << "错误：请设置环境变量 DEEPSEEK_API_KEY" << std::endl;
        return 1;
    }

    const char *home = std::getenv("HOME");
    std::string dict_dir = std::string(home ? home : ".") + "/.myagent/dict";

    HttpClient http;
    LlmProvider llm({api_key, "deepseek-v4-pro", "https://api.deepseek.com"}, http);

    ToolRegistry reg;
    registerCmdTool(reg);

    std::string memory_dir = std::string(home ? home : ".") + "/.myagent/memory";
    MemoryStore memory(memory_dir, dict_dir);

    Agent agent(llm, reg);

    agent.events.onThinking = [](const std::string &text) {
        std::cout << DIM << "[思考] " << truncate(text, 5) << RESET << "\n";
    };
    agent.events.onToolCall = [](const std::string &name, const std::string &args) {
        std::cout << YELLOW << "[调用] " << name
                  << "(" << truncate(args, 3) << ")" << RESET << "\n";
    };
    agent.events.onToolResult = [](const std::string &name, const std::string &result) {
        std::cout << CYAN << "[结果] " << name << " → "
                  << truncate(result, 5) << RESET << "\n";
    };

    std::cout << "Agent 已就绪 (输入 exit 退出, 空行提交)\n";

    std::string line;
    while (std::getline(std::cin, line))
    {
        if (line == "exit" || line == "quit") break;

        if (!line.empty())
        {
            std::string input;
            input += line;
            while (std::getline(std::cin, line) && !line.empty())
            {
                input += "\n";
                input += line;
            }

            if (input.empty()) continue;

            std::string context = memory.recall(input);
            std::string augmented = context.empty()
                ? input
                : "以下是相关的历史记忆，请参考回答:\n" + context + "\n当前问题: " + input;

            try
            {
                std::string answer = agent.process(augmented);
                std::cout << answer << std::endl;
                memory.save(input, answer); // 保存完整内容
            }
            catch (const std::exception &e)
            {
                std::cerr << "错误: " << e.what() << std::endl;
            }
        }
    }

    curl_global_cleanup();
    return 0;
}
