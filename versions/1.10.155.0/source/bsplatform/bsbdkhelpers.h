#pragma once
#include "bsplatform/bsplatformenums.h"
#include "bsplatform/bsplatformdefs.h"
#include "bsplatform/bsusercontent.h"
#include "game/gameenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/status/extserverstatusresult.h"
#include "sdk/sdkenums.h"

// What the game calls things, and what the SDK of Bethesda.net does.
namespace BSPlatform {

const char *GetProductName();
const char *GetVirtualCurrencyId();
const char *GetBDKLanguageFromBGSLanguage(const char *apLanguage);

bnet::Platform GetBDKPlatform(BNetPlatform aePlatform);
BNetPlatform GetBNetPlatform(bnet::Platform aePlatform);
BNetPlatform GetCurrentPlatform();
bnet::UgcType::AbuseType GetBDKAbuseType(BSUserContent::AbuseType aeAbuseType);

bnet::UgcType::Sort GetBDKSortType(BSSearchParams::SearchOrder aeSearchOrder);
bnet::UgcType::Order GetBDKSortOrder(BSSearchParams::SearchOrder aeSearchOrder);

BNetResult GetBNetResult(bnet::BNetError aeError);
BSExternalServerStatusInfo::Status GetBNetExtServerStatus(bnet::Status::ExtServerStatusResult::StatusEntry::Value aeStatus);

}  // namespace BSPlatform
