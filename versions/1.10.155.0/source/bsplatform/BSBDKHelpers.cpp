#include "bsplatform/bsplatformdefs.h"
#include "bsplatform/bsusercontent.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/status/extserverstatusresult.h"
#include "sdk/sdkenums.h"

namespace { extern const char *pProductNameC; }
namespace { extern const char *pCreationCreditsIdC; }

namespace BSPlatform {

bnet::UgcType::Order GetBDKSortOrder(BSSearchParams::SearchOrder aeSearchOrder) {
    return static_cast<bnet::UgcType::Order>(aeSearchOrder == BSSearchParams::BNET_ALPHABETICAL);
}

BSExternalServerStatusInfo::Status GetBNetExtServerStatus(bnet::Status::ExtServerStatusResult::StatusEntry::Value aeStatus) {
    switch (aeStatus) {
    case bnet::Status::ExtServerStatusResult::StatusEntry::Down:
        return BSExternalServerStatusInfo::Down;
    case bnet::Status::ExtServerStatusResult::StatusEntry::Up:
        return BSExternalServerStatusInfo::Up;
    }
    return BSExternalServerStatusInfo::Unknown;
}

const char *GetProductName() {
    return pProductNameC;
}

const char *GetVirtualCurrencyId() {
    return pCreationCreditsIdC;
}

}  // namespace BSPlatform
