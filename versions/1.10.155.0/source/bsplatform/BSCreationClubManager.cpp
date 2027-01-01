#include "bscore/bsstring.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/xinisetting.h"
#include "bsplatform/bsasyncrequest.h"
#include "bsplatform/bsbdkhelpers.h"
#include "bsplatform/bsbethesdaplatform.h"
#include "bsplatform/bsbnetaccountmanager.h"
#include "bsplatform/bsbnetlogger.h"
#include "bsplatform/bscreationclubmanager.h"
#include "bsplatform/bsusercontent.h"
#include "bssystemutilities/bssystemutility.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/arrayview.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/asyncoperationproxy.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callbackbind.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/externalauthinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/typetraits/typetraits.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/platform.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugc.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugcbrowseinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugcbrowseselfinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugccontent.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugccreationinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugccreationresult.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugceditinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugclistcategoriesresult.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugcpagedcontentlistresult.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/user.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/vccs/catalog/catalog.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/vccs/fulfillment/fulfillment.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/vccs/wallet/wallet.h"

extern SettingT<INISettingCollection> uiDefaultNumSearchResults;
namespace {
const char *pExternalCatalogIdC = "mods_fallout4_windows";
}

SettingT<INISettingCollection> uiEditorNumSearchResults("uiEditorNumSearchResults:Bethesda.net", 10000u);

namespace BSPlatform {

BSCreationClubManager::BSCreationClubManager(BSBethesdaPlatform *apParent, BSBNetAccountManager *apAccountManager) :
    pParent(apParent), pAccountManager(apAccountManager) {}

BSCreationClubManager::~BSCreationClubManager() {}

void BSCreationClubManager::Initialize() {}

void BSCreationClubManager::Shutdown() {}

void BSCreationClubManager::Update() {}

bool BSCreationClubManager::IsPlatformInitialized() const {
    return pParent && pParent->IsInitialized();
}

bool BSCreationClubManager::IsLoggedIn() const {
    return IsPlatformInitialized() && pAccountManager && pAccountManager->IsLoggedIn(true);
}

BNetResult BSCreationClubManager::GetCreation(const char *apContentId, BSCreation &arCreationOut) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arCreationOut.Clear();

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId =
            GetCreationAsync(apContentId, [&](BNetResult aeResult, unsigned __int64 auiRequestId, const BSCreation &arCreation) {
                eresult = aeResult;

                if (aeResult == BNET_SUCCESS)
                    arCreationOut = arCreation;
            });
        if (uirequestId != bnet::INVALID_OPERATION_ID)
            pParent->FlushRequest(uirequestId);
        else
            eresult = BNET_INVALID_REQUEST_ID;
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSCreationClubManager::GetCreationAsync(const char *apContentId,
                                                         std::function<void(BNetResult, unsigned __int64, const BSCreation &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        if (!BSstrempty(apContentId)) {
            bnet::AsyncOperationProxy asyncProxy = bnet::Ugc::GetDetailedContent(
                pAccountManager->GetBNetUser(), apContentId,
                bnet::CallbackBind<bnet::Ugc::ContentCallback, BSCreationClubManager>(*this, &BSCreationClubManager::OnGetCreation));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSCreation &)>>(
                                                     std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::GetDetailedContent");
            }
        }
    }
    return uirequestId;
}

void BSCreationClubManager::OnGetCreation(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcContent> &&aupResult,
                                          bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest =
            dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSCreation &)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);

            BSCreation creation;
            if (eresult == BNET_SUCCESS && aupResult != nullptr) {
                if (_stricmp(aupResult->GetProduct(), GetProductName()) == 0)
                    creation.SetCreation(*aupResult);
                else
                    eresult = BNET_DATA_NOT_FOUND;
            }

            if (prequest->callback)
                prequest->callback(eresult, aOperationId, creation);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

BNetResult BSCreationClubManager::PurchaseCreation(const BSCreation &arCreation) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId =
            PurchaseCreationAsync(arCreation, [&](BNetResult aeResult, unsigned __int64 auiRequestId) { eresult = aeResult; });
        if (uirequestId != bnet::INVALID_OPERATION_ID)
            pParent->FlushRequest(uirequestId);
        else
            eresult = BNET_INVALID_REQUEST_ID;
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSCreationClubManager::PurchaseCreationAsync(const BSCreation &arCreation,
                                                              std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        if (arCreation.QPriceId() > 0) {
            const char *products[] = {GetProductName()};
            bnet::AsyncOperationProxy asyncProxy = bnet::VCCS::Wallet::UgcPurchase(
                pAccountManager->GetBNetUser(), static_cast<bnet::VCCS::Price::Id>(arCreation.QPriceId()), bnet::MakeView(products),
                bnet::CallbackBind<bnet::VCCS::Wallet::PurchaseCallback, BSCreationClubManager>(
                    *this, &BSCreationClubManager::OnPurchaseCreation));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(
                                                     std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::VCCS::Wallet::Purchase");
            }
        }
    }
    return uirequestId;
}

void BSCreationClubManager::OnPurchaseCreation(unsigned __int64 aOperationId,
                                               bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult> &&aupResult, bnet::BNetError aeErrorCode,
                                               const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);
            if (prequest->callback)
                prequest->callback(eresult, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

BNetResult BSCreationClubManager::GetWalletBalance(int &arBalanceOut) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arBalanceOut = 0;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId = GetWalletBalanceAsync([&](BNetResult aeResult, unsigned __int64 auiRequestId, int aBalance) {
            eresult = aeResult;

            if (aeResult == BNET_SUCCESS)
                arBalanceOut = aBalance;
        });
        if (uirequestId != bnet::INVALID_OPERATION_ID)
            pParent->FlushRequest(uirequestId);
        else
            eresult = BNET_INVALID_REQUEST_ID;
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSCreationClubManager::GetWalletBalanceAsync(std::function<void(BNetResult, unsigned __int64, int)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        bnet::AsyncOperationProxy asyncProxy =
            bnet::VCCS::Wallet::GetBalance(pAccountManager->GetBNetUser(), GetVirtualCurrencyId(),
                                           bnet::CallbackBind<bnet::VCCS::Wallet::BalanceCallback, BSCreationClubManager>(
                                               *this, &BSCreationClubManager::OnGetWalletBalance));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, int)>>(
                                                 std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::VCCS::Wallet::GetBalance");
        }
    }
    return uirequestId;
}

void BSCreationClubManager::OnGetWalletBalance(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::VCCS::Wallet::Balance> &&aupResult,
                                               bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, int)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);
            int ibalance = 0;
            if (eresult == BNET_SUCCESS && aupResult != nullptr)
                ibalance = aupResult->GetBalance();

            if (prequest->callback)
                prequest->callback(eresult, aOperationId, ibalance);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

BNetResult BSCreationClubManager::RefreshBNetEntitlements() {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId =
            RefreshBNetEntitlementsAsync([&](BNetResult aeResult, unsigned __int64 auiRequestId) { eresult = aeResult; });
        if (uirequestId != bnet::INVALID_OPERATION_ID)
            pParent->FlushRequest(uirequestId);
        else
            eresult = BNET_INVALID_REQUEST_ID;
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSCreationClubManager::RefreshBNetEntitlementsAsync(std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        const char *products[] = {GetProductName()};
        bnet::AsyncOperationProxy asyncProxy = bnet::Ugc::RefreshEntitlement(
            pAccountManager->GetBNetUser(), bnet::MakeView(products),
            bnet::CallbackBind<bnet::Ugc::VoidCallback, BSCreationClubManager>(*this, &BSCreationClubManager::OnRefreshBNetEntitlements));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(std::move(asyncProxy),
                                                                                                                   std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::RefreshEntitlement");
        }
    }
    return uirequestId;
}

void BSCreationClubManager::OnRefreshBNetEntitlements(unsigned __int64 aOperationId, bnet_std::void_t &&aVoid, bnet::BNetError aeErrorCode,
                                                      const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);
            if (prequest->callback)
                prequest->callback(eresult, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

BNetResult BSCreationClubManager::RefreshSteamEntitlements() {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId =
            RefreshSteamEntitlementsAsync([&](BNetResult aeResult, unsigned __int64 auiRequestId) { eresult = aeResult; });
        if (uirequestId != bnet::INVALID_OPERATION_ID)
            pParent->FlushRequest(uirequestId);
        else
            eresult = BNET_INVALID_REQUEST_ID;
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSCreationClubManager::RefreshSteamEntitlementsAsync(std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        char *pappTicket = nullptr;
        unsigned __int64 uiappTicketSize = 0;
        BSSystemUtility::QInstance().GetAuthenticationInfo(pappTicket, uiappTicketSize);
        if (pappTicket && *pappTicket)
            uirequestId = RefreshSteamEntitlementsAsync(reinterpret_cast<unsigned char *>(pappTicket), uiappTicketSize, aCallback);
    }
    return uirequestId;
}

BNetResult BSCreationClubManager::RefreshSteamEntitlements(unsigned char *apAppTicket, unsigned __int64 auiTicketSize) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId = RefreshSteamEntitlementsAsync(
            apAppTicket, auiTicketSize, [&](BNetResult aeResult, unsigned __int64 auiRequestId) { eresult = aeResult; });
        if (uirequestId != bnet::INVALID_OPERATION_ID)
            pParent->FlushRequest(uirequestId);
        else
            eresult = BNET_INVALID_REQUEST_ID;
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSCreationClubManager::RefreshSteamEntitlementsAsync(unsigned char *apAppTicket, unsigned __int64 auiTicketSize,
                                                                      std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        bnet::SteamExternalAuthInfo authInfo(apAppTicket, auiTicketSize);
        bnet::AsyncOperationProxy asyncProxy = bnet::VCCS::Fulfillment::UpdateFirstPartyEntitlements(
            pAccountManager->GetBNetUser(), authInfo,
            bnet::CallbackBind<bnet::VCCS::Fulfillment::UpdateFirstPartyEntitlementsCallback, BSCreationClubManager>(
                *this, &BSCreationClubManager::OnRefreshFirstPartyEntitlements));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(std::move(asyncProxy),
                                                                                                                   std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::VCCS::Fulfillment::UpdateFirstPartyEntitlements");
        }
    }
    return uirequestId;
}

BNetResult BSCreationClubManager::RefreshPS4Entitlements() {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId =
            RefreshPS4EntitlementsAsync([&](BNetResult aeResult, unsigned __int64 auiRequestId) { eresult = aeResult; });
        if (uirequestId != bnet::INVALID_OPERATION_ID)
            pParent->FlushRequest(uirequestId);
        else
            eresult = BNET_INVALID_REQUEST_ID;
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSCreationClubManager::RefreshPS4EntitlementsAsync(std::function<void(BNetResult, unsigned __int64)> aCallback) {
    return bnet::INVALID_OPERATION_ID;
}

BNetResult BSCreationClubManager::RefreshXboxOneEntitlements() {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId =
            RefreshXboxOneEntitlementsAsync([&](BNetResult aeResult, unsigned __int64 auiRequestId) { eresult = aeResult; });
        if (uirequestId != bnet::INVALID_OPERATION_ID)
            pParent->FlushRequest(uirequestId);
        else
            eresult = BNET_INVALID_REQUEST_ID;
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSCreationClubManager::RefreshXboxOneEntitlementsAsync(std::function<void(BNetResult, unsigned __int64)> aCallback) {
    return bnet::INVALID_OPERATION_ID;
}

void BSCreationClubManager::OnRefreshFirstPartyEntitlements(unsigned __int64 aOperationId, bnet_std::void_t &&aVoid,
                                                            bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);
            if (prequest->callback)
                prequest->callback(eresult, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

BNetResult BSCreationClubManager::GetPurchasedCreationsList(const BSSearchParams &arSearchParams, BSTArray<BSCreation> &arCreationsOut) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arCreationsOut.Clear(true);

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId = GetPurchasedCreationsListAsync(
            arSearchParams, [&](BNetResult aeResult, unsigned __int64 auiRequestId, const BSTArray<BSCreation> &arCreations) {
                eresult = aeResult;

                if (aeResult == BNET_SUCCESS)
                    arCreations.CopyTo(arCreationsOut);
            });
        if (uirequestId != bnet::INVALID_OPERATION_ID)
            pParent->FlushRequest(uirequestId);
        else
            eresult = BNET_INVALID_REQUEST_ID;
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSCreationClubManager::GetPurchasedCreationsListAsync(
    const BSSearchParams &arSearchParams, std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        bnet::UgcBrowseInfo browseInfo(GetBDKSortType(arSearchParams.QSearchOrder()), GetBDKSortOrder(arSearchParams.QSearchOrder()),
                                       arSearchParams.QPage(), arSearchParams.QCount());
        browseInfo.SetPlatform(bnet::GetCurrentPlatform());
        browseInfo.SetProduct(GetProductName());
        browseInfo.SetCreationClubContent(true);
        bnet::AsyncOperationProxy asyncProxy =
            bnet::Ugc::ListSubscribed(pAccountManager->GetBNetUser(), browseInfo,
                                      bnet::CallbackBind<bnet::Ugc::PagedContentListCallback, BSCreationClubManager>(
                                          *this, &BSCreationClubManager::OnGetPurchasedCreationsList));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId,
                                new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)>>(
                                    std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::ListSubscribed");
        }
    }
    return uirequestId;
}

void BSCreationClubManager::OnGetPurchasedCreationsList(unsigned __int64 aOperationId,
                                                        bnet::UniquePtr<bnet::UgcPagedContentListResult> &&aupResult,
                                                        bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest =
            dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);
            BSTArray<BSCreation> creationsList;
            if (eresult == BNET_SUCCESS && aupResult != nullptr && aupResult->GetContents() != nullptr) {
                for (auto it = aupResult->GetContents()->cbegin(); it != aupResult->GetContents()->cend(); ++it) {
                    if (!it->IsBundle())
                        creationsList.Add(BSCreation(*it));
                }
            }
            if (prequest->callback)
                prequest->callback(eresult, aOperationId, creationsList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

BNetResult BSCreationClubManager::GetFeaturedCreationsList(BSTArray<BSCreation> &arCreationsOut) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arCreationsOut.Clear(true);

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId =
            GetFeaturedCreationsListAsync([&](BNetResult aeResult, unsigned __int64 auiRequestId, const BSTArray<BSCreation> &arCreations) {
                eresult = aeResult;

                if (aeResult == BNET_SUCCESS)
                    arCreations.CopyTo(arCreationsOut);
            });
        if (uirequestId != bnet::INVALID_OPERATION_ID)
            pParent->FlushRequest(uirequestId);
        else
            eresult = BNET_INVALID_REQUEST_ID;
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSCreationClubManager::GetFeaturedCreationsListAsync(
    std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        bnet::AsyncOperationProxy asyncProxy = bnet::Ugc::ListFeaturedCreationClub(
            pAccountManager->GetBNetUser(), bnet::CallbackBind<bnet::Ugc::ContentListCallback, BSCreationClubManager>(
                                                *this, &BSCreationClubManager::OnGetFeaturedCreationsList));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId,
                                new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)>>(
                                    std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::ListFeaturedCreationClub");
        }
    }
    return uirequestId;
}

void BSCreationClubManager::OnGetFeaturedCreationsList(unsigned __int64 aOperationId,
                                                       bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25>> &&aupResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest =
            dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);
            BSTArray<BSCreation> creationsList;
            if (eresult == BNET_SUCCESS && aupResult != nullptr) {
                for (auto it = aupResult->begin(); it != aupResult->end(); ++it) {
                    creationsList.Add(BSCreation(*it));
                }
            }
            if (prequest->callback)
                prequest->callback(eresult, aOperationId, creationsList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

BNetResult BSCreationClubManager::SearchCreations(const BSSearchParams &arSearchParams, BSTArray<BSCreation> &arCreationsOut) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arCreationsOut.Clear(true);

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId = SearchCreationsAsync(
            arSearchParams, [&](BNetResult aeResult, unsigned __int64 auiRequestId, const BSTArray<BSCreation> &arCreations) {
                eresult = aeResult;

                if (aeResult == BNET_SUCCESS)
                    arCreations.CopyTo(arCreationsOut);
            });
        if (uirequestId != bnet::INVALID_OPERATION_ID)
            pParent->FlushRequest(uirequestId);
        else
            eresult = BNET_INVALID_REQUEST_ID;
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSCreationClubManager::SearchCreationsAsync(
    const BSSearchParams &arSearchParams, std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        bnet::UgcBrowseInfo browseInfo(GetBDKSortType(arSearchParams.QSearchOrder()), GetBDKSortOrder(arSearchParams.QSearchOrder()),
                                       arSearchParams.QPage(), arSearchParams.QCount());
        browseInfo.SetPlatform(bnet::GetCurrentPlatform());
        browseInfo.SetProduct(GetProductName());
        browseInfo.SetCreationClubContent(true);

        if (!BSstrempty(arSearchParams.QSearchText()))
            browseInfo.SetSearchText(arSearchParams.QSearchText());
        if (!BSstrempty(arSearchParams.QSearchAuthor()))
            browseInfo.SetAuthorName(arSearchParams.QSearchAuthor());

        BSTArray<BSString> categories;
        arSearchParams.GetCategories(categories);
        for (auto it = categories.begin(); it != categories.end(); ++it)
            browseInfo.AddCategory(it->QString());

        bnet::AsyncOperationProxy asyncProxy =
            bnet::Ugc::Browse(pAccountManager->GetBNetUser(), browseInfo,
                              bnet::CallbackBind<bnet::Ugc::PagedContentListCallback, BSCreationClubManager>(
                                  *this, &BSCreationClubManager::OnSearchCreations));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId,
                                new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)>>(
                                    std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::Browse");
        }
    }
    return uirequestId;
}

void BSCreationClubManager::OnSearchCreations(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult> &&aupResult,
                                              bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest =
            dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);
            BSTArray<BSCreation> creationsList;
            if (eresult == BNET_SUCCESS && aupResult != nullptr && aupResult->GetContents() != nullptr) {
                for (auto it = aupResult->GetContents()->cbegin(); it != aupResult->GetContents()->cend(); ++it) {
                    creationsList.Add(BSCreation(*it));
                }
            }
            if (prequest->callback)
                prequest->callback(eresult, aOperationId, creationsList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

BNetResult BSCreationClubManager::GetCategoriesList(BSTArray<BSString> &arCategoriesOut, bool abUseCacheIfAvailable) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arCategoriesOut.Clear(true);

    if (IsPlatformInitialized()) {
        if (CachedCategories.QEmpty() || !abUseCacheIfAvailable) {
            unsigned __int64 uirequestId =
                GetCategoriesListAsync([&](BNetResult aeResult, unsigned __int64 auiRequestId, const BSTArray<BSString> &arCategories) {
                    eresult = aeResult;

                    if (aeResult == BNET_SUCCESS)
                        arCategories.CopyTo(arCategoriesOut);
                });
            if (uirequestId != bnet::INVALID_OPERATION_ID)
                pParent->FlushRequest(uirequestId);
            else
                eresult = BNET_INVALID_REQUEST_ID;
        } else {
            CachedCategories.CopyTo(arCategoriesOut);
            eresult = BNET_SUCCESS;
        }
    } else {
        eresult = BNET_NOT_INITIALIZED;
    }
    return eresult;
}

unsigned __int64 BSCreationClubManager::GetCategoriesListAsync(
    std::function<void(BNetResult, unsigned __int64, const BSTArray<BSString> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsPlatformInitialized()) {
        bnet::AsyncOperationProxy asyncProxy =
            bnet::Ugc::ListCreationClubCategories(bnet::CallbackBind<bnet::Ugc::ListCategoriesCallback, BSCreationClubManager>(
                *this, &BSCreationClubManager::OnGetCategoriesList));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId,
                                new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSString> &)>>(
                                    std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::ListCreationClubCategories");
        }
    }
    return uirequestId;
}

void BSCreationClubManager::OnGetCategoriesList(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcListCategoriesResult> &&aupResult,
                                                bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest =
            dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSString> &)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);

            if (eresult == BNET_SUCCESS && aupResult != nullptr) {
                const auto &rcategories = aupResult->GetCategories();
                CachedCategories.Clear(true);
                CachedCategories.SetAllocSize(rcategories.size());
                for (auto it = rcategories.cbegin(); it != rcategories.cend(); ++it)
                    CachedCategories.Add(it->c_str());

                QuickSort(CachedCategories,
                          [](const BSString &arLeft, const BSString &arRight) { return strcmp(arLeft.QString(), arRight.QString()); });
            }

            if (prequest->callback)
                prequest->callback(eresult, aOperationId, CachedCategories);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

unsigned int BSCreationClubManager::GetNumCategoriesCached() const {
    return CachedCategories.QSize();
}

BNetResult BSCreationClubManager::GetCategoriesListCached(BSTArray<BSString> &arCategoriesOut) const {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arCategoriesOut.Clear(true);

    if (IsPlatformInitialized()) {
        CachedCategories.CopyTo(arCategoriesOut);
        eresult = BNET_SUCCESS;
    } else {
        eresult = BNET_NOT_INITIALIZED;
    }
    return eresult;
}

BNetResult BSCreationClubManager::GetCreationsListFromVccsEntitlements(const BSTArray<unsigned int> &arEntitlementIdList,
                                                                       BSTArray<BSCreation> &arCreationsOut) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arCreationsOut.Clear(true);

    if (IsPlatformInitialized()) {
        unsigned __int64 uirequestId = GetCreationsListFromVccsEntitlementsAsync(
            arEntitlementIdList, [&](BNetResult aeResult, unsigned __int64 auiRequestId, const BSTArray<BSCreation> &arCreations) {
                eresult = aeResult;

                if (aeResult == BNET_SUCCESS)
                    arCreations.CopyTo(arCreationsOut);
            });
        if (uirequestId != bnet::INVALID_OPERATION_ID)
            pParent->FlushRequest(uirequestId);
        else
            eresult = BNET_INVALID_REQUEST_ID;
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSCreationClubManager::GetCreationsListFromVccsEntitlementsAsync(
    const BSTArray<unsigned int> &arEntitlementIdList,
    std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsPlatformInitialized()) {
        if (arEntitlementIdList.QSize() > 0) {
            BSSearchParams searchParams;
            bnet::UgcBrowseInfo browseInfo(GetBDKSortType(searchParams.QSearchOrder()), GetBDKSortOrder(searchParams.QSearchOrder()),
                                           searchParams.QPage(), searchParams.QCount());
            browseInfo.SetPlatform(bnet::GetCurrentPlatform());
            browseInfo.SetProduct(GetProductName());
            browseInfo.SetCreationClubContent(true);

            BSTArray<bnet::VCCS::Fulfillment::EntitlementId> entitlementIdList(arEntitlementIdList.QSize());
            for (unsigned int entitlementId : arEntitlementIdList)
                entitlementIdList.Add(static_cast<bnet::VCCS::Fulfillment::EntitlementId>(entitlementId));
            bnet::ArrayView<bnet::VCCS::Fulfillment::EntitlementId> entitlementIdListView(&entitlementIdList.GetFirst(), entitlementIdList.QSize());

            bnet::AsyncOperationProxy asyncProxy =
                bnet::Ugc::ListContentByVccsEntitlementIds(entitlementIdListView, browseInfo,
                                                           bnet::CallbackBind<bnet::Ugc::ContentListCallback, BSCreationClubManager>(
                                                               *this, &BSCreationClubManager::OnGetCreationsListFromVccsEntitlements));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId,
                                    new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)>>(
                                        std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::ListContentByVccsEntitlementIds");
            }
        }
    }
    return uirequestId;
}

void BSCreationClubManager::OnGetCreationsListFromVccsEntitlements(
    unsigned __int64 aOperationId, bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25>> &&aupResult, bnet::BNetError aeErrorCode,
    const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest =
            dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);
            BSTArray<BSCreation> creationsList;
            if (eresult == BNET_SUCCESS && aupResult != nullptr) {
                for (auto it = aupResult->begin(); it != aupResult->end(); ++it) {
                    creationsList.Add(BSCreation(*it));
                }
            }
            if (prequest->callback)
                prequest->callback(eresult, aOperationId, creationsList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

BNetResult BSCreationClubManager::GetVccsCatalogItemEntitlementList(const char *apCatalogItemId,
                                                                    BSTArray<unsigned int> &arEntitlementIdListOut) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arEntitlementIdListOut.Clear(true);

    if (IsPlatformInitialized()) {
        unsigned __int64 uirequestId = GetVccsCatalogItemEntitlementListAsync(
            apCatalogItemId, [&](BNetResult aeResult, unsigned __int64 auiRequestId, const BSTArray<unsigned int> &arEntitlementIdList) {
                eresult = aeResult;

                if (aeResult == BNET_SUCCESS)
                    arEntitlementIdList.CopyTo(arEntitlementIdListOut);
            });
        if (uirequestId != bnet::INVALID_OPERATION_ID)
            pParent->FlushRequest(uirequestId);
        else
            eresult = BNET_INVALID_REQUEST_ID;
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSCreationClubManager::GetVccsCatalogItemEntitlementListAsync(
    const char *apCatalogItemId, std::function<void(BNetResult, unsigned __int64, const BSTArray<unsigned int> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsPlatformInitialized()) {
        if (!BSstrempty(apCatalogItemId)) {
            bnet::AsyncOperationProxy asyncProxy =
                bnet::VCCS::Catalog::GetItem(apCatalogItemId, pExternalCatalogIdC, bnet::VCCS::Catalog::IncludeFulfillments,
                                             bnet::CallbackBind<bnet::VCCS::Catalog::ItemCallback, BSCreationClubManager>(
                                                 *this, &BSCreationClubManager::OnGetVccsCatalogItemEntitlementList));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId,
                                    new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<unsigned int> &)>>(
                                        std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::VCCS::Catalog::GetItem");
            }
        }
    }
    return uirequestId;
}

void BSCreationClubManager::OnGetVccsCatalogItemEntitlementList(unsigned __int64 aOperationId,
                                                                bnet::UniquePtr<bnet::VCCS::Catalog::Item> &&aupResult,
                                                                bnet::BNetError aeErrorCode,
                                                                const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest =
            dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<unsigned int> &)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);

            BSTArray<unsigned int> entitlementIdList;
            if (eresult == BNET_SUCCESS && aupResult != nullptr) {
                auto fulfillments = aupResult->GetFulfillments();
                for (auto it = fulfillments.cbegin(); it != fulfillments.cend(); ++it) {
                    if (it->GetType() == bnet::VCCS::Fulfillment::DetailsType::Entitlement) {
                        int entitlementId = atoi(it->GetDeliverableId());
                        if (entitlementId != 0)
                            entitlementIdList.Add(static_cast<unsigned int>(entitlementId));
                    }
                }
            }

            if (prequest->callback)
                prequest->callback(eresult, aOperationId, entitlementIdList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

BNetResult BSCreationClubManager::GetBundleChildCreations(const char *apCatalogItemId, BSTArray<BSCreation> &arCreationsOut) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arCreationsOut.Clear(true);

    if (IsPlatformInitialized()) {
        if (!BSstrempty(apCatalogItemId)) {
            BSTArray<unsigned int> entitlementIdList;
            eresult = GetVccsCatalogItemEntitlementList(apCatalogItemId, entitlementIdList);
            if (eresult == BNET_SUCCESS) {
                if (entitlementIdList.QSize() > 0) {
                    BSTArray<BSCreation> creations;
                    eresult = GetCreationsListFromVccsEntitlements(entitlementIdList, creations);
                    if (eresult == BNET_SUCCESS) {
                        for (auto it = creations.begin(); it != creations.end(); ++it) {
                            // A bundle does not count as a child of another.
                            if (!it->IsBundle())
                                arCreationsOut.Add(*it);
                        }
                    }
                }
            }
        }
    }
    return eresult;
}

unsigned __int64 BSCreationClubManager::GetBundleChildCreationsAsync(
    const char *apCatalogItemId, std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)> aCallback) {
    unsigned __int64 uirequestId =
        GetVccsCatalogItemEntitlementListAsync(apCatalogItemId, [=](BNetResult aeResult, unsigned __int64 auiOriginalRequestId,
                                                                    const BSTArray<unsigned int> &arEntitlementIdList) {
            if (aeResult == BNET_SUCCESS && arEntitlementIdList.QSize() != 0) {
                GetCreationsListFromVccsEntitlementsAsync(
                    arEntitlementIdList, [=](BNetResult aeResult, unsigned __int64 auiRequestId, const BSTArray<BSCreation> &arCreations) {
                        BSTArray<BSCreation> creations;
                        if (aeResult == BNET_SUCCESS) {
                            for (auto it = arCreations.begin(); it != arCreations.end(); ++it) {
                                if (!it->IsBundle())
                                    creations.Add(*it);
                            }
                        }
                        if (aCallback)
                            aCallback(aeResult, auiOriginalRequestId, creations);
                    });
            } else {
                if (aCallback)
                    aCallback(aeResult, auiOriginalRequestId, BSTArray<BSCreation>());
            }
        });
    return uirequestId;
}

BNetResult BSCreationClubManager::CreateCreation(const BSCreation &arCreation, BSString &arContentIdOut) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arContentIdOut = "";

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId =
            CreateCreationAsync(arCreation, [&](BNetResult aeResult, unsigned __int64 auiRequestId, const char *apContentId) {
                eresult = aeResult;

                if (aeResult == BNET_SUCCESS)
                    arContentIdOut = apContentId;
            });
        if (uirequestId != bnet::INVALID_OPERATION_ID)
            pParent->FlushRequest(uirequestId);
        else
            eresult = BNET_INVALID_REQUEST_ID;
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSCreationClubManager::CreateCreationAsync(const BSCreation &arCreation,
                                                            std::function<void(BNetResult, unsigned __int64, const char *)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        bnet::UgcCreationInfo ugcCreationInfo(arCreation.QTitle(), arCreation.QDescription(), GetBDKPlatform(arCreation.QPlatform()));
        ugcCreationInfo.SetProductName(GetProductName());
        ugcCreationInfo.SetCreationClubContent(true);
        ugcCreationInfo.SetCreationClubAuthorEmail(arCreation.QAuthorEmail());

        BSTArray<BSString> categories;
        arCreation.GetCategories(categories);
        for (auto it = categories.begin(); it != categories.end(); ++it)
            ugcCreationInfo.AddCategory(it->QString());

        ugcCreationInfo.SetIsBundle(arCreation.IsBundle());

        bnet::AsyncOperationProxy asyncProxy = bnet::Ugc::Create(
            pAccountManager->GetBNetUser(), ugcCreationInfo,
            bnet::CallbackBind<bnet::Ugc::CreationCallback, BSCreationClubManager>(*this, &BSCreationClubManager::OnCreateCreation));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const char *)>>(
                                                 std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::Create");
        }
    }
    return uirequestId;
}

void BSCreationClubManager::OnCreateCreation(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcCreationResult> &&aupResult,
                                             bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const char *)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);
            if (prequest->callback) {
                if (eresult == BNET_SUCCESS && aupResult != nullptr)
                    prequest->callback(eresult, aOperationId, aupResult->GetDocumentId());
                else
                    prequest->callback(eresult, aOperationId, "");
            }
        }
        pParent->DeleteRequest(aOperationId);
    }
}

BNetResult BSCreationClubManager::UpdateCreation(const BSCreation &arCreation) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId =
            UpdateCreationAsync(arCreation, [&](BNetResult aeResult, unsigned __int64 auiRequestId) { eresult = aeResult; });
        if (uirequestId != bnet::INVALID_OPERATION_ID)
            pParent->FlushRequest(uirequestId);
        else
            eresult = BNET_INVALID_REQUEST_ID;
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSCreationClubManager::UpdateCreationAsync(const BSCreation &arCreation,
                                                            std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        bnet::UgcEditInfo ugcEditInfo;
        ugcEditInfo.SetTitle(arCreation.QTitle());
        ugcEditInfo.SetDescription(arCreation.QDescription());
        ugcEditInfo.AddPublicPlatform(GetBDKPlatform(arCreation.QPlatform()));

        BSTArray<BSString> categories;
        arCreation.GetCategories(categories);
        for (const BSString &category : categories)
            ugcEditInfo.AddCategory(category.QString());

        bnet::AsyncOperationProxy asyncProxy = bnet::Ugc::EditContent(
            pAccountManager->GetBNetUser(), arCreation.QContentIdString(), ugcEditInfo,
            bnet::CallbackBind<bnet::Ugc::VoidCallback, BSCreationClubManager>(*this, &BSCreationClubManager::OnUpdateCreation));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(std::move(asyncProxy),
                                                                                                                   std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::EditContent");
        }
    }
    return uirequestId;
}

void BSCreationClubManager::OnUpdateCreation(unsigned __int64 aOperationId, bnet_std::void_t &&aVoid, bnet::BNetError aeErrorCode,
                                             const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);
            if (prequest->callback)
                prequest->callback(eresult, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

BNetResult BSCreationClubManager::DeleteCreation(const char *apContentId) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId =
            DeleteCreationAsync(apContentId, [&](BNetResult aeResult, unsigned __int64 auiRequestId) { eresult = aeResult; });
        if (uirequestId != bnet::INVALID_OPERATION_ID)
            pParent->FlushRequest(uirequestId);
        else
            eresult = BNET_INVALID_REQUEST_ID;
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSCreationClubManager::DeleteCreationAsync(const char *apContentId,
                                                            std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        if (!BSstrempty(apContentId)) {
            bnet::AsyncOperationProxy asyncProxy = bnet::Ugc::Delete(
                pAccountManager->GetBNetUser(), apContentId,
                bnet::CallbackBind<bnet::Ugc::VoidCallback, BSCreationClubManager>(*this, &BSCreationClubManager::OnDeleteCreation));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(
                                                     std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::Delete");
            }
        }
    }
    return uirequestId;
}

void BSCreationClubManager::OnDeleteCreation(unsigned __int64 aOperationId, bnet_std::void_t &&aVoid, bnet::BNetError aeErrorCode,
                                             const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);
            if (prequest->callback)
                prequest->callback(eresult, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

BNetResult BSCreationClubManager::GetAuthoredCreationsList(BSTArray<BSCreation> &arCreationsOut) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arCreationsOut.Clear(true);

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId =
            GetAuthoredCreationsListAsync([&](BNetResult aeResult, unsigned __int64 auiRequestId, const BSTArray<BSCreation> &arCreations) {
                eresult = aeResult;

                if (aeResult == BNET_SUCCESS)
                    arCreations.CopyTo(arCreationsOut);
            });
        if (uirequestId != bnet::INVALID_OPERATION_ID)
            pParent->FlushRequest(uirequestId);
        else
            eresult = BNET_INVALID_REQUEST_ID;
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSCreationClubManager::GetAuthoredCreationsListAsync(
    std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        BSSearchParams searchParams;
        searchParams.SetCount((pParent->IsEditor() ? uiEditorNumSearchResults : uiDefaultNumSearchResults).Int());

        bnet::UgcBrowseSelfInfo browseInfo(GetBDKSortType(searchParams.QSearchOrder()), GetBDKSortOrder(searchParams.QSearchOrder()),
                                           searchParams.QPage(), searchParams.QCount());
        browseInfo.SetProduct(GetProductName());
        browseInfo.SetCreationClubContent(true);
        if (!pParent->IsEditor())
            browseInfo.SetPlatform(bnet::GetCurrentPlatform());

        bnet::AsyncOperationProxy asyncProxy =
            bnet::Ugc::ListAuthoredContent(pAccountManager->GetBNetUser(), browseInfo,
                                           bnet::CallbackBind<bnet::Ugc::PagedContentListCallback, BSCreationClubManager>(
                                               *this, &BSCreationClubManager::OnGetAuthoredCreationsList));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId,
                                new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)>>(
                                    std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::ListAuthoredContent");
        }
    }
    return uirequestId;
}

void BSCreationClubManager::OnGetAuthoredCreationsList(unsigned __int64 aOperationId,
                                                       bnet::UniquePtr<bnet::UgcPagedContentListResult> &&aupResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest =
            dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);
            BSTArray<BSCreation> creationsList;
            if (eresult == BNET_SUCCESS && aupResult != nullptr && aupResult->GetContents() != nullptr) {
                for (auto it = aupResult->GetContents()->cbegin(); it != aupResult->GetContents()->cend(); ++it) {
                    creationsList.Add(BSCreation(*it));
                }
            }
            if (prequest->callback)
                prequest->callback(eresult, aOperationId, creationsList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

}  // namespace BSPlatform
