#pragma once
#include <iosfwd>
#include <map>
#include <utility>
#include <vector>
#include <xmemory0>
#include <xstddef>
#include <xstring>
#include <xtree>

class FutStrMapC : public std::map<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::pair<const std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > {
public:
    typedef std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > > IT;
    typedef std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > > CIT;
    bool getTagData(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, std::basic_string<char, std::char_traits<char>, std::allocator<char> > &) const;
    bool getTagIndices(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, std::vector<int, std::allocator<int> > &) const;
    bool getTagVals(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, std::vector<double, std::allocator<double> > &) const;
    bool getTagVal(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, double &) const;
    void setTagData(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);
    void setTagIndices(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, const std::vector<int, std::allocator<int> > &);
    void setTagVals(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, const std::vector<double, std::allocator<double> > &);
    void setTagVal(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, double);
};
