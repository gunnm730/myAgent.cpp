#include "http_client.hpp"
#include <curl/curl.h>
#include <stdexcept>

struct HttpClient::Impl
{
    CURL *handle = nullptr;
};

static size_t writeCallback(void *data, size_t size, size_t nmemb, void *user_ptr)
{
    size_t total = size * nmemb;
    auto *response = static_cast<HttpClient::Response *>(user_ptr);
    response->body.append(static_cast<char *>(data), total);
    return total;
}

HttpClient::HttpClient()
    : impl_(std::make_unique<Impl>())
{
    impl_->handle = curl_easy_init();
    if (!impl_->handle)
        throw std::runtime_error("curl_easy_init() failed");

    curl_easy_setopt(impl_->handle, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(impl_->handle, CURLOPT_NOSIGNAL, 1L);
    curl_easy_setopt(impl_->handle, CURLOPT_TIMEOUT, 120L);
}

HttpClient::~HttpClient()
{
    if (impl_->handle)
        curl_easy_cleanup(impl_->handle);
}

HttpClient::Response HttpClient::post(const std::string &url,
                                       const std::string &body,
                                       const std::map<std::string, std::string> &headers)
{
    Response response;

    curl_easy_setopt(impl_->handle, CURLOPT_URL, url.c_str());
    curl_easy_setopt(impl_->handle, CURLOPT_POSTFIELDS, body.c_str());
    curl_easy_setopt(impl_->handle, CURLOPT_POSTFIELDSIZE, (long)body.size());
    curl_easy_setopt(impl_->handle, CURLOPT_WRITEDATA, &response);

    struct curl_slist *header_list = nullptr;
    for (const auto &[key, value] : headers)
    {
        std::string header = key + ": " + value;
        header_list = curl_slist_append(header_list, header.c_str());
    }
    curl_easy_setopt(impl_->handle, CURLOPT_HTTPHEADER, header_list);

    CURLcode result = curl_easy_perform(impl_->handle);

    if (result == CURLE_OK)
        curl_easy_getinfo(impl_->handle, CURLINFO_RESPONSE_CODE, &response.status_code);
    else
        response.body = std::string("curl error: ") + curl_easy_strerror(result);

    curl_slist_free_all(header_list);
    return response;
}
