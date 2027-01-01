#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include "BSTArray.h"

// @f4 0x142583790
// BSPlatform::BSModsManager::OnFlagContent   bsmodsmanager.cpp:1679
namespace f4m_1425837a0 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_1425837a0
{
    virtual ~BSAsyncRequestBase_1425837a0();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_1425837a0 : BSAsyncRequestBase_1425837a0
{
    virtual ~BSAsyncRequest_1425837a0();
    Callback callback;
};

typedef BSAsyncRequest_1425837a0<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase_1425837a0* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct RequestOwner_1425837a0
{
    void* manager;
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void BSPlatform_BSModsManager_OnFlagContent(RequestOwner_1425837a0* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, void* a_extra)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging(a_id, a_response, a_extra);
    BSAsyncRequestBase_1425837a0* base = BSPlatform_BSBethesdaPlatform_GetRequest(a_self->manager, a_id);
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
}   // namespace f4m_1425837a0

// @f4 0x142583860
// BSPlatform::BSModsManager::OnGetAuthoredContentList   bsmodsmanager.cpp:1790
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142583870 {
#define _VARIADIC_MAX 10   // the game's std::function has ten _Nil slots

// BSTArray.h does not declare these constructors and destructors yet.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* apBase);                 // BSTArrayBase::BSTArrayBase
void BSTArrayBase_dtor(BSTArrayBase* apBase);                 // BSTArrayBase::~BSTArrayBase

struct HeapAllocatorPart : BSTArrayHeapAllocator
{
    HeapAllocatorPart() { BSTArrayHeapAllocator_ctor(this); }
    ~HeapAllocatorPart() { BSTArrayHeapAllocator_dtor(this); }
};
struct BasePart : BSTArrayBase
{
    BasePart() { BSTArrayBase_ctor(this); }
    ~BasePart() { BSTArrayBase_dtor(this); }
};

template <class T, class Allocator>
class BSTArray : public HeapAllocatorPart, public BasePart
{
public:
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }

    unsigned int Add(T&& arItem);

    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i) {
            pEntry->~T();
            ++pEntry;
        }
    }
};

namespace bnet {

enum BNetError : unsigned __int64 { BNET_OK };   // only "no error" (0) is used here

class HttpResponseInfo;

class UgcContent
{
public:
    char cUnknown[0xbfe0];   // layout not modelled: only the size is used here
};

template <class T>
class UniquePtr
{
public:
    T* operator->() const { return m_ptr; }
    operator bool() const { return m_ptr != 0; }

    T* m_ptr;
    void (*m_deleter)(T*);
};

namespace _impl {

template <class T> class StdAllocator;

template <class T, int N, bool B, class A>
class FixedVector
{
public:
    bool UsesHeap() const { return pFirst != pLast; }
    T* begin() { return UsesHeap() ? pFirst : (T*)aStorage; }
    T* end() { return UsesHeap() ? pFirst + uiSize : (T*)aStorage + uiSize; }

    T* pFirst;
    T* pLast;
    T* pEnd;
    uint64_t uiSize;
    char aStorage[N * sizeof(T)];   // inline storage for the first N items
};

}   // namespace _impl

class UgcPagedContentListResult
{
public:
    UniquePtr<_impl::FixedVector<UgcContent, 25, true, _impl::StdAllocator<UgcContent> > > m_content;   // guessed name
};

}   // namespace bnet

namespace BSPlatform {

enum BNetResult { BNET_RESULT_OK = 0 };   // only success (0) is named here

BNetResult GetBNetResult(bnet::BNetError aeError);

class BSUserContent
{
public:
    BSUserContent(const bnet::UgcContent& arContent);
    ~BSUserContent();

    char cUnknown[0x158];   // layout not modelled
};

class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
};

template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    Callback kCallback;   // guessed name
};

class BSBethesdaPlatform
{
public:
    virtual ~BSBethesdaPlatform();
    bool DeleteRequest(unsigned __int64 aOperationId);
private:
    BSAsyncRequestBase* GetRequest(unsigned __int64 aOperationId) const;
    friend class BSModsManager;
public:
    unsigned char ucUnknown08;   // meaning unknown: singleton base byte
    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
};

class BSBNetLogger
{
public:
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
                                         const bnet::HttpResponseInfo& arHttpResponseInfo);
};

class BSBNetAccountManager;

class BSModsManager
{
    void OnGetAuthoredContentList(unsigned __int64 aOperationId,
                                  bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
    static bool IsValidForCurrentPlatform(const bnet::UgcContent& arContent);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
};

typedef BSAsyncRequest<std::function<void (BNetResult, unsigned __int64,
                                           const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> >
    UserContentListRequest;

// src: PC_PDB_2019 0x142583870
void BSModsManager::OnGetAuthoredContentList(unsigned __int64 aOperationId,
                                             bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult,
                                             bnet::BNetError aeErrorCode,
                                             const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pBaseRequest = pParent->GetRequest(aOperationId);
    if (!pBaseRequest)
        return;

    UserContentListRequest* pRequest = dynamic_cast<UserContentListRequest*>(pBaseRequest);
    if (pRequest) {
        BNetResult eResult = GetBNetResult(aeErrorCode);
        BSTArray<BSUserContent, BSTArrayHeapAllocator> contentList;
        if (eResult == BNET_RESULT_OK && aspResult && aspResult->m_content) {
            for (bnet::UgcContent* pContent = aspResult->m_content->begin();
                 pContent != aspResult->m_content->end(); ++pContent) {
                if (pParent->bEditor || IsValidForCurrentPlatform(*pContent))
                    contentList.Add(BSUserContent(*pContent));
            }
        }
        if (pRequest->kCallback)
            pRequest->kCallback(eResult, aOperationId, contentList);
    }
    pParent->DeleteRequest(aOperationId);
}

}   // namespace BSPlatform
}   // namespace f4m_142583870
#pragma pop_macro("_VARIADIC_MAX")
