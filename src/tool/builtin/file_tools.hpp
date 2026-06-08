#pragma once

#include "tool/registry.hpp"
#include <filesystem>
#include <fstream>
#include <sstream>

// ── 参数定义 ──

FORGEANT_PARAMS(ReadFileParams, (std::string, path))

FORGEANT_PARAMS(ListDirParams, (std::string, path))

FORGEANT_PARAMS(WriteFileParams, (std::string, path), (std::string, content))

// ── 注册函数 ──

inline void registerFileTools(ToolRegistry &reg, const std::string &workspace)
{
    reg.add(Tool::makeTool<ReadFileParams>(
        "read_file",
        "读取文件内容。path 为文件路径。",
        [workspace](ReadFileParams p) -> std::string
        {
            std::filesystem::path file_path = workspace + "/" + p.path;
            std::ifstream in(file_path);
            if (!in)
                return "错误：无法读取文件 " + file_path.string();
            std::ostringstream oss;
            oss << in.rdbuf();
            return oss.str();
        }));

    reg.add(Tool::makeTool<ListDirParams>(
        "list_directory",
        "列出目录下的文件和子目录。path 为目录路径。",
        [workspace](ListDirParams p) -> std::string
        {
            std::filesystem::path dir_path = workspace + "/" + p.path;
            if (!std::filesystem::exists(dir_path))
                return "错误：目录不存在 " + dir_path.string();
            if (!std::filesystem::is_directory(dir_path))
                return "错误：不是目录 " + dir_path.string();

            std::ostringstream oss;
            for (const auto &entry : std::filesystem::directory_iterator(dir_path))
            {
                oss << (entry.is_directory() ? "[DIR]  " : "[FILE] ")
                    << entry.path().filename().string() << "\n";
            }
            return oss.str();
        }));

    reg.add(Tool::makeTool<WriteFileParams>(
        "write_file",
        "写入内容到文件。path 为文件路径，content 为要写入的内容。",
        [workspace](WriteFileParams p) -> std::string
        {
            std::filesystem::path file_path = workspace + "/" + p.path;
            // 确保父目录存在
            std::filesystem::create_directories(file_path.parent_path());
            std::ofstream out(file_path);
            if (!out)
                return "错误：无法写入文件 " + file_path.string();
            out << p.content;
            return "文件已写入：" + file_path.string();
        }));
}
