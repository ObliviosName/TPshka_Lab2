#pragma once
#include <string>

// Чтение одного символа UTF-8 (для английских и русских букв).
inline unsigned nextChar(const std::string& s, size_t& pos)
{
    unsigned c = static_cast<unsigned char>(s[pos++]);
    if (c < 128) return c;
    int n = (c >= 0xC2 && c <= 0xDF) ? 1 :
            (c >= 0xE0 && c <= 0xEF) ? 2 :
            (c >= 0xF0 && c <= 0xF4) ? 3 : 0;
    if (!n || pos + n > s.size()) return 0xFFFD;
    unsigned value = c & (0x7F >> (n + 1));
    for (int i = 0; i < n; ++i)
    {
        unsigned b = static_cast<unsigned char>(s[pos]);
        if ((b & 0xC0) != 0x80) return 0xFFFD;
        ++pos;
        value = (value << 6) | (b & 0x3F);
    }
    return value;
}

inline bool isLetter(unsigned c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
           (c >= 0x410 && c <= 0x44F) || c == 0x401 || c == 0x451;
}

inline bool isDigit(unsigned c)
{
    return c >= '0' && c <= '9';
}

inline unsigned letterWeight(unsigned c)
{
    if (c >= 'A' && c <= 'Z') c += 32;
    if (c >= 0x410 && c <= 0x42F) c += 32;
    if (c == 0x401) c = 0x451;
    // Ё располагается после Е, перед Ж.
    if (c == 0x451) return 0x1000 + 6;
    if (c >= 0x430 && c <= 0x44F)
        return 0x1000 + c - 0x430 + (c >= 0x436 ? 1 : 0);
    return c;
}

inline int compareNames(const std::string& a, const std::string& b)
{
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size())
    {
        unsigned x = letterWeight(nextChar(a, i));
        unsigned y = letterWeight(nextChar(b, j));
        if (x != y) return x < y ? -1 : 1;
    }
    if (i < a.size()) return 1;
    if (j < b.size()) return -1;
    return 0;
}
