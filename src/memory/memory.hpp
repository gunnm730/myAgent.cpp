#pragma once

#include <memory>
#include <string>
#include <vector>

namespace cppjieba {
class Jieba;
}

class MemoryStore
{
public:
    MemoryStore(const std::string &workspace,
                const std::string &dict_dir = "dict");
    ~MemoryStore();

    void save(const std::string &query, const std::string &answer);

    std::string recall(const std::string &query, int top_n = 3);

private:
    std::string dir_;
    std::unique_ptr<cppjieba::Jieba> jieba_;

    std::vector<std::string> extractKeywords(const std::string &text);

    struct ScoredMemory
    {
        std::string query;
        std::string answer;
        std::string date;
        double score;
        bool operator<(const ScoredMemory &o) const { return score > o.score; }
    };
};
