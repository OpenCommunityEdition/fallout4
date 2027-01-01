#pragma once
#include <utility>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet {

// A string for the functions of the network, which take wide characters on Windows.
template <int Size, int Overflow = true, int Warn = true>
class NetString : public _impl::FixedWString<Size, Overflow, Warn> {
public:
    typedef _impl::FixedWString<Size, Overflow, Warn> Base;

    NetString() {}
    NetString(const char *ptr) : Base(ptr) {}
    NetString(const NetString &other) : Base(other) {}
    NetString(NetString &&other) : Base(std::move(other)) {}
};

}  // namespace bnet
