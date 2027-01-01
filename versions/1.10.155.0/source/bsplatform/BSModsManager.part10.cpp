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

// @f4 0x142582d40
// BSPlatform::BSModsManager::OnDeleteUGC   bsmodsmanager.cpp:576
namespace f4m_142582d50 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

struct BSAsyncRequestBase_142582d50
{
    virtual ~BSAsyncRequestBase_142582d50();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_142582d50 : BSAsyncRequestBase_142582d50
{
    virtual ~BSAsyncRequest_142582d50();
    Callback callback;
};

typedef BSAsyncRequest_142582d50<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

extern "C" const unsigned char DAT_1438adda0[];   // source type descriptor
extern "C" const unsigned char DAT_1438ade50[];   // target type descriptor
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase_142582d50* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct RequestOwner_142582d50
{
    void* manager;
};

void BSPlatform_BSModsManager_OnDeleteUGC(RequestOwner_142582d50* a_self, unsigned long long a_id, void* a_unused,
                   void* a_response, void* a_extra)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging(a_id, a_response, a_extra);
    BSAsyncRequestBase_142582d50* base = BSPlatform_BSBethesdaPlatform_GetRequest(a_self->manager, a_id);
    if (base) {
        ResultRequest* request = (ResultRequest*)RTDynamicCast(base, 0, (const void*)DAT_1438adda0,
                                                              (const void*)DAT_1438ade50, 0);
        if (request) {
            BSPlatform::BNetResult result = BSPlatform_GetBNetResult(a_response);
            if (request->callback) {
                request->callback(result, a_id);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(a_self->manager, a_id);
    }
}
}   // namespace f4m_142582d50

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

// @f4 0x142582fa0
// BSPlatform::BSModsManager::OnDownloadBinaryData   bsmodsmanager.cpp:879
namespace f4m_142582fb0 {
extern const char DAT_142c4bb83[];
extern const uint64_t bnet_FileChunk_UNKNOWN_SIZE;

namespace bnet {
enum BNetError : uint64_t { kSuccess = 0 };
class HttpResponseInfo;
template <class T> class UniquePtr {
public:
  T *m_ptr;
  void (*m_deleter)(T *);
  T *operator->() const { return m_ptr; }
};
class IDownloader;
namespace _impl {
class SharedMutex;
}
class FileChunk {
public:
  IDownloader *m_fileDownloader;
  _impl::SharedMutex *m_fileDownloaderMutex;
  unsigned char *m_buffer;
  uint64_t m_bytesRead;
  uint64_t m_bytesToRead;
  bool m_chunkRequested;
  bool IsLast() const {
    if (m_bytesToRead == bnet_FileChunk_UNKNOWN_SIZE)
      return m_bytesRead == 0;
    return m_bytesToRead == 0;
  }
};
} // namespace bnet

extern uint64_t bnet_FileChunk_GetNextChunk(bnet::FileChunk *, unsigned char *, uint64_t);

namespace BSStorageDefs {
enum ErrorCode {};
enum SeekMode {};
} // namespace BSStorageDefs
class BSStorage {
public:
  virtual ~BSStorage();
  virtual uint64_t GetSize() const;
  virtual uint64_t GetPosition() const;
  virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) const;
  virtual BSStorageDefs::ErrorCode Read(uint64_t, unsigned char *) const;
  virtual BSStorageDefs::ErrorCode Write(uint64_t length,
                                         const unsigned char *data);
};

namespace BSPlatform {
enum BNetResult { kSuccess = 0, kWriteFailed = 276 };
BNetResult GetBNetResult(bnet::BNetError);
class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t, bnet::BNetError,
                                       const bnet::HttpResponseInfo &);
};
class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();
  unsigned char asyncProxy[32];
  int64_t iCreateTime;
  BSFixedString sName;
  unsigned uNameCrc32;
};
template <class Callback> class BSAsyncRequest : public BSAsyncRequestBase {
public:
  Callback callback;
};
class BSDownloadRequest
    : public BSAsyncRequest<
          std::function<void(BNetResult, uint64_t, const char *)>> {
public:
  std::unique_ptr<unsigned char[]> upBuffer;
  uint64_t uiBufferSize;
  uint64_t uiDownloadSize;
  std::unique_ptr<BSStorage> upStorageOut;
  struct {
    char *pString;
    unsigned short sLen, sMaxLen;
  } sFileName;
  const char *GetFileName() const {
    return sFileName.pString ? sFileName.pString : DAT_142c4bb83;
  }
};
class BSBethesdaPlatform {
  friend class BSModsManager;
  BSAsyncRequestBase *GetRequest(uint64_t) const;

public:
  bool DeleteRequest(uint64_t);
};
class BSModsManager {
  BSBethesdaPlatform *pParent;
  void OnDownloadBinaryData(uint64_t, bnet::UniquePtr<bnet::FileChunk> &&,
                            bnet::BNetError, const bnet::HttpResponseInfo &);
};

// src: PC_PDB_2019 0x142582fb0
void BSModsManager::OnDownloadBinaryData(
    uint64_t aOperationId, bnet::UniquePtr<bnet::FileChunk> &&aspResult,
    bnet::BNetError aeErrorCode,
    const bnet::HttpResponseInfo &arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode,
                                         arHttpResponseInfo);
  BSAsyncRequestBase *base = pParent->GetRequest(aOperationId);
  if (!base)
    return;
  BSDownloadRequest *request = dynamic_cast<BSDownloadRequest *>(base);
  if (!request)
    return;
  if (aeErrorCode == bnet::kSuccess && aspResult.m_ptr &&
      request->upStorageOut) {
    if (request->upStorageOut->Write(aspResult->m_bytesRead,
                                     aspResult->m_buffer) == 0) {
      if (aspResult->IsLast()) {
        request->upStorageOut.reset();
        if (request->callback)
          request->callback(kSuccess, aOperationId, request->GetFileName());
        pParent->DeleteRequest(aOperationId);
      } else {
        bnet_FileChunk_GetNextChunk(aspResult.m_ptr, request->upBuffer.get(),
                      request->uiBufferSize);
      }
    } else {
      request->upStorageOut.reset();
      if (request->callback)
        request->callback(kWriteFailed, aOperationId, request->GetFileName());
      pParent->DeleteRequest(aOperationId);
    }
  } else {
    if (request->callback)
      request->callback(GetBNetResult(aeErrorCode), aOperationId,
                        request->GetFileName());
    pParent->DeleteRequest(aOperationId);
  }
}
} // namespace BSPlatform
}   // namespace f4m_142582fb0
