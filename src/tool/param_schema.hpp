#pragma once

#include <nlohmann/json.hpp>
#include <vector>

/// ── 基础类型 → JSON Schema ──

template <typename T>
struct ParamSchema
{
    static_assert(sizeof(T) == 0,
                  "请用 FORGEANT_PARAMS 宏定义，或手动特化 ParamSchema<>");
};

template <>
struct ParamSchema<std::string>
{
    static nlohmann::json schema() { return {{"type", "string"}}; }
};

template <>
struct ParamSchema<int>
{
    static nlohmann::json schema() { return {{"type", "integer"}}; }
};

template <>
struct ParamSchema<double>
{
    static nlohmann::json schema() { return {{"type", "number"}}; }
};

template <>
struct ParamSchema<bool>
{
    static nlohmann::json schema() { return {{"type", "boolean"}}; }
};

template <class T>
struct ParamSchema<std::vector<T>>
{
    static nlohmann::json schema()
    {
        return {
            {"type", "array"},
            {"items", ParamSchema<T>::schema()}};
    }
};

/// ── 变参宏迭代：支持任意数量的 (Type, Name) 对 ──

// 宏参数计数: (T1,N1),(T2,N2),... → 返回括号对数
#define FORGEANT_NARG(...) \
    FORGEANT_NARG_(__VA_ARGS__, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0)
#define FORGEANT_NARG_(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, N, ...) N

// 串联宏
#define FORGEANT_CAT_(a, b) a##b
#define FORGEANT_CAT(a, b) FORGEANT_CAT_(a, b)

// FOR_EACH 递归: FE_n 调用 WHAT(X) 处理每个 (Type,Name) 对
// 用 WHAT(X) 而非 WHAT X — 前者无空格，宏能正确展开
#define FORGEANT_FE_0(WHAT)
#define FORGEANT_FE_1(WHAT, X) WHAT(X)
#define FORGEANT_FE_2(WHAT, X, ...) WHAT(X) FORGEANT_FE_1(WHAT, __VA_ARGS__)
#define FORGEANT_FE_3(WHAT, X, ...) WHAT(X) FORGEANT_FE_2(WHAT, __VA_ARGS__)
#define FORGEANT_FE_4(WHAT, X, ...) WHAT(X) FORGEANT_FE_3(WHAT, __VA_ARGS__)
#define FORGEANT_FE_5(WHAT, X, ...) WHAT(X) FORGEANT_FE_4(WHAT, __VA_ARGS__)
#define FORGEANT_FE_6(WHAT, X, ...) WHAT(X) FORGEANT_FE_5(WHAT, __VA_ARGS__)
#define FORGEANT_FE_7(WHAT, X, ...) WHAT(X) FORGEANT_FE_6(WHAT, __VA_ARGS__)
#define FORGEANT_FE_8(WHAT, X, ...) WHAT(X) FORGEANT_FE_7(WHAT, __VA_ARGS__)
#define FORGEANT_FE_9(WHAT, X, ...) WHAT(X) FORGEANT_FE_8(WHAT, __VA_ARGS__)
#define FORGEANT_FE_10(WHAT, X, ...) WHAT(X) FORGEANT_FE_9(WHAT, __VA_ARGS__)

#define FORGEANT_FOR_EACH_PAIR(N, WHAT, ...) \
    FORGEANT_CAT(FORGEANT_FE_, N)(WHAT, __VA_ARGS__)

// 解包 (Type,Name) → 调用实际宏
// 等价于: FORGEANT_PAIR(Type,Name) 被展开两次
//   FE_n 第一次调用 → FORGEANT_UNPACK_X((Type,Name))
//   → FORGEANT_UNPACK_X_IMPL Type,Name → X_IMPL(Type, Name)
#define FORGEANT_UNPACK_DECL(Pair) \
    FORGEANT_UNPACK_DECL_IMPL Pair
#define FORGEANT_UNPACK_DECL_IMPL(Type, Name) Type Name;

#define FORGEANT_UNPACK_FROM(Pair) \
    FORGEANT_UNPACK_FROM_IMPL Pair
#define FORGEANT_UNPACK_FROM_IMPL(Type, Name) \
    j.at(#Name).get_to(p.Name);

#define FORGEANT_UNPACK_SCHEMA(Pair) \
    FORGEANT_UNPACK_SCHEMA_IMPL Pair
#define FORGEANT_UNPACK_SCHEMA_IMPL(Type, Name) \
    {#Name, ParamSchema<Type>::schema()},

/// ── 主宏：一行生成 struct + from_json + ParamSchema ──
/// 用法: FORGEANT_PARAMS(WeatherParams, (std::string, city), (int, days))
/// 每个字段写成 (类型, 字段名) 形式
#define FORGEANT_PARAMS(Struct, ...)                                 \
    struct Struct                                                    \
    {                                                                \
        FORGEANT_FOR_EACH_PAIR(                                      \
            FORGEANT_NARG(__VA_ARGS__),                              \
            FORGEANT_UNPACK_DECL,                                    \
            __VA_ARGS__)                                             \
    };                                                               \
    inline void from_json(const nlohmann::json &j, Struct &p)        \
    {                                                                \
        FORGEANT_FOR_EACH_PAIR(                                      \
            FORGEANT_NARG(__VA_ARGS__),                              \
            FORGEANT_UNPACK_FROM,                                    \
            __VA_ARGS__)                                             \
    }                                                                \
    template <>                                                      \
    struct ParamSchema<Struct>                                       \
    {                                                                \
        static nlohmann::json schema()                               \
        {                                                            \
            return {{"type", "object"},                              \
                    {"properties",                                   \
                     {FORGEANT_FOR_EACH_PAIR(FORGEANT_NARG(          \
                                                 __VA_ARGS__),       \
                                             FORGEANT_UNPACK_SCHEMA, \
                                             __VA_ARGS__)}}};        \
        }                                                            \
    };
