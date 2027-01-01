#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <string.h>
#include "BSTArray_inst.h"
#include <memory>
#include "BSFixedString.h"

// @f4 0x142582e10
// BSPlatform::BSModsManager::OnUploadBinaryData   bsmodsmanager.cpp:692
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142582e20 {
#define _VARIADIC_MAX 10

namespace bnet
{
enum BNetError : unsigned __int64
{
    Success = 0
};

class HttpResponseInfo;
class IUgcUploader;

class UgcChunkUploadResult
{
public:
    enum Status
    {
        Completed = 0,
        WaitingForNextChunk = 1,
        Cancelled = 2
    };

    Status GetStatus() const { return m_status; }

    BNetError bnet_UgcChunkUploadResult_UploadNextChunk(const unsigned char* apChunk, unsigned __int64 auiChunkSize);

    IUgcUploader* m_uploader;
    Status m_status;
    unsigned __int64 m_lastChunkId;
    unsigned __int64 m_uploadId;
    void* m_uploaderMutex;
};

template <class T>
class UniquePtr
{
public:
    T* get() const { return m_ptr; }
    T* operator->() const { return m_ptr; }

    T* m_ptr;
    void (*m_deleter)(T*);
};
}

namespace BSPlatform
{
enum BNetResult
{
    BNET_SUCCESS = 0,
    BNET_UNKNOWN_ERROR = 4,
    BNET_CANCELLED = 15,
    BNET_CONTENT_BUFFER_ERROR = 0x119
};

class BSBNetAccountManager;
class BSModsManager;
class BSStorage;

class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
};

template <class TFunc>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    TFunc callback;
};

class BSUploadRequest : public BSAsyncRequest<std::function<void __cdecl(BNetResult, unsigned __int64)> >
{
public:
    bool PrepareNextChunk();

    std::unique_ptr<BSStorage, std::default_delete<BSStorage> > upSource;
    unsigned __int64 uiUploadDataSize;
    std::unique_ptr<unsigned char[], std::default_delete<unsigned char[]> > upChunkBuffer;
    unsigned __int64 uiCurrentChunkSize;
    unsigned __int64 uiTotalChunks;
    unsigned __int64 uiTotalBytesUploaded;
    unsigned __int64 uiTotalChunksUploaded;
};

class BSBethesdaPlatform
{
public:
    bool DeleteRequest(unsigned __int64 auiRequestId);

private:
    BSAsyncRequestBase* GetRequest(unsigned __int64 auiRequestId) const;

    friend class BSModsManager;
};

class BSBNetLogger
{
public:
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
};

BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

template <class TChar, int IMaxLen, template <class, class> class TMgmt>
class BSStringT;

template <class TChar, class TMaxLen>
class DynamicMemoryManagementPol;

class BSModsManager
{
public:
    BSModsManager(BSBethesdaPlatform* apParent, BSBNetAccountManager* apAccountManager);
    ~BSModsManager();

private:
    void OnUploadBinaryData(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcChunkUploadResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

public:
    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    unsigned __int64 uiUploadBufferSize;
    unsigned __int64 uiDownloadBufferSize;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CachedCategories;
};
}

// src: PC_PDB_2019 0x142582e20
void BSPlatform::BSModsManager::OnUploadBinaryData(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcChunkUploadResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    if (BSAsyncRequestBase* pRequestBase = pParent->GetRequest(aOperationId))
    {
        BSUploadRequest* pRequest = dynamic_cast<BSUploadRequest*>(pRequestBase);
        if (aspResult.get() && pRequest)
        {
            if (aeErrorCode == bnet::Success)
            {
                bnet::UgcChunkUploadResult::Status status = aspResult->GetStatus();
                if (status == bnet::UgcChunkUploadResult::WaitingForNextChunk)
                {
                    if (pRequest->PrepareNextChunk())
                    {
                        aspResult->bnet_UgcChunkUploadResult_UploadNextChunk(pRequest->upChunkBuffer.get(), pRequest->uiCurrentChunkSize);
                        return;
                    }
                    if (pRequest->callback)
                        pRequest->callback(BNET_CONTENT_BUFFER_ERROR, aOperationId);
                }
                else
                {
                    BNetResult result = BNET_SUCCESS;
                    if (status != bnet::UgcChunkUploadResult::Completed)
                    {
                        // Q14: test != Cancelled so the cmovne loads BNET_CANCELLED then BNET_UNKNOWN_ERROR
                        result = (status != bnet::UgcChunkUploadResult::Cancelled) ? BNET_UNKNOWN_ERROR : BNET_CANCELLED;
                    }
                    if (pRequest->callback)
                        pRequest->callback(result, aOperationId);
                }
                // Q14: delete in each finishing branch so this stays in r14 and the status callback keeps r8-before-edx order
                pParent->DeleteRequest(aOperationId);
            }
            else
            {
                if (pRequest->callback)
                    pRequest->callback(GetBNetResult(aeErrorCode), aOperationId);
                pParent->DeleteRequest(aOperationId);
            }
        }
        else if (pRequest)
        {
            if (pRequest->callback)
                pRequest->callback(GetBNetResult(aeErrorCode), aOperationId);
            pParent->DeleteRequest(aOperationId);
        }
    }
}
}   // namespace f4m_142582e20
#pragma pop_macro("_VARIADIC_MAX")
