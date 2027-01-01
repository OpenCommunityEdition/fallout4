#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class QueryArray; struct NoBracketsT; struct NoQuotesT; }

namespace bnet {

struct NoBracketsT {
};

struct NoQuotesT {
};

class QueryArray {
public:
    typedef _impl::FixedString<500> ArrayStringT;
    QueryArray(bool);
    QueryArray(NoBracketsT);
    QueryArray();
    const char *c_str() const;
    unsigned __int64 size() const;
    void Open();
    void Close();
    void Push(const QueryArray &);
    void Push(const char *, bool);
    void Push(const char *, NoQuotesT);
    void Push(const char *);
    bool HasBrackets() const;
private:
    static const unsigned __int64 ARRAY_SIZE;
    _impl::FixedString<500> m_array;
    unsigned __int64 m_currentDepth;
    bool m_firstElement;
    bool m_hasBrackets;
};

}  // namespace bnet
