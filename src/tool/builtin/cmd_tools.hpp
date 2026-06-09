#pragma once

#include "tool/param_schema.hpp"
#include "tool/registry.hpp"

FORGEANT_PARAMS(CmdParams, (std::string, command))

void registerCmdTool(ToolRegistry &reg, const std::string &workspace);
