#pragma once

#include "llm/llm_provider.hpp"
#include "tool/registry.hpp"
#include "types/conversation.hpp"
#include <functional>
#include <nlohmann/json.hpp>
#include <stdexcept>

/// @brief Agent 事件回调，由外部设置以可视化输出
struct AgentEvents
{
    std::function<void(const std::string &)> onThinking;     // 思考过程
    std::function<void(const std::string &, const std::string &)> onToolCall;   // (name, args)
    std::function<void(const std::string &, const std::string &)> onToolResult; // (name, result)
};

class Agent
{
public:
    Agent(LlmProvider &llm, ToolRegistry &tools) : llm_(llm), tools_(tools) {}

    AgentEvents events;

    /// @brief 统一入口: LLM 自动判断意图并路由
    std::string process(const std::string &user_input);

    /// @brief 工具调用: 带工具的多轮对话
    std::string run(const std::string &user_input);

    /// @brief 结构化输出: 让 LLM 返回符合 T 的 JSON
    template <typename T>
    T structured(const std::string &user_input)
    {
        Conversation conv;
        conv.addMessage({Message::ROLE::user, {TextBlock{
            user_input + "\n\n只输出 JSON，严格遵循以下格式，不要其他文字:\n" +
            ::ParamSchema<T>::schema().dump(2)}}});

        for (int i = 0; i <= max_structured_retries_; i++)
        {
            conv.trim(trim_size_);
            Message reply = sendAndReceive(conv, false);
            conv.addMessage(reply);

            if (auto text = reply.text())
            {
                try
                {
                    return nlohmann::json::parse(*text).get<T>();
                }
                catch (const std::exception &e)
                {
                    if (i < max_structured_retries_)
                        conv.addMessage({Message::ROLE::user, {TextBlock{
                            std::string("JSON 解析失败: ") + e.what() +
                            "。请重新输出。"}}});
                }
            }
        }

        throw std::runtime_error("结构化输出重试超过上限");
    }

    /// @brief 固定计划: 拆解任务 → 顺序执行 → 自检 → 汇总
    std::string plan(const std::string &goal);

    /// @brief 动态计划: 每步重新评估 → 自检 → 汇总
    std::string replan(const std::string &goal);

private:
    LlmProvider &llm_;
    ToolRegistry &tools_;

    int max_iterations_ = 20;
    int max_structured_retries_ = 5;
    int max_plan_rounds_ = 10;
    size_t trim_size_ = 20;

    /// @brief 构造请求 → 发送 → 解析回复，过程中触发回调
    Message sendAndReceive(Conversation &conv, bool with_tools = true)
    {
        nlohmann::json tools = with_tools ? tools_.toJson()
                                          : nlohmann::json::array();
        nlohmann::json request = conv.toRequestJson(llm_.model(), tools);
        request["thinking"] = {{"type", "enabled"}};

        Message reply = Message::fromResponse(llm_.chat(request.dump()));

        if (!reply.reasoning.empty() && events.onThinking)
            events.onThinking(reply.reasoning);

        return reply;
    }

    static bool isPass(const std::string &critique)
    {
        for (const char *p = critique.c_str(); *p; ++p)
        {
            if (*p == 'P' || *p == 'p')
            {
                if ((p[1] == 'A' || p[1] == 'a') &&
                    (p[2] == 'S' || p[2] == 's') &&
                    (p[3] == 'S' || p[3] == 's'))
                    return true;
            }
        }
        return false;
    }

    std::string reflect(const std::string &question, const std::string &answer);
    void executeTools(const Message &reply, Conversation &conv);
};
