#include "agent.hpp"

// PlanStepDef — 仅 plan() 内部使用，必须在全局作用域（模板特化要求）
FORGEANT_PARAMS(PlanStepDef, (std::string, description))

// ── 统一入口 ──

std::string Agent::process(const std::string &user_input)
{
    // 不带工具，让 LLM 判断意图
    Conversation conv;
    conv.addMessage({Message::ROLE::user, {TextBlock{
        "分析以下用户输入意图，只回复一个词:\n"
        "- 如果任务需要分解为多个步骤执行，回复 PLAN\n"
        "- 如果任务需要动态调整方向，回复 REPLAN\n"
        "- 否则回复 RUN\n\n"
        "用户输入: " + user_input}}});

    Message reply = sendAndReceive(conv, false);
    std::string mode = reply.text().value_or("RUN");

    if (mode.find("REPLAN") != std::string::npos)
        return replan(user_input);
    if (mode.find("PLAN") != std::string::npos)
        return plan(user_input);
    return run(user_input);
}

// ── 自检 ──

std::string Agent::reflect(const std::string &question, const std::string &answer)
{
    Conversation conv;
    conv.addMessage({Message::ROLE::user, {TextBlock{"原始问题: " + question + "\n\n"
                                                                               "以下回答:\n" +
                                                     answer + "\n\n"
                                                              "请检查这个回答是否有事实错误、遗漏或逻辑问题。"
                                                              "如果回答正确，只回复 'PASS'。"
                                                              "如果存在问题，请先说明问题所在，然后给出修正后的完整回答。"}}});

    Message reply = sendAndReceive(conv, false);
    return reply.text().value_or(answer);
}

// ── 工具执行 ──

void Agent::executeTools(const Message &reply, Conversation &conv)
{
    for (const auto &block : reply.content)
    {
        if (auto *tool_use = std::get_if<ToolUseBlock>(&block))
        {
            auto *tool = tools_.find(tool_use->name);
            if (!tool)
            {
                conv.addMessage({Message::ROLE::tool,
                                 {ToolResultBlock{tool_use->id,
                                                  "错误: 未找到工具 " + tool_use->name}}});
                continue;
            }

            if (events.onToolCall)
                events.onToolCall(tool_use->name, tool_use->arguments);

            std::string result;
            try
            {
                result = tool->execute(tool_use->arguments);
            }
            catch (const std::exception &e)
            {
                result = "工具执行失败: " + std::string(e.what()) +
                         "。请检查参数格式是否正确，修正后重试。";
            }

            if (events.onToolResult)
                events.onToolResult(tool_use->name, result);

            conv.addMessage({Message::ROLE::tool,
                             {ToolResultBlock{tool_use->id, result}}});
        }
    }
}

// ── 工具调用 ──

std::string Agent::run(const std::string &user_input)
{
    Conversation conv;
    conv.addMessage({Message::ROLE::user, {TextBlock{user_input}}});

    for (int i = 0; i < max_iterations_; i++)
    {
        conv.trim(trim_size_);
        Message reply = sendAndReceive(conv);
        conv.addMessage(reply);

        if (!reply.hasTool())
        {
            std::string answer = reply.text().value_or("");
            std::string critique = reflect(user_input, answer);
            return isPass(critique) ? answer : critique;
        }

        executeTools(reply, conv);
    }

    // 迭代耗尽：从对话历史中提取最后一条有意义的回复
    for (auto it = conv.getMessages().rbegin();
         it != conv.getMessages().rend(); ++it)
    {
        if (it->role == Message::ROLE::assistant)
            if (auto t = it->text())
                return *t;
    }

    throw std::runtime_error("超过最大迭代次数 (" +
                             std::to_string(max_iterations_) +
                             ") 且无可用回复");
}

// ── 固定计划 ──

std::string Agent::plan(const std::string &goal)
{
    auto steps = structured<std::vector<PlanStepDef>>(
        "把以下任务进行步骤拆分,只输出json数组:\n" + goal);

    std::string context;
    for (int i = 0; i < steps.size(); ++i)
    {
        std::string prompt = "目标: " + goal +
                             "\n已完成步骤:\n" + context +
                             "\n当前步骤: " + steps[i].description;
        try
        {
            context += "步骤" + std::to_string(i + 1) + ": " +
                       steps[i].description + " -> " + run(prompt) + "\n";
        }
        catch (const std::exception &e)
        {
            context += "步骤" + std::to_string(i + 1) + ": " +
                       steps[i].description + " -> 执行失败: " + e.what() + "\n";
        }
    }

    try
    {
        std::string report = run("根据以下结果生成最终报告:\n" + context);
        std::string critique = reflect(goal, report);
        return isPass(critique) ? report : critique;
    }
    catch (const std::exception &)
    {
        return "当前进度:\n" + context + "\n[警告: 最终汇总失败]";
    }
}

// ── 动态计划 ──

std::string Agent::replan(const std::string &goal)
{
    std::string context;
    try
    {
        for (int i = 0; i < max_plan_rounds_; ++i)
        {
            std::string decision = run(
                "目标: " + goal + "\n已完成:\n" + context +
                "\n下一步动作（已完成则说 FINISH）:");
            if (decision.find("FINISH") != std::string::npos)
                break;

            context += "步骤: " + decision +
                       "\n结果: " + run(decision) + "\n";
        }

        std::string report = run("根据以下结果生成最终报告:\n" + context);
        std::string critique = reflect(goal, report);
        return isPass(critique) ? report : critique;
    }
    catch (const std::exception &)
    {
        return "当前进度:\n" + context + "\n[警告: 执行中断]";
    }
}
