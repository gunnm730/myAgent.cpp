#!/bin/bash
set -ex

cd "$(dirname "$0")"

g++ -std=c++23 \
    -I$HOME/opt/json/include \
    -I$HOME/opt/cppjieba/include \
    -I$HOME/opt/cppjieba/deps/limonp/include \
    -Isrc \
    src/main.cpp \
    src/agent/agent.cpp \
    src/http/http_client.cpp \
    src/llm/llm_provider.cpp \
    src/memory/memory.cpp \
    src/tool/registry.cpp \
    src/tool/builtin/file_tools.cpp \
    src/tool/builtin/cmd_tools.cpp \
    src/types/conversation.cpp \
    src/types/message.cpp \
    -lcurl \
    -o myAgent

echo "编译完成: ./myAgent"
