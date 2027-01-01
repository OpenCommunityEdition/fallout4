#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/ugcfilterinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/ugcpagefilterinfo.h"
#include "sdk/sdkenums.h"

namespace bnet {

class UgcBrowseSelfInfo : public bnet::_detail::UgcFilterInfo, public bnet::_detail::UgcPageFilterInfo {
public:
    UgcBrowseSelfInfo(bnet::UgcType::Sort sort, bnet::UgcType::Order order, int page, int resultCount);
    UgcBrowseSelfInfo(bnet::UgcType::Sort, int, int);
};

}  // namespace bnet
