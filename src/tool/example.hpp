#include "registry.hpp"

// 用法: FORGEANT_PARAMS(结构体名, (类型, 字段名), ...)
FORGEANT_PARAMS(WeatherParams, (std::string, city), (int, days))

int example()
{
    ToolRegistry reg;
    reg.add(Tool::makeTool<WeatherParams>(
        "get_weather", "获取指定天气",
        [](WeatherParams p) { return p.city + ": 晴朗, 25度"; }));
    return 0;
}
