#include "bscore/bsstring.h"
#include "bsplatform/bsasyncrequest.h"
#include "bsplatform/bsbdkhelpers.h"
#include "bsplatform/bsbethesdaplatform.h"
#include "bsplatform/bsbnetlogger.h"
#include "bsplatform/bscoreservicesmanager.h"
#include "bsplatform/bsplatformdefs.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/asyncoperationproxy.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callbackbind.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/cms/cms.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/cms/cmsmessage.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/network/httpresponseinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/status/extserverstatusresult.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/status/status.h"

namespace BSPlatform {

BSCoreServicesManager::BSCoreServicesManager(BSBethesdaPlatform *apParent) : pParent(apParent), iMotdProductId(0) {}

BSCoreServicesManager::~BSCoreServicesManager() {
    Shutdown();
}

void BSCoreServicesManager::Initialize(int aiMotdProductId) {
    iMotdProductId = aiMotdProductId;
}

void BSCoreServicesManager::Shutdown() {
    iMotdProductId = 0;
}

void BSCoreServicesManager::Update() {}

bool BSCoreServicesManager::IsPlatformInitialized() const {
    return pParent && pParent->IsInitialized();
}

BNetResult BSCoreServicesManager::GetMOTD(BSString &arMessageOut) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arMessageOut = "";

    if (IsPlatformInitialized()) {
        if (sCachedMotdMessage.IsEmpty()) {
            unsigned __int64 uirequestId = GetMOTDAsync([&](BNetResult aeResult, unsigned __int64 auiRequestId, const char *apMessage) {
                eresult = aeResult;

                if (aeResult == BNET_SUCCESS && !BSstrempty(apMessage))
                    arMessageOut = apMessage;
            });
            if (uirequestId != bnet::INVALID_OPERATION_ID)
                pParent->FlushRequest(uirequestId);
            else
                eresult = BNET_INVALID_REQUEST_ID;
        } else {
            eresult = GetMOTDCached(arMessageOut);
        }
    } else {
        eresult = BNET_NOT_INITIALIZED;
    }
    return eresult;
}

unsigned __int64 BSCoreServicesManager::GetMOTDAsync(std::function<void(BNetResult, unsigned __int64, const char *)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsPlatformInitialized()) {
        bnet::AsyncOperationProxy asyncProxy = bnet::CMS::ListMessages(
            static_cast<bnet::CMS::ProductId>(iMotdProductId), bnet::CMS::MessageOfTheDay,
            bnet::CallbackBind<bnet::CMS::MessageListCallback, BSCoreServicesManager>(*this, &BSCoreServicesManager::OnGetMOTD));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const char *)>>(
                                                 std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::CMS::ListMessages");
        }
    }
    return uirequestId;
}

void BSCoreServicesManager::OnGetMOTD(unsigned __int64 aOperationId,
                                      bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5>> &&aupResult,
                                      bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const char *)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);

            if (aupResult != nullptr && eresult == BNET_SUCCESS) {
                if (aupResult->size() > 0)
                    sCachedMotdMessage = aupResult->front().GetContent();
            }

            if (prequest->callback)
                prequest->callback(eresult, aOperationId, sCachedMotdMessage.QString());
        }
        pParent->DeleteRequest(aOperationId);
    }
}

BNetResult BSCoreServicesManager::GetMOTDCached(BSString &arMessageOut) const {
    arMessageOut = "";

    if (IsPlatformInitialized()) {
        arMessageOut = sCachedMotdMessage;
        return BNET_SUCCESS;
    }
    return BNET_NOT_INITIALIZED;
}

BNetResult BSCoreServicesManager::GetExternalServerStatus(BSExternalServerStatusInfo &arStatusInfoOut) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arStatusInfoOut.Reset();

    if (IsPlatformInitialized()) {
        unsigned __int64 uirequestId = GetExternalServerStatusAsync(
            [&](BNetResult aeResult, unsigned __int64 auiRequestId, const BSExternalServerStatusInfo &arStatusInfo) {
                eresult = aeResult;

                if (aeResult == BNET_SUCCESS)
                    arStatusInfoOut = arStatusInfo;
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

unsigned __int64 BSCoreServicesManager::GetExternalServerStatusAsync(
    std::function<void(BNetResult, unsigned __int64, const BSExternalServerStatusInfo &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsPlatformInitialized()) {
        bnet::AsyncOperationProxy asyncProxy =
            bnet::Status::GetExtServerStatus(static_cast<bnet::Status::ProductId>(iMotdProductId),
                                             bnet::CallbackBind<bnet::Status::ExtServerStatusCallback, BSCoreServicesManager>(
                                                 *this, &BSCoreServicesManager::OnGetExternalServerStatus));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId,
                                new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSExternalServerStatusInfo &)>>(
                                    std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Status::GetExtServerStatus");
        }
    }
    return uirequestId;
}

void BSCoreServicesManager::OnGetExternalServerStatus(unsigned __int64 aOperationId,
                                                      bnet::UniquePtr<bnet::Status::ExtServerStatusResult> &&aupResult,
                                                      bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest =
            dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSExternalServerStatusInfo &)>> *>(
                prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);

            BSExternalServerStatusInfo statusInfo;
            if (aupResult != nullptr && eresult == BNET_SUCCESS) {
                for (auto status : aupResult->GetStatuses()) {
                    if (BSstricmp("CreationClub", status.GetName()) == 0)
                        statusInfo.eCreationClubStatus = GetBNetExtServerStatus(status.GetValue());
                    else if (BSstricmp("Mods", status.GetName()) == 0)
                        statusInfo.eModsStatus = GetBNetExtServerStatus(status.GetValue());
                }
            }

            if (prequest->callback)
                prequest->callback(eresult, aOperationId, statusInfo);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSCoreServicesManager::InitFakeSteamPurchase(Steam::Dev::CcPackType aCcPackType) {}

void BSCoreServicesManager::FinalizeFakeSteamPurchase() {}

}  // namespace BSPlatform
