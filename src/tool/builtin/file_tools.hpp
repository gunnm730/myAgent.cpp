#pragma once

#include "tool/registry.hpp"

FORGEANT_PARAMS(ReadFileParams, (std::string, path))
FORGEANT_PARAMS(ListDirParams, (std::string, path))
FORGEANT_PARAMS(WriteFileParams, (std::string, path), (std::string, content))

void registerFileTools(ToolRegistry &reg);
