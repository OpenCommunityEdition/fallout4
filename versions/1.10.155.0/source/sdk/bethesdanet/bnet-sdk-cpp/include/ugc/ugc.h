#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/sdkenums.h"

namespace bnet {

namespace Ugc {

struct ListFeaturedParams {
    ListFeaturedParams(bool, bool, Optional<Platform, 1>);
    ListFeaturedParams();
    bool CreationClubMod;
    bool CreationClubStudioOwner;
    Optional<Platform, 1> BrowsePlatform;
};

}  // namespace Ugc

}  // namespace bnet
