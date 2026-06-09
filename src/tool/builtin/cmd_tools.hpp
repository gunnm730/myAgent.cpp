#pragma once

#include "tool/param_schema.hpp"
#include "tool/registry.hpp"

FORGEANT_PARAMS(CmdParams, (std::string, command), (std::string, mode))

void registerCmdTool(ToolRegistry &reg);
