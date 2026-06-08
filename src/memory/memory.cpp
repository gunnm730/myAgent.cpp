#include "memory.hpp"

#include <algorithm>
#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>

#include <cppjieba/Jieba.hpp>

namespace fs = std::filesystem;

MemoryStore::MemoryStore(const std::string &workspace, const std::string &dict_dir)
    : dir_(workspace)
{
    std::string d = dict_dir;
    if (d.empty()) d = ".";

    jieba_ = std::make_unique<cppjieba::Jieba>(
        d + "/jieba.dict.utf8",
        d + "/hmm_model.utf8",
        d + "/user.dict.utf8",
        d + "/idf.utf8",
        d + "/stop_words.utf8");
}

MemoryStore::~MemoryStore() = default;

// ── 关键词提取：委托给 cppjieba ──

std::vector<std::string> MemoryStore::extractKeywords(const std::string &text)
{
    std::vector<std::string> keywords;
    jieba_->extractor.Extract(text, keywords, 20); // top 20 by TF-IDF
    return keywords;
}

// ── 存储 ──

void MemoryStore::save(const std::string &query, const std::string &answer)
{
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::ostringstream timestamp;
    timestamp << std::put_time(std::localtime(&time), "%Y-%m-%d_%H%M%S");

    std::string safe_query = query.substr(0, 30);
    for (auto &c : safe_query)
        if (c == '/' || c == '\\' || c == ':' || c == '?' ||
            c == '*' || c == '"' || c == '<' || c == '>' || c == '|')
            c = '_';

    fs::path filepath = fs::path(dir_) / (timestamp.str() + "_" + safe_query + ".md");
    fs::create_directories(dir_);

    std::ofstream out(filepath);
    if (!out) return;
    out << "---\n"
        << "query: " << query << "\n"
        << "date: " << timestamp.str() << "\n"
        << "---\n\n"
        << answer << "\n";
}

// ── 检索 ──

std::string MemoryStore::recall(const std::string &query, int top_n)
{
    auto keywords = extractKeywords(query);
    if (keywords.empty()) return "";

    if (!fs::exists(dir_)) return "";

    std::vector<ScoredMemory> results;

    for (const auto &entry : fs::directory_iterator(dir_))
    {
        if (entry.path().extension() != ".md") continue;

        std::ifstream in(entry.path());
        if (!in) continue;
        std::string content((std::istreambuf_iterator<char>(in)),
                             std::istreambuf_iterator<char>());

        // 读 frontmatter
        std::string mem_query, mem_date;
        auto fm_start = content.find("---\n");
        if (fm_start == std::string::npos) continue;
        auto fm_end = content.find("---\n", fm_start + 4);
        if (fm_end == std::string::npos) continue;

        std::string fm = content.substr(fm_start + 4, fm_end - fm_start - 4);
        std::string answer = content.substr(fm_end + 4);

        auto pos_q = fm.find("query: ");
        if (pos_q != std::string::npos)
        {
            auto end_q = fm.find("\n", pos_q);
            mem_query = fm.substr(pos_q + 7, end_q - pos_q - 7);
        }
        auto pos_d = fm.find("date: ");
        if (pos_d != std::string::npos)
        {
            auto end_d = fm.find("\n", pos_d);
            mem_date = fm.substr(pos_d + 6, end_d - pos_d - 6);
        }

        // 算命中数
        int hits = 0;
        for (const auto &kw : keywords)
            if (content.find(kw) != std::string::npos)
                hits++;
        if (hits == 0) continue;

        // 时间衰减
        double days = 0.0;
        if (!mem_date.empty())
        {
            std::tm tm = {};
            std::istringstream ss(mem_date.substr(0, 10));
            ss >> std::get_time(&tm, "%Y-%m-%d");
            if (!ss.fail())
            {
                auto mem_time = std::chrono::system_clock::from_time_t(std::mktime(&tm));
                auto now = std::chrono::system_clock::now();
                days = std::chrono::duration<double>(now - mem_time).count() / 86400.0;
            }
        }
        double time_decay = 1.0 / (1.0 + days * 0.1);
        double score = hits * time_decay;

        results.push_back({mem_query, answer, mem_date, score});
    }

    std::sort(results.begin(), results.end());

    std::ostringstream out;
    int count = 0;
    for (const auto &r : results)
    {
        if (count >= top_n) break;
        out << "[" << r.date.substr(0, 10) << "] "
            << "用户问: " << r.query << "\n"
            << "回答: " << r.answer << "\n"
            << "──\n";
        count++;
    }

    return out.str();
}
