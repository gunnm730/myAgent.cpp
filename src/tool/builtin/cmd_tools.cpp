#include "cmd_tools.hpp"
#include <array>
#include <cstdio>

void registerCmdTool(ToolRegistry &reg, const std::string &workspace)
{
    reg.add(Tool::makeTool<CmdParams>(
        "cmd",
        "在 workspace 下执行终端命令。command 为要执行的命令。",
        [workspace](CmdParams p) -> std::string
        {
            // ── 1. 命令黑名单 ──
            static const std::array<const char *, 12> blocked = {
                "rm -rf /", "rm -rf ~", "rm -rf .",
                "sudo", "mkfs",
                "dd if=", "shutdown",
                "reboot", "init 0",
                "> /dev/", "> /etc/",
                ":(){ :|:& };:" // fork bomb
            };

            for (const auto &b : blocked)
            {
                if (p.command.find(b) != std::string::npos)
                    return "错误: 命令包含被禁止的操作: " + std::string(b);
            }

            // ── 2. 沙箱：始终在 workspace 下执行 ──
            std::string safe_cmd = "cd " + workspace + " && " + p.command;

            // ── 3. 执行 ──
            std::string result;
            FILE *pipe = popen(safe_cmd.c_str(), "r");
            if (!pipe)
                return "错误: 无法执行命令";

            char buffer[256];
            while (fgets(buffer, sizeof(buffer), pipe) != nullptr)
                result += buffer;

            int status = pclose(pipe);

            if (!result.empty() && result.back() == '\n')
                result.pop_back();

            return result + "\n退出状态: " + std::to_string(status);
        }));
}
