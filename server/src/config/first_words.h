#pragma once
#include <map>
#include <string>

namespace first_words
{
struct Entry
{
    const char *code;
    const char *custom;
    const char *abc;
};

// ABC 单键常用字表另加 yi；空项沿用词库排序。
inline constexpr Entry entries[] = {
    {"a", "啊", "啊"}, {"b", "不", "不"}, {"c", "才", "才"},  {"d", "的", "的"}, {"e", "饿", "饿"}, {"f", "发", "发"},
    {"g", "个", "个"}, {"h", "好", "和"}, {"i", "", "一"},    {"j", "就", "就"}, {"k", "可", "可"}, {"l", "了", "了"},
    {"m", "吗", "没"}, {"n", "你", "年"}, {"o", "", "哦"},    {"p", "跑", "批"}, {"q", "去", "去"}, {"r", "人", "日"},
    {"s", "是", "是"}, {"t", "他", "他"}, {"u", "", ""},      {"v", "", ""},     {"w", "我", "我"}, {"x", "想", "小"},
    {"y", "有", "有"}, {"z", "在", "在"}, {"yi", "一", "一"}, {"zh", "", "这"},  {"sh", "", "上"},  {"ch", "", "出"},
};

inline bool ValidMode(const std::string &mode)
{
    return mode == "custom" || mode == "abc" || mode == "off";
}

struct Preferences
{
    std::string mode = "abc";
    std::map<std::string, std::string> words;

    Preferences()
    {
        for (const auto &entry : entries)
        {
            words.emplace(std::string("custom_") + entry.code, entry.custom);
            words.emplace(std::string("abc_") + entry.code, entry.abc);
        }
    }

    std::string Lookup(const std::string &input) const
    {
        if (mode == "off" || input.empty() || input.size() > 2)
            return {};
        const auto it = words.find(mode + "_" + input);
        return it == words.end() ? std::string{} : it->second;
    }
};
} // namespace first_words
