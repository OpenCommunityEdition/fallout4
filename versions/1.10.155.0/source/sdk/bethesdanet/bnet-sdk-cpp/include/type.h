#pragma once

namespace bnet { namespace _impl { template <class T> class StdAllocator; template <int T, int U, int V, class W> class FixedString; }}

namespace bnet {

struct Type {
    typedef bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > DateStringT;
private:
    Type();
public:
    static const unsigned __int64 DATE_SIZE;
};

}  // namespace bnet
