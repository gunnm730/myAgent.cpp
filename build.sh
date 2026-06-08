#!/bin/bash
set -ex

cd "$(dirname "$0")"

g++ -std=c++23 \
    -I$HOME/opt/json/include \
    -I$HOME/opt/cppjieba/include \
    -I$HOME/opt/cppjieba/deps/limonp/include \
    -Isrc \
    src/main.cpp \
    src/http/http_client.cpp \
    src/llm/llm_provider.cpp \
    src/memory/memory.cpp \
    -lcurl \
    -o myAgent

echo "编译完成: ./myAgent"
