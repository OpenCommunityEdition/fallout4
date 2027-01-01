#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/ugcauthorfilterinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/ugcfilterinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/ugcpagefilterinfo.h"
#include "sdk/sdkenums.h"

namespace bnet {

class UgcBrowseInfo : public _detail::UgcFilterInfo, public _detail::UgcAuthorFilterInfo, public _detail::UgcPageFilterInfo {
public:
    UgcBrowseInfo(UgcType::Sort sort, UgcType::Order order, int page, int resultCount)
        : _detail::UgcPageFilterInfo(sort, order, page, resultCount) {}
    UgcBrowseInfo(UgcType::Sort, int, int);
};

}  // namespace bnet
