#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/ugcauthorfilterinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/ugcfilterinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/ugcpagefilterinfo.h"
#include "sdk/sdkenums.h"

namespace bnet {

class UgcBrowseInfo : public bnet::_detail::UgcFilterInfo, public bnet::_detail::UgcAuthorFilterInfo, public bnet::_detail::UgcPageFilterInfo {
public:
    UgcBrowseInfo(bnet::UgcType::Sort sort, bnet::UgcType::Order order, int page, int resultCount);
    UgcBrowseInfo(bnet::UgcType::Sort, int, int);
};

}  // namespace bnet
