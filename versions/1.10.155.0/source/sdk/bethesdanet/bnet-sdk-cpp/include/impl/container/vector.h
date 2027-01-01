#pragma once
#include <vector>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/stdallocator.h"

namespace bnet {

namespace _impl {

template <class T>
class Vector : public std::vector<T, _impl::StdAllocator<T> > {
public:
    typedef std::vector<T, _impl::StdAllocator<T> > Base;
    typedef unsigned __int64 size_type;
    Vector(unsigned __int64);
    Vector(_impl::Vector<T> &&);
    Vector(const _impl::Vector<T> &);
    Vector();
    _impl::Vector<T> &operator=(_impl::Vector<T> &&);
    _impl::Vector<T> &operator=(const _impl::Vector<T> &);
};

}  // namespace _impl

}  // namespace bnet
