# AI Agent 学习与开发路线图

> 从零开始，构建你自己的 C++ Agent Framework
> 最后更新：2026-06-03

---

## 目录

1. [第一部分：Agent 整体知识地图](#第一部分agent-整体知识地图)
2. [第二部分：项目开发路线图](#第二部分项目开发路线图)
3. [第三部分：概念学习路线](#第三部分概念学习路线)
4. [第四部分：何时阅读两个参考项目](#第四部分何时阅读两个参考项目)

---

# 第一部分：Agent 整体知识地图

## 什么是 AI Agent？

**一句话定义：**
AI Agent = LLM（大脑）+ Tools（手脚）+ Loop（循环）

一个 Agent 不是简单的一次性问答，而是一个**持续循环的系统**：LLM 思考 → 决定行动 → 执行工具 → 观察结果 → 再次思考……直到完成任务。

## 核心概念速览

先建立一张全局地图，告诉你每个概念是什么、为什么存在。

```
                    ┌─────────────────────────────────────────────┐
                    │              Agent Loop (核心循环)           │
                    │                                              │
                    │  User Input                                  │
                    │      │                                       │
                    │      ▼                                       │
                    │  ┌──────────┐   Tool Call    ┌──────────┐   │
                    │  │   LLM    │ ──────────────► │  Tools   │   │
                    │  │ (大脑)   │ ◄────────────── │ (工具)   │   │
                    │  └──────────┘   Tool Result   └──────────┘   │
                    │      │                                       │
                    │      ▼  (或继续思考)                          │
                    │  Final Answer ──► User                       │
                    └─────────────────────────────────────────────┘
```

### 概念定义

| 概念 | 一句话定义 | 为什么存在 |
|------|-----------|-----------|
| **Agent** | 一个能自主决策、使用工具、完成多步任务的 AI 程序 | 单次问答无法完成复杂任务，需要自主推理和行动 |
| **Agent Loop** | LLM 与工具之间的反复交互循环 | 让 LLM 能够"思考-行动-观察"循环迭代，而不是一次出结果 |
| **Tool Calling** | LLM 请求调用某个函数的能力 | LLM 本身不能操作外部世界（查文件、搜网页、执行代码），需要工具作为接口 |
| **ReAct** | Reasoning + Acting（推理+行动）的模式 | 让 LLM 一边推理一边行动，而不是先想完再做或先做再想 |
| **Memory** | Agent 保存和回忆信息的能力 | 单轮对话没有上下文记忆，无法完成长期任务 |
| **Planner** | 将大任务分解为子任务的模块 | 复杂任务无法一步完成，需要先规划再执行 |
| **Reflection** | Agent 自我检查和改进的能力 | Agent 可能犯错，需要能发现错误并修正 |
| **MCP** | Model Context Protocol，AI 模型的标准化工具协议 | 避免每个工具写不同的接口，统一工具接入标准 |
| **Multi-Agent** | 多个 Agent 协作完成任务的架构 | 单一 Agent 能力有限，不同 Agent 可以专精不同领域 |
| **Structured Output** | LLM 输出结构化数据（JSON 等）而非自然语言 | 程序需要解析输出，自然语言不稳定且难以处理 |

## 各模块关系图

```
                           ┌──────────────┐
                           │   Planner    │  (可选：拆解任务)
                           └──────┬───────┘
                                  │ 子任务列表
                                  ▼
┌────────┐     ┌──────────────────────────────────────┐     ┌──────────┐
│ User   │────►│            Agent Loop                │────►│  Output  │
│ Input  │     │                                      │     └──────────┘
└────────┘     │  ┌──────┐   ┌──────────┐   ┌──────┐ │
               │  │ LLM  │◄─►│ ReAct    │──►│Tool  │ │
               │  │      │   │ (推理)   │   │Call  │ │
               │  └──────┘   └──────────┘   └──┬───┘ │
               │                                │     │
               │       ┌────────────────────────┘     │
               │       │  Tool Results                │
               │       ▼                              │
               │  ┌──────────┐                        │
               │  │ Memory   │◄──── 读写上下文        │
               │  └──────────┘                        │
               │                                      │
               │  ┌──────────┐                        │
               │  │Reflection│◄──── 自检循环          │
               │  └──────────┘                        │
               └──────────────────────────────────────┘
                           │
                           ▼
                    ┌──────────────┐
                    │ Multi-Agent  │ (可选：多个Agent协作)
                    │  Orchestrator│
                    └──────────────┘
```

## 学习路线（总览）

建议的**学习顺序**（从基础到高级）：

```
第一阶段：基础
  ● Agent Loop（核心）
  ● Tool Calling
  ● ReAct 模式

第二阶段：核心能力
  ● Structured Output
  ● Memory 系统

第三阶段：增强能力
  ● Planner（规划器）
  ● Reflection（反思）

第四阶段：生态与协作
  ● MCP 协议
  ● Multi-Agent 系统
```

---

# 第二部分：项目开发路线图

## 总体演进路线

```
Version 0 ──► Version 1 ──► Version 2 ──► Version 3 ──► Future
   │              │              │              │
   │ 单轮对话     │ 最小Agent    │ 完整Agent    │ 生产级框架
   │ 无工具       │ 有工具       │ 有记忆       │ 多Agent
   │ 无循环       │ 有循环       │ 有规划       │ 有MCP
```

## Version 0：LLM 基础调用

### 目标
让 LLM 能回答一个问题，理解最基本的 API 调用流程。

### 需要掌握的知识
1. **HTTP 请求基础**：POST、GET、JSON 格式
2. **LLM API 调用格式**：Messages = [{role, content}]
3. **C++ JSON 库**：推荐 nlohmann/json（最流行的 C++ JSON 库）
4. **CMake 构建系统**：基本的 CMakeLists.txt 编写
5. **HTTP 客户端**：libcurl（最成熟的 C/C++ HTTP 库）

> **为什么从 API 调用开始？** 任何 Agent 的起点都是让 LLM 说话。先跑通一次 API 调用，你才有一个可以测试后续所有功能的基础设施。

### 需要实现的模块

```
1. HTTP 客户端模块（HttpClient）
   - 发送 POST 请求
   - 设置 Headers（API Key, Content-Type）
   - 接收响应
   - 错误处理

2. LLM Provider 模块（最小版）
   - 构造 Chat Completion 请求
   - 解析 LLM 响应
   - 提取回答文本

3. 简单的 CLI 交互程序
   - 读取用户输入
   - 调用 LLM
   - 打印回答
```

### 建议目录结构

```
myAgent/
├── CMakeLists.txt
├── README.md
├── vcpkg.json              # 依赖管理（可选）
├── src/
│   ├── main.cpp            # CLI 入口
│   ├── http/
│   │   ├── http_client.hpp
│   │   └── http_client.cpp
│   ├── llm/
│   │   ├── llm_provider.hpp
│   │   └── llm_provider.cpp
│   └── config/
│       └── config.hpp      # API Key、模型名等配置
└── third_party/
    └── json/               # nlohmann/json（或通过包管理器）
```

### 推荐开发顺序

1. **第1步**：搭建 CMake 项目，集成 nlohmann/json 和 libcurl
2. **第2步**：实现 HTTP 客户端，能发送 POST 请求到 LLM API
3. **第3步**：实现 LLM Provider，构造请求并解析响应
4. **第4步**：实现 CLI 交互，能多次提问
5. **第5步**：验证：输入问题，得到回答

### 预计代码规模

- 总代码量：约 200-300 行 C++
- 核心文件：3-4 个 .cpp + 3-4 个 .hpp

### 完成后的能力

✅ 让 LLM 回答单轮问题
✅ 维护多轮对话（消息列表累积）
✅ 切换不同的 LLM Provider（至少一个，如 OpenAI/Anthropic）
❌ 还没有 Agent Loop（没有工具调用能力）

---

## Version 1：最小可运行 Agent（LLM + Tool + Loop）

### 目标
实现 Agent 的**最小原型**：LLM 能调用工具、工具结果能反馈给 LLM、形成循环。

**这是最重要的一次跳变**——从这里开始，你真正拥有了一个 Agent。

### 为什么需要升级 V0
V0 只是 API 调用封装，LLM 无法做任何实际操作。有了工具，LLM 才能"动手"。

### 需要掌握的知识

1. **Tool Calling 原理**
   - LLM 如何在响应中表达"我想调用工具"（tool_use block）
   - Tool 的定义格式：name、description、parameters（JSON Schema）
   - 客户端如何执行工具并将结果返回给 LLM

2. **ReAct 模式**
   - Thought（思考）：LLM 分析当前状态
   - Action（行动）：LLM 决定调用哪个工具
   - Observation（观察）：工具返回结果
   - 循环直至 Final Answer

3. **Agent Loop 实现**
   - 循环结构：发送 → 检查响应 → 执行工具 → 发送结果 → 重复
   - 终止条件：LLM 输出 final answer / 达到最大迭代次数 / 出错

4. **Tool Registry 设计**
   - 按名称注册/查找工具
   - 工具参数的 JSON Schema 自动生成
   - 工具执行的调度

### 需要实现的模块

```
1. Tool 系统
   - Tool 结构体：name, description, parameters_schema, execute_fn
   - Tool Registry：注册、查找、执行
   - make_tool 辅助函数（简化工具定义）

2. Agent Loop
   - run() 方法：接收用户输入
   - 循环：调用 LLM → 检查是否有 tool_use → 执行工具 → 继续
   - 终止条件判断

3. 内置工具（2-3个简单工具用于验证）
   - 获取当前时间（不需要外部依赖）
   - 简单计算器（或Python eval）
   - 文件读取/写入

4. 改进的 CLI
   - 显示 Agent 的思考过程（可选）
   - 显示工具调用和结果
   - 退出条件
```

### 关键代码结构（Agent Loop 伪代码）

```
function run(user_input):
    conversation.add_user_message(user_input)

    for iteration in 1..max_iterations:
        response = llm_provider.chat(conversation, tools)

        if response.has_final_answer():
            conversation.add_assistant_message(response.text)
            return response.text

        if response.has_tool_call():
            conversation.add_assistant_message(response)  // 含 tool_use
            for each tool_call in response.tool_calls:
                tool = registry.find(tool_call.name)
                result = tool.execute(tool_call.args)
                conversation.add_tool_result(tool_call.id, result)

        // 继续循环

    throw MaxIterationsExceeded()
```

### 建议目录结构

```
myAgent/
├── CMakeLists.txt
├── README.md
├── vcpkg.json
├── src/
│   ├── main.cpp                 # CLI 入口
│   ├── http/
│   │   ├── http_client.hpp
│   │   └── http_client.cpp
│   ├── llm/
│   │   ├── llm_provider.hpp
│   │   └── llm_provider.cpp
│   ├── agent/
│   │   ├── agent.hpp            # Agent 类，包含 run() 循环
│   │   ├── agent.cpp
│   │   ├── agent_options.hpp    # 配置项
│   │   └── agent_result.hpp     # 返回类型
│   ├── tool/
│   │   ├── tool.hpp             # Tool 结构体、make_tool
│   │   ├── tool.hpp
│   │   ├── registry.hpp         # ToolRegistry
│   │   ├── registry.cpp
│   │   └── builtin_tools.hpp    # 内置工具
│   ├── types/
│   │   ├── message.hpp          # Message 类型
│   │   ├── content.hpp          # ContentBlock（text, tool_use, tool_result）
│   │   └── conversation.hpp     # Conversation（消息列表）
│   └── config/
│       └── config.hpp
└── third_party/
    └── json/
```

### 推荐开发顺序

1. **第1步**：定义 Message / ContentBlock / Conversation 类型系统
2. **第2步**：实现 Tool 和 ToolRegistry
3. **第3步**：修改 LLM Provider 支持 tool_use（发送 tool 定义、解析 tool_use 响应）
4. **第4步**：实现 Agent Loop 核心逻辑
5. **第5步**：实现 2-3 个内置工具
6. **第6步**：验证：让 Agent 使用工具回答问题

### 验证示例

```
用户：现在几点了？顺便帮我查一下今天的日期。

Agent: 让我调用时间工具来获取信息...
→ 调用 get_current_time()
← 结果：2026-06-03 19:45:00

Agent: 当前时间是 2026年6月3日 19:45。
```

```
用户：计算 123 * 456 + 789 的结果。

Agent: 让我分步计算...
→ 调用 calculator(123 * 456)
← 结果：56088
→ 调用 calculator(56088 + 789)
← 结果：56877

Agent: 结果是 56877。
```

### 预计代码规模

- 总代码量：约 600-900 行 C++
- 核心新增：agent loop (~150行)、tool 系统 (~200行)、类型系统 (~150行)

### 完成后的能力

✅ Agent 能调用工具并处理结果
✅ 实现了 ReAct 风格的多步推理
✅ 工具注册和调度机制
✅ 循环终止控制
✅ 可以运行一个真实的 Agent 任务

❌ 还没有 Memory（每次对话都是独立的）
❌ 还没有 Planner（任务分解）
❌ 还没有 Reflection（自我纠错）

---

## Version 2：结构化输出 + 记忆系统

### 目标
让 Agent 具备结构化输出能力和持久化记忆功能。

### 为什么需要升级 V1

**V1 的局限：**
- Agent 的输出是自由文本，程序难以可靠解析
- 每次启动 Agent 都是"失忆"状态，无法记住之前的交互
- 没有长期记忆，无法完成涉及多轮对话的复杂任务

### 需要掌握的知识

#### 结构化输出
- **什么是 JSON Schema**：描述数据结构的规范
- **LLM 的 Structured Output 支持**：强制 LLM 按 Schema 输出
- **Schema 到 C++ 类型的映射**：从 JSON Schema 推导 C++ 结构体定义
- **为什么需要结构化输出**：程序化使用 Agent 输出的基础

#### 记忆系统
- **短期记忆 vs 长期记忆**：上下文窗口 vs 持久化存储
- **Memory 的类型**：
  - 语义记忆：事实性知识（"用户喜欢 Python"）
  - 情景记忆：历史交互记录（"上次我们讨论了某项目"）
  - 程序记忆：如何做事的步骤（"处理这个问题的标准流程"）
- **Memory 的存储**：文件系统 / 向量数据库 / 键值存储
- **Memory 的检索**：
  - 关键词搜索
  - 语义搜索（需要 embedding）
  - 时间衰减排序

### 需要实现的模块

```
1. Structured Output 系统
   - JSON Schema 自动生成工具
   - Schema 验证器（LLM 输出是否符合预期）
   - 重试机制（输出不符合 Schema 时让 LLM 重试）

2. Memory 系统（最小版：文件存储）
   - Memory Store 接口：save, load, search
   - 文件系统实现：每条记忆存为一个文件
   - 关键词提取和搜索 
   - 记忆注入到系统提示词中

3. Conversation Manager（改进）
   - 上下文窗口管理（超出限制时进行压缩或裁剪）
   - 系统提示词动态构建（注入记忆）
```

### 结构化输出示例

```cpp
// 定义你期望的输出结构
struct MovieReview {
    std::string title;
    int rating;        // 1-10
    std::vector<std::string> strengths;
    std::vector<std::string> weaknesses;
};

// 自动生成 JSON Schema
// {
//   "type": "object",
//   "properties": {
//     "title": {"type": "string"},
//     "rating": {"type": "integer", "minimum": 1, "maximum": 10},
//     "strengths": {"type": "array", "items": {"type": "string"}},
//     "weaknesses": {"type": "array", "items": {"type": "string"}}
//   }
// }

// Agent 返回结构化数据
auto result = agent.run<MovieReview>("评价《黑客帝国》");
std::cout << result.output.rating << "/10";
```

### 记忆系统设计

```
记忆存储目录结构：
workspace/
└── memory/
    ├── 2026-06-01_user-prefers-python.md
    ├── 2026-06-02_discussed-project-alpha.md
    └── 2026-06-03_learned-cpp-agent-framework.md

每条记忆文件格式：
---
name: user-prefers-python
description: 用户提到偏好 Python 作为脚本语言
metadata:
  type: user
---

用户表示：虽然主要用 C++，但喜欢用 Python 写脚本和工具。
```

### 预计代码规模

- 总代码量：新增约 400-600 行 C++
- 结构化输出：~200行
- Memory 系统：~300行

### 完成后的能力

✅ V1 全部能力
✅ 结构化输出（类型安全的 LLM 响应）
✅ 持久化记忆（跨对话的记忆）
✅ 关键词搜索记忆

❌ 还没有 Planner（任务分解）
❌ 还没有 Reflection（自我纠错）
❌ Memory 还比较基础（没有语义搜索/向量 embedding）

---

## Version 3：Planner + Reflection

### 目标
让 Agent 具备规划复杂任务的能力和自我纠错能力。

### 为什么需要升级 V2

**V2 的局限：**
- Agent 面对复杂任务时只能"摸着石头过河"，缺乏整体规划
- Agent 犯错后没有自我修正机制
- 无法处理失败和重试

### 需要掌握的知识

#### Planner（规划器）
- **任务分解（Task Decomposition）**：将大问题拆解为小步骤
- **Plan 的表达**：步骤列表、依赖关系、执行状态
- **RePlan**：执行过程中根据新信息调整计划
- **Plan-and-Execute 模式**：先规划再执行 vs 边规划边执行

#### Reflection（反思）
- **Self-Critique**：Agent 审视自己的输出并改进
- **Self-Ask**：Agent 主动提问来澄清模糊信息
- **错误恢复**：工具执行失败后如何重试或寻找替代方案
- **验证循环**：输出结果后验证正确性

### 需要实现的模块

```
1. Planner 系统
   - Plan 类型：steps[], status, dependencies
   - PlanExecutor：按计划逐步执行
   - RePlanner：根据执行结果调整计划
   - Plan-Execute 模式 vs 动态规划

2. Reflection 系统
   - OutputValidator：验证 Agent 输出
   - ErrorHandler：处理工具错误，决定重试/跳过/报告
   - Self-Critique 循环：先输出 → 自我审查 → 改进
   - Confidence Check：Agent 对自己的回答标注信心度

3. 错误处理和重试机制
   - Tool 执行超时
   - LLM 调用失败重试
   - 循环检测（Tool Loop Detector）
```

### Planner 设计

```
Plan 数据结构：
{
  "goal": "查一下天气然后发邮件给小明",
  "steps": [
    { "id": 1, "description": "获取北京的天气", "tool": "get_weather", "status": "completed" },
    { "id": 2, "description": "获取小明的邮箱地址", "tool": "search_contacts", "status": "pending" },
    { "id": 3, "description": "撰写邮件内容", "tool": "write_draft", "status": "waiting", "depends_on": [1, 2] },
    { "id": 4, "description": "发送邮件", "tool": "send_email", "status": "waiting", "depends_on": [3] }
  ]
}
```

### Two Modes of Planning

**方式一：Plan-then-Execute**
```
用户：帮我分析这份数据
  ↓
Agent 先制定完整计划
  ↓
按计划逐步执行
  ↓
执行完毕总结
```
优点：结构清晰，适合确定性强的任务
缺点：计划可能不符合实际情况

**方式二：Dynamic Planning（ReAct + Planning）**
```
用户：帮我分析这份数据
  ↓
Agent 边思考边执行
  ↓
在每一步中动态决定下一步
  ↓
根据中间结果调整策略
  ↓
任务完成
```
优点：灵活，适合不确定性强的任务
缺点：可能遗漏整体考量

### Reflection 设计

```
Agent Output
    │
    ▼
┌────────────────┐
│ Self-Critique  │─── 质疑自己的结论
│   "我的回答    │─── 检查是否有遗漏
│    正确吗？"   │─── 检查是否有错误
└────────┬───────┘
         │ 发现错误
         ▼
    ┌──────────┐
    │  修正    │─── 重新生成或补充
    └────┬─────┘
         │ 验证通过
         ▼
    Final Answer
```

### 预计代码规模

- 总代码量：新增约 500-800 行 C++
- Planner：~300行
- Reflection：~200行
- 错误处理增强：~150行

### 完成后的能力

✅ V2 全部能力
✅ 复杂任务规划与执行
✅ 动态 replan
✅ 自我审查和改进
✅ 错误恢复机制

❌ 还没有 MCP 支持
❌ 还没有 Multi-Agent
❌ 还没有工具生态（只有内置工具）

---

## Version 4+：MCP + Multi-Agent（高级主题）

### MCP（Model Context Protocol）

**这是什么？**
MCP 是 Anthropic 提出的**标准化 AI 工具协议**。类比一下：
- USB 标准：各种设备通过统一接口连接电脑
- MCP 标准：各种工具通过统一接口连接 LLM

**为什么需要 MCP？**
- 没有 MCP：每个工具系统自己定义接口，工具不能跨系统复用
- 有 MCP：一次开发的工具可以在任何兼容的 Agent 框架中使用

**MCP 的核心概念：**
- **MCP Server**：提供工具的服务端（如文件系统 MCP Server、数据库 MCP Server）
- **MCP Client**：Agent 内部连接 MCP Server 的客户端
- **Transport**：通信方式（stdio、HTTP SSE、Streamable HTTP）
- **Tool Discovery**：Client 可以查询 Server 有哪些工具可用

**实现 MCP 支持（最小版本）：**
1. MCP Client：连接到 MCP Server，获取工具列表
2. 工具同步：将 MCP 工具注册到 Agent 的 ToolRegistry
3. 调用转发：Agent 调用工具时，通过 MCP Client 转发

### Multi-Agent（多 Agent 系统）

**这是什么？**
多个 Agent 协同工作，每个 Agent 有专门的职责和能力。

**为什么需要 Multi-Agent？**
- **单一 Agent 能力有限**：一个模型无法擅长所有领域
- **关注点分离**：不同 Agent 负责不同任务（规划、编码、审查）
- **并行处理**：多个 Agent 可以同时处理不同子任务
- **专业化**：可以为不同任务配置不同的模型/工具

**Multi-Agent 架构模式：**

```
模式一：Orchestrator-Worker（协调者-工作者）
  ┌──────────────┐
  │ Orchestrator │── 负责任务分解和分配
  └──────┬───────┘
         │
    ┌────┴────┬────┐
    │         │    │
  Worker1  Worker2 Worker3
  (编码)   (测试)  (文档)

模式二：Debate（辩论模式）
  Agent1 ──── 讨论 ──── Agent2
     │                    │
     └─────── 共识 ──────┘

模式三：Pipeline（流水线模式）
  Input → Agent1(分析) → Agent2(设计) → Agent3(实现) → Agent4(审查) → Output
```

**最小 Multi-Agent 实现：**
1. **Agent Registry**：注册和管理多个 Agent
2. **Orchestrator**：负责任务分发和结果汇总
3. **子 Agent 通信**：Agent 之间传递消息

---

## 项目文件结构总览（完成 V3 后）

```
myAgent/
├── CMakeLists.txt
├── README.md
├── vcpkg.json
├── examples/
│   ├── basic_chat.cpp          # V0 示例
│   ├── tool_usage.cpp          # V1 示例
│   ├── structured_output.cpp   # V2 示例
│   └── planning.cpp            # V3 示例
├── src/
│   ├── main.cpp
│   ├── http/
│   │   ├── http_client.hpp
│   │   └── http_client.cpp
│   ├── llm/
│   │   ├── llm_provider.hpp
│   │   ├── llm_provider.cpp
│   │   ├── anthropic_provider.hpp
│   │   ├── anthropic_provider.cpp
│   │   ├── openai_provider.hpp
│   │   └── openai_provider.cpp
│   ├── agent/
│   │   ├── agent.hpp           # Agent Loop
│   │   ├── agent.cpp
│   │   ├── options.hpp
│   │   ├── result.hpp
│   │   ├── error.hpp
│   │   ├── planner.hpp         # 规划器
│   │   ├── planner.cpp
│   │   ├── reflector.hpp       # 反思器
│   │   └── reflector.cpp
│   ├── tool/
│   │   ├── tool.hpp
│   │   ├── registry.hpp
│   │   ├── registry.cpp
│   │   └── builtin/
│   │       ├── time_tool.hpp
│   │       ├── calculator_tool.hpp
│   │       └── file_tool.hpp
│   ├── memory/
│   │   ├── memory_store.hpp
│   │   ├── memory_store.cpp
│   │   ├── keyword_search.hpp
│   │   └── keyword_search.cpp
│   ├── structured/
│   │   ├── structured.hpp      # 结构化输出
│   │   └── structured.cpp
│   ├── types/
│   │   ├── message.hpp
│   │   ├── content.hpp
│   │   ├── conversation.hpp
│   │   └── role.hpp
│   ├── json/
│   │   ├── json.hpp            # 封装 nlohmann/json
│   │   └── json.cpp
│   └── config/
│       └── config.hpp
├── tests/
│   ├── test_agent.cpp
│   ├── test_tool.cpp
│   ├── test_memory.cpp
│   └── test_structured.cpp
└── docs/
    └── architecture.md
```

---

# 第三部分：概念学习路线

## 按优先级分类

### 必须先学（Foundation）

这些是 Agent 的根基，跳过任何一个都无法理解 Agent 是如何工作的。

| 概念 | 建议学习时间 | 为什么必须 | 实践方式 |
|------|-------------|-----------|---------|
| **HTTP API 调用** | 1-2 天 | 所有 LLM 交互都是通过 HTTP | 用 curl 调一次 LLM API |
| **LLM API 消息格式** | 1 天 | messages[] 是所有 Agent 交互的基础 | 手动构造并发送消息 |
| **JSON** | 1-2 天 | 几乎所有 Agent 数据都是 JSON | 使用 nlohmann/json 解析和生成 |
| **Agent Loop** | 3-5 天 | Agent 的核心骨架 | 在 V1 中实现 |
| **Tool Calling** | 3-5 天 | Agent 操作外部世界的唯一方式 | 在 V1 中实现 |
| **ReAct 模式** | 2-3 天 | 理解 Agent 的决策方式 | 阅读 ReAct 论文或示例 |

### 建议学习（Core）

这些是 Agent 系统的核心能力，掌握后可以构建真正有用的 Agent。

| 概念 | 建议学习时间 | 为什么重要 | 实践方式 |
|------|-------------|-----------|---------|
| **Structured Output** | 2-3 天 | 让 Agent 输出可被程序消费 | 在 V2 中实现 |
| **JSON Schema** | 2-3 天 | 描述数据结构的标准方式 | 用 schema 约束 LLM 输出 |
| **Memory 系统** | 3-5 天 | Agent 需要记住过去 | 在 V2 中实现 |
| **上下文窗口管理** | 1-2 天 | 处理长对话的必然需求 | 实现消息压缩/裁剪 |
| **Planner** | 3-5 天 | 处理复杂任务的关键 | 在 V3 中实现 |
| **Reflection** | 2-4 天 | 提高 Agent 可靠性的关键 | 在 V3 中实现 |
| **错误处理与重试** | 1-2 天 | 生产环境的必备能力 | 在 V3 中完善 |

### 高级主题（Advanced）

这些是现代 Agent 框架的加分项，V3 完成后逐步探索。

| 概念 | 建议学习时间 | 前置条件 | 实践方式 |
|------|-------------|---------|---------|
| **MCP 协议** | 3-5 天 | 完成 V1+V2 | 实现 MCP Client |
| **Multi-Agent** | 5-7 天 | 完成 V3 | 实现 Orchestrator-Worker |
| **向量数据库** | 3-4 天 | Memory 基础 | 集成向量搜索 |
| **Embedding** | 2-3 天 | 理解向量数据库 | 用嵌入做语义搜索 |
| **Function Calling** | 1 天 | Tool Calling 基础 | 了解各平台的实现差异 |
| **Streaming** | 2-3 天 | 理解 HTTP SSE | 实现流式输出 |
| **Tool Loop Detection** | 1-2 天 | Agent Loop 深入 | 检测工具调用死循环 |
| **Hook System** | 2-3 天 | Agent Loop 架构 | 实现生命周期钩子 |
| **Prompt Engineering** | 持续积累 | 所有概念 | 优化 Agent 行为 |

## 推荐学习资源

### 必读文章
1. **[ReAct 论文](https://arxiv.org/abs/2210.03629)** — Agent 模式的起源，必须阅读
2. **[OpenAI Function Calling 文档](https://platform.openai.com/docs/guides/function-calling)** — 理解 Tool Calling 的 API 设计
3. **[Anthropic Tool Use 文档](https://docs.anthropic.com/en/docs/build-with-claude/tool-use)** — 另一个参考实现
4. **[LLM Agents 综述](https://lilianweng.github.io/posts/2023-06-23-agent/)** — Lilian Weng 的经典博客

### 推荐阅读顺序

```
1. 先理解 ReAct 模式（论文或博客）
2. 读懂一个 LLM 的 Tool Calling API 文档
3. 实现 V0 后，阅读参考项目的 HTTP 客户端设计
4. 实现 V1 后，阅读 forgeant 的 Agent Loop
5. 实现 V2 后，阅读 forgeant 的 Structured Output
6. 实现 V3 后，阅读 forgeant 的整个代码库作为对比
7. 最后再研究 ionclaw（它太复杂，适合作为远期目标）
```

---

# 第四部分：何时阅读两个参考项目

## Forgeant（~1,150 行 C++）

**项目定位：** C++ Agent Framework（轻量库，不是应用）

**适合作为参考的阶段：**

### 阶段：V0 完成后
**可以阅读的内容：**
- `src/http/curl_client.cpp` — HTTP 客户端实现
- `src/json/json.cpp` — JSON 封装
- `src/types/` — Message、Conversation、Role 类型定义

**应该忽略的内容：**
- Agent Loop 相关代码（还没到 V1，读了也难理解）
- Provider 实现细节

**阅读目的：** 对比自己的 HTTP 和 JSON 封装，学习如何组织 C++ 项目的模块结构。

### 阶段：V1 完成后
**可以阅读的内容：**
- `include/forgeant/agent/agent.hpp` — Agent 类接口设计
- `include/forgeant/tool/tool.hpp` — Tool 定义方式
- `include/forgeant/tool/registry.hpp` — 工具注册机制
- `src/agent/agent.cpp` — Agent Loop 实现（158 行，非常精简！）

**重点对比：**
```
自己实现的 Agent Loop  vs  Forgeant 的 Agent Loop
- 循环结构有什么不同？
- Tool dispatching 的方式？
- 错误处理策略？
- 终止条件判断？
```

**应该忽略的内容：**
- Structured Output（V2 才看）
- 多 Provider 支持的具体实现

### 阶段：V2 完成后
**可以阅读的内容：**
- `include/forgeant/structured/structured.hpp` — 结构化输出系统
- `src/structured/structured.cpp` — 实现细节
- `include/forgeant/schema/param_schema.hpp` — Schema 生成
- `src/schema/schema.cpp` — Schema 实现

**重点对比：**
```
自己实现的结构化输出 vs Forgeant 的 structured<T>()
- Schema 生成方式？
- 解析和重试机制？
- 错误信息的呈现？
```

### 阶段：V3 完成后
**可以阅读的内容：**
- 整个 `forgeant` 目录的完整架构
- 测试代码（`tests/`）——学习如何测试 Agent
- 基准测试（`benchmarks/`）——了解性能考量

**阅读目的：** 全面对比自己的框架与一个成熟的 C++ Agent Framework，找出差异并学习。

### Forgeant 的优点和局限

**优点：**
- 代码量少（~1,150 行），容易完整阅读
- 清晰的模块划分
- 类型安全的工具定义（make_tool<Params>）
- 支持多 Provider（Anthropic/OpenAI/Ollama）
- 代码质量高（ASan、UBSan、Valgrind）

**局限（你的框架可以对标的改进点）：**
- 没有 Memory 系统（你的 V2 会超过它）
- 没有 Planner（你的 V3 会超过它）
- 没有 Reflection（你的 V3 会超过它）
- 没有 MCP 支持
- 没有 Multi-Agent

也就是说，**Forgeant 是一个优秀的 Agent 核心实现**，但它只做到你的 V1+V2 的一部分。

---

## IonClaw（~41,850 行 C++）

**项目定位：** 完整 AI Agent 编排平台（全功能应用）

**什么时候可以开始看？**

> **⚠️ 警告：V3 完成之前，不建议深入阅读 IonClaw。**
>
> 原因：IonClaw 是一个**生产级全功能平台**，包含了大量与 Agent 核心无关的内容（HTTP 服务器、Web 界面、WebSocket、图像生成、移动端构建等）。过早阅读会让你迷失在细节中。

### 建议的阅读阶段

### 阶段：V3 完成后

**可以阅读的核心模块（选择性阅读）：**
1. **Agent Loop** (`agent/AgentLoop.hpp` — 关注接口，不看完整实现)
2. **Tool 系统** (`tool/ToolRegistry.hpp`)
3. **Memory 系统** (`agent/MemoryStore.hpp`)
4. **Compaction** (`agent/Compaction.hpp`) — 上下文压缩策略（你的 V2 缺少这个）

**应该忽略的内容（至少 90% 的代码）：**
- HTTP Server 相关 (`server/`)
- WebSocket (`bus/`)
- 图像生成 (`image/`)
- 搜索 provider (`search/`)
- 移动端构建相关
- Cron 调度 (`cron/`)
- Signal 信令 (`signal/`)
- Flutter/Apple 相关

### 阶段：你的框架 V4+（MCP/Multi-Agent 阶段）

**可以阅读的高级模块：**
1. **MCP 实现** (`mcp/McpDispatcher.hpp`, `mcp/McpTypes.hpp`)
2. **Orchestrator** (`agent/Orchestrator.hpp`) — 理解 Multi-Agent 编排
3. **Classifier** (`agent/Classifier.hpp`) — 多 Agent 的消息路由
4. **Subagent Registry** (`agent/SubagentRegistry.hpp`)
5. **Task Board 系统** (`task/`)

### 从 IonClaw 可以学到什么

| 概念 | 在 IonClaw 中的位置 | 在你的框架中的对应 |
|------|--------------------|-------------------|
| **生产级 Agent Loop** | `agent/AgentLoop.hpp` | V1 的 Agent Loop（对比差距）|
| **Memory 系统** | `agent/MemoryStore.hpp` | V2 的 Memory（对比增强）|
| **上下文窗口管理** | `agent/Compaction.hpp` | V2 的上下文管理 |
| **Hook 系统** | `agent/HookRunner.hpp` | 你还没实现，可参考 |
| **MCP** | `mcp/` | V4 的目标 |
| **Orchestrator** | `agent/Orchestrator.hpp` | V4 的 Multi-Agent 目标 |
| **搜索系统** | `search/` | 参考设计模式 |
| **工具生态** | `tool/builtin/` | 参考工具种类 |
| **Skills 系统** | `agent/SkillsLoader.hpp` | 高级动态能力加载 |

---

## 两个项目的核心差异

| 维度 | Forgeant | IonClaw |
|------|---------|---------|
| 定位 | C++ Agent 库 | 完整 Agent 编排平台 |
| 代码量 | ~1,150 行 | ~41,850 行 |
| 学习价值 | ★★★★★（核心实现完整且简洁） | ★★★☆☆（太大太复杂） |
| 适合阅读阶段 | V0 之后持续参考 | V3 之后选择性阅读 |
| 包含 Memory | ❌ | ✅ |
| 包含 Planner | ❌ | ❌（在 Agent Loop 中隐式实现） |
| 包含 MCP | ❌ | ✅（Server + Client） |
| 包含 Multi-Agent | ❌ | ✅ |
| 包含 Web UI | ❌ | ✅ |
| 包含 Skills | ❌ | ✅ |

---

## 学习节奏建议

### 方案一：全职学习（每天 4-6 小时）

| 阶段 | 时间 | 目标 |
|------|------|------|
| V0 | 第1周 | 调通 API，理解交互流程 |
| V1 | 第2-3周 | 实现最小 Agent，理解核心概念 |
| V2 | 第4-5周 | 结构化输出 + 记忆系统 |
| V3 | 第6-8周 | Planner + Reflection |
| V4+ | 第9周起 | MCP / Multi-Agent |

### 方案二：业余学习（每天 1-2 小时）

| 阶段 | 时间 | 目标 |
|------|------|------|
| V0 | 第1-2周 | 调通 API，理解交互流程 |
| V1 | 第3-5周 | 实现最小 Agent |
| V2 | 第6-8周 | 结构化输出 + 记忆系统 |
| V3 | 第9-12周 | Planner + Reflection |
| V4+ | 第13周起 | MCP / Multi-Agent |

### 每个 Version 的投入构成

```
学习原理 ──── 30% 时间（阅读文档、理解概念）
设计架构 ──── 20% 时间（画图、写设计文档）
编码实现 ──── 30% 时间（写代码）
测试验证 ──── 20% 时间（调试、验证、写测试）
```

---

## 最终目标

完成 V3 后，你的框架将具备：

```
✅ 多 Provider 支持 (Anthropic/OpenAI/Ollama)
✅ 完整的 Agent Loop (ReAct)
✅ Tool 注册与调度系统
✅ 结构化输出 (类型安全)
✅ 持久化记忆系统
✅ 任务规划器 (Planner)
✅ 自我反思 (Reflection)
✅ 错误处理和重试
✅ 上下文窗口管理
```

这是**超过 Forgeant 的水平**，并**接近 IonClaw 核心能力的 60%**。

后续扩展方向：
- V4: MCP 支持（达到 IonClaw 的 MCP 能力）
- V5: Multi-Agent 编排（达到 IonClaw 的编排能力）
- V6: 生产化（日志、监控、性能优化）

---

*这份路线图是一个活文档，随着学习的深入，你可以根据自己的理解修改和调整各个阶段的内容。关键是从最小的可运行系统开始，逐步增加复杂度，始终保持"先理解再实现"的原则。*
