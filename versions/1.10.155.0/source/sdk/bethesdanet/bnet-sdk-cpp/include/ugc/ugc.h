#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/sdkenums.h"

namespace bnet {

namespace Ugc {

struct ListFeaturedParams {
    ListFeaturedParams(bool, bool, bnet::Optional<bnet::Platform, 1>);
    ListFeaturedParams();
    bool CreationClubMod;  // 0x0
    bool CreationClubStudioOwner;  // 0x1
    bnet::Optional<bnet::Platform, 1> BrowsePlatform;  // 0x4
};

}  // namespace Ugc

}  // namespace bnet
