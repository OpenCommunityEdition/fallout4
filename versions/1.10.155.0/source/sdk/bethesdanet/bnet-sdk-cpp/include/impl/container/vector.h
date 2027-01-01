#pragma once
#include <vector>

namespace bnet { namespace _impl { template <class T> class StdAllocator; template <class T> class Vector; }}

namespace bnet {

namespace _impl {

template <class T>
class Vector : public std::vector<T, bnet::_impl::StdAllocator<T> > {
public:
    typedef std::vector<T, bnet::_impl::StdAllocator<T> > Base;
    typedef unsigned __int64 size_type;
    Vector(unsigned __int64);
    Vector(bnet::_impl::Vector<T> &&);
    Vector(const bnet::_impl::Vector<T> &);
    Vector();
    bnet::_impl::Vector<T> & operator=(bnet::_impl::Vector<T> &&);
    bnet::_impl::Vector<T> & operator=(const bnet::_impl::Vector<T> &);
};

}  // namespace _impl

}  // namespace bnet
