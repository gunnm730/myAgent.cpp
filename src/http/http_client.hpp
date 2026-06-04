#pragma once

#include <string>
#include <map>

class HttpClient
{
public:
    struct Response
    {
        long status_code = 0;
        std::string body;
    };

    HttpClient();
    ~HttpClient();

    // 禁止拷贝
    HttpClient(const HttpClient &) = delete;
    HttpClient &operator=(const HttpClient &) = delete;

    Response post(
        const std::string &url,
        const std::string &body,
        const std::map<std::string, std::string> &headers);

private:
    void *handle_;
};
