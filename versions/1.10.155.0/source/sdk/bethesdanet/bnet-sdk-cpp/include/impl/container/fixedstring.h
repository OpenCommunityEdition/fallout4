#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/fixedstring.h"

namespace bnet { namespace _impl { template <class T> class StdAllocator; template <int T, int U, int V, class W> class FixedString; }}

namespace bnet {

namespace _impl {

template <int T, int U, int V, class W>
class FixedString : public bnet::_impl::_detail::FixedString<char, T, U, V, bnet::_impl::StdAllocator<char> > {
public:
    typedef bnet::_impl::_detail::FixedString<char, T, U, V, bnet::_impl::StdAllocator<char> > Base;
    FixedString(const wchar_t * ptr, unsigned __int64 count);
    FixedString(const wchar_t * ptr);
    FixedString(bnet::_impl::FixedString<T, U, V, bnet::_impl::StdAllocator<char> > && ptr);
    FixedString(const bnet::_impl::FixedString<T, U, V, bnet::_impl::StdAllocator<char> > & ptr);
    FixedString(const char * ptr, unsigned __int64 count);
    FixedString(const char * ptr);
    FixedString();
    bnet::_impl::FixedString<T, U, V, bnet::_impl::StdAllocator<char> > & operator=(const wchar_t * ptr);
    bnet::_impl::FixedString<T, U, V, bnet::_impl::StdAllocator<char> > & operator=(bnet::_impl::FixedString<T, U, V, bnet::_impl::StdAllocator<char> > && ptr);
    bnet::_impl::FixedString<T, U, V, bnet::_impl::StdAllocator<char> > & operator=(const bnet::_impl::FixedString<T, U, V, bnet::_impl::StdAllocator<char> > & ptr);
    bnet::_impl::FixedString<T, U, V, bnet::_impl::StdAllocator<char> > & operator=(const char * ptr);
    void Set(const wchar_t *);
    void Set(const wchar_t * other, unsigned __int64 count);
    void Set(const char *);
    void Set(const char * other, unsigned __int64 count);
};

}  // namespace _impl

}  // namespace bnet
