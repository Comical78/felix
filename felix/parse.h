#pragma once
#include <string>
[[nodiscard]] inline bool extract_field(const std::string& line, const char* key, std::string& out) {
    std::string needle = std::string("\"") + key + "\"";
    size_t p = line.find(needle);
    if (p == std::string::npos) return false;
    p += needle.size();
    while (p < line.size() && (' ' == line[p] || '\t' == line[p] || ':' == line[p])) ++p;
    if (p >= line.size() || '"' != line[p]) return false;
    ++p;
    out.clear();
    while (p < line.size()) {
        char c = line[p++];
        if (c == '"') return true;
        if (c == '\\' && p < line.size()) {
            char e = line[p++];
            switch (e) {
                case 'n': out.push_back('\n'); break;
                case 't': out.push_back('\t'); break;
                case 'r': out.push_back('\r'); break;
                case '"': out.push_back('"'); break;
                case '\\': out.push_back('\\'); break;
                case '/': out.push_back('/'); break;
                default: out.push_back(e); break;
            }
        } else out.push_back(c);
    }
    return false;
}