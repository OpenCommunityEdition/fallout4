#include "bscore/bsstring.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/xinisetting.h"
#include "bsplatform/bsasyncrequest.h"
#include "bsplatform/bsbdkhelpers.h"
#include "bsplatform/bsbethesdaplatform.h"
#include "bsplatform/bsbnetaccountmanager.h"
#include "bsplatform/bsbnetlogger.h"
#include "bsplatform/bsmodsmanager.h"
#include "bsplatform/bsusercontent.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bssystemfilestorage.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/arrayview.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/asyncoperationproxy.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callbackbind.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/externalauthinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/typetraits/typetraits.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/network/filechunk.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/network/httpresponseinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/platform.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugc.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugcbrowseinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugcbrowseselfinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugcchunkuploadresult.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugccontent.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugccreationinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugccreationresult.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugceditinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugclistcategoriesresult.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugcpagedcontentlistresult.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/user.h"

static const unsigned __int64 DEFAULT_UPLOAD_BUFFER_SIZE = 50 * 1024 * 1024;
static const unsigned __int64 DEFAULT_DOWNLOAD_BUFFER_SIZE = 1024 * 1024;

SettingT<INISettingCollection> uiUploadBufferSize("uiUploadBufferSize:Bethesda.net", 0u);
SettingT<INISettingCollection> uiDownloadBufferSize("uiDownloadBufferSize:Bethesda.net", 0u);
SettingT<INISettingCollection> uiDefaultNumSearchResults("uiDefaultNumSearchResults:Bethesda.net", 98u);

namespace BSPlatform {

BSModsManager::BSModsManager(BSBethesdaPlatform *apParent, BSBNetAccountManager *apAccountManager) :
    pParent(apParent), pAccountManager(apAccountManager), uiUploadBufferSize(DEFAULT_UPLOAD_BUFFER_SIZE),
    uiDownloadBufferSize(DEFAULT_DOWNLOAD_BUFFER_SIZE) {}

BSModsManager::~BSModsManager() {}

void BSModsManager::Initialize() {
    unsigned __int64 uiuploadBufferSize = ::uiUploadBufferSize.UInt();
    if (uiuploadBufferSize > 0)
        uiUploadBufferSize = uiuploadBufferSize;

    unsigned __int64 uidownloadBufferSize = ::uiDownloadBufferSize.UInt();
    if (uidownloadBufferSize > 0)
        uiDownloadBufferSize = uidownloadBufferSize;
}

void BSModsManager::Shutdown() {}

void BSModsManager::Update() {}

bool BSModsManager::IsPlatformInitialized() const {
    return pParent && pParent->IsInitialized();
}

bool BSModsManager::IsLoggedIn() const {
    return IsPlatformInitialized() && pAccountManager && pAccountManager->IsLoggedIn(true);
}

BNetResult BSModsManager::CreateUGC(const BSUserContent &arContent, BSString &arContentId) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arContentId = "";

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId =
            CreateUGCAsync(arContent, std::bind(&BSModsManager::CreateUGCSyncCallback, this, std::placeholders::_1, std::placeholders::_2,
                                                std::placeholders::_3, &eresult, &arContentId));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

void BSModsManager::OnCreateUGC(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcCreationResult> &&aspResult,
                                bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const char *)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = BNET_SUCCESS;

            if (arHttpResponseInfo.GetStatus() == 409 && arHttpResponseInfo.GetCode() == 13002) {
                eresult = BNET_UGC_TITLE_UNAVAILABLE;
            } else if (arHttpResponseInfo.GetStatus() == 400 && arHttpResponseInfo.GetCode() == 5001) {
                eresult = BNET_UGC_FORBIDDEN_CONTENT;
            } else {
                eresult = GetBNetResult(aeErrorCode);
            }

            if (prequest->callback) {
                if (aspResult != nullptr && eresult == BNET_SUCCESS)
                    prequest->callback(eresult, aOperationId, aspResult->GetDocumentId());
                else
                    prequest->callback(eresult, aOperationId, "");
            }
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSModsManager::CreateUGCSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, const char *apContentId,
                                          BNetResult *apResultOut, BSString *apContentIdOut) {
    if (apResultOut)
        *apResultOut = aeResult;

    if (aeResult == BNET_SUCCESS && apContentIdOut)
        *apContentIdOut = apContentId;
}

BNetResult BSModsManager::UpdateUGC(const BSUserContent &arContent) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId = UpdateUGCAsync(
            arContent, std::bind(&BSModsManager::UpdateUGCSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSModsManager::UpdateUGCAsync(const BSUserContent &arContent,
                                               std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        bnet::UgcEditInfo ugcEditInfo;
        ugcEditInfo.SetTitle(arContent.QTitle());
        ugcEditInfo.SetDescription(arContent.QDescription());

        BSTArray<BSString> categories;
        arContent.GetCategories(categories);
        for (auto it = categories.begin(); it != categories.end(); ++it)
            ugcEditInfo.AddCategory(it->QString());

        BSTArray<BNetPlatform> platforms;
        arContent.GetPlatforms(platforms);
        for (auto it = platforms.begin(); it != platforms.end(); ++it)
            ugcEditInfo.AddPublicPlatform(GetBDKPlatform(*it));

        bnet::AsyncOperationProxy asyncProxy =
            bnet::Ugc::EditContent(pAccountManager->GetBNetUser(), arContent.QContentIdString(), ugcEditInfo,
                                   bnet::CallbackBind<bnet::Ugc::VoidCallback, BSModsManager>(*this, &BSModsManager::OnUpdateUGC));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(std::move(asyncProxy),
                                                                                                                   std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::EditContent");
        }
    }
    return uirequestId;
}

void BSModsManager::OnUpdateUGC(unsigned __int64 aOperationId, bnet_std::void_t &&aResult, bnet::BNetError aeErrorCode,
                                const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = BNET_SUCCESS;

            if (aeErrorCode == bnet::BNetError::Success) {
                eresult = BNET_SUCCESS;
            } else if (arHttpResponseInfo.GetStatus() == 409 && arHttpResponseInfo.GetCode() == 9000) {
                eresult = BNET_UGC_TITLE_UNAVAILABLE;
            } else if (arHttpResponseInfo.GetStatus() == 400 && arHttpResponseInfo.GetCode() == 5001) {
                eresult = BNET_UGC_FORBIDDEN_CONTENT;
            } else {
                eresult = GetBNetResult(aeErrorCode);
            }

            if (prequest->callback)
                prequest->callback(eresult, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSModsManager::UpdateUGCSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSModsManager::GetUGC(const char *apContentId, BSUserContent &arContent) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arContent.Clear();

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId =
            GetUGCAsync(apContentId, std::bind(&BSModsManager::GetUGCSyncCallback, this, std::placeholders::_1, std::placeholders::_2,
                                               std::placeholders::_3, &eresult, &arContent));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSModsManager::GetUGCAsync(const char *apContentId,
                                            std::function<void(BNetResult, unsigned __int64, const BSUserContent &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        if (!BSstrempty(apContentId)) {
            bnet::AsyncOperationProxy asyncProxy = bnet::Ugc::GetDetailedContent(
                pAccountManager->GetBNetUser(), apContentId,
                bnet::CallbackBind<bnet::Ugc::ContentCallback, BSModsManager>(*this, &BSModsManager::OnGetUGC));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId,
                                    new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSUserContent &)>>(
                                        std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::GetDetailedContent");
            }
        }
    }
    return uirequestId;
}

void BSModsManager::OnGetUGC(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcContent> &&aspResult, bnet::BNetError aeErrorCode,
                             const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest =
            dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSUserContent &)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);

            BSUserContent userContent;
            if (aspResult != nullptr && eresult == BNET_SUCCESS) {
                if (BSstricmp(aspResult->GetProduct(), GetProductName()) == 0)
                    userContent.SetContent(*aspResult);
                else
                    eresult = BNET_DATA_NOT_FOUND;
            }

            if (prequest->callback)
                prequest->callback(eresult, aOperationId, userContent);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSModsManager::GetUGCSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, const BSUserContent &arContent,
                                       BNetResult *apResultOut, BSUserContent *apContentOut) {
    if (apResultOut)
        *apResultOut = aeResult;

    if (apContentOut && aeResult == BNET_SUCCESS)
        *apContentOut = arContent;
}

BNetResult BSModsManager::DeleteUGC(const char *apContentId) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId = DeleteUGCAsync(
            apContentId, std::bind(&BSModsManager::DeleteUGCSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSModsManager::DeleteUGCAsync(const char *apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        if (!BSstrempty(apContentId)) {
            bnet::AsyncOperationProxy asyncProxy =
                bnet::Ugc::Delete(pAccountManager->GetBNetUser(), apContentId,
                                  bnet::CallbackBind<bnet::Ugc::VoidCallback, BSModsManager>(*this, &BSModsManager::OnDeleteUGC));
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

void BSModsManager::OnDeleteUGC(unsigned __int64 aOperationId, bnet_std::void_t &&aVoid, bnet::BNetError aeErrorCode,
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

void BSModsManager::DeleteUGCSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSModsManager::UploadBinaryData(const char *apContentId, std::unique_ptr<BSStorage> aupSource) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId = UploadBinaryDataAsync(
            apContentId, std::move(aupSource),
            std::bind(&BSModsManager::UploadBinaryDataSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSModsManager::UploadBinaryDataAsync(const char *apContentId, std::unique_ptr<BSStorage> aupSource,
                                                      std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        if (!BSstrempty(apContentId) && aupSource && aupSource->GetSize() > 0) {
            unsigned __int64 uitotalSize = aupSource->GetSize();
            unsigned __int64 uichunkSize = uiUploadBufferSize;
            unsigned __int64 uichunkCount = (uitotalSize + uichunkSize - 1) / uichunkSize;
            if (uichunkCount == 1)
                uichunkSize = uitotalSize;
            std::unique_ptr<unsigned char[]> upbuffer(new unsigned char[uichunkSize]);
            aupSource->Read(uichunkSize, upbuffer.get());

            bnet::AsyncOperationProxy asyncProxy = bnet::Ugc::UploadContentByChunks(
                pAccountManager->GetBNetUser(), apContentId, "Mod.ckm", uichunkCount, upbuffer.get(), uichunkSize, uitotalSize,
                bnet::CallbackBind<bnet::Ugc::UploadChunkCallback, BSModsManager>(*this, &BSModsManager::OnUploadBinaryData));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                std::unique_ptr<BSUploadRequest> upuploadRequest(new BSUploadRequest(std::move(asyncProxy), std::move(aCallback)));
                upuploadRequest->upSource = std::move(aupSource);
                upuploadRequest->uiUploadDataSize = uitotalSize;
                upuploadRequest->upChunkBuffer = std::move(upbuffer);
                upuploadRequest->uiCurrentChunkSize = uichunkSize;
                upuploadRequest->uiTotalChunks = uichunkCount;

                pParent->AddRequest(uirequestId, upuploadRequest.release());
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::UploadContentByChunks");
            }
        }
    }
    return uirequestId;
}

void BSModsManager::UploadBinaryDataSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSModsManager::DownloadBinaryData(const char *apContentId, int aiProjectId, int aiBranchId, const char *apFileName,
                                             unsigned __int64 auiFileSize) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId =
            DownloadBinaryDataAsync(apContentId, aiProjectId, aiBranchId, apFileName, auiFileSize,
                                    std::bind(&BSModsManager::DownloadBinaryDataSyncCallback, this, std::placeholders::_1,
                                              std::placeholders::_2, std::placeholders::_3, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSModsManager::DownloadBinaryDataAsync(const char *apContentId, int aiProjectId, int aiBranchId, const char *apFileName,
                                                        unsigned __int64 auiFileSize,
                                                        std::function<void(BNetResult, unsigned __int64, const char *)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        if (!BSstrempty(apContentId) && aiProjectId != -1 && aiBranchId != -1 && !BSstrempty(apFileName) && auiFileSize > 0) {
            std::unique_ptr<BSSystemFileStorage> upstorage(
                new BSSystemFileStorage(apFileName, BSSystemFile::AM_WRONLY, BSSystemFile::OM_CREAT));
            if (upstorage && upstorage->IsGood()) {
                std::unique_ptr<unsigned char[]> upbuffer(new unsigned char[uiDownloadBufferSize]);

                bnet::AsyncOperationProxy asyncProxy = bnet::Ugc::DownloadContent(
                    pAccountManager->GetBNetUser(), apContentId, aiProjectId, aiBranchId, auiFileSize, upbuffer.get(), uiDownloadBufferSize,
                    bnet::CallbackBind<bnet::Ugc::DownloadCallback, BSModsManager>(*this, &BSModsManager::OnDownloadBinaryData));
                uirequestId = asyncProxy.GetOperationId();
                if (uirequestId != bnet::INVALID_OPERATION_ID) {
                    std::unique_ptr<BSDownloadRequest> updownloadRequest(
                        new BSDownloadRequest(std::move(asyncProxy), std::move(aCallback)));
                    updownloadRequest->upBuffer = std::move(upbuffer);
                    updownloadRequest->uiBufferSize = uiDownloadBufferSize;
                    updownloadRequest->uiDownloadSize = auiFileSize;
                    updownloadRequest->upStorageOut = std::move(upstorage);
                    updownloadRequest->sFileName = apFileName;

                    pParent->AddRequest(uirequestId, updownloadRequest.release());
                    BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::DownloadContent");
                } else {
                    BSSystemFile::DeleteFile(apFileName);
                }
            }
        }
    }
    return uirequestId;
}

void BSModsManager::OnDownloadBinaryData(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::FileChunk> &&aspResult,
                                         bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        BSDownloadRequest *prequest = dynamic_cast<BSDownloadRequest *>(prequestBase);
        if (prequest) {
            if (aeErrorCode == bnet::BNetError::Success && aspResult != nullptr && prequest->upStorageOut) {
                if (prequest->upStorageOut->Write(aspResult->GetBytesRead(), aspResult->GetBuffer()) == BSStorageDefs::NONE) {
                    if (aspResult->IsDownloadCompleted()) {
                        prequest->upStorageOut.reset();
                        if (prequest->callback)
                            prequest->callback(BNET_SUCCESS, aOperationId, prequest->sFileName);
                        pParent->DeleteRequest(aOperationId);
                    } else {
                        aspResult->GetNextChunk(prequest->upBuffer.get(), prequest->uiBufferSize);
                    }
                } else {
                    prequest->upStorageOut.reset();
                    if (prequest->callback)
                        prequest->callback(BNET_ILLEGAL_FILE_OPERATION, aOperationId, prequest->sFileName);
                    pParent->DeleteRequest(aOperationId);
                }
            } else {
                if (prequest->callback)
                    prequest->callback(GetBNetResult(aeErrorCode), aOperationId, prequest->sFileName);
                pParent->DeleteRequest(aOperationId);
            }
        }
    }
}

void BSModsManager::DownloadBinaryDataSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, const char *apFilename,
                                                   BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSModsManager::DownloadImage(const char *apImageURL, unsigned char *apImageBuffer, unsigned __int64 auiBufferSize) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId = DownloadImageAsync(
            apImageURL, apImageBuffer, auiBufferSize,
            std::bind(&BSModsManager::DownloadImageSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSModsManager::DownloadImageAsync(const char *apImageURL, unsigned char *apImageBuffer, unsigned __int64 auiBufferSize,
                                                   std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        if (!BSstrempty(apImageURL) && apImageBuffer && auiBufferSize > 0) {
            bnet::AsyncOperationProxy asyncProxy = bnet::Ugc::DownloadPreview(
                pAccountManager->GetBNetUser(), apImageURL, auiBufferSize, apImageBuffer, auiBufferSize,
                bnet::CallbackBind<bnet::Ugc::DownloadCallback, BSModsManager>(*this, &BSModsManager::OnDownloadImage));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(
                                                     std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::DownloadPreview");
            }
        }
    }
    return uirequestId;
}

void BSModsManager::OnDownloadImage(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::FileChunk> &&aspResult,
                                    bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>> *>(prequestBase);
        if (prequest) {
            if (aspResult != nullptr) {
                if (aeErrorCode == bnet::BNetError::Success) {
                    if (aspResult->IsDownloadCompleted()) {
                        if (prequest->callback)
                            prequest->callback(BNET_SUCCESS, aOperationId);
                    } else {
                        if (prequest->callback)
                            prequest->callback(BNET_UNKNOWN_ERROR, aOperationId);
                    }
                } else {
                    if (prequest->callback)
                        prequest->callback(GetBNetResult(aeErrorCode), aOperationId);
                }
            } else {
                if (prequest->callback)
                    prequest->callback(GetBNetResult(aeErrorCode), aOperationId);
            }
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSModsManager::DownloadImageSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSModsManager::Subscribe(const char *apContentId) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId = SubscribeAsync(
            apContentId, std::bind(&BSModsManager::SubscribeSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSModsManager::SubscribeAsync(const char *apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        if (!BSstrempty(apContentId)) {
            bnet::AsyncOperationProxy asyncProxy =
                bnet::Ugc::Subscribe(pAccountManager->GetBNetUser(), apContentId,
                                     bnet::CallbackBind<bnet::Ugc::VoidCallback, BSModsManager>(*this, &BSModsManager::OnSubscribe));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(
                                                     std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::Subscribe");
            }
        }
    }
    return uirequestId;
}

void BSModsManager::OnSubscribe(unsigned __int64 aOperationId, bnet_std::void_t &&aVoid, bnet::BNetError aeErrorCode,
                                const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult;
            if (arHttpResponseInfo.GetStatus() == 409 && arHttpResponseInfo.GetCode() == 13015)
                eresult = BNET_SUCCESS;
            else
                eresult = GetBNetResult(aeErrorCode);

            if (prequest->callback)
                prequest->callback(eresult, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSModsManager::SubscribeSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSModsManager::Unsubscribe(const char *apContentId) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId = UnsubscribeAsync(
            apContentId, std::bind(&BSModsManager::UnsubscribeSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSModsManager::UnsubscribeAsync(const char *apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        if (!BSstrempty(apContentId)) {
            bnet::AsyncOperationProxy asyncProxy =
                bnet::Ugc::Unsubscribe(pAccountManager->GetBNetUser(), apContentId,
                                       bnet::CallbackBind<bnet::Ugc::VoidCallback, BSModsManager>(*this, &BSModsManager::OnUnsubscribe));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(
                                                     std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::Unsubscribe");
            }
        }
    }
    return uirequestId;
}

void BSModsManager::OnUnsubscribe(unsigned __int64 aOperationId, bnet_std::void_t &&aVoid, bnet::BNetError aeErrorCode,
                                  const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult;
            if (arHttpResponseInfo.GetStatus() == 400 && arHttpResponseInfo.GetCode() == 13016)
                eresult = BNET_SUCCESS;
            else
                eresult = GetBNetResult(aeErrorCode);

            if (prequest->callback)
                prequest->callback(eresult, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSModsManager::UnsubscribeSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSModsManager::Follow(const char *apContentId) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId = FollowAsync(
            apContentId, std::bind(&BSModsManager::FollowSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSModsManager::FollowAsync(const char *apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        if (!BSstrempty(apContentId)) {
            bnet::AsyncOperationProxy asyncProxy =
                bnet::Ugc::Follow(pAccountManager->GetBNetUser(), apContentId,
                                  bnet::CallbackBind<bnet::Ugc::VoidCallback, BSModsManager>(*this, &BSModsManager::OnFollow));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(
                                                     std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::Follow");
            }
        }
    }
    return uirequestId;
}

void BSModsManager::OnFollow(unsigned __int64 aOperationId, bnet_std::void_t &&aVoid, bnet::BNetError aeErrorCode,
                             const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult;
            if (arHttpResponseInfo.GetStatus() == 409 && arHttpResponseInfo.GetCode() == 13056)
                eresult = BNET_SUCCESS;
            else
                eresult = GetBNetResult(aeErrorCode);

            if (prequest->callback)
                prequest->callback(eresult, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSModsManager::FollowSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSModsManager::Unfollow(const char *apContentId) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId = UnfollowAsync(
            apContentId, std::bind(&BSModsManager::UnfollowSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSModsManager::UnfollowAsync(const char *apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        if (!BSstrempty(apContentId)) {
            bnet::AsyncOperationProxy asyncProxy =
                bnet::Ugc::Unfollow(pAccountManager->GetBNetUser(), apContentId,
                                    bnet::CallbackBind<bnet::Ugc::VoidCallback, BSModsManager>(*this, &BSModsManager::OnUnfollow));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(
                                                     std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::Unfollow");
            }
        }
    }
    return uirequestId;
}

void BSModsManager::OnUnfollow(unsigned __int64 aOperationId, bnet_std::void_t &&aVoid, bnet::BNetError aeErrorCode,
                               const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult;
            if (arHttpResponseInfo.GetStatus() == 400 && arHttpResponseInfo.GetCode() == 13057)
                eresult = BNET_SUCCESS;
            else
                eresult = GetBNetResult(aeErrorCode);

            if (prequest->callback)
                prequest->callback(eresult, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSModsManager::UnfollowSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSModsManager::RateContent(const char *apContentId, int aiRating) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId = RateContentAsync(
            apContentId, aiRating,
            std::bind(&BSModsManager::RateContentSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSModsManager::RateContentAsync(const char *apContentId, int aiRating,
                                                 std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        if (!BSstrempty(apContentId)) {
            bnet::AsyncOperationProxy asyncProxy =
                bnet::Ugc::Rate(pAccountManager->GetBNetUser(), apContentId, aiRating,
                                bnet::CallbackBind<bnet::Ugc::VoidCallback, BSModsManager>(*this, &BSModsManager::OnRateContent));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(
                                                     std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::Rate");
            }
        }
    }
    return uirequestId;
}

void BSModsManager::OnRateContent(unsigned __int64 aOperationId, bnet_std::void_t &&aVoid, bnet::BNetError aeErrorCode,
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

void BSModsManager::RateContentSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSModsManager::FlagContent(const char *apContentId, BSUserContent::AbuseType aeAbuseType, const char *apMessage) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId = FlagContentAsync(
            apContentId, aeAbuseType, apMessage,
            std::bind(&BSModsManager::FlagContentSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSModsManager::FlagContentAsync(const char *apContentId, BSUserContent::AbuseType aeAbuseType, const char *apMessage,
                                                 std::function<void(BNetResult, unsigned __int64)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        if (!BSstrempty(apContentId)) {
            bnet::AsyncOperationProxy asyncProxy =
                bnet::Ugc::Flag(pAccountManager->GetBNetUser(), apContentId, apMessage, GetBDKAbuseType(aeAbuseType),
                                bnet::CallbackBind<bnet::Ugc::VoidCallback, BSModsManager>(*this, &BSModsManager::OnFlagContent));
            uirequestId = asyncProxy.GetOperationId();
            if (uirequestId != bnet::INVALID_OPERATION_ID) {
                pParent->AddRequest(uirequestId, new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)>>(
                                                     std::move(asyncProxy), std::move(aCallback)));
                BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::Flag");
            }
        }
    }
    return uirequestId;
}

void BSModsManager::OnFlagContent(unsigned __int64 aOperationId, bnet_std::void_t &&aVoid, bnet::BNetError aeErrorCode,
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

void BSModsManager::FlagContentSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, BNetResult *apResultOut) {
    if (apResultOut)
        *apResultOut = aeResult;
}

BNetResult BSModsManager::GetAuthoredContentList(BSTArray<BSUserContent> &arContentList) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arContentList.Clear(true);

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId =
            GetAuthoredContentListAsync(std::bind(&BSModsManager::GetAuthoredContentListSyncCallback, this, std::placeholders::_1,
                                                  std::placeholders::_2, std::placeholders::_3, &eresult, &arContentList));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSModsManager::GetAuthoredContentListAsync(
    std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        BSSearchParams searchParams;
        searchParams.SetCount(uiDefaultNumSearchResults.Int());

        bnet::UgcBrowseSelfInfo browseInfo(GetBDKSortType(searchParams.QSearchOrder()), GetBDKSortOrder(searchParams.QSearchOrder()),
                                           searchParams.QPage(), searchParams.QCount());
        if (!pParent->IsEditor())
            browseInfo.SetPlatform(bnet::GetCurrentPlatform());

        if (!BSstrempty(GetProductName()))
            browseInfo.SetProduct(GetProductName());

        bnet::AsyncOperationProxy asyncProxy = bnet::Ugc::ListAuthoredContent(
            pAccountManager->GetBNetUser(), browseInfo,
            bnet::CallbackBind<bnet::Ugc::PagedContentListCallback, BSModsManager>(*this, &BSModsManager::OnGetAuthoredContentList));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId,
                                new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)>>(
                                    std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::ListAuthoredContent");
        }
    }
    return uirequestId;
}

void BSModsManager::OnGetAuthoredContentList(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult> &&aspResult,
                                             bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)>> *>(
            prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);
            BSTArray<BSUserContent> contentList;
            if (eresult == BNET_SUCCESS && aspResult != nullptr && aspResult->GetContents() != nullptr) {
                for (auto it = aspResult->GetContents()->cbegin(); it != aspResult->GetContents()->cend(); ++it) {
                    if (pParent->IsEditor() || IsValidForCurrentPlatform(*it))
                        contentList.Add(BSUserContent(*it));
                }
            }

            if (prequest->callback)
                prequest->callback(eresult, aOperationId, contentList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSModsManager::GetAuthoredContentListSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId,
                                                       const BSTArray<BSUserContent> &arContentList, BNetResult *apResultOut,
                                                       BSTArray<BSUserContent> *apContentListOut) {
    if (apResultOut)
        *apResultOut = aeResult;

    if (apContentListOut && aeResult == BNET_SUCCESS)
        arContentList.CopyTo(*apContentListOut);
}

BNetResult BSModsManager::GetSubscribedContentList(BSTArray<BSUserContent> &arContentList) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arContentList.Clear(true);

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId =
            GetSubscribedContentListAsync(std::bind(&BSModsManager::GetSubscribedContentListSyncCallback, this, std::placeholders::_1,
                                                    std::placeholders::_2, std::placeholders::_3, &eresult, &arContentList));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSModsManager::GetSubscribedContentListAsync(
    std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        BSSearchParams searchParams;
        searchParams.SetCount(uiDefaultNumSearchResults.Int());

        bnet::UgcBrowseInfo browseInfo(GetBDKSortType(searchParams.QSearchOrder()), GetBDKSortOrder(searchParams.QSearchOrder()),
                                       searchParams.QPage(), searchParams.QCount());
        if (!pParent->IsEditor())
            browseInfo.SetPlatform(bnet::GetCurrentPlatform());

        if (!BSstrempty(GetProductName()))
            browseInfo.SetProduct(GetProductName());

        bnet::AsyncOperationProxy asyncProxy = bnet::Ugc::ListSubscribed(
            pAccountManager->GetBNetUser(), browseInfo,
            bnet::CallbackBind<bnet::Ugc::PagedContentListCallback, BSModsManager>(*this, &BSModsManager::OnGetSubscribedContentList));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId,
                                new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)>>(
                                    std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::ListSubscribed");
        }
    }
    return uirequestId;
}

void BSModsManager::OnGetSubscribedContentList(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult> &&aspResult,
                                               bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)>> *>(
            prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);
            BSTArray<BSUserContent> contentList;
            if (eresult == BNET_SUCCESS && aspResult != nullptr && aspResult->GetContents() != nullptr) {
                const char *pusername = pAccountManager->IsLoggedIn(true) ? pAccountManager->GetBNetUser().GetUsername() : "";
                for (auto it = aspResult->GetContents()->cbegin(); it != aspResult->GetContents()->cend(); ++it) {
                    if (pParent->IsEditor() || IsValidForCurrentPlatform(*it)) {
                        if (it->IsPublic() || (!BSstrempty(pusername) && BSstrcmp(it->GetUsername(), pusername) == 0))
                            contentList.Add(BSUserContent(*it));
                    }
                }
            }

            if (prequest->callback)
                prequest->callback(eresult, aOperationId, contentList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSModsManager::GetSubscribedContentListSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId,
                                                         const BSTArray<BSUserContent> &arContentList, BNetResult *apResultOut,
                                                         BSTArray<BSUserContent> *apContentListOut) {
    if (apResultOut)
        *apResultOut = aeResult;

    if (apContentListOut && aeResult == BNET_SUCCESS)
        arContentList.CopyTo(*apContentListOut);
}

BNetResult BSModsManager::GetFollowedContentList(BSTArray<BSUserContent> &arContentList) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arContentList.Clear(true);

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId =
            GetFollowedContentListAsync(std::bind(&BSModsManager::GetFollowedContentListSyncCallback, this, std::placeholders::_1,
                                                  std::placeholders::_2, std::placeholders::_3, &eresult, &arContentList));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSModsManager::GetFollowedContentListAsync(
    std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        BSSearchParams searchParams;
        searchParams.SetCount(uiDefaultNumSearchResults.Int());

        bnet::UgcBrowseInfo browseInfo(GetBDKSortType(searchParams.QSearchOrder()), GetBDKSortOrder(searchParams.QSearchOrder()),
                                       searchParams.QPage(), searchParams.QCount());
        if (!pParent->IsEditor())
            browseInfo.SetPlatform(bnet::GetCurrentPlatform());

        if (!BSstrempty(GetProductName()))
            browseInfo.SetProduct(GetProductName());

        bnet::AsyncOperationProxy asyncProxy = bnet::Ugc::ListFollowed(
            pAccountManager->GetBNetUser(), browseInfo,
            bnet::CallbackBind<bnet::Ugc::PagedContentListCallback, BSModsManager>(*this, &BSModsManager::OnGetFollowedContentList));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId,
                                new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)>>(
                                    std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::ListFollowed");
        }
    }
    return uirequestId;
}

void BSModsManager::OnGetFollowedContentList(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult> &&aspResult,
                                             bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)>> *>(
            prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);
            BSTArray<BSUserContent> contentList;
            if (eresult == BNET_SUCCESS && aspResult != nullptr && aspResult->GetContents() != nullptr) {
                const char *pusername = pAccountManager->IsLoggedIn(true) ? pAccountManager->GetBNetUser().GetUsername() : "";
                for (auto it = aspResult->GetContents()->cbegin(); it != aspResult->GetContents()->cend(); ++it) {
                    if (pParent->IsEditor() || IsValidForCurrentPlatform(*it)) {
                        if (it->IsPublic() || (!BSstrempty(pusername) && BSstrcmp(it->GetUsername(), pusername) == 0))
                            contentList.Add(BSUserContent(*it));
                    }
                }
            }

            if (prequest->callback)
                prequest->callback(eresult, aOperationId, contentList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSModsManager::GetFollowedContentListSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId,
                                                       const BSTArray<BSUserContent> &arContentList, BNetResult *apResultOut,
                                                       BSTArray<BSUserContent> *apContentListOut) {
    if (apResultOut)
        *apResultOut = aeResult;

    if (apContentListOut && aeResult == BNET_SUCCESS)
        arContentList.CopyTo(*apContentListOut);
}

BNetResult BSModsManager::GetFeaturedContentList(BSTArray<BSUserContent> &arContentList) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arContentList.Clear(true);

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId =
            GetFeaturedContentListAsync(std::bind(&BSModsManager::GetFeaturedContentListSyncCallback, this, std::placeholders::_1,
                                                  std::placeholders::_2, std::placeholders::_3, &eresult, &arContentList));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSModsManager::GetFeaturedContentListAsync(
    std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        bnet::AsyncOperationProxy asyncProxy = bnet::Ugc::ListFeatured(
            bnet::CallbackBind<bnet::Ugc::ContentListCallback, BSModsManager>(*this, &BSModsManager::OnGetFeaturedContentList));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId,
                                new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)>>(
                                    std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::ListFeatured");
        }
    }
    return uirequestId;
}

void BSModsManager::OnGetFeaturedContentList(unsigned __int64 aOperationId,
                                             bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25>> &&aspResult,
                                             bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)>> *>(
            prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);
            BSTArray<BSUserContent> contentList;
            if (aspResult != nullptr && eresult == BNET_SUCCESS) {
                const char *pusername = pAccountManager->IsLoggedIn(true) ? pAccountManager->GetBNetUser().GetUsername() : "";
                for (auto it = aspResult->cbegin(); it != aspResult->cend(); ++it) {
                    if (pParent->IsEditor() || IsValidForCurrentPlatform(*it)) {
                        if (it->IsPublic() || (!BSstrempty(pusername) && BSstrcmp(it->GetUsername(), pusername) == 0))
                            contentList.Add(BSUserContent(*it));
                    }
                }
            }

            if (prequest->callback)
                prequest->callback(eresult, aOperationId, contentList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSModsManager::GetFeaturedContentListSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId,
                                                       const BSTArray<BSUserContent> &arContentList, BNetResult *apResultOut,
                                                       BSTArray<BSUserContent> *apContentListOut) {
    if (apResultOut)
        *apResultOut = aeResult;

    if (apContentListOut && aeResult == BNET_SUCCESS)
        arContentList.CopyTo(*apContentListOut);
}

BNetResult BSModsManager::SearchContent(const BSSearchParams &arSearchParams, BSTArray<BSUserContent> &arContentList) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arContentList.Clear(true);

    if (IsLoggedIn()) {
        unsigned __int64 uirequestId =
            SearchContentAsync(arSearchParams, std::bind(&BSModsManager::SearchContentSyncCallback, this, std::placeholders::_1,
                                                         std::placeholders::_2, std::placeholders::_3, &eresult, &arContentList));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_LOGGED_IN;
    }
    return eresult;
}

unsigned __int64 BSModsManager::SearchContentAsync(
    const BSSearchParams &arSearchParams, std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsLoggedIn()) {
        bnet::UgcBrowseInfo browseInfo(GetBDKSortType(arSearchParams.QSearchOrder()), GetBDKSortOrder(arSearchParams.QSearchOrder()),
                                       arSearchParams.QPage(), arSearchParams.QCount());
        if (!BSstrempty(arSearchParams.QSearchText()))
            browseInfo.SetSearchText(arSearchParams.QSearchText());

        if (!BSstrempty(arSearchParams.QSearchAuthor()))
            browseInfo.SetAuthorName(arSearchParams.QSearchAuthor());

        BSTArray<BSString> categories;
        arSearchParams.GetCategories(categories);
        for (auto it = categories.begin(); it != categories.end(); ++it)
            browseInfo.AddCategory(it->QString());

        if (!pParent->IsEditor())
            browseInfo.SetPlatform(bnet::GetCurrentPlatform());

        if (!BSstrempty(GetProductName()))
            browseInfo.SetProduct(GetProductName());

        bnet::AsyncOperationProxy asyncProxy = bnet::Ugc::Browse(
            pAccountManager->GetBNetUser(), browseInfo,
            bnet::CallbackBind<bnet::Ugc::PagedContentListCallback, BSModsManager>(*this, &BSModsManager::OnSearchContent));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId,
                                new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)>>(
                                    std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::Browse");
        }
    }
    return uirequestId;
}

void BSModsManager::OnSearchContent(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult> &&aspResult,
                                    bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest = dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent> &)>> *>(
            prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);
            BSTArray<BSUserContent> contentList;
            if (eresult == BNET_SUCCESS && aspResult != nullptr && aspResult->GetContents() != nullptr) {
                const char *pusername = pAccountManager->IsLoggedIn(true) ? pAccountManager->GetBNetUser().GetUsername() : "";
                for (auto it = aspResult->GetContents()->cbegin(); it != aspResult->GetContents()->cend(); ++it) {
                    if (pParent->IsEditor() || IsValidForCurrentPlatform(*it)) {
                        if (it->IsPublic() || (!BSstrempty(pusername) && BSstrcmp(it->GetUsername(), pusername) == 0))
                            contentList.Add(BSUserContent(*it));
                    }
                }
            }

            if (prequest->callback)
                prequest->callback(eresult, aOperationId, contentList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSModsManager::SearchContentSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId,
                                              const BSTArray<BSUserContent> &arContentList, BNetResult *apResultOut,
                                              BSTArray<BSUserContent> *apContentListOut) {
    if (apResultOut)
        *apResultOut = aeResult;

    if (apContentListOut && aeResult == BNET_SUCCESS)
        arContentList.CopyTo(*apContentListOut);
}

BNetResult BSModsManager::GetCategoriesList(BSTArray<BSString> &arCategories, bool abUseCacheIfAvailable) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arCategories.Clear(true);

    if (IsPlatformInitialized()) {
        if (CachedCategories.QEmpty() || !abUseCacheIfAvailable) {
            unsigned __int64 uirequestId =
                GetCategoriesListAsync(std::bind(&BSModsManager::GetCategoriesListSyncCallback, this, std::placeholders::_1,
                                                 std::placeholders::_2, std::placeholders::_3, &eresult, &arCategories));
            pParent->FlushRequest(uirequestId);
        } else {
            CachedCategories.CopyTo(arCategories);
            eresult = BNET_SUCCESS;
        }
    } else {
        eresult = BNET_NOT_INITIALIZED;
    }
    return eresult;
}

unsigned __int64 BSModsManager::GetCategoriesListAsync(
    std::function<void(BNetResult, unsigned __int64, const BSTArray<BSString> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsPlatformInitialized()) {
        bnet::AsyncOperationProxy asyncProxy = bnet::Ugc::ListCategories(
            bnet::CallbackBind<bnet::Ugc::ListCategoriesCallback, BSModsManager>(*this, &BSModsManager::OnGetCategories));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId,
                                new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSString> &)>>(
                                    std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::ListCategories");
        }
    }
    return uirequestId;
}

void BSModsManager::OnGetCategories(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcListCategoriesResult> &&aspResult,
                                    bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest =
            dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSString> &)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);
            if (aspResult != nullptr && eresult == BNET_SUCCESS) {
                const auto &rcategories = aspResult->GetCategories();
                CachedCategories.Clear(true);
                CachedCategories.SetAllocSize(static_cast<unsigned int>(rcategories.size()));

                for (auto it = rcategories.cbegin(); it != rcategories.cend(); ++it)
                    CachedCategories.Add(it->c_str());

                QuickSort(CachedCategories,
                          [](const BSString &arLeft, const BSString &arRight) { return BSstrcmp(arLeft.QString(), arRight.QString()); });
            }

            if (prequest->callback)
                prequest->callback(eresult, aOperationId, CachedCategories);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSModsManager::GetCategoriesListSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId,
                                                  const BSTArray<BSString> &arCategories, BNetResult *apResultOut,
                                                  BSTArray<BSString> *apCategoriesOut) {
    if (apResultOut)
        *apResultOut = aeResult;

    if (apCategoriesOut && aeResult == BNET_SUCCESS)
        arCategories.CopyTo(*apCategoriesOut);
}

unsigned int BSModsManager::GetNumCategoriesCached() const {
    return CachedCategories.QSize();
}

BNetResult BSModsManager::GetCategoriesListCached(BSTArray<BSString> &arCategories) const {
    BNetResult eresult = BNET_SUCCESS;
    arCategories.Clear(true);

    if (IsPlatformInitialized())
        CachedCategories.CopyTo(arCategories);
    else
        eresult = BNET_NOT_INITIALIZED;
    return eresult;
}

BNetResult BSModsManager::GetBlacklist(BSTArray<BSString> &arBlacklist) {
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    arBlacklist.Clear(true);

    if (IsPlatformInitialized()) {
        unsigned __int64 uirequestId = GetBlacklistAsync(std::bind(&BSModsManager::GetBlacklistSyncCallback, this, std::placeholders::_1,
                                                                   std::placeholders::_2, std::placeholders::_3, &eresult, &arBlacklist));
        pParent->FlushRequest(uirequestId);
    } else {
        eresult = BNET_NOT_INITIALIZED;
    }
    return eresult;
}

unsigned __int64 BSModsManager::GetBlacklistAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSString> &)> aCallback) {
    unsigned __int64 uirequestId = bnet::INVALID_OPERATION_ID;

    if (IsPlatformInitialized()) {
        bnet::AsyncOperationProxy asyncProxy = bnet::Ugc::ListBlacklistedContent(
            bnet::CallbackBind<bnet::Ugc::BlacklistCallback, BSModsManager>(*this, &BSModsManager::OnGetBlacklist));
        uirequestId = asyncProxy.GetOperationId();
        if (uirequestId != bnet::INVALID_OPERATION_ID) {
            pParent->AddRequest(uirequestId,
                                new BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSString> &)>>(
                                    std::move(asyncProxy), std::move(aCallback)));
            BSBNetLogger::SubmitRequestForLogging(uirequestId, "bnet::Ugc::ListBlacklistedContent");
        }
    }
    return uirequestId;
}

void BSModsManager::OnGetBlacklist(unsigned __int64 aOperationId,
                                   bnet::UniquePtr<const bnet::_impl::FixedVector<bnet::_impl::FixedString<10>, 16>> &&aspResult,
                                   bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase *prequestBase = pParent->GetRequest(aOperationId);
    if (prequestBase) {
        auto *prequest =
            dynamic_cast<BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSString> &)>> *>(prequestBase);
        if (prequest) {
            BNetResult eresult = GetBNetResult(aeErrorCode);
            BSTArray<BSString> blacklist;
            if (aspResult != nullptr && eresult == BNET_SUCCESS) {
                for (auto it = aspResult->cbegin(); it != aspResult->cend(); ++it) {
                    if (!BSstrempty(it->c_str()))
                        blacklist.Add(it->c_str());
                }
            }

            if (prequest->callback)
                prequest->callback(eresult, aOperationId, blacklist);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

void BSModsManager::GetBlacklistSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, const BSTArray<BSString> &arBlacklist,
                                             BNetResult *apResultOut, BSTArray<BSString> *apBlacklistOut) {
    if (apResultOut)
        *apResultOut = aeResult;

    if (apBlacklistOut && aeResult == BNET_SUCCESS)
        arBlacklist.CopyTo(*apBlacklistOut);
}

bool BSModsManager::IsValidForCurrentPlatform(const bnet::UgcContent &arContent) {
    bool bvalid = false;
    for (bnet::Platform platform : arContent.GetPlatforms()) {
        if (platform == bnet::GetCurrentPlatform()) {
            bvalid = true;
            break;
        }
    }
    return bvalid;
}

}  // namespace BSPlatform
