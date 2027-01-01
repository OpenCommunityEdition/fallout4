#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/ugcfilterinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/ugcpagefilterinfo.h"
#include "sdk/sdkenums.h"

namespace bnet {

class UgcBrowseSelfInfo : public _detail::UgcFilterInfo, public _detail::UgcPageFilterInfo {
public:
    UgcBrowseSelfInfo(UgcType::Sort sort, UgcType::Order order, int page, int resultCount)
        : _detail::UgcPageFilterInfo(sort, order, page, resultCount) {}
    UgcBrowseSelfInfo(UgcType::Sort, int, int);
};

}  // namespace bnet
