#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include "BSTArray.h"

// @f4 0x1425831c0
// BSPlatform::BSModsManager::OnDownloadImage   bsmodsmanager.cpp:1015
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425831d0 {
#define _VARIADIC_MAX 10

namespace bnet {
enum BNetError : __int64 { BNET_OK };
class HttpResponseInfo;

template <class T> class UniquePtr {
public:
    T* get() const { return pObject; }
    T* pObject;
};
}

extern void* bnet_FileChunk_UNKNOWN_SIZE;

namespace bnet {
class FileChunk {
public:
    bool IsEmpty() const
    {
        if (pData == bnet_FileChunk_UNKNOWN_SIZE)
            return uiSize == 0;
        return pData == 0;
    }
    unsigned __int64 uiPad[3];
    unsigned __int64 uiSize;
    void* pData;
};
}

namespace BSPlatform {
enum BNetResult { BNET_RESULT_OK = 0, BNET_RESULT_NOT_FOUND = 4 };
BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

class BSBNetLogger {
public:
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    unsigned __int64 uiPad[7];
};

template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    Callback Callback;
};

typedef std::function<void(BNetResult, unsigned __int64)> DownloadCallback;

class BSBNetAccountManager;
class BSModsManager;

class BSBethesdaPlatform {
    friend class BSModsManager;
private:
    BSAsyncRequestBase* GetRequest(unsigned __int64 auiRequestId) const;
public:
    bool DeleteRequest(unsigned __int64 auiRequestId);
};

class BSModsManager {
private:
    void OnDownloadImage(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::FileChunk>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    unsigned __int64 uiUploadBufferSize;
    unsigned __int64 uiDownloadBufferSize;
};

// src: PC_PDB_2019 0x1425831d0
void BSModsManager::OnDownloadImage(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::FileChunk>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pBase = pParent->GetRequest(aOperationId);
    if (pBase) {
        BSAsyncRequest<DownloadCallback>* pRequest = dynamic_cast<BSAsyncRequest<DownloadCallback>*>(pBase);
        if (pRequest) {
            bnet::FileChunk* pChunk = aspResult.get();
            if (pChunk) {
                if (aeErrorCode == bnet::BNET_OK) {
                    if (pChunk->IsEmpty()) {
                        if (pRequest->Callback)
                            pRequest->Callback(BNET_RESULT_OK, aOperationId);
                    } else {
                        if (pRequest->Callback)
                            pRequest->Callback(BNET_RESULT_NOT_FOUND, aOperationId);
                    }
                } else {
                    if (pRequest->Callback)
                        pRequest->Callback(GetBNetResult(aeErrorCode), aOperationId);
                }
            } else {
                if (pRequest->Callback)
                    pRequest->Callback(GetBNetResult(aeErrorCode), aOperationId);
            }
        }
        pParent->DeleteRequest(aOperationId);
    }
}
}
}   // namespace f4m_1425831d0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142583300
// BSPlatform::BSModsManager::OnSubscribe   bsmodsmanager.cpp:1140
namespace f4m_142583310 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// The request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_142583310
{
    virtual ~BSAsyncRequestBase_142583310();
    unsigned long long unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_142583310 : BSAsyncRequestBase_142583310
{
    virtual ~BSAsyncRequest_142583310();
    Callback callback;
};

typedef BSAsyncRequest_142583310<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging(unsigned long long id, void* response, void* message);
extern "C" BSAsyncRequestBase_142583310* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" int BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct RequestOwner_142583310
{
    void* manager;
};

// The two integers the response message carries.
struct NetworkMessage
{
    int type;
    int sub;
};

// Finishes request a_id: runs the callback if one is registered, then drops the request.
void BSPlatform_BSModsManager_OnSubscribe(RequestOwner_142583310* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, NetworkMessage* a_message)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging(a_id, a_response, a_message);
    BSAsyncRequestBase_142583310* base = BSPlatform_BSBethesdaPlatform_GetRequest(a_self->manager, a_id);
    if (base) {
        int result = 0;
        ResultRequest* request = (ResultRequest*)RTDynamicCast(base, 0, (const void*)DAT_1438adda0,
                                                              (const void*)DAT_1438ade50, 0);
        if (request) {
            // This one message pair already carries its own result.
            if (a_message->type != 0x199 || a_message->sub != 0x32d7) {
                result = BSPlatform_GetBNetResult(a_response);
            }
            if (request->callback) {
                request->callback((BSPlatform::BNetResult)result, a_id);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(a_self->manager, a_id);
    }
}
}   // namespace f4m_142583310
