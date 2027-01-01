#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/network/url.h"
#include "sdk/sdkenums.h"

namespace bnet { class Query; class QueryArray; }

namespace bnet {

class Query {
public:
    Query(bnet::Query &&);
    Query(const bnet::Query &);
    Query(bnet::QuerySeparator);
    Query();
    bnet::Query & operator=(bnet::Query &&);
    bnet::Query & operator=(const bnet::Query &);
    const char * c_str() const;
    unsigned __int64 size() const;
    void Append(const char * key, const bnet::QueryArray & value);
    void Append(const char * key, const char * value);
private:
    bnet::Url m_query;  // 0x0
};

}  // namespace bnet
