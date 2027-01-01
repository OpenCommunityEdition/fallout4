#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class QueryArray; struct NoBracketsT; struct NoQuotesT; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

struct NoBracketsT {
};

struct NoQuotesT {
};

class QueryArray {
public:
    typedef bnet::_impl::FixedString<500, 1, 1, bnet::_impl::StdAllocator<char> > ArrayStringT;
    QueryArray(bool);
    QueryArray(bnet::NoBracketsT);
    QueryArray();
    const char * c_str() const;
    unsigned __int64 size() const;
    void Open();
    void Close();
    void Push(const bnet::QueryArray &);
    void Push(const char *, bool);
    void Push(const char *, bnet::NoQuotesT);
    void Push(const char *);
    bool HasBrackets() const;
private:
    static const unsigned __int64 ARRAY_SIZE;
    bnet::_impl::FixedString<500, 1, 1, bnet::_impl::StdAllocator<char> > m_array;  // 0x0
    unsigned __int64 m_currentDepth;  // 0x218
    bool m_firstElement;  // 0x220
    bool m_hasBrackets;  // 0x221
};

}  // namespace bnet
