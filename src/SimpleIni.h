// Stand-in for the SimpleIni library (not available for OS/2): only the calls Ri-li makes.
#ifndef LIRI_SIMPLEINI_STANDIN_H
#define LIRI_SIMPLEINI_STANDIN_H
#include <cstdio>
#include <cstring>
#include <map>
#include <string>

typedef int SI_Error;

class CSimpleIniA
{
public:
    explicit CSimpleIniA(bool = false) {}
    SI_Error LoadFile(const char *path)
    {
        FILE *f = fopen(path, "r");
        if (!f) return -1;
        char line[512];
        std::string section;
        while (fgets(line, sizeof line, f)) {
            line[strcspn(line, "\r\n")] = 0;
            if (line[0] == '[') { section.assign(line + 1, strcspn(line + 1, "]")); continue; }
            char *eq = strchr(line, '=');
            if (!eq) continue;
            std::string key(line, eq - line);
            key.erase(key.find_last_not_of(' ') + 1);
            const char *v = eq + 1;
            while (*v == ' ') ++v;
            data[section][key] = v;
        }
        fclose(f);
        return 0;
    }
    const char *GetValue(const char *section, const char *key, const char *def = nullptr) const
    {
        auto s = data.find(section);
        if (s == data.end()) return def;
        auto k = s->second.find(key);
        return k == s->second.end() ? def : k->second.c_str();
    }
    void SetValue(const char *section, const char *key, const char *value) { data[section][key] = value; }
    SI_Error SaveFile(const char *path) const
    {
        FILE *f = fopen(path, "w");
        if (!f) return -1;
        for (const auto &s : data) {
            fprintf(f, "[%s]\n", s.first.c_str());
            for (const auto &k : s.second) fprintf(f, "%s = %s\n", k.first.c_str(), k.second.c_str());
        }
        fclose(f);
        return 0;
    }
private:
    std::map<std::string, std::map<std::string, std::string>> data;
};
#endif
