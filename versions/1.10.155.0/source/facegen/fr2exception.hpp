#pragma once
#include <iosfwd>
#include <stdexcept>
#include <xmemory0>
#include <xstring>

class io_error : public std::runtime_error {
public:
    io_error(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);
};

class FutAssertExceptionC : public std::runtime_error {
public:
    FutAssertExceptionC(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);
};
