#include "cmd_tools.hpp"
#include <array>
#include <cstdio>

void registerCmdTool(ToolRegistry &reg)
{
    reg.add(Tool::makeTool<CmdParams>(
        "cmd",
        "执行终端命令。command 为命令，mode 为 r(只读) 或 w(读写)。",
        [](CmdParams p) -> std::string
        {
            static const std::array<const char *, 12> blocked = {
                "rm -rf /", "rm -rf ~", "rm -rf .",
                "sudo", "mkfs",
                "dd if=", "shutdown",
                "reboot", "init 0",
                "> /dev/", "> /etc/",
                ":(){ :|:& };:"
            };

            for (const auto &b : blocked)
            {
                if (p.command.find(b) != std::string::npos)
                    return "错误: 命令包含被禁止的操作: " + std::string(b);
            }

            std::string result;
            FILE *pipe = popen(p.command.c_str(), "r");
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
