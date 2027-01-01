#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/ugcauthorfilterinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/ugcfilterinfo.h"

namespace bnet {

class UgcFilterInfo : public bnet::_detail::UgcFilterInfo, public bnet::_detail::UgcAuthorFilterInfo {
};

}  // namespace bnet
