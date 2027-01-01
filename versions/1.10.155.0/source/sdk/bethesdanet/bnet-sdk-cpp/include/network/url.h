#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/sdkenums.h"

namespace bnet { class QueryArray; class Url; }

namespace bnet {

class Url {
public:
    typedef _impl::FixedString<4000, true, false> UrlStringT;
    Url(Url &&);
    Url(const Url &);
    Url(const char *, QuerySeparator);
    Url(const char *);
    Url(QuerySeparator);
    Url();
    Url &operator=(Url &&);
    Url &operator=(const Url &);
    const char *c_str() const;
    unsigned __int64 size() const { return m_url.size(); }
    void AppendPath(const char *);
    void AppendQuery(const char *, const QueryArray &);
    void AppendQuery(const char *, const char *);
private:
    bool AppendKey(const char *);
    void AppendEncoded(const char *);
    static const unsigned __int64 URL_SIZE;
    _impl::FixedString<4000, true, false> m_url;
    bool m_queryStarted;
    char m_querySeparator;
};

}  // namespace bnet
