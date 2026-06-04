#include "http_client.hpp"
#include <curl/curl.h>
#include <stdexcept>

static size_t write_callback(void *data, size_t size, size_t nmemb, void *user_ptr)
{
    size_t total = size * nmemb;
    auto *response = static_cast<HttpClient::Response *>(user_ptr);
    response->body.append(static_cast<char *>(data), total);
    return total;
}

HttpClient::HttpClient()
{
    handle_ = curl_easy_init();
    if (!handle_)
    {
        throw std::runtime_error("curl_easy_init() failed");
    }

    auto *h = static_cast<CURL *>(handle_);
    curl_easy_setopt(h, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(h, CURLOPT_NOSIGNAL, 1L);
    curl_easy_setopt(h, CURLOPT_TIMEOUT, 120L);
}

HttpClient::~HttpClient()
{
    if (handle_)
        curl_easy_cleanup(static_cast<CURL *>(handle_));
}

HttpClient::Response HttpClient::post(const std::string &url, const std::string &body, const std::map<std::string, std::string> &headers)
{
    auto *h = static_cast<CURL *>(handle_);
    Response response;

    curl_easy_setopt(h, CURLOPT_URL, url.c_str());
    curl_easy_setopt(h, CURLOPT_POSTFIELDS, body.c_str());
    curl_easy_setopt(h, CURLOPT_POSTFIELDSIZE, (long)body.size());
    curl_easy_setopt(h, CURLOPT_WRITEDATA, &response);

    curl_slist *header_list = nullptr;
    for (const auto &[key, value] : headers)
    {
        std::string header = key + ": " + value;
        header_list = curl_slist_append(header_list, header.c_str());
    }
    curl_easy_setopt(h, CURLOPT_HTTPHEADER, header_list);

    CURLcode result = curl_easy_perform(h);

    if (result == CURLE_OK)
    {
        curl_easy_getinfo(h, CURLINFO_RESPONSE_CODE, &response.status_code);
    }
    else
    {
        response.body = std::string("curl error: ") + curl_easy_strerror(result);
    }

    curl_slist_free_all(header_list);
    return response;
}
