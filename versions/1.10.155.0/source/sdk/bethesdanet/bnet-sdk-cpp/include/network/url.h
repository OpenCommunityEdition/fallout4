#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/sdkenums.h"

namespace bnet { class QueryArray; class Url; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class Url {
public:
    typedef bnet::_impl::FixedString<4000, 1, 0, bnet::_impl::StdAllocator<char> > UrlStringT;
    Url(bnet::Url &&);
    Url(const bnet::Url &);
    Url(const char *, bnet::QuerySeparator);
    Url(const char *);
    Url(bnet::QuerySeparator);
    Url();
    bnet::Url & operator=(bnet::Url &&);
    bnet::Url & operator=(const bnet::Url &);
    const char * c_str() const;
    unsigned __int64 size() const;
    void AppendPath(const char *);
    void AppendQuery(const char *, const bnet::QueryArray &);
    void AppendQuery(const char *, const char *);
private:
    bool AppendKey(const char *);
    void AppendEncoded(const char *);
    static const unsigned __int64 URL_SIZE;
    bnet::_impl::FixedString<4000, 1, 0, bnet::_impl::StdAllocator<char> > m_url;  // 0x0
    bool m_queryStarted;  // 0xfc0
    char m_querySeparator;  // 0xfc1
};

}  // namespace bnet
