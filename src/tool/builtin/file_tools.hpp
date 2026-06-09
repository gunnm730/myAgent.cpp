#pragma once

#include "tool/registry.hpp"

// ── 参数定义 ──

FORGEANT_PARAMS(ReadFileParams, (std::string, path))
FORGEANT_PARAMS(ListDirParams, (std::string, path))
FORGEANT_PARAMS(WriteFileParams, (std::string, path), (std::string, content))

// ── 注册函数 ──

void registerFileTools(ToolRegistry &reg, const std::string &workspace);
