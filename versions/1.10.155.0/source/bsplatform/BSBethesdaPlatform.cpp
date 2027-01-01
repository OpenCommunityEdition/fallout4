#include <windows.h>
#include "bscore/bsautolock.h"
#include "bscore/bssafesleep.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bsmain/xinisetting.h"
#include "bsplatform/bsasyncrequest.h"
#include "bsplatform/bsbdkhelpers.h"
#include "bsplatform/bsbethesdaplatform.h"
#include "bsplatform/bsbethesdaplatform.local.h"
#include "bsplatform/bsbnetaccountinfo.h"
#include "bsplatform/bsbnetaccountmanager.h"
#include "bsplatform/bsbnetlogger.h"
#include "bsplatform/bscoreservicesmanager.h"
#include "bsplatform/bscreationclubmanager.h"
#include "bsplatform/bsmodsmanager.h"
#include "bssystem/bsstorage.h"
#include "game/gameenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/allocator.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/bnet.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/bneterror.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/bnetoption.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/bneterrorcallback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callbackbind.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callbackfactory.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/country.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/gateway.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/language.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/network/httpresponseinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/product.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/serverinfo.h"

namespace BSPlatform { void LogLocalOnlyMessage(const char *, ...); }
extern SettingT<INISettingCollection> sLanguage;
namespace BSPlatform {
bnet::Gateway::Environment ConvertBdk(EnvironmentType aeEnvironment);
void LogErrorToBNet(const BSErrorLogInfo &arLogInfo, const char *apMessage);
const char *GetBNetResultString(BNetResult aeResult);
const char *GetBNetResultUserMessage(BNetResult aeResult);
}
namespace {
unsigned int uBdkJobThreadCount = 6;
}

SettingT<INISettingCollection> bEnableBNetPlatform("bEnablePlatform:Bethesda.net", true);
SettingT<INISettingCollection> sBNetEnvironment("sEnvironment:Bethesda.net", "Auto");

namespace {

void OnBDKError(unsigned __int64 aOperationId, bnet::BNetErrorResult &&aErrorResult, bnet::BNetError aeErrorCode,
                const bnet::EmptyStatus &arEmptyStatus) {
    BSPlatform::BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, aErrorResult);
}

}  // namespace

namespace BSPlatform {

bnet::UniquePtr<bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>> BSTerminatedCallback::Clone() const {
    return bnet::CallbackFactory::Create<BSTerminatedCallback>(pBethesdaPlatform);
}

void BSTerminatedCallback::Call() {
    if (pBethesdaPlatform)
        pBethesdaPlatform->SetInitialized(false);
}

void BSBethesdaPlatform::InitSDM() {
    ::BSTSingletonSDM<BSBethesdaPlatform, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
}

void BSBethesdaPlatform::KillSDM() {
    QInstance().Shutdown();
    ::BSTSingletonSDM<BSBethesdaPlatform, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
}

BSBethesdaPlatform::BSBethesdaPlatform() :
    bEnablePlatform(false), bInitialized(false), bEditor(false), sCountryCode(""), sLanguageCode(""), pAccountManager(nullptr), pModsManager(nullptr), pCreationClubManager(nullptr),
    pCoreServicesManager(nullptr), pTerminatedCallback(nullptr) {
    pTerminatedCallback = new BSTerminatedCallback(this);
}

BSBethesdaPlatform::~BSBethesdaPlatform() {
    Shutdown();
    delete pTerminatedCallback;
}

void BSBethesdaPlatform::Initialize(bool abEditor, int aiIssuerId) {
    bEnablePlatform = bEnableBNetPlatform.Bool();
    bEditor = abEditor;

    if (bEnablePlatform && !bInitialized) {
        SetCountryCode(nullptr);
        SetLanguageCode(sLanguage.String());

        Environment.SetEnvironment(sBNetEnvironment.String(), true, bEditor, aiIssuerId);

        bnet::Product bnetProduct(Environment.QBeamKey(), "", "", "", "");
        bnetProduct.SetName("FALLOUT4");
        bnetProduct.SetShouldUseBeamAuth(true);
        bnetProduct.SetOAuthClientId(Environment.QOAuthId());
        bnetProduct.SetEventLoggingSecretKey(Environment.QLoggingKey());
        bnetProduct.SetEventLoggingProductId(Environment.QLoggingProductId());
        bnetProduct.EnableAutomaticMetricsLogging(false);

        bnet::ServerInfo bnetServers(bnet::Gateway(ConvertBdk(Environment.QEnvironment())));

        bnet::BNetOption bnetOptions(bnet::Allocator(malloc, free), nullptr, 4, false);
        bnetOptions.SetSystemEnabled(bnet::BNetServer::Cdp, true);
        bnetOptions.SetSystemEnabled(bnet::BNetServer::CMS, true);
        bnetOptions.SetSystemEnabled(bnet::BNetServer::Entitlements, true);
        bnetOptions.SetSystemEnabled(bnet::BNetServer::EventLogging, true);
        bnetOptions.SetSystemEnabled(bnet::BNetServer::Session, true);
        bnetOptions.SetSystemEnabled(bnet::BNetServer::Ugc, true);
        bnetOptions.SetSystemEnabled(bnet::BNetServer::VCCS, true);
        bnetOptions.SetJobThreadCount(uBdkJobThreadCount);
#ifdef BETAVERSION
        bnetOptions.SetLogFct(BSBNetLogger::BdkLoggerFn);
        bnetOptions.SetLogMinSeverity(bnet::LoggerSeverity::Trace);
#endif

        bnet::BNet::ErrorCode errorCode = bnet::BNet::Initialize(
            bnetProduct, bnet::LanguageStringToEnum(GetLanguageCode()), bnetServers, *pTerminatedCallback,
            bnet::MakeCallback<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>>(OnBDKError), bnetOptions);
        if (errorCode == bnet::BNet::Success) {
            SetInitialized(true);

            if (!pAccountManager) {
                pAccountManager = new BSBNetAccountManager(this);
                if (pAccountManager)
                    pAccountManager->Initialize(Environment.QEntitlementsProductId());
            }

            if (!pModsManager) {
                pModsManager = new BSModsManager(this, pAccountManager);
                if (pModsManager)
                    pModsManager->Initialize();
            }

            if (!pCreationClubManager) {
                pCreationClubManager = new BSCreationClubManager(this, pAccountManager);
                if (pCreationClubManager)
                    pCreationClubManager->Initialize();
            }

            if (!pCoreServicesManager) {
                pCoreServicesManager = new BSCoreServicesManager(this);
                if (pCoreServicesManager)
                    pCoreServicesManager->Initialize(Environment.QMotdProductId());
            }

            BizIntEventManager.HandleBNetInitialize();
        }
    }
}

void BSBethesdaPlatform::Shutdown() {
    BizIntEventManager.HandleBNetShutdown();

    if (pCoreServicesManager)
        pCoreServicesManager->Shutdown();

    if (pCreationClubManager)
        pCreationClubManager->Shutdown();

    if (pModsManager)
        pModsManager->Shutdown();

    if (pAccountManager)
        pAccountManager->Shutdown();

    bnet::BNet::Terminate();

    delete pCoreServicesManager;
    pCoreServicesManager = nullptr;

    delete pCreationClubManager;
    pCreationClubManager = nullptr;

    delete pModsManager;
    pModsManager = nullptr;

    delete pAccountManager;
    pAccountManager = nullptr;
}

void BSBethesdaPlatform::Update() {
    if (bEnablePlatform && bInitialized) {
        bnet::BNet::Pump();
        if (pAccountManager)
            pAccountManager->Update();
        if (pModsManager)
            pModsManager->Update();
        if (pCreationClubManager)
            pCreationClubManager->Update();
        if (pCoreServicesManager)
            pCoreServicesManager->Update();
    }
}

bool BSBethesdaPlatform::IsLoggedIn(bool abValidateCDP) const {
    if (bEnablePlatform && bInitialized && pAccountManager)
        return pAccountManager->IsLoggedIn(abValidateCDP);
    return false;
}

BNetResult BSBethesdaPlatform::Login(const char *apUsername, const char *apPassword) {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->Login(apUsername, apPassword);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::LoginAsync(const char *apUsername, const char *apPassword, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pAccountManager)
            uirequestId = pAccountManager->LoginAsync(apUsername, apPassword, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::LoginSteam(unsigned char *apAppTicket, unsigned __int64 auiTicketSize) {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->LoginSteam(apAppTicket, auiTicketSize);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::LoginSteamAsync(unsigned char *apAppTicket, unsigned __int64 auiTicketSize, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pAccountManager)
            uirequestId = pAccountManager->LoginSteamAsync(apAppTicket, auiTicketSize, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::LoginPS4() {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->LoginPS4();
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::LoginPS4Async(std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pAccountManager)
            uirequestId = pAccountManager->LoginPS4Async(aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::LoginXboxOne() {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->LoginXboxOne();
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::LoginXboxOneAsync(std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pAccountManager)
            uirequestId = pAccountManager->LoginXboxOneAsync(aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::Logout() {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->Logout();
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

bool BSBethesdaPlatform::GetDefaultNewsOptIn() const {
    bool bresult = false;
    if (!sCountryCode.IsEmpty()) {
        if (BSstricmp(sCountryCode, bnet::CountryEnumToString(bnet::Country::UNITED_STATES)) == 0 ||
            BSstricmp(sCountryCode, bnet::CountryEnumToString(bnet::Country::BRAZIL)) == 0 ||
            BSstricmp(sCountryCode, bnet::CountryEnumToString(bnet::Country::RUSSIA)) == 0 ||
            BSstricmp(sCountryCode, bnet::CountryEnumToString(bnet::Country::TURKEY)) == 0)
            bresult = true;
    }
    return bresult;
}

BNetResult BSBethesdaPlatform::CreateQuickAccount(const BSBNetAccountInfo &arAccountInfo) {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->CreateQuickAccount(arAccountInfo);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::CreateQuickAccountAsync(const BSBNetAccountInfo &arAccountInfo, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pAccountManager)
            uirequestId = pAccountManager->CreateQuickAccountAsync(arAccountInfo, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::IsAccountLinkable() {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->IsAccountLinkable();
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::IsAccountLinkableAsync(std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pAccountManager)
            uirequestId = pAccountManager->IsAccountLinkableAsync(aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::LinkSteam(unsigned char *apAppTicket, unsigned __int64 auiTicketSize) {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->LinkSteam(apAppTicket, auiTicketSize);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::LinkSteamAsync(unsigned char *apAppTicket, unsigned __int64 auiTicketSize, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pAccountManager)
            uirequestId = pAccountManager->LinkSteamAsync(apAppTicket, auiTicketSize, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::LinkPS4() {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->LinkPS4();
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::LinkPS4Async(std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pAccountManager)
            uirequestId = pAccountManager->LinkPS4Async(aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::LinkXboxOne() {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->LinkXboxOne();
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::LinkXboxOneAsync(std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pAccountManager)
            uirequestId = pAccountManager->LinkXboxOneAsync(aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::UnlinkSteam(const char *apPassword) {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->UnlinkSteam(apPassword);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::UnlinkSteamAsync(const char *apPassword, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pAccountManager)
            uirequestId = pAccountManager->UnlinkSteamAsync(apPassword, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::UnlinkPS4(const char *apPassword) {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->UnlinkPS4(apPassword);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::UnlinkPS4Async(const char *apPassword, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pAccountManager)
            uirequestId = pAccountManager->UnlinkPS4Async(apPassword, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::UnlinkXboxOne(const char *apPassword) {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->UnlinkXboxOne(apPassword);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::UnlinkXboxOneAsync(const char *apPassword, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pAccountManager)
            uirequestId = pAccountManager->UnlinkXboxOneAsync(apPassword, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::VerifyLink(BNetPlatform aePlatform) {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->VerifyLink(aePlatform);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::VerifyLinkAsync(BNetPlatform aePlatform, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pAccountManager)
            uirequestId = pAccountManager->VerifyLinkAsync(aePlatform, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::RequestCode() {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->RequestCode();
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::RequestCodeAsync(std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pAccountManager)
            uirequestId = pAccountManager->RequestCodeAsync(aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::VerifyCode(const char *apOTPCode) {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->VerifyCode(apOTPCode);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::VerifyCodeAsync(const char *apOTPCode, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pAccountManager)
            uirequestId = pAccountManager->VerifyCodeAsync(apOTPCode, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::GetLegalDocumentsList(bool abDownloadContent,
                                                     BSTArray<BSLegalDocument, BSTArrayHeapAllocator> &arDocumentList) {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->GetLegalDocumentsList(abDownloadContent, arDocumentList);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetLegalDocumentsListAsync(bool abDownloadContent, std::function<void(BNetResult, unsigned __int64, const BSTArray<BSLegalDocument> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pAccountManager)
            uirequestId = pAccountManager->GetLegalDocumentsListAsync(abDownloadContent, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::GetUnacceptedLegalDocumentsList(BSTArray<BSLegalDocument, BSTArrayHeapAllocator> &arDocumentList) {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->GetUnacceptedLegalDocumentsList(arDocumentList);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetUnacceptedLegalDocumentsListAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSLegalDocument> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pAccountManager)
            uirequestId = pAccountManager->GetUnacceptedLegalDocumentsListAsync(aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::AcceptLegalDocument(int aiDocumentId) {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->AcceptLegalDocument(aiDocumentId);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::AcceptLegalDocumentAsync(int aiDocumentId, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pAccountManager)
            uirequestId = pAccountManager->AcceptLegalDocumentAsync(aiDocumentId, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::GetEntitlementsList(BSTArray<BSEntitlement, BSTArrayHeapAllocator> &arEntitlementsList) {
    if (bEnablePlatform) {
        if (pAccountManager)
            return pAccountManager->GetEntitlementsList(arEntitlementsList);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetEntitlementsListAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSEntitlement> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pAccountManager)
            uirequestId = pAccountManager->GetEntitlementsListAsync(aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::CreateUGC(const BSUserContent &arContent, BSStringT<char, -1, DynamicMemoryManagementPol> &arContentId) {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->CreateUGC(arContent, arContentId);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::CreateUGCAsync(const BSUserContent &arContent, std::function<void(BNetResult, unsigned __int64, const char *)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->CreateUGCAsync(arContent, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::UpdateUGC(const BSUserContent &arContent) {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->UpdateUGC(arContent);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::UpdateUGCAsync(const BSUserContent &arContent, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->UpdateUGCAsync(arContent, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::GetUGC(const char *apContentId, BSUserContent &arContent) {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->GetUGC(apContentId, arContent);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetUGCAsync(const char *apContentId, std::function<void(BNetResult, unsigned __int64, const BSUserContent &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->GetUGCAsync(apContentId, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::DeleteUGC(const char *apContentId) {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->DeleteUGC(apContentId);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::DeleteUGCAsync(const char *apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->DeleteUGCAsync(apContentId, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::UploadBinaryData(const char *apContentId, std::unique_ptr<BSStorage> aupSource) {
    BNetResult eresult;
    if (bEnablePlatform) {
        if (pModsManager)
            eresult = pModsManager->UploadBinaryData(apContentId, std::move(aupSource));
        else
            eresult = BNET_NOT_INITIALIZED;
    } else {
        eresult = BNET_NOT_ENABLED;
    }
    return eresult;
}

unsigned __int64 BSBethesdaPlatform::UploadBinaryDataAsync(const char *apContentId, std::unique_ptr<BSStorage> aupSource, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->UploadBinaryDataAsync(apContentId, std::move(aupSource), aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::DownloadBinaryData(const char *apContentId, int aiProjectId, int aiBranchId, const char *apFileName,
                                                  unsigned __int64 auiFileSize) {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->DownloadBinaryData(apContentId, aiProjectId, aiBranchId, apFileName, auiFileSize);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::DownloadBinaryDataAsync(const char *apContentId, int aiProjectId, int aiBranchId, const char *apFileName, unsigned __int64 auiFileSize, std::function<void(BNetResult, unsigned __int64, const char *)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->DownloadBinaryDataAsync(apContentId, aiProjectId, aiBranchId, apFileName, auiFileSize, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::DownloadImage(const char *apImageURL, unsigned char *apImageBuffer, unsigned __int64 auiBufferSize) {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->DownloadImage(apImageURL, apImageBuffer, auiBufferSize);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::DownloadImageAsync(const char *apImageURL, unsigned char *apImageBuffer, unsigned __int64 auiBufferSize, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->DownloadImageAsync(apImageURL, apImageBuffer, auiBufferSize, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::Subscribe(const char *apContentId) {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->Subscribe(apContentId);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::SubscribeAsync(const char *apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->SubscribeAsync(apContentId, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::Unsubscribe(const char *apContentId) {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->Unsubscribe(apContentId);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::UnsubscribeAsync(const char *apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->UnsubscribeAsync(apContentId, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::Follow(const char *apContentId) {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->Follow(apContentId);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::FollowAsync(const char *apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->FollowAsync(apContentId, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::Unfollow(const char *apContentId) {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->Unfollow(apContentId);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::UnfollowAsync(const char *apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->UnfollowAsync(apContentId, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::RateContent(const char *apContentId, int aiRating) {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->RateContent(apContentId, aiRating);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::RateContentAsync(const char *apContentId, int aiRating, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->RateContentAsync(apContentId, aiRating, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::FlagContent(const char *apContentId, BSUserContent::AbuseType aeAbuseType, const char *apMessage) {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->FlagContent(apContentId, aeAbuseType, apMessage);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::FlagContentAsync(const char *apContentId, BSUserContent::AbuseType aeAbuseType, const char *apMessage, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->FlagContentAsync(apContentId, aeAbuseType, apMessage, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::GetAuthoredContentList(BSTArray<BSUserContent, BSTArrayHeapAllocator> &arContentList) {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->GetAuthoredContentList(arContentList);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetAuthoredContentListAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->GetAuthoredContentListAsync(aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::GetSubscribedContentList(BSTArray<BSUserContent, BSTArrayHeapAllocator> &arContentList) {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->GetSubscribedContentList(arContentList);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetSubscribedContentListAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->GetSubscribedContentListAsync(aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::GetFollowedContentList(BSTArray<BSUserContent, BSTArrayHeapAllocator> &arContentList) {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->GetFollowedContentList(arContentList);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetFollowedContentListAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->GetFollowedContentListAsync(aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::GetFeaturedContentList(BSTArray<BSUserContent, BSTArrayHeapAllocator> &arContentList) {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->GetFeaturedContentList(arContentList);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetFeaturedContentListAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->GetFeaturedContentListAsync(aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::SearchContent(const BSSearchParams &arSearchParams,
                                             BSTArray<BSUserContent, BSTArrayHeapAllocator> &arContentList) {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->SearchContent(arSearchParams, arContentList);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::SearchContentAsync(const BSSearchParams &arSearchParams, std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->SearchContentAsync(arSearchParams, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::GetCategoriesList(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>,
                                                 BSTArrayHeapAllocator> &arCategories, bool abUseCacheIfAvailable) {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->GetCategoriesList(arCategories, abUseCacheIfAvailable);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetCategoriesListAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSString> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->GetCategoriesListAsync(aCallback);
    }
    return uirequestId;
}

unsigned int BSBethesdaPlatform::GetNumCategoriesCached() const {
    if (bEnablePlatform && pModsManager)
        return pModsManager->GetNumCategoriesCached();
    return 0;
}

BNetResult BSBethesdaPlatform::GetCategoriesListCached(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>,
                                                       BSTArrayHeapAllocator> &arCategories) const {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->GetCategoriesListCached(arCategories);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

BNetResult BSBethesdaPlatform::GetBlacklist(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &arBlacklist) {
    if (bEnablePlatform) {
        if (pModsManager)
            return pModsManager->GetBlacklist(arBlacklist);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetBlacklistAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSString> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pModsManager)
            uirequestId = pModsManager->GetBlacklistAsync(aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::GetCreation(const char *apContentId, BSCreation &arCreationOut) {
    if (bEnablePlatform) {
        if (pCreationClubManager)
            return pCreationClubManager->GetCreation(apContentId, arCreationOut);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetCreationAsync(const char *apContentId, std::function<void(BNetResult, unsigned __int64, const BSCreation &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pCreationClubManager)
            uirequestId = pCreationClubManager->GetCreationAsync(apContentId, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::PurchaseCreation(const BSCreation &arCreation) {
    if (bEnablePlatform) {
        if (pCreationClubManager)
            return pCreationClubManager->PurchaseCreation(arCreation);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::PurchaseCreationAsync(const BSCreation &arCreation, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pCreationClubManager)
            uirequestId = pCreationClubManager->PurchaseCreationAsync(arCreation, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::GetWalletBalance(int &arBalanceOut) {
    if (bEnablePlatform) {
        if (pCreationClubManager)
            return pCreationClubManager->GetWalletBalance(arBalanceOut);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetWalletBalanceAsync(std::function<void(BNetResult, unsigned __int64, int)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pCreationClubManager)
            uirequestId = pCreationClubManager->GetWalletBalanceAsync(aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::RefreshBNetEntitlements() {
    if (bEnablePlatform) {
        if (pCreationClubManager)
            return pCreationClubManager->RefreshBNetEntitlements();
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::RefreshBNetEntitlementsAsync(std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pCreationClubManager)
            uirequestId = pCreationClubManager->RefreshBNetEntitlementsAsync(aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::RefreshFirstPartyEntitlements() {
    if (bEnablePlatform) {
        if (pCreationClubManager)
            return pCreationClubManager->RefreshSteamEntitlements();
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::RefreshFirstPartyEntitlementsAsync(std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pCreationClubManager)
            uirequestId = pCreationClubManager->RefreshSteamEntitlementsAsync(aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::RefreshSteamEntitlements(unsigned char *apAppTicket, unsigned __int64 auiTicketSize) {
    if (bEnablePlatform) {
        if (pCreationClubManager)
            return pCreationClubManager->RefreshSteamEntitlements(apAppTicket, auiTicketSize);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::RefreshSteamEntitlementsAsync(unsigned char *apAppTicket, unsigned __int64 auiTicketSize, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pCreationClubManager)
            uirequestId = pCreationClubManager->RefreshSteamEntitlementsAsync(apAppTicket, auiTicketSize, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::GetPurchasedCreationsList(const BSSearchParams &arSearchParams,
                                                         BSTArray<BSCreation, BSTArrayHeapAllocator> &arCreationsOut) {
    if (bEnablePlatform) {
        if (pCreationClubManager)
            return pCreationClubManager->GetPurchasedCreationsList(arSearchParams, arCreationsOut);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetPurchasedCreationsListAsync(const BSSearchParams &arSearchParams, std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pCreationClubManager)
            uirequestId = pCreationClubManager->GetPurchasedCreationsListAsync(arSearchParams, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::GetFeaturedCreationsList(BSTArray<BSCreation, BSTArrayHeapAllocator> &arCreationsOut) {
    if (bEnablePlatform) {
        if (pCreationClubManager)
            return pCreationClubManager->GetFeaturedCreationsList(arCreationsOut);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetFeaturedCreationsListAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pCreationClubManager)
            uirequestId = pCreationClubManager->GetFeaturedCreationsListAsync(aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::SearchCreations(const BSSearchParams &arSearchParams,
                                               BSTArray<BSCreation, BSTArrayHeapAllocator> &arCreationsOut) {
    if (bEnablePlatform) {
        if (pCreationClubManager)
            return pCreationClubManager->SearchCreations(arSearchParams, arCreationsOut);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::SearchCreationsAsync(const BSSearchParams &arSearchParams, std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pCreationClubManager)
            uirequestId = pCreationClubManager->SearchCreationsAsync(arSearchParams, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::GetCreationClubCategoriesList(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>,
                                                             BSTArrayHeapAllocator> &arCategoriesOut, bool abUseCacheIfAvailable) {
    if (bEnablePlatform) {
        if (pCreationClubManager)
            return pCreationClubManager->GetCategoriesList(arCategoriesOut, abUseCacheIfAvailable);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetCreationClubCategoriesListAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSString> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pCreationClubManager)
            uirequestId = pCreationClubManager->GetCategoriesListAsync(aCallback);
    }
    return uirequestId;
}

unsigned int BSBethesdaPlatform::GetNumCreationClubCategoriesCached() const {
    if (bEnablePlatform && pCreationClubManager)
        return pCreationClubManager->GetNumCategoriesCached();
    return 0;
}

BNetResult BSBethesdaPlatform::GetCreationClubCategoriesListCached(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>,
                                                                   BSTArrayHeapAllocator> &arCategoriesOut) const {
    if (bEnablePlatform) {
        if (pCreationClubManager)
            return pCreationClubManager->GetCategoriesListCached(arCategoriesOut);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

BNetResult BSBethesdaPlatform::GetCreationsListFromVccsEntitlements(const BSTArray<unsigned int,
                                                                    BSTArrayHeapAllocator> &arEntitlementIdList,
                                                                    BSTArray<BSCreation, BSTArrayHeapAllocator> &arCreationsOut) {
    if (bEnablePlatform) {
        if (pCreationClubManager)
            return pCreationClubManager->GetCreationsListFromVccsEntitlements(arEntitlementIdList, arCreationsOut);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetCreationsListFromVccsEntitlementsAsync(const BSTArray<unsigned int> &arEntitlementIdList, std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pCreationClubManager)
            uirequestId = pCreationClubManager->GetCreationsListFromVccsEntitlementsAsync(arEntitlementIdList, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::GetVccsCatalogItemEntitlementList(const char *apCatalogItemId,
                                                                 BSTArray<unsigned int, BSTArrayHeapAllocator> &arEntitlementIdListOut) {
    if (bEnablePlatform) {
        if (pCreationClubManager)
            return pCreationClubManager->GetVccsCatalogItemEntitlementList(apCatalogItemId, arEntitlementIdListOut);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetVccsCatalogItemEntitlementListAsync(const char *apCatalogItemId, std::function<void(BNetResult, unsigned __int64, const BSTArray<unsigned int> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pCreationClubManager)
            uirequestId = pCreationClubManager->GetVccsCatalogItemEntitlementListAsync(apCatalogItemId, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::GetBundleChildCreations(const char *apCatalogItemId,
                                                       BSTArray<BSCreation, BSTArrayHeapAllocator> &arCreationsOut) {
    if (bEnablePlatform) {
        if (pCreationClubManager)
            return pCreationClubManager->GetBundleChildCreations(apCatalogItemId, arCreationsOut);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetBundleChildCreationsAsync(const char *apCatalogItemId, std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pCreationClubManager)
            uirequestId = pCreationClubManager->GetBundleChildCreationsAsync(apCatalogItemId, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::CreateCreation(const BSCreation &arCreation,
                                              BSStringT<char, -1, DynamicMemoryManagementPol> &arContentIdOut) {
    if (bEnablePlatform) {
        if (pCreationClubManager)
            return pCreationClubManager->CreateCreation(arCreation, arContentIdOut);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::CreateCreationAsync(const BSCreation &arCreation, std::function<void(BNetResult, unsigned __int64, const char *)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pCreationClubManager)
            uirequestId = pCreationClubManager->CreateCreationAsync(arCreation, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::UpdateCreation(const BSCreation &arCreation) {
    if (bEnablePlatform) {
        if (pCreationClubManager)
            return pCreationClubManager->UpdateCreation(arCreation);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::UpdateCreationAsync(const BSCreation &arCreation, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pCreationClubManager)
            uirequestId = pCreationClubManager->UpdateCreationAsync(arCreation, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::DeleteCreation(const char *apContentId) {
    if (bEnablePlatform) {
        if (pCreationClubManager)
            return pCreationClubManager->DeleteCreation(apContentId);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::DeleteCreationAsync(const char *apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pCreationClubManager)
            uirequestId = pCreationClubManager->DeleteCreationAsync(apContentId, aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::GetAuthoredCreationsList(BSTArray<BSCreation, BSTArrayHeapAllocator> &arCreationsOut) {
    if (bEnablePlatform) {
        if (pCreationClubManager)
            return pCreationClubManager->GetAuthoredCreationsList(arCreationsOut);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetAuthoredCreationsListAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pCreationClubManager)
            uirequestId = pCreationClubManager->GetAuthoredCreationsListAsync(aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::GetMOTD(BSStringT<char, -1, DynamicMemoryManagementPol> &arMessageOut) {
    if (bEnablePlatform) {
        if (pCoreServicesManager)
            return pCoreServicesManager->GetMOTD(arMessageOut);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetMOTDAsync(std::function<void(BNetResult, unsigned __int64, const char *)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pCoreServicesManager)
            uirequestId = pCoreServicesManager->GetMOTDAsync(aCallback);
    }
    return uirequestId;
}

BNetResult BSBethesdaPlatform::GetMOTDCached(BSStringT<char, -1, DynamicMemoryManagementPol> &arMessageOut) const {
    if (bEnablePlatform) {
        if (pCoreServicesManager)
            return pCoreServicesManager->GetMOTDCached(arMessageOut);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

BNetResult BSBethesdaPlatform::GetExternalServerStatus(BSExternalServerStatusInfo &arStatusInfoOut) {
    if (bEnablePlatform) {
        if (pCoreServicesManager)
            return pCoreServicesManager->GetExternalServerStatus(arStatusInfoOut);
        return BNET_NOT_INITIALIZED;
    }
    return BNET_NOT_ENABLED;
}

unsigned __int64 BSBethesdaPlatform::GetExternalServerStatusAsync(std::function<void(BNetResult, unsigned __int64, const BSExternalServerStatusInfo &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;
    if (bEnablePlatform) {
        if (pCoreServicesManager)
            uirequestId = pCoreServicesManager->GetExternalServerStatusAsync(aCallback);
    }
    return uirequestId;
}

void BSBethesdaPlatform::InitFakeSteamPurchase(Steam::Dev::CcPackType aCcPackType) {
    if (pCoreServicesManager)
        pCoreServicesManager->InitFakeSteamPurchase(aCcPackType);
}

void BSBethesdaPlatform::FinalizeFakeSteamPurchase() {
    if (pCoreServicesManager)
        pCoreServicesManager->FinalizeFakeSteamPurchase();
}

void BSBethesdaPlatform::LogClientErrorToBNet(Logger::ClientModule aeClientModule, __int64 aParam0, __int64 aParam1, const char *apFormat,
                                              ...) {
    char szBuffer[1024] = "";
    va_list args;
    va_start(args, apFormat);
    vsprintf_s(szBuffer, sizeof(szBuffer), apFormat, args);
    va_end(args);

    BSErrorLogInfo logErrorInfo(ErrorLogType::ClientSpecific, static_cast<__int64>(aeClientModule), 0, 0, aParam0, aParam1, 0ll, 0ll, 0ll);
    LogErrorToBNet(logErrorInfo, szBuffer);
}

const char *BSBethesdaPlatform::GetBNetResultString(BNetResult aeResult) {
    return BSPlatform::GetBNetResultString(aeResult);
}

const char *BSBethesdaPlatform::GetBNetResultUserMessage(BNetResult aeResult) {
    return BSPlatform::GetBNetResultUserMessage(aeResult);
}

void BSBethesdaPlatform::SetCountryCode(const char *apCountryCode) {
    sCountryCode = "";

    if (!BSstrempty(apCountryCode)) {
        sCountryCode.Set(apCountryCode, 2);
        sCountryCode.MakeUpper();
    } else {
        // Where Windows says that the user is.
        wchar_t pcountryCode[16] = {0};
        GetGeoInfoW(GetUserGeoID(GEOCLASS_NATION), GEO_ISO2, pcountryCode, sizeof(pcountryCode), 0);
        if (!BSstrempty(pcountryCode)) {
            char pbuffer[16] = {0};
            BSWideToMultiByteChar(pcountryCode, pbuffer, sizeof(pbuffer));
            sCountryCode.Set(pbuffer, 2);
            sCountryCode.MakeUpper();
        }
    }

    if (sCountryCode.IsEmpty()) {
        sCountryCode.Set(bnet::CountryEnumToString(bnet::Country::UNITED_STATES), 2);
        sCountryCode.MakeUpper();
    }
}

void BSBethesdaPlatform::SetLanguageCode(const char *apLanguage) {
    sLanguageCode = "";

    if (!BSstrempty(apLanguage)) {
        const char *pBdkLang = GetBDKLanguageFromBGSLanguage(apLanguage);
        sLanguageCode = bnet::LanguageEnumToString(bnet::LanguageStringToEnum(pBdkLang));
    }

    if (sLanguageCode.IsEmpty())
        sLanguageCode.Set(bnet::LanguageEnumToString(bnet::Language::ENGLISH), 2);

    sLanguageCode.MakeLower();
}

float BSBethesdaPlatform::GetRequestProgress(unsigned __int64 auiRequestId) const {
    float fcurrentProgress = 0.0f;

    if (bEnablePlatform) {
        BSAutoLock<BSCriticalSection> lock(AsyncRequestsCS);

        auto it = AsyncRequests.find(auiRequestId);
        if (it != AsyncRequests.end() && it->second) {
            fcurrentProgress = it->second->GetRequestProgress() * 100.0f;
            BSClamp(fcurrentProgress, 0.0f, 100.0f);
        }
    }

    return fcurrentProgress;
}

void BSBethesdaPlatform::CancelRequest(unsigned __int64 auiRequestId) {
    if (bEnablePlatform) {
        BSBNetLogger::SubmitResponseForLogging(auiRequestId, BNET_CANCELLED, "User Cancelled");

        BSAutoLock<BSCriticalSection> lock(AsyncRequestsCS);

        auto it = AsyncRequests.find(auiRequestId);
        if (it != AsyncRequests.end() && it->second)
            it->second->CancelRequest();
    }
}

bool BSBethesdaPlatform::AddRequest(unsigned __int64 auiRequestId, BSAsyncRequestBase *apRequest) {
    bool bresult = false;

    if (auiRequestId != bnet::INVALID_OPERATION_ID && apRequest) {
        BSAutoLock<BSCriticalSection> lock(AsyncRequestsCS);

        bresult = AsyncRequests.insert(std::make_pair(auiRequestId, apRequest)).second;
    }

    return bresult;
}

BSAsyncRequestBase *BSBethesdaPlatform::GetRequest(unsigned __int64 auiRequestId) const {
    BSAutoLock<BSCriticalSection> lock(AsyncRequestsCS);

    BSAsyncRequestBase *prequest = nullptr;

    auto it = AsyncRequests.find(auiRequestId);

    if (it != AsyncRequests.end())
        prequest = it->second;

    return prequest;
}

BNetResult BSBethesdaPlatform::FlushRequest(unsigned __int64 auiRequestId) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    if (auiRequestId != bnet::INVALID_OPERATION_ID) {
        AsyncRequestsCS.Lock();
        auto it = AsyncRequests.find(auiRequestId);
        if (it != AsyncRequests.end()) {
            BSSafeSleep sleeper;
            while (it != AsyncRequests.end() && it->second && it->second->GetTerminationState() == bnet::BNetError::InProgress) {
                AsyncRequestsCS.Unlock();
                sleeper.Sleep();
                bnet::BNet::Pump();
                AsyncRequestsCS.Lock();
                it = AsyncRequests.find(auiRequestId);
            }
            AsyncRequestsCS.Unlock();
            eresult = BNET_SUCCESS;
        } else {
            AsyncRequestsCS.Unlock();
        }
    } else {
        eresult = BNET_INVALID_REQUEST_ID;
    }
    return eresult;
}

bool BSBethesdaPlatform::DeleteRequest(unsigned __int64 auiRequestId) {
    BSAutoLock<BSCriticalSection> lock(AsyncRequestsCS);

    bool bresult = false;

    auto it = AsyncRequests.find(auiRequestId);

    if (it != AsyncRequests.end()) {
        delete it->second;
        AsyncRequests.erase(it);

        bresult = true;
    }

    return bresult;
}

void BSBethesdaPlatform::HandleFirstPartyUserSignedIn() {
    LogLocalOnlyMessage("BSPlatform: BSBethesdaPlatform::HandleFirstPartyUserSignedIn() called");
}

void BSBethesdaPlatform::HandleFirstPartyUserSignedOut() {
    LogLocalOnlyMessage("BSPlatform: BSBethesdaPlatform::HandleFirstPartyUserSignedOut() called");
}

void BSBethesdaPlatform::HandleAppConstrained(bool aIsConstrained) {
    LogLocalOnlyMessage("BSPlatform: BSBethesdaPlatform::HandleAppConstrained() called");
    BizIntEventManager.HandleAppConstrained(aIsConstrained);
}

void BSBethesdaPlatform::SubmitBizIntClientTrackingEvent(BizInt::ClientTrackingEventType aeClientTrackingEvent) {
    BizIntEventManager.HandleClientTrackingEvent(aeClientTrackingEvent);
}

}  // namespace BSPlatform
