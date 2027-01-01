#pragma once

namespace bnet { namespace _impl { template <class T> class StdAllocator; template <int T, int U, int V, class W> class FixedString; }}

namespace bnet {

struct LegalType {
    typedef bnet::_impl::FixedString<70, 1, 1, bnet::_impl::StdAllocator<char> > DocUrlStringT;
    typedef bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > DocTypeStringT;
    typedef bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > DocNameStringT;
    typedef bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > DocIdStringT;
private:
    LegalType();
public:
    static const unsigned __int64 DOC_URL_SIZE;
    static const unsigned __int64 DOC_TYPE_SIZE;
    static const unsigned __int64 DOC_NAME_SIZE;
    static const unsigned __int64 DOC_ID_SIZE;
};

}  // namespace bnet
