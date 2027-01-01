#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/network/url.h"
#include "sdk/sdkenums.h"

namespace bnet { class Query; class QueryArray; }

namespace bnet {

class Query {
public:
    Query(Query &&);
    Query(const Query &);
    Query(QuerySeparator);
    Query();
    Query &operator=(Query &&);
    Query &operator=(const Query &);
    const char *c_str() const;
    unsigned __int64 size() const;
    void Append(const char *key, const QueryArray &value);
    void Append(const char *key, const char *value) { m_query.AppendQuery(key, value); }
private:
    Url m_query;
};

}  // namespace bnet
