#pragma once
#include <iosfwd>
#include <vector>
#include <xmemory0>
#include <xstring>

struct FutCsvLineS {
    std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > fieldList;  // 0x0
};

template <class T>
struct FutParseStrValsTypeTraits {
    static T GetDefaultVal();
};
