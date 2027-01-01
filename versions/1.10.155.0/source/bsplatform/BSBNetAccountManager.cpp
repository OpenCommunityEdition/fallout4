#include "bscore/bsstring.h"
#include "bscore/bstarrayalg.h"
#include "bsplatform/bsasyncrequest.h"
#include "bsplatform/bsbdkhelpers.h"
#include "bsplatform/bsbethesdaplatform.h"
#include "bsplatform/bsbnetaccountinfo.h"
#include "bsplatform/bsbnetaccountmanager.h"
#include "bsplatform/bsbnetlogger.h"
#include "bsplatform/bsentitlement.h"
#include "bsplatform/bslegaldocument.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/account/account.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/account/accountauthenticationstatus.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/account/accountcallback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/account/accountlinkingresult.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/account/accountquickcreationinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/account/accountresult.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/account/cdpaccesstoken.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/account/externalaccountinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/asyncoperationproxy.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callbackbind.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/country.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/entitlements/entitlements.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/entitlements/entitlementsitem.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/externalauthinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/typetraits/typetraits.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/language.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/legal/legal.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/legal/legaldocument.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/network/httpresponseinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/user.h"

namespace BSPlatform {

BSBNetAccountManager::BSBNetAccountManager(BSBethesdaPlatform *apParent) : pParent(apParent), iEntitlementsProductId(0) {}

BSBNetAccountManager::~BSBNetAccountManager() {
    Shutdown();
}

void BSBNetAccountManager::Initialize(int aiEntitlementsProductId) {
    iEntitlementsProductId = aiEntitlementsProductId;
    upUser.reset();
}

void BSBNetAccountManager::Shutdown() {
    iEntitlementsProductId = 0;
    upUser.reset();
}

void BSBNetAccountManager::Update() {}

bool BSBNetAccountManager::IsPlatformInitialized() const {
    return pParent && pParent->IsInitialized();
}

bool BSBNetAccountManager::IsLoggedIn(bool abValidateCDP) const {
    bool bloggedIn = false;

    if (IsPlatformInitialized() && upUser != nullptr) {
        const char *pusername = upUser->GetUsername();
        const char *paccessTokenBEAM = upUser->GetAccessToken().GetToken();
        const char *paccessTokenCDP = upUser->GetCdpAccessToken().GetToken();

        if (!BSstrempty(pusername) && !BSstrempty(paccessTokenBEAM)) {
            if (abValidateCDP)
                bloggedIn = !BSstrempty(paccessTokenCDP);
            else
                bloggedIn = true;
        }
    }
    return bloggedIn;
}

BNetResult BSBNetAccountManager::Login(const char *apUsername, const char *apPassword) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    upUser.reset();

    if (IsPlatformInitialized()) {
        unsigned __int64 uirequestId =
            LoginAsync(apUsername, apPassword,
                       std::bind(&BSBNetAccountManager::LoginSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_INITIALIZED;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::LoginAsync(const char *apUsername, const char *apPassword,
                                                  std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    upUser.reset();

    if (IsPlatformInitialized()) {
        if (IsValidUsernameCharacters(apUsername) && IsValidPasswordCharacters(apPassword)) {
            bnet::AsyncOperationProxy asyncProxy = bnet::Account::CredentialsAuthenticate(
                apUsername, apPassword,
                bnet::CallbackBind<bnet::AccountCallback, BSBNetAccountManager>(*this, &BSBNetAccountManager::OnAuthenticate));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(
                                                     std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Account::CredentialsAuthenticate");
            }
        } else {
            if (aCallback)
                aCallback(BNET_INVALID_CREDENTIALS, uirequestId);
        }
    }
    return uirequestId;
}

BNetResult BSBNetAccountManager::LoginSteam(unsigned char *apAppTicket, unsigned __int64 auiTicketSize) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    upUser.reset();

    if (IsPlatformInitialized()) {
        unsigned __int64 uirequestId = LoginSteamAsync(
            apAppTicket, auiTicketSize,
            std::bind(&BSBNetAccountManager::LoginSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_INITIALIZED;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::LoginSteamAsync(unsigned char *apAppTicket, unsigned __int64 auiTicketSize,
                                                       std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    upUser.reset();

    if (IsPlatformInitialized()) {
        if (apAppTicket && auiTicketSize > 0) {
            bnet::AsyncOperationProxy asyncProxy = bnet::Account::ExternalAuthenticate(
                bnet::SteamExternalAuthInfo(apAppTicket, auiTicketSize),
                bnet::CallbackBind<bnet::AccountCallback, BSBNetAccountManager>(*this, &BSBNetAccountManager::OnAuthenticate));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(
                                                     std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Account::ExternalAuthenticate");
            }
        }
    }
    return uirequestId;
}

BNetResult BSBNetAccountManager::LoginPS4() {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    upUser.reset();

    if (IsPlatformInitialized()) {
        unsigned __int64 uirequestId = LoginPS4Async(
            std::bind(&BSBNetAccountManager::LoginSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_INITIALIZED;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::LoginPS4Async(std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    upUser.reset();
    return uirequestId;
}

BNetResult BSBNetAccountManager::LoginXboxOne() {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    upUser.reset();

    if (IsPlatformInitialized()) {
        unsigned __int64 uirequestId = LoginXboxOneAsync(
            std::bind(&BSBNetAccountManager::LoginSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_INITIALIZED;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::LoginXboxOneAsync(std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    upUser.reset();
    return uirequestId;
}

void BSBNetAccountManager::OnAuthenticate(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::AccountResult> &&aspResult,
                                          bnet::BNetError aeErrorCode, const bnet::AccountAuthenticationStatus &arAuthenticationStatus) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arAuthenticationStatus);

    upUser.reset();

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);

            if (aspResult != nullptr && aspResult->GetUser())
                upUser = aspResult->MoveUser();

            if (upUser != nullptr) {
                pParent->RefreshBNetEntitlementsAsync(nullptr);
                pParent->BizIntEventManager.HandleBNetLogin(upUser->GetId());
            }

            if (prequest->callback)
                prequest->callback(eresult, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSBNetAccountManager::LoginSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSBNetAccountManager::Logout() {
    LogLocalOnlyMessage("BSPlatform: BSBNetAccountManager::Logout() called");

    pParent->BizIntEventManager.HandleBNetLogout();
    upUser.reset();
    return BNET_SUCCESS;
}

BNetResult BSBNetAccountManager::GetFirstPartyEmailAndCountryCode(BSString &arEmailAddressOut, BSString &arCountryCodeOut) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arEmailAddressOut = "";
    arCountryCodeOut = "";

    if (IsPlatformInitialized()) {
        unsigned __int64 uirequestId = GetFirstPartyEmailAndCountryCodeAsync(
            [&](BNetResult aeResult, unsigned __int64 auiRequestId, const char *apEmailAddress, const char *apCountryCode) {
                eresult = aeResult;

                if (aeResult == BNET_SUCCESS) {
                    arEmailAddressOut = apEmailAddress;
                    arCountryCodeOut = apCountryCode;
                }
            });
        if (uirequestId != bnet::INVALID_OPERATION_ID)
            pParent->FlushRequest(uirequestId);
        else
            eresult = BNET_INVALID_REQUEST_ID;
    } else {
        eresult = BNET_NOT_INITIALIZED;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::GetFirstPartyEmailAndCountryCodeAsync(
    std::function<void(BNetResult, unsigned __int64, const char *, const char *)> aCallback) {
    return bnet::INVALID_OPERATION_ID;
}

void BSBNetAccountManager::OnGetFirstPartyEmailAndCountryCode(unsigned __int64 aOperationId,
                                                              bnet::UniquePtr<bnet::ExternalAccountInfo> &&aupResult,
                                                              bnet::BNetError aeErrorCode,
                                                              const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest =
            dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const char *, const char *)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);

            const char *pEmailAddress = "";
            const char *pCountryCode = "";

            if (eresult == BNET_SUCCESS && aupResult != nullptr) {
                pEmailAddress = aupResult->GetEmail();

                auto country = aupResult->GetCountry();
                if (country.HasData())
                    pCountryCode = bnet::CountryEnumToString(*country);
            }

            if (prequest->callback)
                prequest->callback(eresult, aOperationId, pEmailAddress, pCountryCode);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

BNetResult BSBNetAccountManager::CreateQuickAccount(const BSBNetAccountInfo &arAccountInfo) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    upUser.reset();

    if (IsPlatformInitialized()) {
        unsigned __int64 uirequestId =
            CreateQuickAccountAsync(arAccountInfo, std::bind(&BSBNetAccountManager::CreateQuickAccountSyncCallback, this,
                                                             std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_INITIALIZED;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::CreateQuickAccountAsync(const BSBNetAccountInfo &arAccountInfo,
                                                               std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    upUser.reset();

    if (IsPlatformInitialized()) {
        if (arAccountInfo.ValidForQuickCreate()) {
            bnet::AccountQuickCreationInfo accountInfo(arAccountInfo.QEmailAddress(), bnet::CountryStringToEnum(pParent->GetCountryCode()),
                                                       bnet::LanguageStringToEnum(pParent->GetLanguageCode()), arAccountInfo.QNewsOptIn(),
                                                       arAccountInfo.QCoppaCompliant());

            const char *pusername = arAccountInfo.QUsername();
            if (!BSstrempty(pusername))
                accountInfo.SetUsername(pusername);

            BSTArray<int> acceptedDocuments;
            arAccountInfo.GetAcceptedLegalDocuments(acceptedDocuments);
            for (unsigned int i = 0; i < acceptedDocuments.QSize(); ++i)
                accountInfo.AddAcceptedLegalDocument(acceptedDocuments[i]);

            bnet::AsyncOperationProxy asyncProxy = bnet::Account::QuickCreate(
                accountInfo, bnet::CallbackBind<bnet::AccountCallback, BSBNetAccountManager>(*this, &BSBNetAccountManager::OnQuickCreate));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(
                                                     std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Account::QuickCreate");
            }
        }
    }
    return uirequestId;
}

void BSBNetAccountManager::OnQuickCreate(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::AccountResult> &&aspResult,
                                         bnet::BNetError aeErrorCode, const bnet::AccountAuthenticationStatus &arAuthenticationStatus) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arAuthenticationStatus);

    upUser.reset();

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);

            if (aspResult != nullptr && aspResult->GetUser())
                upUser = aspResult->MoveUser();

            if (prequest->callback)
                prequest->callback(eresult, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSBNetAccountManager::CreateQuickAccountSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSBNetAccountManager::IsAccountLinkable() {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsPlatformInitialized()) {
        unsigned __int64 uirequestId = IsAccountLinkableAsync(
            std::bind(&BSBNetAccountManager::IsAccountLinkableSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_INITIALIZED;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::IsAccountLinkableAsync(std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn(true)) {
        bnet::AsyncOperationProxy asyncProxy = bnet::Account::IsAccountLinkable(
            *upUser, bnet::STEAM,
            bnet::CallbackBind<bnet::AccountBoolCallback, BSBNetAccountManager>(*this, &BSBNetAccountManager::OnIsAccountLinkable));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(std::move(asyncProxy),
                                                                                                                   std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Account::IsAccountLinkable");
        }
    }
    return uirequestId;
}

void BSBNetAccountManager::OnIsAccountLinkable(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode,
                                               const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult;

            if (aeErrorCode == bnet::BNetError::Success)
                eresult = abResult ? BNET_BEAM_ACCOUNT_LINKABLE : BNET_BEAM_ACCOUNT_NOT_LINKABLE;
            else
                eresult = GetBNetResult(aeErrorCode);

            if (prequest->callback)
                prequest->callback(eresult, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSBNetAccountManager::IsAccountLinkableSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSBNetAccountManager::LinkSteam(unsigned char *apAppTicket, unsigned __int64 auiTicketSize) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn(false)) {
        unsigned __int64 uirequestId = LinkSteamAsync(
            apAppTicket, auiTicketSize,
            std::bind(&BSBNetAccountManager::LinkSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::LinkSteamAsync(unsigned char *apAppTicket, unsigned __int64 auiTicketSize,
                                                      std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn(false)) {
        if (apAppTicket && auiTicketSize > 0) {
            bnet::AsyncOperationProxy asyncProxy = bnet::Account::LinkAccount(
                *upUser, bnet::SteamExternalAuthInfo(apAppTicket, auiTicketSize),
                bnet::CallbackBind<bnet::AccountLinkingCallback, BSBNetAccountManager>(*this, &BSBNetAccountManager::OnLinkAccount));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(
                                                     std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Account::LinkAccount");
            }
        }
    }
    return uirequestId;
}

BNetResult BSBNetAccountManager::LinkPS4() {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn(false)) {
        unsigned __int64 uirequestId =
            LinkPS4Async(std::bind(&BSBNetAccountManager::LinkSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::LinkPS4Async(std::function<void(BNetResult, unsigned __int64)> aCallback) {
    return bnet::INVALID_OPERATION_ID;
}

BNetResult BSBNetAccountManager::LinkXboxOne() {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn(false)) {
        unsigned __int64 uirequestId = LinkXboxOneAsync(
            std::bind(&BSBNetAccountManager::LinkSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::LinkXboxOneAsync(std::function<void(BNetResult, unsigned __int64)> aCallback) {
    return bnet::INVALID_OPERATION_ID;
}

void BSBNetAccountManager::OnLinkAccount(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::AccountLinkingResult> &&aspResult,
                                         bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);

            if (upUser != nullptr)
                pParent->RefreshFirstPartyEntitlementsAsync(nullptr);

            if (prequest->callback)
                prequest->callback(eresult, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSBNetAccountManager::LinkSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSBNetAccountManager::UnlinkSteam(const char *apPassword) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn(false)) {
        unsigned __int64 uirequestId = UnlinkSteamAsync(
            apPassword, std::bind(&BSBNetAccountManager::UnlinkSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::UnlinkSteamAsync(const char *apPassword,
                                                        std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn(false)) {
        if (!BSstrempty(apPassword)) {
            bnet::AsyncOperationProxy asyncProxy = bnet::Account::UnlinkAccount(
                *upUser, bnet::STEAM, apPassword,
                bnet::CallbackBind<bnet::AccountVoidCallback, BSBNetAccountManager>(*this, &BSBNetAccountManager::OnUnlinkAccount));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(
                                                     std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Account::UnlinkAccount");
            }
        }
    }
    return uirequestId;
}

BNetResult BSBNetAccountManager::UnlinkPS4(const char *apPassword) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn(false)) {
        unsigned __int64 uirequestId = UnlinkPS4Async(
            apPassword, std::bind(&BSBNetAccountManager::UnlinkSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::UnlinkPS4Async(const char *apPassword, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn(false)) {
        if (!BSstrempty(apPassword)) {
            bnet::AsyncOperationProxy asyncProxy = bnet::Account::UnlinkAccount(
                *upUser, bnet::ORBIS, apPassword,
                bnet::CallbackBind<bnet::AccountVoidCallback, BSBNetAccountManager>(*this, &BSBNetAccountManager::OnUnlinkAccount));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(
                                                     std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Account::UnlinkAccount");
            }
        }
    }
    return uirequestId;
}

BNetResult BSBNetAccountManager::UnlinkXboxOne(const char *apPassword) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn(false)) {
        unsigned __int64 uirequestId = UnlinkXboxOneAsync(
            apPassword, std::bind(&BSBNetAccountManager::UnlinkSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::UnlinkXboxOneAsync(const char *apPassword,
                                                          std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn(false)) {
        if (!BSstrempty(apPassword)) {
            bnet::AsyncOperationProxy asyncProxy = bnet::Account::UnlinkAccount(
                *upUser, bnet::DURANGO, apPassword,
                bnet::CallbackBind<bnet::AccountVoidCallback, BSBNetAccountManager>(*this, &BSBNetAccountManager::OnUnlinkAccount));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(
                                                     std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Account::UnlinkAccount");
            }
        }
    }
    return uirequestId;
}

void BSBNetAccountManager::OnUnlinkAccount(unsigned __int64 aOperationId, bnet_std::void_t &&aVoid, bnet::BNetError aeErrorCode,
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

void BSBNetAccountManager::UnlinkSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSBNetAccountManager::VerifyLink(BNetPlatform aePlatform) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn(false)) {
        unsigned __int64 uirequestId = VerifyLinkAsync(aePlatform, std::bind(&BSBNetAccountManager::VerifyLinkSyncCallback, this,
                                                                             std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::VerifyLinkAsync(BNetPlatform aePlatform,
                                                       std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn(false)) {
        bnet::AuthScheme authScheme = bnet::STEAM;

        if (aePlatform == BNET_PS4)
            authScheme = bnet::ORBIS;
        else if (aePlatform == BNET_XB1)
            authScheme = bnet::DURANGO;

        bnet::AsyncOperationProxy asyncProxy = bnet::Account::VerifyLink(
            *upUser, authScheme,
            bnet::CallbackBind<bnet::AccountBoolCallback, BSBNetAccountManager>(*this, &BSBNetAccountManager::OnVerifyLink));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(std::move(asyncProxy),
                                                                                                                   std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Account::VerifyLink");
        }
    }
    return uirequestId;
}

void BSBNetAccountManager::OnVerifyLink(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode,
                                        const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult;

            if (aeErrorCode == bnet::BNetError::Success)
                eresult = abResult ? BNET_SUCCESS : BNET_ACCOUNT_NOT_LINKED;
            else
                eresult = GetBNetResult(aeErrorCode);

            if (prequest->callback)
                prequest->callback(eresult, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSBNetAccountManager::VerifyLinkSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSBNetAccountManager::RequestCode() {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsPlatformInitialized()) {
        unsigned __int64 uirequestId = RequestCodeAsync(
            std::bind(&BSBNetAccountManager::RequestCodeSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_INITIALIZED;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::RequestCodeAsync(std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn(true)) {
        bnet::AsyncOperationProxy asyncProxy = bnet::Account::AddFingerprint(
            *upUser, bnet::CallbackBind<bnet::AccountVoidCallback, BSBNetAccountManager>(*this, &BSBNetAccountManager::OnAddFingerprint));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(std::move(asyncProxy),
                                                                                                                   std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Account::AddFingerprint");
        }
    }
    return uirequestId;
}

void BSBNetAccountManager::OnAddFingerprint(unsigned __int64 aOperationId, bnet_std::void_t &&aVoid, bnet::BNetError aeErrorCode,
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

void BSBNetAccountManager::RequestCodeSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSBNetAccountManager::VerifyCode(const char *apOTPCode) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsPlatformInitialized()) {
        unsigned __int64 uirequestId = VerifyCodeAsync(apOTPCode, std::bind(&BSBNetAccountManager::VerifyCodeSyncCallback, this,
                                                                            std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_INITIALIZED;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::VerifyCodeAsync(const char *apOTPCode, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn(true)) {
        if (!BSstrempty(apOTPCode)) {
            bnet::AsyncOperationProxy asyncProxy = bnet::Account::VerifyFingerprint(
                *upUser, apOTPCode,
                bnet::CallbackBind<bnet::AccountBoolCallback, BSBNetAccountManager>(*this, &BSBNetAccountManager::OnVerifyFingerprint));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(
                                                     std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Account::VerifyFingerprint");
            }
        }
    }
    return uirequestId;
}

void BSBNetAccountManager::OnVerifyFingerprint(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode,
                                               const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult;

            if (abResult && aeErrorCode == bnet::BNetError::Success)
                eresult = BNET_SUCCESS;
            else
                eresult = GetBNetResult(aeErrorCode);

            if (prequest->callback)
                prequest->callback(eresult, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSBNetAccountManager::VerifyCodeSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSBNetAccountManager::GetLegalDocumentsList(bool abDownloadContent, BSTArray<BSLegalDocument> &arDocumentList) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arDocumentList.Clear(true);

    if (IsPlatformInitialized()) {
        unsigned __int64 uirequestId = GetLegalDocumentsListAsync(
            abDownloadContent, std::bind(&BSBNetAccountManager::GetLegalDocumentsListSyncCallback, this, std::placeholders::_1,
                                         std::placeholders::_2, std::placeholders::_3, &eresult, &arDocumentList));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_INITIALIZED;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::GetLegalDocumentsListAsync(
    bool abDownloadContent, std::function<void(BNetResult, unsigned __int64, const BSTArray<BSLegalDocument> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsPlatformInitialized()) {
        bnet::AsyncOperationProxy asyncProxy =
            bnet::Legal::ListLegalDocuments(bnet::LanguageStringToEnum(pParent->GetLanguageCode()), "TXT",
                                            bnet::CountryStringToEnum(pParent->GetCountryCode()), abDownloadContent,
                                            bnet::CallbackBind<bnet::Legal::DocumentListCallback, BSBNetAccountManager>(
                                                *this, &BSBNetAccountManager::OnListLegalDocuments));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId,
                                new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSLegalDocument> &)>>(
                                    std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Legal::ListLegalDocuments");
        }
    }
    return uirequestId;
}

BNetResult BSBNetAccountManager::GetUnacceptedLegalDocumentsList(BSTArray<BSLegalDocument> &arDocumentList) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arDocumentList.Clear(true);

    if (IsLoggedIn(false)) {
        unsigned __int64 uirequestId = GetUnacceptedLegalDocumentsListAsync(
            std::bind(&BSBNetAccountManager::GetLegalDocumentsListSyncCallback, this, std::placeholders::_1, std::placeholders::_2,
                      std::placeholders::_3, &eresult, &arDocumentList));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::GetUnacceptedLegalDocumentsListAsync(
    std::function<void(BNetResult, unsigned __int64, const BSTArray<BSLegalDocument> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn(false)) {
        bnet::AsyncOperationProxy asyncProxy =
            bnet::Legal::ListUnacceptedLegalDocuments(GetBNetUser(), bnet::LanguageStringToEnum(pParent->GetLanguageCode()), "TXT",
                                                      bnet::CountryStringToEnum(pParent->GetCountryCode()), true,
                                                      bnet::CallbackBind<bnet::Legal::DocumentListCallback, BSBNetAccountManager>(
                                                          *this, &BSBNetAccountManager::OnListLegalDocuments));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId,
                                new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSLegalDocument> &)>>(
                                    std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Legal::ListUnacceptedLegalDocuments");
        }
    }
    return uirequestId;
}

void BSBNetAccountManager::OnListLegalDocuments(unsigned __int64 aOperationId,
                                                bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5>> &&aspResult,
                                                bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest =
            dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSLegalDocument> &)>> *>(
                prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);

            BSTArray<BSLegalDocument> documentList;
            if (aspResult != nullptr && eresult == BNET_SUCCESS) {
                for (auto it = aspResult->cbegin(); it != aspResult->cend(); ++it)
                    documentList.Add(BSLegalDocument(*it));

                QuickSort(documentList, [](const BSLegalDocument &arItem1, const BSLegalDocument &arItem2) -> int {
                    BSLegalDocument::DocumentType docType1 = arItem1.QType();
                    BSLegalDocument::DocumentType docType2 = arItem2.QType();

                    return docType1 < docType2 ? -1 : docType1 > docType2;
                });
            }

            if (prequest->callback)
                prequest->callback(eresult, aOperationId, documentList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSBNetAccountManager::GetLegalDocumentsListSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId,
                                                             const BSTArray<BSLegalDocument> &arDocumentList, BNetResult *apResultOut,
                                                             BSTArray<BSLegalDocument> *apDocumentListOut) {
    if (apResultOut)
        *apResultOut = aeResult;

    if (apDocumentListOut && aeResult == BNET_SUCCESS)
        arDocumentList.CopyTo(*apDocumentListOut);
}

BNetResult BSBNetAccountManager::AcceptLegalDocument(int aiDocumentId) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn(false)) {
        unsigned __int64 uirequestId =
            AcceptLegalDocumentAsync(aiDocumentId, std::bind(&BSBNetAccountManager::AcceptLegalDocumentSyncCallback, this,
                                                             std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::AcceptLegalDocumentAsync(int aiDocumentId,
                                                                std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn(false)) {
        bnet::AsyncOperationProxy asyncProxy = bnet::Legal::AcceptLegalDocument(
            *upUser, aiDocumentId,
            bnet::CallbackBind<bnet::Legal::BoolCallback, BSBNetAccountManager>(*this, &BSBNetAccountManager::OnAcceptLegalDocument));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(std::move(asyncProxy),
                                                                                                                   std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Legal::AcceptLegalDocument");
        }
    }
    return uirequestId;
}

void BSBNetAccountManager::OnAcceptLegalDocument(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode,
                                                 const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult;

            if (abResult && aeErrorCode == bnet::BNetError::Success)
                eresult = BNET_SUCCESS;
            else
                eresult = GetBNetResult(aeErrorCode);

            if (prequest->callback)
                prequest->callback(eresult, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSBNetAccountManager::AcceptLegalDocumentSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSBNetAccountManager::GetEntitlementsList(BSTArray<BSEntitlement> &arEntitlementsList) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arEntitlementsList.Clear(true);

    if (IsLoggedIn(false)) {
        unsigned __int64 uirequestId =
            GetEntitlementsListAsync(std::bind(&BSBNetAccountManager::GetEntitlementsListSyncCallback, this, std::placeholders::_1,
                                               std::placeholders::_2, std::placeholders::_3, &eresult, &arEntitlementsList));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSBNetAccountManager::GetEntitlementsListAsync(
    std::function<void(BNetResult, unsigned __int64, const BSTArray<BSEntitlement> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn(false)) {
        bnet::AsyncOperationProxy asyncProxy =
            bnet::Entitlements::List(*upUser, iEntitlementsProductId,
                                     bnet::CallbackBind<bnet::Entitlements::ItemListCallback, BSBNetAccountManager>(
                                         *this, &BSBNetAccountManager::OnListEntitlements));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId,
                                new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSEntitlement> &)>>(
                                    std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Entitlements::List");
        }
    }
    return uirequestId;
}

void BSBNetAccountManager::OnListEntitlements(unsigned __int64 aOperationId,
                                              bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item>> &&aspResult,
                                              bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSEntitlement> &)>> *>(
            prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);

            BSTArray<BSEntitlement> entitlementsList;
            if (aspResult != nullptr && eresult == BNET_SUCCESS) {
                for (auto it = aspResult->cbegin(); it != aspResult->cend(); ++it)
                    entitlementsList.Add(BSEntitlement(*it));
            }

            if (prequest->callback)
                prequest->callback(eresult, aOperationId, entitlementsList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSBNetAccountManager::GetEntitlementsListSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId,
                                                           const BSTArray<BSEntitlement> &arEntitlementsList, BNetResult *apResultOut,
                                                           BSTArray<BSEntitlement> *apEntitlementsListOut) {
    if (apResultOut)
        *apResultOut = aeResult;

    if (apEntitlementsListOut && aeResult == BNET_SUCCESS)
        arEntitlementsList.CopyTo(*apEntitlementsListOut);
}

bool BSBNetAccountManager::IsValidUsernameCharacters(const char *apUsername) const {
    // Besides ASCII letters, digits and some punctuation, the letters of Latin-1 and of Windows-1252 are valid, in UTF-8.
    bool bvalid = false;

    if (!BSstrempty(apUsername)) {
        bvalid = true;

        const unsigned char *pcharacter = reinterpret_cast<const unsigned char *>(apUsername);
        while (unsigned char ucode = *pcharacter) {
            if (ucode >= '0' && ucode <= '9') {
                ++pcharacter;
                continue;
            }

            if (ucode >= 'A' && ucode <= 'Z') {
                ++pcharacter;
                continue;
            }

            if (ucode >= 'a' && ucode <= 'z') {
                ++pcharacter;
                continue;
            }

            if (ucode == '+' || ucode == '-' || ucode == '.' || ucode == '_') {
                ++pcharacter;
                continue;
            }

            if (ucode == 0xC3) {
                ucode = pcharacter[1];
                if (ucode >= 0x80 && ucode <= 0xBF && ucode != 0xB7) {
                    pcharacter += 2;
                    continue;
                }
            } else if (ucode == 0xC5) {
                ucode = pcharacter[1];
                if (ucode == 0x92 || ucode == 0x93 || ucode == 0xA0 || ucode == 0xA1 || ucode == 0xB8 || ucode == 0xBD || ucode == 0xBE) {
                    pcharacter += 2;
                    continue;
                }
            }

            bvalid = false;
            break;
        }
    }
    return bvalid;
}

bool BSBNetAccountManager::IsValidPasswordCharacters(const char *apPassword) const {
    bool bvalid = false;

    if (!BSstrempty(apPassword)) {
        bvalid = true;

        const unsigned char *pcharacter = reinterpret_cast<const unsigned char *>(apPassword);
        while (unsigned char ucode = *pcharacter) {
            if (ucode >= '!' && ucode <= '~') {
                ++pcharacter;
                continue;
            }

            if (ucode == 0xC3) {
                ucode = pcharacter[1];
                if (ucode >= 0x80 && ucode <= 0xBF) {
                    pcharacter += 2;
                    continue;
                }
            } else if (ucode == 0xC5) {
                ucode = pcharacter[1];
                if (ucode == 0x92 || ucode == 0x93 || ucode == 0xA0 || ucode == 0xA1 || ucode == 0xB8 || ucode == 0xBD || ucode == 0xBE) {
                    pcharacter += 2;
                    continue;
                }
            }

            bvalid = false;
            break;
        }
    }
    return bvalid;
}

}  // namespace BSPlatform
