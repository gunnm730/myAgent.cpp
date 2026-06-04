# curl 使用指南（V0 阶段）

> 面向目标：使用 libcurl 发送 HTTP POST 请求到 LLM API
> 仓库位置：`~/opt/curl`
> 适用版本：curl 8.x

---

## 1. 你需要了解的 curl 概念

curl 是一个 C 库（libcurl），提供了"HTTP 请求的一切"。

对 V0 来说，你只需要接触它的 **easy interface**（简单接口）—— 这是 curl 最基本、最常用的 API，名字都以 `curl_easy_` 开头。

整个请求过程可以概括为三步：

```
1. 创建一个 handle（句柄）
2. 用 setopt 设置各种选项（URL、请求头、请求体）
3. 用 perform 执行请求
```

---

## 2. 核心 API 速查

### 2.1 生命周期管理

```c
#include <curl/curl.h>

// 【全局初始化】—— 整个程序调用一次即可
CURLcode curl_global_init(long flags);  // flags: CURL_GLOBAL_ALL / CURL_GLOBAL_SSL
void curl_global_cleanup(void);

// 【创建/销毁句柄】—— 每个请求一个句柄
CURL *curl_easy_init(void);
void curl_easy_cleanup(CURL *handle);
```

### 2.2 设置选项

```c
CURLcode curl_easy_setopt(CURL *handle, CURLoption option, ...);
```

这是 curl 的**万能设置函数**，通过不同的 `option` 参数控制请求的行为。

| 你要做的事 | 用的 option | 值类型 |
|-----------|------------|-------|
| 设置请求 URL | `CURLOPT_URL` | `const char *` |
| 设置请求方法为 POST | `CURLOPT_POST` | `long` (1) |
| 设置 POST 请求体 | `CURLOPT_POSTFIELDS` | `const char *` |
| 设置 POST 请求体大小 | `CURLOPT_POSTFIELDSIZE` | `long` |
| 添加自定义请求头 | `CURLOPT_HTTPHEADER` | `struct curl_slist *` |
| 设置响应写入回调 | `CURLOPT_WRITEFUNCTION` | 函数指针 |
| 设置响应写入目标 | `CURLOPT_WRITEDATA` | `void *` |
| 设置 SSL 验证 | `CURLOPT_SSL_VERIFYPEER` | `long` (0/1) |
| 禁用信号处理 | `CURLOPT_NOSIGNAL` | `long` (1) |
| 设置超时 | `CURLOPT_TIMEOUT` | `long` (秒) |
| 设置 verbose 调试 | `CURLOPT_VERBOSE` | `long` (1) |

### 2.3 执行请求

```c
CURLcode curl_easy_perform(CURL *handle);
// 返回 CURLE_OK 表示成功
// 返回其他值表示失败，用 curl_easy_strerror() 获取错误信息

const char *curl_easy_strerror(CURLcode code);
```

### 2.4 自定义请求头

```c
// 构建 header 列表
struct curl_slist *curl_slist_append(struct curl_slist *list, const char *string);

// 释放 header 列表
void curl_slist_free_all(struct curl_slist *list);
```

---

## 3. 完整示例：调用 OpenAI API

下面是一个最精简的例子，展示如何用 libcurl 发送一次 LLM API 请求。

注意：**把 `"YOUR_API_KEY"` 和 `"YOUR_MODEL"` 替换成实际值**。

```cpp
#include <curl/curl.h>
#include <string>
#include <iostream>

// ============================================================
// 回调函数：libcurl 每收到一块数据就会调用它
// ============================================================
static size_t WriteCallback(void *contents,
                            size_t size,
                            size_t nmemb,
                            void *userp) {
    size_t total_size = size * nmemb;
    auto *response = static_cast<std::string *>(userp);
    response->append(static_cast<char *>(contents), total_size);
    return total_size;
}

int main() {
    // 1. 全局初始化（程序启动时调用一次）
    curl_global_init(CURL_GLOBAL_ALL);

    // 2. 创建句柄
    CURL *curl = curl_easy_init();
    if (!curl) {
        std::cerr << "curl_easy_init() failed" << std::endl;
        return 1;
    }

    // 3. 准备请求体（JSON 格式）
    std::string post_data = R"({
        "model": "gpt-4o",
        "messages": [
            {"role": "user", "content": "你好，介绍一下你自己。"}
        ]
    })";

    // 4. 准备响应接收容器
    std::string response;

    // 5. 设置所有选项
    curl_easy_setopt(curl, CURLOPT_URL, "https://api.openai.com/v1/chat/completions");
    curl_easy_setopt(curl, CURLOPT_POST, 1L);                       // POST 方法
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, post_data.c_str());  // 请求体
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, (long)post_data.size());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);   // 响应回调
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);           // 回调参数

    // 6. 设置请求头
    struct curl_slist *headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    headers = curl_slist_append(headers, "Authorization: Bearer YOUR_API_KEY");
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    // 7. 执行请求
    CURLcode result = curl_easy_perform(curl);

    // 8. 检查结果
    if (result != CURLE_OK) {
        std::cerr << "curl_easy_perform() failed: "
                  << curl_easy_strerror(result) << std::endl;
    } else {
        std::cout << "Response:\n" << response << std::endl;
    }

    // 9. 清理
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    curl_global_cleanup();

    return 0;
}
```

---

## 4. C++ 封装建议

在你的 V0 项目中，建议把 curl 封装成一个小型 C++ 类，而不是到处写 C 风格代码。

### 4.1 最小封装：HttpClient

```cpp
// http_client.hpp
#pragma once

#include <curl/curl.h>
#include <string>
#include <map>

class HttpClient {
public:
    struct Response {
        long status_code = 0;
        std::string body;
    };

    HttpClient();
    ~HttpClient();

    // 禁止拷贝
    HttpClient(const HttpClient &) = delete;
    HttpClient &operator=(const HttpClient &) = delete;

    // 发送 POST 请求
    Response post(const std::string &url,
                  const std::string &body,
                  const std::map<std::string, std::string> &headers);

private:
    static size_t writeCallback(void *contents, size_t size, size_t nmemb, void *userp);

    CURL *handle_;
};
```

### 4.2 实现要点

```cpp
// http_client.cpp
#include "http_client.hpp"
#include <stdexcept>

HttpClient::HttpClient() {
    handle_ = curl_easy_init();
    if (!handle_) {
        throw std::runtime_error("curl_easy_init() failed");
    }

    // 公共设置
    curl_easy_setopt(handle_, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(handle_, CURLOPT_NOSIGNAL, 1L);  // 多线程安全
    curl_easy_setopt(handle_, CURLOPT_TIMEOUT, 120L);
    curl_easy_setopt(handle_, CURLOPT_SSL_VERIFYPEER, 1L);
}

HttpClient::~HttpClient() {
    if (handle_) {
        curl_easy_cleanup(handle_);
    }
}

HttpClient::Response HttpClient::post(
    const std::string &url,
    const std::string &body,
    const std::map<std::string, std::string> &headers) {

    Response response;

    // 设置 URL
    curl_easy_setopt(handle_, CURLOPT_URL, url.c_str());

    // 设置 POST 选项
    curl_easy_setopt(handle_, CURLOPT_POST, 1L);
    curl_easy_setopt(handle_, CURLOPT_POSTFIELDS, body.c_str());
    curl_easy_setopt(handle_, CURLOPT_POSTFIELDSIZE, (long)body.size());

    // 设置响应接收
    curl_easy_setopt(handle_, CURLOPT_WRITEDATA, &response.body);

    // 构建请求头
    struct curl_slist *header_list = nullptr;
    for (const auto &[key, value] : headers) {
        std::string header = key + ": " + value;
        header_list = curl_slist_append(header_list, header.c_str());
    }
    curl_easy_setopt(handle_, CURLOPT_HTTPHEADER, header_list);

    // 执行
    CURLcode result = curl_easy_perform(handle_);

    if (result == CURLE_OK) {
        curl_easy_getinfo(handle_, CURLINFO_RESPONSE_CODE, &response.status_code);
    } else {
        response.body = std::string("curl error: ") + curl_easy_strerror(result);
    }

    // 清理请求头
    curl_slist_free_all(header_list);

    return response;
}

size_t HttpClient::writeCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t total = size * nmemb;
    auto *str = static_cast<std::string *>(userp);
    str->append(static_cast<char *>(contents), total);
    return total;
}
```

---

## 5. 编译链接

### 5.1 安装依赖（Ubuntu/Debian）

```bash
sudo apt install libcurl4-openssl-dev libssl-dev
```

安装后：
- 头文件：`/usr/include/x86_64-linux-gnu/curl/curl.h`
- `pkg-config --cflags --libs libcurl` → `-lcurl`

### 5.2 在你的 CMake 项目中使用

```cmake
# CMakeLists.txt
cmake_minimum_required(VERSION 3.16)
project(myAgent VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 使用系统 libcurl
find_package(CURL REQUIRED)

add_executable(myAgent
    src/main.cpp
    src/http/http_client.cpp
)

target_link_libraries(myAgent PRIVATE CURL::libcurl)
```

### 5.3 不使用 CMake 的直接编译

```bash
g++ -std=c++23 \
    src/main.cpp src/http/http_client.cpp \
    -lcurl \
    -o myAgent
```

---

## 6. curl API 速查表（详细版）

### 常用 OPTION 完整列表

```c
// ======== 基本设置 ========
CURLOPT_URL                    // const char*   : 请求 URL
CURLOPT_POST                   // long          : 设为 1 表示 POST
CURLOPT_POSTFIELDS             // const char*   : POST 请求体（指针）
CURLOPT_POSTFIELDSIZE          // long          : 请求体字节数

// ======== 自定义请求方法 ========
CURLOPT_CUSTOMREQUEST          // const char*   : 自定义方法如 "GET"/"DELETE"/"PUT"

// ======== 请求头 ========
CURLOPT_HTTPHEADER             // curl_slist*   : 自定义请求头链表
CURLOPT_USERAGENT              // const char*   : User-Agent 头

// ======== 响应处理 ========
CURLOPT_WRITEFUNCTION          // 函数指针       : 数据接收回调
CURLOPT_WRITEDATA              // void*         : 传给回调的用户数据
CURLOPT_HEADERFUNCTION         // 函数指针       : 响应头接收回调
CURLOPT_HEADERDATA             // void*         : 传给响应头回调的用户数据

// ======== 连接设置 ========
CURLOPT_TIMEOUT                // long          : 总超时（秒）
CURLOPT_CONNECTTIMEOUT         // long          : 连接超时（秒）
CURLOPT_NOSIGNAL               // long          : 多线程时设为 1
CURLOPT_TCP_KEEPALIVE          // long          : TCP keepalive
CURLOPT_TCP_KEEPIDLE           // long          : keepalive 空闲时间

// ======== SSL ========
CURLOPT_SSL_VERIFYPEER         // long          : 验证对端证书（默认 1）
CURLOPT_SSL_VERIFYHOST         // long          : 验证主机名（默认 2）

// ======== 调试 ========
CURLOPT_VERBOSE                // long          : 输出调试信息
CURLOPT_DEBUGFUNCTION          // 函数指针       : 调试回调

// ======== 读取信息（请求后） ========
// 用 curl_easy_getinfo() 获取：
CURLINFO_RESPONSE_CODE         // long*          : HTTP 状态码
CURLINFO_TOTAL_TIME            // double*        : 总耗时
CURLINFO_SIZE_DOWNLOAD         // double*        : 下载字节数
CURLINFO_CONTENT_TYPE          // char**         : Content-Type
```

### 错误码

| 错误码 | 含义 |
|--------|------|
| `CURLE_OK` | 成功 |
| `CURLE_URL_MALFORMAT` | URL 格式错误 |
| `CURLE_COULDNT_RESOLVE_HOST` | DNS 解析失败 |
| `CURLE_COULDNT_CONNECT` | 连接失败 |
| `CURLE_OPERATION_TIMEDOUT` | 操作超时 |
| `CURLE_SSL_CONNECT_ERROR` | SSL 握手失败 |
| `CURLE_HTTP_RETURNED_ERROR` | HTTP 返回错误（需配合 CURLOPT_FAILONERROR） |
| `CURLE_WRITE_ERROR` | 写入回调返回了错误 |
| `CURLE_READ_ERROR` | 读取错误 |

---

## 7. 与 forgeant 的实现对比

在你完成 V0 后，可以参考 forgeant 的 curl 封装：

```
forgeant 相关文件：
  include/forgeant/http/client.hpp      ← 抽象接口
  include/forgeant/http/curl_client.hpp ← curl 具体实现
  src/http/curl_client.cpp              ← 实现代码
```

**forgeant 额外做了这些事（V0 不需要，但可以了解）：**
- 抽象出 `HttpClient` 接口，curl 只是其中一个实现
- 支持请求重试
- 支持连接复用（keep-alive）
- 更详细的错误信息传递

---

## 8. 小结：V0 阶段你只需要 7 个函数

```c
// 生命周期
curl_global_init()      // 程序启动时一次
curl_easy_init()        // 创建请求句柄
curl_easy_perform()     // 执行请求
curl_easy_cleanup()     // 销毁句柄
curl_global_cleanup()   // 程序退出时一次

// 设置选项
curl_easy_setopt()      // 设置所有选项

// 错误信息
curl_easy_strerror()    // 错误码转字符串

// 请求头（额外）
curl_slist_append()     // 构建请求头
curl_slist_free_all()   // 释放请求头
```

这就是 V0 HTTP 客户端的全部知识。把这些封装好，你就可以对 LLM API 发 POST 请求、收到 JSON 响应，然后进入下一步：解析响应、构造消息、实现 Agent Loop。
