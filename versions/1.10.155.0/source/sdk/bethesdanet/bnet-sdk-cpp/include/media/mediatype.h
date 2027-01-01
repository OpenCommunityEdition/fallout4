#pragma once

namespace bnet { namespace _impl { template <class T> class StdAllocator; template <int T, int U, int V, class W> class FixedString; }}

namespace bnet {

struct MediaType {
    typedef bnet::_impl::FixedString<300, 1, 1, bnet::_impl::StdAllocator<char> > UrlStringT;
    typedef bnet::_impl::FixedString<70, 1, 1, bnet::_impl::StdAllocator<char> > NameStringT;
private:
    MediaType();
public:
    static const unsigned __int64 URL_SIZE;
    static const unsigned __int64 NAME_SIZE;
};

}  // namespace bnet
