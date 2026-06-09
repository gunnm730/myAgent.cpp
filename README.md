# myAgent

从零构建的 C++ Agent 框架，逐步理解 AI Agent 的核心运作机制。

## 架构

```
main.cpp
  └── Agent::process()        ← 统一入口，LLM 自动分类意图
        ├── run()             ← 工具调用 ReAct 循环
        ├── plan()            ← 任务分解 + 顺序执行
        └── replan()          ← 动态评估 + 调整方向

src/
├── agent/                    ← Agent Loop + Planner + Reflection
├── llm/                      ← HTTP 桥接 (DeepSeek API)
├── http/                     ← libcurl 封装
├── tool/
│   ├── builtin/              ← 内置工具 (cmd, file)
│   ├── param_schema.hpp      ← FORGEANT_PARAMS 宏 + JSON Schema
│   ├── tool.hpp              ← Tool 结构体 + make_tool 工厂
│   └── registry.hpp/cpp      ← 工具注册/查找
├── memory/                   ← 文件系统记忆 + cppjieba 检索
└── types/                    ← Message / Conversation / ContentBlock
```

## 依赖

| 库 | 用途 | 安装 |
|---|---|---|
| libcurl | HTTP 请求 | `sudo apt install libcurl4-openssl-dev` |
| nlohmann/json | JSON 解析 | 放到 `~/opt/json/include/` |
| cppjieba | 中文分词 | 头文件放 `~/opt/cppjieba/` |

运行时数据：
- `~/.myagent/dict/` — 分词词库（从 cppjieba 的 dict/ 拷贝 5 个 .utf8 文件）
- `~/.myagent/memory/` — 记忆数据（自动创建）

## 编译

```bash
./build.sh          # g++ -std=c++23 一键编译
./myAgent           # 运行
```

或软链接到 PATH：

```bash
ln -s $(pwd)/myAgent ~/.local/bin/myAgent
myAgent             # 任意目录运行
```

## 使用

```bash
export DEEPSEEK_API_KEY=sk-你的key
./myAgent
```

交互方式：输入文本，空行提交，`exit` 退出。

```
> 北京天气怎么样？

> 分析 workspace 的代码结构并生成报告
```

Agent 会自动判断意图并选择合适的执行模式。终端彩色输出：灰色=思考，黄色=工具调用，青色=工具结果。

## 版本

- V0：LLM 调用 + 多轮对话
- V1：Agent Loop + Tool Calling + ReAct
- V2：结构化输出 + 记忆系统 + 内置工具
- V3：Planner + Reflection + 架构优化 + 可视化
