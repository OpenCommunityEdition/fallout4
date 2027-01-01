#include <string.h>
#include "bscore/bsstring.h"
#include "bsplatform/bsplatformdefs.h"
#include "bsplatform/bsplatformenums.h"
#include "bsplatform/bsusercontent.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/gateway.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/status/extserverstatusresult.h"
#include "sdk/sdkenums.h"

namespace { extern const char *pProductNameC; }
namespace { extern const char *pCreationCreditsIdC; }

namespace BSPlatform {

bnet::Gateway::Environment ConvertBdk(EnvironmentType aeEnv) {
    switch (aeEnv) {
    case Development:
        return bnet::Gateway::Dev;
    case Testing:
        return bnet::Gateway::Testing;
    case Integration:
        return bnet::Gateway::Integration;
    case LoadTest:
        return bnet::Gateway::LoadTest;
    case Staging:
        return bnet::Gateway::Staging;
    case Cert:
        return bnet::Gateway::CertB;
    case Production:
        return bnet::Gateway::Live;
    default:
        return bnet::Gateway::Count;
    }
}

bnet::UgcType::AbuseType GetBDKAbuseType(BSUserContent::AbuseType aeAbuseType) {
    switch (aeAbuseType) {
    case BSUserContent::UGC_GENERAL_ABUSE:
        return bnet::UgcType::GeneralAbuse;
    case BSUserContent::UGC_OFFENSIVE_CONTENT:
        return bnet::UgcType::OffensiveContent;
    case BSUserContent::UGC_MALICIOUS_CONTENT:
        return bnet::UgcType::MaliciousContent;
    case BSUserContent::UGC_HARASSMENT:
        return bnet::UgcType::Harassment;
    case BSUserContent::UGC_PIRACY_OR_STOLEN:
        return bnet::UgcType::PiracyOrStolen;
    case BSUserContent::UGC_BAD_NAME:
        return bnet::UgcType::BadName;
    case BSUserContent::UGC_SPAM:
        return bnet::UgcType::Spam;
    case BSUserContent::UGC_MISPLACED:
        return bnet::UgcType::Misplaced;
    default:
        return bnet::UgcType::GeneralAbuse;
    }
}

bnet::UgcType::Sort GetBDKSortType(BSSearchParams::SearchOrder aeSearchOrder) {
    switch (aeSearchOrder) {
    case BSSearchParams::BNET_MOST_POPULAR_ALL_TIME:
        return bnet::UgcType::MostPopularAllTime;
    case BSSearchParams::BNET_MOST_POPULAR_DAY:
        return bnet::UgcType::MostPopularDay;
    case BSSearchParams::BNET_MOST_POPULAR_WEEK:
        return bnet::UgcType::MostPopularWeek;
    case BSSearchParams::BNET_MOST_POPULAR_MONTH:
        return bnet::UgcType::MostPopularMonth;
    case BSSearchParams::BNET_MOST_DOWNLOADED_ALL_TIME:
        return bnet::UgcType::MostDownloadedAllTime;
    case BSSearchParams::BNET_MOST_FOLLOWED_ALL_TIME:
        return bnet::UgcType::MostFollowedAllTime;
    case BSSearchParams::BNET_MOST_FOLLOWED_DAY:
        return bnet::UgcType::MostFollowedDay;
    case BSSearchParams::BNET_MOST_FOLLOWED_WEEK:
        return bnet::UgcType::MostFollowedWeek;
    case BSSearchParams::BNET_MOST_FOLLOWED_MONTH:
        return bnet::UgcType::MostFollowedMonth;
    case BSSearchParams::BNET_HIGHEST_RATED_ALL_TIME:
        return bnet::UgcType::HighestRatedAllTime;
    case BSSearchParams::BNET_HIGHEST_RATED_DAY:
        return bnet::UgcType::HighestRatedDay;
    case BSSearchParams::BNET_HIGHEST_RATED_WEEK:
        return bnet::UgcType::HighestRatedWeek;
    case BSSearchParams::BNET_HIGHEST_RATED_MONTH:
        return bnet::UgcType::HighestRatedMonth;
    case BSSearchParams::BNET_DATE_PUBLISHED:
        return bnet::UgcType::DatePublished;
    case BSSearchParams::BNET_DATE_UPDATED:
        return bnet::UgcType::DateUpdated;
    case BSSearchParams::BNET_ALPHABETICAL:
        return bnet::UgcType::Alphabetical;
    case BSSearchParams::BNET_UNORDERED:
        return bnet::UgcType::Unordered;
    default:
        return bnet::UgcType::Unordered;
    }
}

bnet::UgcType::Order GetBDKSortOrder(BSSearchParams::SearchOrder aeSearchOrder) {
    return static_cast<bnet::UgcType::Order>(aeSearchOrder == BSSearchParams::BNET_ALPHABETICAL);
}

const char *GetBDKLanguageFromBGSLanguage(const char *apBgsLang) {
    if (!BSstricmp(apBgsLang, "esmx"))
        return "es-419";
    if (!BSstricmp(apBgsLang, "ptbr"))
        return "pt-BR";
    return apBgsLang;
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
