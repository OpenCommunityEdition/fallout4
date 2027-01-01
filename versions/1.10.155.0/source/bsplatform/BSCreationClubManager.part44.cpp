#include "f4_common.h"
#include <string.h>
#include <chrono>
#include <stdarg.h>
#include <stdlib.h>
#include <type_traits>
#include "BSTArray.h"
#include <functional>
#include <vector>
#include <new>
#include <xutility>
#include <atomic>
#include <cstring>
#include "BSSpinLock.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>
#include "MemoryManager.h"
#include <xmemory>
#include <utility>
#include <memory>
#include "Setting.h"

// @f4 0x1425c3f50
// BSPlatform::BSCreationClubManager::BSCreationClubManager   bscreationclubmanager.cpp:62
namespace f4m_1425c3f60 {
// src: PC_PDB_2019 0x1425c3f60
// BSPlatform::BSCreationClubManager::BSCreationClubManager(apParent, apAccountManager) (BSPlatform/BSCreationClubManager.cpp)

// BSTArrayHeapAllocator::BSTArrayHeapAllocator / ~BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase / ~BSTArrayBase
void BSTArrayHeapAllocator_ctor(void* apAllocator);
void BSTArrayHeapAllocator_dtor(void* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

// The allocator and count bases with their (out-of-line) constructors.
template <class Allocator>
struct BSTArrayAllocatorPart : Allocator
{
    BSTArrayAllocatorPart() { BSTArrayHeapAllocator_ctor(this); }
    ~BSTArrayAllocatorPart() { BSTArrayHeapAllocator_dtor(this); }
};

struct BSTArrayBasePart : BSTArrayBase
{
    BSTArrayBasePart() { BSTArrayBase_ctor(this); }
    ~BSTArrayBasePart() { BSTArrayBase_dtor(this); }
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayAllocatorPart<Allocator>, public BSTArrayBasePart
{
};

// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>, reduced)
class DynamicMemoryManagementPol;
template <class T, int N, class Policy>
class BSStringT
{
public:
    T* pString;          // 00
    uint16_t usLen;      // 08
    uint16_t usMaxLen;   // 0a
};

namespace BSPlatform
{
    class BSBethesdaPlatform;
    class BSBNetAccountManager;

    // src: PC_PDB_2019 (BSPlatform::BSCreationClubManager)
    class BSCreationClubManager
    {
    public:
        BSCreationClubManager(BSBethesdaPlatform* apParent, BSBNetAccountManager* apAccountManager);

        BSBethesdaPlatform* pParent;                                                   // 00
        BSBNetAccountManager* pAccountManager;                                         // 08
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol> > CachedCategories;   // 10
    };

    BSCreationClubManager::BSCreationClubManager(BSBethesdaPlatform* apParent, BSBNetAccountManager* apAccountManager)
        : pParent(apParent), pAccountManager(apAccountManager)
    {
    }
}
}   // namespace f4m_1425c3f60

// @f4 0x1425c3fa0
// BSPlatform::BSCreationClubManager::~BSCreationClubManager   bscreationclubmanager.cpp:69
namespace f4m_1425c3fb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void* BSTArray_dtor(void*);

void BSPlatform_BSCreationClubManager_dtor(Object* apArg1)
{
    BSTArray_dtor(&apArg1->m10);
}
}   // namespace f4m_1425c3fb0

// @f4 0x1425c3fb0
// BSPlatform::BSCreationClubManager::Initialize   bscreationclubmanager.cpp:77
namespace f4m_1425c3fc0 {
// Does nothing (an empty override or callback).
void BSPlatform_BSCreationClubManager_Initialize()
{
}
}   // namespace f4m_1425c3fc0

// @f4 0x1425c3fc0
// BSPlatform::BSCreationClubManager::Shutdown   bscreationclubmanager.cpp:85
namespace f4m_1425c3fd0 {
void BSPlatform_BSCreationClubManager_Shutdown()
{
}
}   // namespace f4m_1425c3fd0

// @f4 0x1425c3fd0
// BSPlatform::BSCreationClubManager::Update   bscreationclubmanager.cpp:93
namespace f4m_1425c3fe0 {
// Does nothing (an empty override or callback).
void BSPlatform_BSCreationClubManager_Update()
{
}
}   // namespace f4m_1425c3fe0

// @f4 0x1425c3fe0
// BSPlatform::BSCreationClubManager::IsPlatformInitialized   bscreationclubmanager.cpp:102
namespace f4m_1425c3ff0 {
struct TargetObject
{
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
};

extern "C" bool BSPlatform_BSCreationClubManager_IsPlatformInitialized(TargetObject* self)
{
    TargetObject* target = (TargetObject*)self->unk00;
    if (target != nullptr && target->unk0a != 0)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1425c3ff0

// @f4 0x1425c93b0
// BSPlatform::BSCreationClubManager::OnGetCategoriesList   bscreationclubmanager.cpp:1256
namespace f4m_1425c93c0 {
namespace bnet {


enum BNetError : __int64
{
    SystemInactive = 0x1LL,
    InvalidArgument = 0x2LL,
    Internal = 0x3LL,
    InternalJsonParserError = 0x4LL,
    InProgress = 0x6LL,
    IntegerOverflow = 0x7LL,
    CannotUseWithBeamAuth = 0x8LL,
    ResponseStatusParseError = 0x9LL,
    ResponseHeaderParseError = 0xALL
};

class HttpResponseInfo;

template <class T>
class UniquePtr
{
public:
    T* m_ptr;
    void (*m_deleter)(T*);
};

class UgcCategory
{
public:
    std::vector<char> vec;
    unsigned __int64 len;
    char inlineBuf[0x40];

    char const* c_str() const
    {
        return vec.capacity() ? vec.data() : inlineBuf;
    }
};

class UgcListCategoriesResult
{
public:
    std::vector<UgcCategory> vec;
    unsigned int count;
    unsigned int pad1c;
    UgcCategory inlineBuf[1];

    UgcCategory const* Begin() const
    {
        return vec.empty() ? inlineBuf : vec.data();
    }
};

}  

class DynamicMemoryManagementPol;

template <class T, int N, class Policy>
class BSStringT;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* data() { return (T*)this->QBuffer(); }
    template <class U>
    unsigned int Add(U val);
};

namespace BSPlatform {


enum BNetResult : __int32
{
    BNET_SUCCESS = 0x0,
    BNET_IN_PROGRESS = 0x1,
    BNET_INVALID_REQUEST_ID = 0x2,
    BNET_INVALID_ARGUMENT = 0x3,
    BNET_UNKNOWN_ERROR = 0x4,
    BNET_NOT_ENABLED = 0x5
};

typedef BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CategoryArray;


typedef std::function<void(BNetResult, unsigned __int64, CategoryArray const&)> BNetStringListCallback;


class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();
    unsigned char m_pad[0x38];
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequest();
    T callback;
};

class BSBethesdaPlatform;

class BSBNetAccountManager;

class BSCreationClubManager
{
public:
    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    CategoryArray CachedCategories;

private:
    void OnGetCategoriesList(unsigned __int64 aOperationId,
        bnet::UniquePtr<bnet::UgcListCategoriesResult>&& aupResult,
        bnet::BNetError aeErrorCode, bnet::HttpResponseInfo const& arHttpResponseInfo);
};

}  

extern unsigned char DAT_1438adda0[];
extern unsigned char DAT_1438ae060[];

void BSPlatform_BSBNetLogger_SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
    bnet::HttpResponseInfo const& arHttpResponseInfo);
BSPlatform::BSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(BSPlatform::BSBethesdaPlatform* pPlatform, unsigned __int64 aOperationId);
void* RTDynamicCast(void* pObject, int vfDelta, void* pSrcType, void* pTargetType, int isReference);
BSPlatform::BNetResult BSPlatform_GetBNetResult(bnet::BNetError aeErrorCode);
void BSTArray_Clear(BSPlatform::CategoryArray* pArray, bool abDeallocate);
unsigned int BSTArray_SetAllocSize(BSPlatform::CategoryArray* pArray, unsigned int aSize);
bnet::UgcCategory* impl_FixedVector_cend(const bnet::UgcListCategoriesResult* resp);
void BSTArray_Add(BSPlatform::CategoryArray* pArray, char const* apString);
int ArrayPartitionRecursive_f(BSPlatform::CategoryArray* pArray, void* pLess, unsigned int aFirst, unsigned int aLast);
void ArrayQuickSortRecursive_f(BSPlatform::CategoryArray* pArray, void* pLess, unsigned int aFirst, unsigned int aLast);
void BSPlatform_BSBethesdaPlatform_DeleteRequest(BSPlatform::BSBethesdaPlatform* pPlatform, unsigned __int64 aOperationId);

struct CategoryLess
{
};

static inline void SortCachedCategories(BSPlatform::CategoryArray& arr, CategoryLess const& less)
{
    if (arr.size > 1)
    {
        unsigned int high = arr.size - 1;
        if (high != 0)
        {
            unsigned int pivot = ArrayPartitionRecursive_f(&arr, (void*)&less, 0, high);
            if (pivot > 0)
                ArrayQuickSortRecursive_f(&arr, (void*)&less, 0, pivot - 1);
            if (pivot < arr.size - 1)
                ArrayQuickSortRecursive_f(&arr, (void*)&less, pivot + 1, high);
        }
    }
}

// src: PC_PDB_2019 0x1425c93c0
void BSPlatform::BSCreationClubManager::OnGetCategoriesList(unsigned __int64 aOperationId,
    bnet::UniquePtr<bnet::UgcListCategoriesResult>&& aupResult, bnet::BNetError aeErrorCode,
    bnet::HttpResponseInfo const& arHttpResponseInfo)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase* pRequest = BSPlatform_BSBethesdaPlatform_GetRequest(this->pParent, aOperationId);
    if (pRequest == nullptr)
        return;

    BSAsyncRequest<BNetStringListCallback>* pTyped =
        dynamic_cast<BSAsyncRequest<BNetStringListCallback>*>(pRequest);
    if (pTyped != nullptr)
    {
        BNetResult eResult = BSPlatform_GetBNetResult(aeErrorCode);
        if (eResult == BNET_SUCCESS)
        {
            bnet::UgcListCategoriesResult* pResult = aupResult.m_ptr;
            if (pResult != nullptr)
            {
                BSTArray_Clear(&this->CachedCategories, true);
                BSTArray_SetAllocSize(&this->CachedCategories, (unsigned int)pResult->count);

                for (bnet::UgcCategory const* pCategory = pResult->Begin();
                     pCategory != impl_FixedVector_cend(pResult); ++pCategory)
                {
                    this->CachedCategories.Add<char const*>(pCategory->c_str());
                }

                SortCachedCategories(this->CachedCategories, CategoryLess());
            }
        }
        if (pTyped->callback)
            pTyped->callback(eResult, aOperationId, this->CachedCategories);
    }
    BSPlatform_BSBethesdaPlatform_DeleteRequest(this->pParent, aOperationId);
}
}   // namespace f4m_1425c93c0

// @f4 0x1425c99e0
// BSPlatform::BSCreationClubManager::OnCreateCreation   bscreationclubmanager.cpp:1755
namespace f4m_1425c99f0 {
// Target is a completion callback for BSPlatform async requests; the name is a
// placeholder.  Types and RTTI come from the executable's own RTTI records.
extern "C" {
void BSPlatform_BSBNetLogger_SubmitResponseForLogging(void* a, void* b, void* c);
void* BSPlatform_BSBethesdaPlatform_GetRequest(void* a, void* b);
void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* a, void* b);
int BSPlatform_GetBNetResult(void* a);
void std_Func_class_op_call(void* out, void* zero, void* owner, void* data);
extern const char DAT_142c4bb83[];
}

namespace BSPlatform {

enum class BNetResult : int {
    Success = 0,
    Failure = 1
};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
};

typedef std::function<void(BNetResult, uint64_t, const char*)> CompletionCallback;

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    char reserved[0x40 - sizeof(void*)];
    T callback;
};

} // namespace BSPlatform

struct RequestHolder {
    void* request;
};

struct StringRange {
    char reserved0[8];
    char* end;
    char reserved10[8];
    void* inlineEnd;
    char reserved20[8];
    char inlineData[0x10];
};

void BSPlatform_BSCreationClubManager_OnCreateCreation(RequestHolder* holder, uint64_t owner, StringRange** range,
                   void* key, void* extra)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging(reinterpret_cast<void*>(owner), key, extra);

    BSPlatform::BSAsyncRequestBase* base = static_cast<BSPlatform::BSAsyncRequestBase*>(
        BSPlatform_BSBethesdaPlatform_GetRequest(holder->request, reinterpret_cast<void*>(owner)));
    if (!base)
        return;

    BSPlatform::BSAsyncRequest<BSPlatform::CompletionCallback>* request =
        dynamic_cast<BSPlatform::BSAsyncRequest<BSPlatform::CompletionCallback>*>(base);
    if (!request)
        goto done;

    BSPlatform::BNetResult result = static_cast<BSPlatform::BNetResult>(BSPlatform_GetBNetResult(key));
    if (!request->callback)
        goto done;

    if (result == BSPlatform::BNetResult::Success) {
        StringRange* strings = *range;
        if (strings) {
            char* text = strings->end;
            if (strings->inlineEnd == text)
                text = strings->inlineData;
            std_Func_class_op_call(&request->callback, 0, reinterpret_cast<void*>(owner), text);
            goto done;
        }
    }

    request->callback(result, owner, DAT_142c4bb83);

done:
    BSPlatform_BSBethesdaPlatform_DeleteRequest(holder->request, reinterpret_cast<void*>(owner));
}
}   // namespace f4m_1425c99f0

// @f4 0x1425c9af0
// BSPlatform::BSCreationClubManager::OnUpdateCreation   bscreationclubmanager.cpp:1866
namespace f4m_1425c9b00 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_1425c9b00
{
    virtual ~BSAsyncRequestBase_1425c9b00();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_1425c9b00 : BSAsyncRequestBase_1425c9b00
{
    virtual ~BSAsyncRequest_1425c9b00();
    Callback callback;
};

typedef BSAsyncRequest_1425c9b00<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase_1425c9b00* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct RequestOwner_1425c9b00
{
    void* manager;
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void BSPlatform_BSCreationClubManager_OnUpdateCreation(RequestOwner_1425c9b00* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, void* a_extra)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging(a_id, a_response, a_extra);
    BSAsyncRequestBase_1425c9b00* base = BSPlatform_BSBethesdaPlatform_GetRequest(a_self->manager, a_id);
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
}   // namespace f4m_1425c9b00

// @f4 0x1425c9bc0
// BSPlatform::BSCreationClubManager::OnDeleteCreation   bscreationclubmanager.cpp:1961
namespace f4m_1425c9bd0 {
namespace BSPlatform {
    enum BNetResult { Success = 0 };

    class BSAsyncRequestBase {
    public:
        virtual ~BSAsyncRequestBase();

    private:
        unsigned char requestState[0x38];
    };

    template<class Callback>
    class BSAsyncRequest : public BSAsyncRequestBase {
    public:
        Callback callback;
    };
}

typedef uint64_t RequestId;
typedef BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, RequestId)> > CompletionRequest;

struct RequestRegistry;
struct ResultPayload;
struct RequestEvent;
struct RequestStatus;

struct RequestManager {
    RequestRegistry* registry;
};

void BSPlatform_BSBNetLogger_SubmitResponseForLogging(RequestId request, const ResultPayload* payload, const RequestStatus* status);
BSPlatform::BSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(RequestRegistry* registry, RequestId request);
BSPlatform::BNetResult BSPlatform_GetBNetResult(const ResultPayload* payload);
void BSPlatform_BSBethesdaPlatform_DeleteRequest(RequestRegistry* registry, RequestId request);

void BSPlatform_BSCreationClubManager_OnDeleteCreation(RequestManager* manager, RequestId request, const RequestEvent*,
    const ResultPayload* payload, const RequestStatus* status)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging(request, payload, status);
    BSPlatform::BSAsyncRequestBase* pendingRequest = BSPlatform_BSBethesdaPlatform_GetRequest(manager->registry, request);
    if (pendingRequest) {
        CompletionRequest* completion = dynamic_cast<CompletionRequest*>(pendingRequest);
        if (completion) {
            const BSPlatform::BNetResult result = BSPlatform_GetBNetResult(payload);
            if (completion->callback)
                completion->callback(result, request);
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(manager->registry, request);
    }
}
}   // namespace f4m_1425c9bd0

// @f4 0x1425ca240
// <lambda_f0b55f18912cae1fd1caa24112611e2d>::<lambda_f0b55f18912cae1fd1caa24112611e2d>   bscreationclubmanager.cpp:1658
namespace f4m_1425ca250 {
struct Base
{
    virtual Base *clone(Base *outer);
};

struct InnerBase
{
    ~InnerBase();

    char pad0[0x18];
    Base *member;     // +0x18
};

struct Inner : InnerBase
{
    __forceinline Inner(const Inner &src)
    {
        Base *m = src.member;
        if (!m)
            member = 0;
        else
        {
            if (m == (Base *)&src)
                member = m->clone((Base *)this);
            else
                member = m->clone(0);
        }
    }
};

struct Outer
{
    __forceinline Outer(void *aHeader, const Inner &src) : header(aHeader), inner(src) {}

    void *header;     // +0
    Inner inner;      // +8
};

// src: reasoned (copy constructor of a derived object holding a cloned pointer)
Outer *lambda_f0b55f18_ctor(Outer *dst, void *header, Inner *src)
{
    dst->Outer::Outer(header, *src);
    return dst;
}
}   // namespace f4m_1425ca250

// @f4 0x1425ca420
// <lambda_0fb5607cc13ade26aa5aae69ef117f05>::<lambda_0fb5607cc13ade26aa5aae69ef117f05>   bscreationclubmanager.cpp:1628
namespace f4m_1425ca430 {

struct FunctionImpl
{
    virtual FunctionImpl* Clone(void* space);
};

// The stored call; its base is what gets destroyed when a clone throws.
struct FunctionBase
{
    FunctionBase() {}
    ~FunctionBase();

    char space[0x18];
    FunctionImpl* impl;
};

struct Function : FunctionBase
{
    __forceinline Function(const Function& other)
    {
        if (!other.impl)
            impl = 0;
        else if (other.impl == (FunctionImpl*)&other)
            impl = other.impl->Clone(this);
        else
            impl = other.impl->Clone(0);
    }
};

struct Holder
{
    Function function;
    void* tail;

    __forceinline Holder(const Function& aFunction, void* const& aTail) : function(aFunction), tail(aTail) {}
};

// src: reasoned (copy constructor of an object holding a cloned pointer member)
Holder* lambda_0fb5607c_ctor(Holder* dst, Holder* src, void* const* tail)
{
    dst->Holder::Holder(src->function, *tail);
    return dst;
}

}   // namespace f4m_1425ca430

// @f4 0x1425ca720
// std::_Func_impl<std::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425ca730 {

namespace BSPlatform {
enum BNetResult {
    kBNetResult_Ok = 0
};
struct BSCreation;
}

struct CreationCallbackBase {
    CreationCallbackBase() {}
    virtual ~CreationCallbackBase();
};

struct CreationCallbackCapture {
    std::function<void()> callback;
    uint64_t context;

    CreationCallbackCapture(const CreationCallbackCapture& other)
        : callback(other.callback), context(other.context) {}
};

template <class Callable>
struct CallableWrapper {
    Callable obj;
    CallableWrapper(Callable&& val) : obj(std::forward<Callable>(val)) {}
};

// src: PC_PDB_2019 0x1425d2b00
struct std_Func_impl_ctor : public CreationCallbackBase {
    CallableWrapper<CreationCallbackCapture> callee;

    std_Func_impl_ctor(CreationCallbackCapture&& val, const void* alloc);
    virtual ~std_Func_impl_ctor();
};

std_Func_impl_ctor::std_Func_impl_ctor(CreationCallbackCapture&& val, const void* alloc)
    : CreationCallbackBase()
    , callee(std::forward<CreationCallbackCapture>(val)) {
    (void)alloc;
}
}   // namespace f4m_1425ca730

// @f4 0x1425ca960
// std::_Func_impl<std::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllo   functional:239
namespace f4m_1425ca970 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// src: PC_PDB_2019 0x1425ca970

extern "C" const void* const DAT_143048cb8;

struct _Func_base {
    ~_Func_base();
};

struct Lambda_f0b55f18912cae1fd1caa24112611e2d {
    void* m_this;
    std::function<void(int, unsigned long long, const void*)> m_callback;
};

struct _Func_impl_1425ca970 : _Func_base {
    const void* _Vptr;
    Lambda_f0b55f18912cae1fd1caa24112611e2d _Callee;

    _Func_impl_1425ca970(Lambda_f0b55f18912cae1fd1caa24112611e2d&& val, void* alloc);
};

_Func_impl_1425ca970::_Func_impl_1425ca970(Lambda_f0b55f18912cae1fd1caa24112611e2d&& val, void* alloc)
    : _Vptr(&DAT_143048cb8), _Callee(static_cast<Lambda_f0b55f18912cae1fd1caa24112611e2d&&>(val))
{
}
}   // namespace f4m_1425ca970

// @f4 0x1425caa30
// std::_Callable_base<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>::_Callable_base<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0><<lambda_0fb5607cc13ade26aa5aae69ef117f05> &>   xrefwrap:317
namespace f4m_1425caa40 {
struct Base
{
    virtual Base *clone(void *outer);
};
struct FuncBase
{
    char pad0[0x18];
    Base *member;     // +0x18
    ~FuncBase();
};
struct Func : FuncBase
{
    Func(const Func &src)
    {
        Base *m = src.member;
        if (!m)
            member = 0;
        else
        {
            if (m == (Base *)&src)
                member = m->clone(this);
            else
                member = m->clone(0);
        }
    }
};
struct Holder
{
    Func func;
    void *tail;       // +0x20
    Holder(const Holder &src);
};
Holder::Holder(const Holder &src) : func(src.func), tail(src.tail)
{
}
}   // namespace f4m_1425caa40

// @f4 0x1425cabf0
// std::_Callable_base<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>::_Callable_base<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0><<lambda_f0b55f18912cae1fd1caa24112611e2d> &>   xrefwrap:317
namespace f4m_1425cac00 {
struct Base
{
    virtual Base *clone(Base *outer);
};

struct InnerBase
{
    ~InnerBase();

    char pad0[0x18];
    Base *member;     // +0x18
};

struct Inner : InnerBase
{
    __forceinline Inner(const Inner &src)
    {
        Base *m = src.member;
        if (!m)
            member = 0;
        else
        {
            if (m == (Base *)&src)
                member = m->clone((Base *)this);
            else
                member = m->clone(0);
        }
    }
};

struct Outer
{
    __forceinline Outer(const Outer &src) : header(src.header), inner(src.inner) {}

    void *header;     // +0
    Inner inner;      // +8
};

// src: reasoned (copy constructor of a derived object holding a cloned pointer)
Outer *std_Callable_base_ctor(Outer *dst, Outer *src)
{
    dst->Outer::Outer(*src);
    return dst;
}
}   // namespace f4m_1425cac00

// @f4 0x1425cacd0
// std::_Func_impl<std::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425cace0 {

namespace BSPlatform {
enum BNetResult {
    kBNetResult_Ok = 0
};
struct BSCreation;
}

struct CreationCallbackBase {
    CreationCallbackBase() {}
    virtual ~CreationCallbackBase();
};

struct CreationCallbackCapture {
    std::function<void()> callback;
    uint64_t context;

    CreationCallbackCapture(const CreationCallbackCapture& other)
        : callback(other.callback), context(other.context) {}
};

template <class Callable>
struct CallableWrapper {
    Callable obj;
    CallableWrapper(Callable&& val) : obj(std::forward<Callable>(val)) {}
};

// src: PC_PDB_2019 0x1425d2b00
struct std_Func_impl_ctor_2 : public CreationCallbackBase {
    CallableWrapper<CreationCallbackCapture> callee;

    std_Func_impl_ctor_2(CreationCallbackCapture&& val, const void* alloc);
    virtual ~std_Func_impl_ctor_2();
};

std_Func_impl_ctor_2::std_Func_impl_ctor_2(CreationCallbackCapture&& val, const void* alloc)
    : CreationCallbackBase()
    , callee(std::forward<CreationCallbackCapture>(val)) {
    (void)alloc;
}
}   // namespace f4m_1425cace0

// @f4 0x1425caf10
// std::_Func_impl<std::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllo   functional:239
namespace f4m_1425caf20 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x1425caf20

extern "C" const void* const DAT_143048cb8;

struct _Func_base {
    ~_Func_base();
};

struct Lambda_f0b55f18912cae1fd1caa24112611e2d {
    void* m_this;
    std::function<void(int, unsigned long long, const void*)> m_callback;
};

struct _Func_impl_1425caf20 : _Func_base {
    const void* _Vptr;
    Lambda_f0b55f18912cae1fd1caa24112611e2d _Callee;

    _Func_impl_1425caf20(Lambda_f0b55f18912cae1fd1caa24112611e2d&& val, void* alloc);
};

_Func_impl_1425caf20::_Func_impl_1425caf20(Lambda_f0b55f18912cae1fd1caa24112611e2d&& val, void* alloc)
    : _Vptr(&DAT_143048cb8), _Callee(static_cast<Lambda_f0b55f18912cae1fd1caa24112611e2d&&>(val))
{
}
}   // namespace f4m_1425caf20

// @f4 0x1425cafe0
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation cons   functional:673
namespace f4m_1425caff0 {
// std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation&)> built from a lambda
// of BSPlatform/BSCreationClubManager.cpp (lambda_0334f482...): the VS2012 <functional> constructor allocates the
// _Func_impl<_Callable_obj<lambda>, std::allocator<...>> with the game's operator new, constructs it from the
// lambda and stores it as the function's implementation.

// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

    static char DAT_1438cc980;            // the singleton's storage (cbuffer)
    static unsigned int DAT_1438cce00;    // its init fence

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// std::allocator::allocate with the game's operator new inlined
template <class T>
struct GameAllocator
{
    T* allocate(size_t count)
    {
        void* ptr = 0;
        if (count != 0
            && (((size_t)(-1) / sizeof(T) < count)
                || (ptr = MemoryManager::GetSingleton().Allocate(count * sizeof(T), 0, false)) == 0))
            std::_Xbad_alloc();
        return (T*)ptr;
    }
};

// the _Func_impl vtable
extern const void* const DAT_143048938[];

// the lambda's captures
struct CreationResultLambda0334f482
{
    void* capture00;
    void* capture08;
};

struct CreationResultLambda0334f482FuncImpl
{
    CreationResultLambda0334f482FuncImpl(const CreationResultLambda0334f482& func) : vftable(DAT_143048938), callee(func) {}

    const void* const* vftable;
    CreationResultLambda0334f482 callee;
    char allocator;   // the empty std::allocator
};

// _Func_class<void, BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation&>
struct CreationResultFunctionBase
{
    CreationResultFunctionBase() {}
    ~CreationResultFunctionBase();

    void* space[3];                                // small-object storage
    CreationResultLambda0334f482FuncImpl* impl;    // 18
};

// std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation&)>
struct CreationResultFunction : CreationResultFunctionBase
{
    CreationResultFunction(CreationResultLambda0334f482&& func);
};

// src: PC_PDB_2019 0x1425caff0
CreationResultFunction::CreationResultFunction(CreationResultLambda0334f482&& func)
{
    GameAllocator<CreationResultLambda0334f482FuncImpl> al;
    CreationResultLambda0334f482FuncImpl* ptr = al.allocate(1);
    impl = ::new (ptr) CreationResultLambda0334f482FuncImpl(func);
}
}   // namespace f4m_1425caff0

// @f4 0x1425cb090
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)><<lambda_07bd1a2a24b5297104651f958fd07edd> >   functional:673
namespace f4m_1425cb0a0 {
extern char DAT_143048af8[];

struct Lambda {
    void* capture;
};

struct FuncImpl {
    void* vtable;
    void* capture;
    char pad[8];
    void* self;
};

FuncImpl* std_function_ctor(FuncImpl* obj, Lambda* src)
{
    try
    {
        FuncImpl* impl;
        if (obj)
        {
            obj->vtable = DAT_143048af8;
            obj->capture = src->capture;
            impl = obj;
        }
        else
        {
            impl = 0;
        }
        obj->self = impl;
        return obj;
    }
    catch (...)
    {
        __assume(0);
    }
}
}   // namespace f4m_1425cb0a0

// @f4 0x1425cb0f0
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)><<lambda_0bac696f8a7e0d598f906fcbb5de76d4> >   functional:673
namespace f4m_1425cb100 {
extern char DAT_1430489f8[];

struct Lambda
{
    void* capture;
};

struct FuncImpl
{
    void* vtable;
    void* capture;
    char pad[8];
    void* self;
};

// src: PC_PDB_2019 0x1425cb100
FuncImpl* std_function_ctor_2(FuncImpl* obj, Lambda* src)
{
    try
    {
        FuncImpl* impl;
        if (obj)
        {
            obj->vtable = DAT_1430489f8;
            obj->capture = src->capture;
            impl = obj;
        }
        else
        {
            impl = 0;
        }
        obj->self = impl;
        return obj;
    }
    catch (...)
    {
        __assume(0);
    }
}
}   // namespace f4m_1425cb100

// @f4 0x1425cb130
// std::_Callable_base<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>::_Callable_base<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0><<lambda_0fb5607cc13ade26aa5aae69ef117f05> >   xrefwrap:317
namespace f4m_1425cb140 {

struct FunctionImpl
{
    virtual FunctionImpl* Clone(void* space);
};

// The stored call; its base is what gets destroyed when a clone throws.
struct FunctionBase
{
    FunctionBase() {}
    ~FunctionBase();

    char space[0x18];
    FunctionImpl* impl;
};

struct Function : FunctionBase
{
    __forceinline Function(const Function& other)
    {
        if (!other.impl)
            impl = 0;
        else if (other.impl == (FunctionImpl*)&other)
            impl = other.impl->Clone(this);
        else
            impl = other.impl->Clone(0);
    }
};

struct Holder
{
    Function function;
    void* tail;

    __forceinline Holder(const Function& aFunction, void* const& aTail) : function(aFunction), tail(aTail) {}
};

// src: reasoned (copy constructor of an object holding a cloned pointer)
Holder* std_Callable_base_ctor_2(Holder* dst, Holder* src)
{
    dst->Holder::Holder(src->function, src->tail);
    return dst;
}

}   // namespace f4m_1425cb140

// @f4 0x1425cb190
// std::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0><<lambda_0fb5607cc13ade26aa5aae69ef117f05> >   xrefwrap:415
namespace f4m_1425cb1a0 {

struct FunctionImpl
{
    virtual FunctionImpl* Clone(void* space);
};

// The stored call; its base is what gets destroyed when a clone throws.
struct FunctionBase
{
    FunctionBase() {}
    ~FunctionBase();

    char space[0x18];
    FunctionImpl* impl;
};

struct Function : FunctionBase
{
    __forceinline Function(const Function& other)
    {
        if (!other.impl)
            impl = 0;
        else if (other.impl == (FunctionImpl*)&other)
            impl = other.impl->Clone(this);
        else
            impl = other.impl->Clone(0);
    }
};

struct Holder
{
    Function function;
    void* tail;

    __forceinline Holder(const Function& aFunction, void* const& aTail) : function(aFunction), tail(aTail) {}
};

// src: reasoned (copy constructor of an object holding a cloned pointer member)
Holder* std_Callable_base_ctor_3(Holder* dst, Holder* src)
{
    dst->Holder::Holder(src->function, src->tail);
    return dst;
}

}   // namespace f4m_1425cb1a0

// @f4 0x1425cb1f0
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __i   functional:673
namespace f4m_1425cb200 {
extern void std_Func_class_Do_alloc(void*, void*, void*);

struct FunctionBase {
    int64_t state;
    ~FunctionBase() { state = 0; }
};

struct std_function_ctor_3 : FunctionBase {
    std_function_ctor_3(void*& callable);
};

std_function_ctor_3::std_function_ctor_3(void*& callable)
{
    int64_t status;
    std_Func_class_Do_alloc(this, &callable, &status);
}
}   // namespace f4m_1425cb200

// @f4 0x1425cb260
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __i   functional:673
namespace f4m_1425cb270 {
// src: PC_PDB_2019 0x1425cb270
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_143048bb8[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { ~FuncBase(); uint8_t pad[0x18]; FuncImpl* impl; };
struct Func : FuncBase { __forceinline Func(const void* lambda); };
Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_143048bb8;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}

Func* Construct(Func* self, const void* lambda) {
    self->Func::Func(lambda);
    return self;
}
}   // namespace f4m_1425cb270

// @f4 0x1425cb330
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __i   functional:673
namespace f4m_1425cb340 {
// src: PC_PDB_2019 0x1425cb340
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_143048c38[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_143048c38;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}
}   // namespace f4m_1425cb340

// @f4 0x1425cb400
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __i   functional:673
namespace f4m_1425cb410 {
// src: PC_PDB_2019 0x1425cb410
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_143048b78[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_143048b78;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}
}   // namespace f4m_1425cb410

// @f4 0x1425cb4d0
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)><<lambda_5e1d78085d6cfb76254daa   functional:673
namespace f4m_1425cb4e0 {
// src: PC_PDB_2019 0x1425cb4e0
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_143048d38[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_143048d38;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}
}   // namespace f4m_1425cb4e0

// @f4 0x1425cb580
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)><<lambda_686312c712459af8e284b8c88446107a> >   functional:673
namespace f4m_1425cb590 {

extern char DAT_143048a38[]; // the table of the stored call

// A std::function whose target fits in its own buffer.
struct FuncTarget {
    const void* vtable;
    void* capture;

    FuncTarget(void* const& apCapture) : vtable(DAT_143048a38), capture(apCapture) {}
};

struct FuncBase {
    static FuncTarget* AllocateLarge(size_t aSize);
    ~FuncBase();

    char space[0x18];
    FuncTarget* self;
};

struct FuncImpl : FuncBase {
    __forceinline FuncImpl(void* const& apCapture)
    {
        if (sizeof(FuncTarget) <= sizeof(space))
            self = ::new (static_cast<void*>(space)) FuncTarget(apCapture);
        else
            self = AllocateLarge(sizeof(FuncTarget));
    }
};

FuncImpl* std_function_ctor_4(FuncImpl* obj, void* src)
{
    obj->FuncImpl::FuncImpl(*(void**)src);
    return obj;
}

}   // namespace f4m_1425cb590

// @f4 0x1425cb600
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __i   functional:673
namespace f4m_1425cb610 {
// src: PC_PDB_2019 0x1425cb610
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_143048b38[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_143048b38;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}
}   // namespace f4m_1425cb610

// @f4 0x1425cb6b0
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)><<lambda_7f629fda89b801fdf6de6977c634dbfe> >   functional:673
namespace f4m_1425cb6c0 {

extern char DAT_143048ab8[]; // the table of the stored call

// A std::function whose target fits in its own buffer.
struct FuncTarget {
    const void* vtable;
    void* capture;

    FuncTarget(void* const& apCapture) : vtable(DAT_143048ab8), capture(apCapture) {}
};

struct FuncBase {
    static FuncTarget* AllocateLarge(size_t aSize);
    ~FuncBase();

    char space[0x18];
    FuncTarget* self;
};

struct FuncImpl : FuncBase {
    __forceinline FuncImpl(void* const& apCapture)
    {
        if (sizeof(FuncTarget) <= sizeof(space))
            self = ::new (static_cast<void*>(space)) FuncTarget(apCapture);
        else
            self = AllocateLarge(sizeof(FuncTarget));
    }
};

FuncImpl* std_function_ctor_5(FuncImpl* obj, void* src)
{
    obj->FuncImpl::FuncImpl(*(void**)src);
    return obj;
}

}   // namespace f4m_1425cb6c0

// @f4 0x1425cb710
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)><<lambda_95f5adb313c553bd8033fb5afcf6ba4d> >   functional:673
namespace f4m_1425cb720 {

extern char DAT_143048a78[]; // the table of the stored call

// A std::function whose target fits in its own buffer.
struct FuncTarget {
    const void* vtable;
    void* capture;

    FuncTarget(void* const& apCapture) : vtable(DAT_143048a78), capture(apCapture) {}
};

struct FuncBase {
    static FuncTarget* AllocateLarge(size_t aSize);
    ~FuncBase();

    char space[0x18];
    FuncTarget* self;
};

struct FuncImpl : FuncBase {
    __forceinline FuncImpl(void* const& apCapture)
    {
        if (sizeof(FuncTarget) <= sizeof(space))
            self = ::new (static_cast<void*>(space)) FuncTarget(apCapture);
        else
            self = AllocateLarge(sizeof(FuncTarget));
    }
};

FuncImpl* std_function_ctor_6(FuncImpl* obj, void* src)
{
    obj->FuncImpl::FuncImpl(*(void**)src);
    return obj;
}

}   // namespace f4m_1425cb720

// @f4 0x1425cb770
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)><<lambda_a48f425a71cf820f5ea84b6e8daacfed> >   functional:673
namespace f4m_1425cb780 {
extern char DAT_143048978[];

struct Lambda {
    void* capture;
};

struct FuncImpl {
    void* vtable;
    void* capture;
    char pad[8];
    void* self;
};

FuncImpl* std_function_ctor_7(FuncImpl* obj, Lambda* src)
{
    try
    {
        FuncImpl* impl;
        if (obj)
        {
            obj->vtable = DAT_143048978;
            obj->capture = src->capture;
            impl = obj;
        }
        else
        {
            impl = 0;
        }
        obj->self = impl;
        return obj;
    }
    catch (...)
    {
        __assume(0);
    }
}
}   // namespace f4m_1425cb780

// @f4 0x1425cb7d0
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)><<lambda_a4dff8aef94e3969d67ebf3e1c581996> >   functional:673
namespace f4m_1425cb7e0 {
extern char DAT_143048d78[];

struct Lambda
{
    void* capture;
};

struct FuncImpl
{
    void* vtable;
    void* capture;
    char pad[8];
    void* self;
};

// src: PC_PDB_2019 0x1425cb7e0
FuncImpl* std_function_ctor_8(FuncImpl* obj, Lambda* src)
{
    try
    {
        FuncImpl* impl;
        if (obj)
        {
            obj->vtable = DAT_143048d78;
            obj->capture = src->capture;
            impl = obj;
        }
        else
        {
            impl = 0;
        }
        obj->self = impl;
        return obj;
    }
    catch (...)
    {
        __assume(0);
    }
}
}   // namespace f4m_1425cb7e0

// @f4 0x1425cb830
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)><<lambda_a9ebd384ee3271b6300721ad3ed6fe19> >   functional:673
namespace f4m_1425cb840 {
extern char DAT_143048db8[];

struct Lambda {
    void* capture;
};

struct FuncImpl {
    void* vtable;
    void* capture;
    char pad[8];
    void* self;
};

FuncImpl* std_function_ctor_9(FuncImpl* obj, Lambda* src)
{
    try
    {
        FuncImpl* impl;
        if (obj)
        {
            obj->vtable = DAT_143048db8;
            obj->capture = src->capture;
            impl = obj;
        }
        else
        {
            impl = 0;
        }
        obj->self = impl;
        return obj;
    }
    catch (...)
    {
        __assume(0);
    }
}
}   // namespace f4m_1425cb840

// @f4 0x1425cb8b0
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &)>::function<void __cdecl(enum BSPlatform::   functional:673
namespace f4m_1425cb8c0 {
// src: PC_PDB_2019 0x1425cb8c0
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_143048bf8[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_143048bf8;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}
}   // namespace f4m_1425cb8c0

// @f4 0x1425cb980
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __i   functional:673
namespace f4m_1425cb990 {
// src: PC_PDB_2019 0x1425cb990
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_143048df8[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_143048df8;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}
}   // namespace f4m_1425cb990

// @f4 0x1425cba50
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,int)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,int)><<lambda_e3889e3fd67be681b38effba84b8c044> >   functional:673
namespace f4m_1425cba60 {
// src: PC_PDB_2019 0x1425cba60
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_1430489b8[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_1430489b8;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}
}   // namespace f4m_1425cba60

// @f4 0x1425cbae0
// std::_Callable_base<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>::_Callable_base<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0><<lambda_f0b55f18912cae1fd1caa24112611e2d> >   xrefwrap:317
namespace f4m_1425cbaf0 {
struct Base
{
    virtual Base *clone(Base *outer);
};

struct InnerBase
{
    ~InnerBase();

    char pad0[0x18];
    Base *member;     // +0x18
};

struct Inner : InnerBase
{
    __forceinline Inner(const Inner &src)
    {
        Base *m = src.member;
        if (!m)
            member = 0;
        else
        {
            if (m == (Base *)&src)
                member = m->clone((Base *)this);
            else
                member = m->clone(0);
        }
    }
};

struct Outer
{
    __forceinline Outer(const Outer &src) : header(src.header), inner(src.inner) {}

    void *header;     // +0
    Inner inner;      // +8
};

// src: reasoned (copy constructor of a derived object holding a cloned pointer)
Outer *std_Callable_base_ctor(Outer *dst, Outer *src)
{
    dst->Outer::Outer(*src);
    return dst;
}
}   // namespace f4m_1425cbaf0

// @f4 0x1425cbb40
// std::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0><<lambda_f0b55f18912cae1fd1caa24112611e2d> >   xrefwrap:415
namespace f4m_1425cbb50 {
struct Base
{
    virtual Base *clone(Base *outer);
};

struct InnerBase
{
    ~InnerBase();

    char pad0[0x18];
    Base *member;     // +0x18
};

struct Inner : InnerBase
{
    __forceinline Inner(const Inner &src)
    {
        Base *m = src.member;
        if (!m)
            member = 0;
        else
        {
            if (m == (Base *)&src)
                member = m->clone((Base *)this);
            else
                member = m->clone(0);
        }
    }
};

struct Outer
{
    __forceinline Outer(const Outer &src) : header(src.header), inner(src.inner) {}

    void *header;     // +0
    Inner inner;      // +8
};

// src: reasoned (copy constructor of a derived object holding a cloned pointer)
Outer *std_Callable_obj_ctor(Outer *dst, Outer *src)
{
    dst->Outer::Outer(*src);
    return dst;
}
}   // namespace f4m_1425cbb50

// @f4 0x1425cbba0
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTAr   functional:673
namespace f4m_1425cbbb0 {
extern void std_Func_class_Do_alloc_2(void*, void*, void*);

struct FunctionBase {
    int64_t state;
    ~FunctionBase() { state = 0; }
};

struct std_function_ctor_10 : FunctionBase {
    std_function_ctor_10(void*& callable);
};

std_function_ctor_10::std_function_ctor_10(void*& callable)
{
    int64_t status;
    std_Func_class_Do_alloc_2(this, &callable, &status);
}
}   // namespace f4m_1425cbbb0

// @f4 0x1425cbc10
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTAr   functional:673
namespace f4m_1425cbc20 {
// src: PC_PDB_2019 0x1425cbc20
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_143048c78[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_143048c78;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}
}   // namespace f4m_1425cbc20

// @f4 0x1425cbe40
// bnet::Optional<bool,1>::operator=<bool &>   optional.h:514
namespace f4m_1425cbe50 {
extern "C" void* detail_Optional_GetRefData(void* self);

struct FUN_1425cbe50_Struct {
    uint8_t unk00;
    uint8_t unk01;
};

extern "C" FUN_1425cbe50_Struct* bnet_Optional_op_assign(FUN_1425cbe50_Struct* self, uint8_t* src)
{
    if (self->unk01 != 0) {
        uint8_t* p = static_cast<uint8_t*>(detail_Optional_GetRefData(self));
        *p = *src;
    } else {
        uint8_t v = *src;
        self->unk00 = v;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->unk01 = 1;
    }
    return self;
}
}   // namespace f4m_1425cbe50

// @f4 0x1425cbe90
// bnet::detail::Optional<bool>::operator=<bool &>   optional.h:154
namespace f4m_1425cbea0 {
// Reasoned: an optional byte (value, then an "engaged" flag).
struct FUN_1425cbea0_OptionalByte
{
    uint8_t* detail_Optional_GetRefData(); // the stored value
    FUN_1425cbea0_OptionalByte* detail_Optional_op_assign(const uint8_t& value);

    uint8_t value;   // 0x00
    bool    engaged; // 0x01
};

// Assignment from a value.
FUN_1425cbea0_OptionalByte* FUN_1425cbea0_OptionalByte::detail_Optional_op_assign(const uint8_t& v)
{
    if (engaged)
        *detail_Optional_GetRefData() = v;
    else
    {
        new (&value) uint8_t(v);
        engaged = true;
    }
    return this;
}
}   // namespace f4m_1425cbea0

// @f4 0x1425cbf70
// ArrayPartitionRecursive<BSStringT<char,-1,DynamicMemoryManagementPol>,<lambda_4aaef91cb236861a3d7c32741f9e0b62>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_1425cbf80 {
struct BSString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad;

    const char* c_str() const {
        return pString ? pString : "";
    }
};

namespace BSTArrayInternal {
void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t auiSize);
}

template <typename T, typename Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) {
        return static_cast<T*>(this->data)[index];
    }

    void Swap(uint32_t a, uint32_t b) {
        char temp[sizeof(T)];
        BSTArrayInternal::SwapElements(&(*this)[a], &(*this)[b], temp, sizeof(T));
    }
};

struct CompareStrings {
    bool operator()(const BSString& a, const BSString& b) const {
        return std::strcmp(a.c_str(), b.c_str()) > 0;
    }
};

uint32_t ArrayPartitionRecursive_f(BSTArray<BSString>& arArray, const CompareStrings& arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex) {
    uint32_t iLeft = aiLowIndex;
    uint32_t iRight = aiHighIndex;
    BSString* pPivot = &arArray[aiLowIndex];
    while (iLeft < iRight) {
        while (iLeft < iRight && arFunctor(arArray[iRight], *pPivot)) {
            --iRight;
        }
        while (iLeft < iRight && !arFunctor(arArray[iLeft], *pPivot)) {
            ++iLeft;
        }
        if (iLeft < iRight) {
            arArray.Swap(iLeft, iRight);
        }
    }
    arArray.Swap(aiLowIndex, iRight);
    return iRight;
}
}   // namespace f4m_1425cbf80

// @f4 0x1425cc0d0
// ArrayQuickSortRecursive<BSStringT<char,-1,DynamicMemoryManagementPol>,<lambda_4aaef91cb236861a3d7c32741f9e0b62>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_1425cc0e0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_f(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1425cc0e0

// @f4 0x1425cca90
// bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager> >   uniqueptrfactory.h:66
namespace f4m_1425ccaa0 {
extern "C" {
    void impl_Memory_Deleter_7(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425ccaa0 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425ccaa0(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425ccaa0();
};

UniquePtr_1425ccaa0 impl_UniquePtrFactory_Create_7(void* ptr) {
    return UniquePtr_1425ccaa0(ptr, &impl_Memory_Deleter_7);
}
}   // namespace f4m_1425ccaa0

// @f4 0x1425ccaf0
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager>,bnet::CallbackBind<bnet::Callback<bn   callbackfactory.h:112
namespace f4m_1425ccb00 {
// src: PC_PDB_2019 0x1425ccb00
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_1430487f8;
void bnet_Callback_ctor_6(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_6(this, &source);
		vtable = &DAT_1430487f8;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr impl_UniquePtrFactory_Create_7(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_11(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return impl_UniquePtrFactory_Create_7(object);
}
}   // namespace f4m_1425ccb00

// @f4 0x1425ccb90
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager>,bnet::CallbackBind<bnet::Callback<bn   callbackfactory.h:112
namespace f4m_1425ccba0 {
void* impl_Memory_New_6(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_7(void* self, void* value);

void* bnet_CallbackFactory_Create_12(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_6(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_7(self, value);
    return self;
}
}   // namespace f4m_1425ccba0

// @f4 0x1425cd180
// bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager> >   memory.h:734
namespace f4m_1425cd190 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_10(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425cd190

// @f4 0x1425cd3c0
// bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager> >   memory.h:522
namespace f4m_1425cd3d0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_7(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425cd3d0

// @f4 0x1425cdb90
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager>,bnet::CallbackBind<bnet::Callback<bnet::U   memory.h:571
namespace f4m_1425cdba0 {
// src: PC_PDB_2019 0x1425cdba0
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_1430487f8;
void bnet_Callback_ctor_6(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_6(this, &source);
		vtable = &DAT_1430487f8;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *impl_Memory_New_15(const BoundCallback *source)
{
	void *memory = impl_Memory_s_allocator(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_1425cdba0

// @f4 0x1425cdc10
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager>,bnet::CallbackBind<bnet::Callback<bnet::U   memory.h:571
namespace f4m_1425cdc20 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14303b270[];
    extern void* DAT_1430487f8[];
}

struct _1425cdc20_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1425cdc20_MovePair(_1425cdc20_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1425cdc20_Sub1 {
    uint64_t m00;
    _1425cdc20_Sub1() : m00((uint64_t)-1) {}
};

struct _1425cdc20_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1425cdc20_Sub2() : m00(0), m08(0) {}
};

struct _1425cdc20_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1425cdc20_MovePair mp;
    uint64_t p28;
    _1425cdc20_Sub1 s1;
    uint8_t pad38[8];
    _1425cdc20_Sub2 s2;
    uint8_t pad50[0x200];
    _1425cdc20_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _1425cdc20_Base(_1425cdc20_Base& o)
        : vtbl(DAT_14303b270), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1425cdc20_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _1425cdc20_CallbackWrapper : public _1425cdc20_Base {
    _1425cdc20_Tail tail;

    _1425cdc20_CallbackWrapper(_1425cdc20_CallbackWrapper& o)
        : _1425cdc20_Base(o)
    {
        vtbl = DAT_1430487f8;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _1425cdc20_CallbackWrapper* MoveClone();
};

_1425cdc20_CallbackWrapper* _1425cdc20_CallbackWrapper::MoveClone() {
    return new _1425cdc20_CallbackWrapper(*this);
}
}   // namespace f4m_1425cdc20

// @f4 0x1425cdf40
// QuickSort<BSStringT<char,-1,DynamicMemoryManagementPol>,<lambda_4aaef91cb236861a3d7c32741f9e0b62>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_1425cdf50 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1425cdf50

// @f4 0x1425ce200
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager> >::StaticCast<bnet::Callback<bnet::UniquePtr<bnet:   uniqueptr.h:221
namespace f4m_1425ce210 {
// src: PC_PDB_2019 0x1425ce210
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> UgcCreationCallback;
typedef CallbackBind<UgcCreationCallback, BSPlatform::BSCreationClubManager> UgcCreationCallbackBind;

template UniquePtr<UgcCreationCallback> UniquePtr<UgcCreationCallbackBind>::StaticCast<UgcCreationCallback, UgcCreationCallbackBind>(
    UniquePtr<UgcCreationCallbackBind>&& ptr,
    void (*newDeleter)(UgcCreationCallback*));

} // namespace bnet
}   // namespace f4m_1425ce210

// @f4 0x1425ce230
// bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bne   uniqueptrfactory.h:81
namespace f4m_1425ce240 {
extern const char impl_Memory_Deleter_18[];
void bnet_UniquePtr_StaticCast_7(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_7(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_7(self, input, impl_Memory_Deleter_18, key, 0);
    return self;
}
}   // namespace f4m_1425ce240

// @f4 0x1425ce320
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_0334f48246e016c65176d35a1707687d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation    xmemory0:22
namespace f4m_1425ce330 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Element_1425ce330
{
    char data[32];
};

Element_1425ce330* std_Allocate(size_t count)
{
    Element_1425ce330* result = 0;
    if (count != 0)
    {
        if (count <= 0x7ffffffffffffffULL)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            result = (Element_1425ce330*)MemoryManager_Allocate(&DAT_1438cc980, count * sizeof(Element_1425ce330), 0, false);
        }
        if (!result)
            std::_Xbad_alloc();
    }
    return result;
}
}   // namespace f4m_1425ce330

// @f4 0x1425ce390
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_07bd1a2a24b5297104651f958fd07edd>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:22
namespace f4m_1425ce3a0 {
// std_Allocate_2: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425ce3a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425ce3a0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425ce3a0* std_Allocate_2(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425ce3a0) < a_count ||
               (block = HeapAllocate_1425ce3a0(a_count * sizeof(Item_1425ce3a0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425ce3a0*>(block);
}
}   // namespace f4m_1425ce3a0

// @f4 0x1425ce400
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_0bac696f8a7e0d598f906fcbb5de76d4>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:22
namespace f4m_1425ce410 {
// std_Allocate_3: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425ce410 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425ce410(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425ce410* std_Allocate_3(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425ce410) < a_count ||
               (block = HeapAllocate_1425ce410(a_count * sizeof(Item_1425ce410))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425ce410*>(block);
}
}   // namespace f4m_1425ce410

// @f4 0x1425ce470
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:22
namespace f4m_1425ce480 {
struct MemoryManager;
struct AllocatedEntry;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

inline void* Allocate(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 0, false);
}

AllocatedEntry* std_Allocate_4(size_t count)
{
    const size_t entrySize = 0x38;
    AllocatedEntry* entries = 0;
    if (count != 0)
    {
        if (count > SIZE_MAX / entrySize
            || !(entries = static_cast<AllocatedEntry*>(Allocate(count * entrySize))))
        {
            std::_Xbad_alloc();
        }
    }
    return entries;
}
}   // namespace f4m_1425ce480

// @f4 0x1425ce4e0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_19d063effc045d3b08475b14b55c3c64>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:22
namespace f4m_1425ce4f0 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_Allocate_5(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425ce4f0

// @f4 0x1425ce550
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_4af6dde34eba7b7ab79d5897fc243ab8>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:22
namespace f4m_1425ce560 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_Allocate_6(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425ce560

// @f4 0x1425ce5c0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_5168267b0012478f3bc13e73ddfdb0ac>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:22
namespace f4m_1425ce5d0 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_Allocate_7(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425ce5d0

// @f4 0x1425ce630
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_5e1d78085d6cfb76254daab0334336da>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,   xmemory0:22
namespace f4m_1425ce640 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_Allocate_8(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425ce640

// @f4 0x1425ce6a0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_686312c712459af8e284b8c88446107a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:22
namespace f4m_1425ce6b0 {
extern "C" {
    extern char DAT_1438cc980[];
    extern uint32_t DAT_1438cce00;
    void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
    void* MemoryManager_Allocate(void* heap, size_t bytes, uint32_t alignment, bool aligned);
}

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// A 24-byte item in the global engine heap.
struct HeapItem {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
};

// src: reasoned name — allocates an array of 24-byte items from the global heap.
void* std_Allocate_9(size_t count)
{
    void* block = 0;
    if (count) {
        if (count > (size_t)-1 / sizeof(HeapItem))
            goto bad_alloc;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        block = MemoryManager_Allocate(DAT_1438cc980, count * sizeof(HeapItem), 0, false);
        if (!block)
            goto bad_alloc;
    }
    return block;

bad_alloc:
    std::_Xbad_alloc();
}
}   // namespace f4m_1425ce6b0

// @f4 0x1425ce710
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_72b2a86752ade662ef1830fca3318a49>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:22
namespace f4m_1425ce720 {
struct MemoryManager;
struct CallableStorage
{
    void* inlineWords[3];
    void* callable;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateCallableStorage(size_t count)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, count * sizeof(CallableStorage), 0, false);
}

CallableStorage* std_Allocate_10(size_t count)
{
    void* storage = 0;
    if (count)
    {
        if (count > SIZE_MAX / sizeof(CallableStorage) ||
            !(storage = AllocateCallableStorage(count)))
        {
            std::_Xbad_alloc();
        }
    }
    return static_cast<CallableStorage*>(storage);
}
}   // namespace f4m_1425ce720

// @f4 0x1425ce780
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_7f629fda89b801fdf6de6977c634dbfe>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:22
namespace f4m_1425ce790 {
// std_Allocate_11: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425ce790 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425ce790(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425ce790* std_Allocate_11(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425ce790) < a_count ||
               (block = HeapAllocate_1425ce790(a_count * sizeof(Item_1425ce790))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425ce790*>(block);
}
}   // namespace f4m_1425ce790

// @f4 0x1425ce7f0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_95f5adb313c553bd8033fb5afcf6ba4d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:22
namespace f4m_1425ce800 {
// std_Allocate_12: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425ce800 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425ce800(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425ce800* std_Allocate_12(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425ce800) < a_count ||
               (block = HeapAllocate_1425ce800(a_count * sizeof(Item_1425ce800))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425ce800*>(block);
}
}   // namespace f4m_1425ce800

// @f4 0x1425ce860
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_a48f425a71cf820f5ea84b6e8daacfed>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:22
namespace f4m_1425ce870 {
// std_Allocate_13: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425ce870 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425ce870(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425ce870* std_Allocate_13(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425ce870) < a_count ||
               (block = HeapAllocate_1425ce870(a_count * sizeof(Item_1425ce870))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425ce870*>(block);
}
}   // namespace f4m_1425ce870

// @f4 0x1425ce8d0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_a4dff8aef94e3969d67ebf3e1c581996>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:22
namespace f4m_1425ce8e0 {
// std_Allocate_14: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425ce8e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425ce8e0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425ce8e0* std_Allocate_14(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425ce8e0) < a_count ||
               (block = HeapAllocate_1425ce8e0(a_count * sizeof(Item_1425ce8e0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425ce8e0*>(block);
}
}   // namespace f4m_1425ce8e0

// @f4 0x1425ce940
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_a9ebd384ee3271b6300721ad3ed6fe19>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:22
namespace f4m_1425ce950 {
// std_Allocate_15: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425ce950 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425ce950(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425ce950* std_Allocate_15(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425ce950) < a_count ||
               (block = HeapAllocate_1425ce950(a_count * sizeof(Item_1425ce950))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425ce950*>(block);
}
}   // namespace f4m_1425ce950

// @f4 0x1425ce9b0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_ac270bf75cbdbacc5d93f5465f5a2a6f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char   xmemory0:22
namespace f4m_1425ce9c0 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_Allocate_16(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425ce9c0

// @f4 0x1425cea20
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_d0a2a575e716eb88f726263bec9b909f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:22
namespace f4m_1425cea30 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_Allocate_17(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425cea30

// @f4 0x1425cea90
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_e3889e3fd67be681b38effba84b8c044>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil   xmemory0:22
namespace f4m_1425ceaa0 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_Allocate_18(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425ceaa0

// @f4 0x1425ceb00
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,B   xmemory0:22
namespace f4m_1425ceb10 {
// std_Allocate_19: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425ceb10 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425ceb10(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425ceb10* std_Allocate_19(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425ceb10) < a_count ||
               (block = HeapAllocate_1425ceb10(a_count * sizeof(Item_1425ceb10))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425ceb10*>(block);
}
}   // namespace f4m_1425ceb10

// @f4 0x1425ceb70
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_fe01bf3e01c516b8dcf06685b35eeaa0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,B   xmemory0:22
namespace f4m_1425ceb80 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_Allocate_20(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425ceb80

// @f4 0x1425cedd0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<   functional:516
namespace f4m_1425cede0 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048938;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_3(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048938;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cede0

// @f4 0x1425ceeb0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425ceec0 {
namespace BSPlatform
{
    enum BNetResult
    {
    };

    class BSCreation;
}

class BSTArrayHeapAllocator;

template <class T, class A>
class BSTArray;

typedef BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> BSCreationArray;

// std::_Func_base<void, BNetResult, uint64_t, const BSTArray<BSCreation>&>
class __declspec(novtable) CreationListFunctionImplBase
{
public:
    virtual CreationListFunctionImplBase* _Copy(void* apWhere);
    virtual CreationListFunctionImplBase* _Move(void* apWhere);
    virtual void _Do_call(BSPlatform::BNetResult aeResult, uint64_t auiRequestID, const BSCreationArray& arCreations);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);

protected:
    CreationListFunctionImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
};

// std::_Func_class<void, BNetResult, uint64_t, const BSTArray<BSCreation>&>: storage of the callback
class CreationListCallbackBase
{
public:
    CreationListCallbackBase() {}
    ~CreationListCallbackBase() { _Tidy(); }

    bool _Local() const { return (const void*)_Impl == (const void*)&_Space; }
    void _Tidy()
    {
        if (_Impl != 0)
        {
            _Impl->_Delete_this(!_Local());
            _Impl = 0;
        }
    }

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    CreationListFunctionImplBase* _Impl;
};

// std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation>&)>: the callback the lambda captures
class CreationListCallback : public CreationListCallbackBase
{
public:
    CreationListCallback(const CreationListCallback& arRight)
    {
        _Reset(arRight);
    }

    void _Reset(const CreationListCallback& arRight)
    {
        if (arRight._Impl == 0)
            _Impl = 0;
        else if (arRight._Local())
            _Impl = arRight._Impl->_Copy(&_Space);
        else
            _Impl = arRight._Impl->_Copy(0);
    }
};

// the lambda: captures the caller's callback and a value by copy
struct CreationListLambda
{
    CreationListCallback fCallback;
    uint64_t uiValue;
};

// vftable of the _Func_impl holding the lambda
extern const void* const DAT_143048cf8[];

class CreationListLambdaImpl;

// std::allocator<_Func_class<...>>: the game's operator new
template <class T>
struct CreationListAllocator
{
    CreationListAllocator() {}
    template <class U>
    CreationListAllocator(const CreationListAllocator<U>&)
    {
    }

    T* allocate(size_t auiCount)
    {
        void* pMemory = MemoryManager::Instance().Allocate(auiCount * sizeof(T), 0, false);
        if (pMemory == 0)
            std::_Xbad_alloc();
        return (T*)pMemory;
    }
};

// the _Func_impl holding the lambda
class __declspec(novtable) CreationListLambdaImpl : public CreationListFunctionImplBase
{
public:
    CreationListLambdaImpl(CreationListLambda&& arLambda, const CreationListAllocator<CreationListLambdaImpl>& arAllocator)
        : CreationListFunctionImplBase(DAT_143048cf8), kLambda(arLambda), kAllocator(arAllocator)
    {
    }

    CreationListLambda kLambda;
    CreationListAllocator<CreationListLambdaImpl> kAllocator;
};

// std::_Func_class<void, BNetResult, uint64_t, const BSTArray<BSCreation>&>
class CreationListFuncClass
{
public:
    void std_Func_class_Do_alloc(CreationListLambda&& _Val, CreationListAllocator<CreationListFuncClass> _Ax);

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    CreationListFunctionImplBase* _Impl;
};

// _Do_alloc: stores a copy of the lambda on the heap
void CreationListFuncClass::std_Func_class_Do_alloc(CreationListLambda&& _Val, CreationListAllocator<CreationListFuncClass> _Ax)
{
    CreationListLambdaImpl* _Ptr = 0;
    CreationListAllocator<CreationListLambdaImpl> _Al = _Ax;
    _Ptr = _Al.allocate(1);
    ::new (_Ptr) CreationListLambdaImpl(std::forward<CreationListLambda>(_Val), _Al);
    _Impl = _Ptr;
}
}   // namespace f4m_1425ceec0

// @f4 0x1425cef80
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425cef90 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048bb8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_4(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048bb8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cef90

// @f4 0x1425cf000
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425cf010 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048c38;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_5(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048c38;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cf010

// @f4 0x1425cf080
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425cf090 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048b78;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_6(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048b78;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cf090

// @f4 0x1425cf100
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<st   functional:516
namespace f4m_1425cf110 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct CallbackCapture
{
    void* receiver;
    void* context;
};

struct CallbackImplementation
{
    const void* dispatch;
    CallbackCapture capture;
    void* allocatorState;
};

struct Callback
{
    unsigned char inlineStorage[24];
    CallbackImplementation* implementation;
};

extern const void* DAT_143048d38[];

void std_Func_class_Do_alloc_7(Callback* callback, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    CallbackImplementation* implementation = static_cast<CallbackImplementation*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImplementation), 0, false));
    if (!implementation)
        std::_Xbad_alloc();

    implementation->dispatch = DAT_143048d38;
    implementation->capture = *capture;
    callback->implementation = implementation;
}
}   // namespace f4m_1425cf110

// @f4 0x1425cf1b0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425cf1c0 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048b38;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_8(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048b38;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cf1c0

// @f4 0x1425cf320
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_1425cf330 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048bf8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_9(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048bf8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cf330

// @f4 0x1425cf3a0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425cf3b0 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048df8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_10(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048df8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cf3b0

// @f4 0x1425cf420
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Calla   functional:516
namespace f4m_1425cf430 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_1430489b8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_11(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_1430489b8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cf430

// @f4 0x1425cf4a0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425cf4b0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

template <class T, class Allocator>
class BSTArray;
class BSTArrayHeapAllocator;

namespace BSPlatform {
enum BNetResult;
}

typedef std::function<void(BSPlatform::BNetResult, unsigned __int64, const BSTArray<unsigned int, BSTArrayHeapAllocator>&)>
    EntitlementCallback;

// What the stored callable captures: its owner and the caller's completion callback.
struct EntitlementCapture
{
    void* owner;
    EntitlementCallback completion;
};

extern const void* DAT_143048cb8[];

// Allocates raw storage from the game heap, as the standard allocator does for one object.
template <class T>
struct HeapAllocator
{
    T* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        void* memory = MemoryManager_Allocate(&DAT_1438cc980, count * sizeof(T), 0, false);
        if (!memory)
            std::_Xbad_alloc();
        return static_cast<T*>(memory);
    }
};

// The dispatch table every stored callable starts with.
struct CallbackBase
{
    CallbackBase() : dispatch(DAT_143048cb8) {}

    const void* dispatch;
};

// Holds the callable object itself.
template <class Callable>
struct CallableObject
{
    template <class Other>
    CallableObject(Other&& value) : object(std::forward<Other>(value)) {}

    Callable object;
};

// Heap-stored implementation of the callable.
template <class Callable, class Allocator>
struct CallbackImplementation : CallbackBase
{
    CallbackImplementation(Callable&& value, const Allocator& allocatorValue)
        : callee(std::forward<Callable>(value)), allocator(allocatorValue)
    {
    }

    CallableObject<Callable> callee;
    Allocator allocator;
};

struct Callback
{
    void Set(CallbackBase* value) { implementation = value; }

    unsigned char inlineStorage[24];
    CallbackBase* implementation;
};

typedef CallbackImplementation<EntitlementCapture, HeapAllocator<Callback> > EntitlementImplementation;

void std_Func_class_Do_alloc_2(Callback* callback, EntitlementCapture&& value, HeapAllocator<Callback> allocator)
{
    HeapAllocator<EntitlementImplementation> implementationAllocator;
    void* memory = implementationAllocator.allocate(1);
    EntitlementImplementation* implementation =
        ::new (memory) EntitlementImplementation(std::forward<EntitlementCapture>(value), allocator);
    callback->Set(implementation);
}
}   // namespace f4m_1425cf4b0

// @f4 0x1425cf560
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425cf570 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048c78;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_12(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048c78;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cf570

// @f4 0x1425cf5e0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset<<la   functional:516
namespace f4m_1425cf5f0 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048938;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048938;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cf5f0

// @f4 0x1425cf6d0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425cf6e0 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048bb8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_2(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048bb8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cf6e0

// @f4 0x1425cf750
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425cf760 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048c38;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_3(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048c38;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cf760

// @f4 0x1425cf7d0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425cf7e0 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048b78;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_4(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048b78;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cf7e0

// @f4 0x1425cf850
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset<<lambda_5e1d78085d6cf   functional:516
namespace f4m_1425cf860 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048d38;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_5(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048d38;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cf860

// @f4 0x1425cf900
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425cf910 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_143048b38[];
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct QueryContext;
struct CreationReceiver;

struct CreationCallback
{
    QueryContext* query;
    CreationReceiver* receiver;
};

struct CallbackImplementation
{
    const void* dispatch;
    CreationCallback callback;
    void* allocatorState;
};

struct CreationCallbackFunction
{
    void* inlineStorage[3];
    CallbackImplementation* implementation;

    void std_Func_class_Reset_6(const CreationCallback& callback);
};

void CreationCallbackFunction::std_Func_class_Reset_6(const CreationCallback& callback)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImplementation* callable = static_cast<CallbackImplementation*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImplementation), 0, false));
    if (!callable)
        std::_Xbad_alloc();

    callable->dispatch = DAT_143048b38;
    callable->callback = callback;
    implementation = callable;
}
}   // namespace f4m_1425cf910

// @f4 0x1425cfa70
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_1425cfa80 {
struct MemoryManager;
struct ContentRequest;
struct ResultReceiver;
struct RequestContext;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_143048bf8[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

struct CallbackCapture
{
    ResultReceiver* receiver;
    RequestContext* context;
};

struct ResultCallback
{
    const void* dispatch;
    CallbackCapture capture;
    void* allocatorState;
};

struct CallbackStorage
{
    void* inlineStorage[3];
    ResultCallback* callback;
};

void std_Func_class_Reset_7(CallbackStorage* storage, const CallbackCapture& capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ResultCallback* callback = static_cast<ResultCallback*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(ResultCallback), 0, false));
    if (!callback)
        std::_Xbad_alloc();

    callback->dispatch = DAT_143048bf8;
    callback->capture.receiver = capture.receiver;
    callback->capture.context = capture.context;
    storage->callback = callback;
}
}   // namespace f4m_1425cfa80

// @f4 0x1425cfaf0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425cfb00 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048df8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_8(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048df8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cfb00

// @f4 0x1425cfb70
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset<<lambda_e3889e3fd67be681b38eff   functional:516
namespace f4m_1425cfb80 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_1430489b8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_9(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_1430489b8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cfb80

// @f4 0x1425cfc00
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425cfc10 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048c78;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_10(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048c78;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cfc10

// @f4 0x1425cfc80
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_all   functional:516
namespace f4m_1425cfc90 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048938;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048938;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cfc90

// @f4 0x1425cfd70
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425cfd80 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048bb8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_2(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048bb8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cfd80

// @f4 0x1425cfdf0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425cfe00 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern const void* const DAT_143048c38;
void MemoryManager_UpdateInitState(void* heap, uint32_t* initFlag);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// The captures of the creation-list callback lambda.
struct CreationListCallback {
    void* owner;
    void* context;
};

// The heap-allocated holder std::function keeps for that lambda.
struct CreationListCallbackImpl {
    const void* vtable;
    CreationListCallback callback;
};

struct CreationListFunction {
    char storage[0x18];
    CreationListCallbackImpl* impl;
};

// src: RTTI (std::function<void(BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSCreation>&)>
// holding a lambda): stores a heap copy of the lambda in the function object.
void ResetCreationListFunction(CreationListFunction* function, const CreationListCallback* callback)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CreationListCallbackImpl* impl = static_cast<CreationListCallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048c38;
    impl->callback = *callback;
    function->impl = impl;
}
}   // namespace f4m_1425cfe00

// @f4 0x1425cfe70
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425cfe80 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048b78;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_3(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048b78;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cfe80

// @f4 0x1425cfef0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_5e1d780   functional:516
namespace f4m_1425cff00 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048d38;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_4(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048d38;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cff00

// @f4 0x1425cffa0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425cffb0 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048b38;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_5(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048b38;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cffb0

// @f4 0x1425d0110
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_1425d0120 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048bf8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_6(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048bf8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425d0120

// @f4 0x1425d0190
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425d01a0 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048df8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_7(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048df8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425d01a0

// @f4 0x1425d0210
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_e3889e3fd67be681   functional:516
namespace f4m_1425d0220 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_1430489b8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_8(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_1430489b8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425d0220

// @f4 0x1425d02a0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425d02b0 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Lock-ceremony globals (claim 115 family).
extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Giant std lambda Func_impl vtable via the DAT address form.
extern char DAT_143048c78;

extern void MemoryManager_UpdateInitState(void*, void*);
extern void* MemoryManager_Allocate(void*, int, int, int);

// Allocated functor: vtable + two captured qwords.
struct F180 {
    void* vtbl;             // +0x00
    uint64_t a;             // +0x08 capture 1
    uint64_t b;             // +0x10 capture 2
};

// Param2: the two captured values.
struct P2_180 {
    uint64_t a;             // +0x00
    uint64_t b;             // +0x08
};

// Holder: functor pointer at +0x18.
struct H180 {
    char pad1[0x18];        // Q4 debt
    F180* f18;              // +0x18
};

void std_Func_class_Reset_alloc_9(H180* self, P2_180* p2)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
    if (!mem) {
        std::_Xbad_alloc();
    }
    F180* f = (F180*)mem;
    f->vtbl = &DAT_143048c78;
    f->a = p2->a;
    f->b = p2->b;
    self->f18 = f;
}
}   // namespace f4m_1425d02b0

// @f4 0x1425d0470
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_fe01bf3e01c516b8dcf06685b35eeaa0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,B   xmemory0:621
namespace f4m_142623a00 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* std_allocator_destroy(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142623a00

// @f4 0x1425d0480
// std::forward<std::_Callable_obj<<lambda_0334f48246e016c65176d35a1707687d>,0> &>   type_traits:1775
namespace f4m_142623a10 {
// Returns the value it is given unchanged.
void* std_forward(void* value)
{
    return value;
}
}   // namespace f4m_142623a10

// @f4 0x1425d0490
// std::forward<std::_Callable_obj<<lambda_07bd1a2a24b5297104651f958fd07edd>,0> &>   type_traits:1775
namespace f4m_142623a20 {
void* std_forward_2(void* value)
{
    return value;
}
}   // namespace f4m_142623a20

// @f4 0x1425d04a0
// std::forward<std::_Callable_obj<<lambda_0bac696f8a7e0d598f906fcbb5de76d4>,0> &>   type_traits:1775
namespace f4m_142623a30 {
void* std_forward_3(void* value)
{
    return value;
}
}   // namespace f4m_142623a30

// @f4 0x1425d04b0
// std::forward<std::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0> &>   type_traits:1775
namespace f4m_142623a40 {
// Returns its argument unchanged.
void* std_forward_4(void* object)
{
    return object;
}
}   // namespace f4m_142623a40

// @f4 0x1425d04c0
// std::forward<std::_Callable_obj<<lambda_19d063effc045d3b08475b14b55c3c64>,0> &>   type_traits:1775
namespace f4m_142623a50 {
void* std_forward_5(void* value)
{
    return value;
}
}   // namespace f4m_142623a50

// @f4 0x1425d04d0
// std::forward<std::_Callable_obj<<lambda_4af6dde34eba7b7ab79d5897fc243ab8>,0> &>   type_traits:1775
namespace f4m_142623a60 {
void* std_forward_6(void* value)
{
    return value;
}
}   // namespace f4m_142623a60

// @f4 0x1425d04e0
// std::forward<std::_Callable_obj<<lambda_5168267b0012478f3bc13e73ddfdb0ac>,0> &>   type_traits:1775
namespace f4m_142623a70 {
// Returns its argument unchanged.
void* std_forward_7(void* object)
{
    return object;
}
}   // namespace f4m_142623a70

// @f4 0x1425d04f0
// std::forward<std::_Callable_obj<<lambda_5e1d78085d6cfb76254daab0334336da>,0> &>   type_traits:1775
namespace f4m_142623a80 {
void* std_forward_8(void* value)
{
    return value;
}
}   // namespace f4m_142623a80

// @f4 0x1425d0500
// std::forward<std::_Callable_obj<<lambda_686312c712459af8e284b8c88446107a>,0> &>   type_traits:1775
namespace f4m_142623a90 {
void* std_forward_9(void* value)
{
    return value;
}
}   // namespace f4m_142623a90

// @f4 0x1425d0510
// std::forward<std::_Callable_obj<<lambda_72b2a86752ade662ef1830fca3318a49>,0> &>   type_traits:1775
namespace f4m_142623aa0 {
void* std_forward_10(void* value)
{
    return value;
}
}   // namespace f4m_142623aa0

// @f4 0x1425d0e80
// <lambda_0fb5607cc13ade26aa5aae69ef117f05>::<lambda_0fb5607cc13ade26aa5aae69ef117f05>
namespace f4m_1425d0e90 {
struct Base
{
    virtual Base *clone(void *outer);
};
struct FuncBase
{
    char pad0[0x18];
    Base *member;     // +0x18
    ~FuncBase();
};
struct Func : FuncBase
{
    Func(const Func &src)
    {
        Base *m = src.member;
        if (!m)
            member = 0;
        else
        {
            if (m == (Base *)&src)
                member = m->clone(this);
            else
                member = m->clone(0);
        }
    }
};
struct Holder
{
    Func func;
    void *tail;       // +0x20
    Holder(const Holder &src);
};
Holder::Holder(const Holder &src) : func(src.func), tail(src.tail)
{
}
}   // namespace f4m_1425d0e90

// @f4 0x1425d0ee0
// <lambda_f0b55f18912cae1fd1caa24112611e2d>::<lambda_f0b55f18912cae1fd1caa24112611e2d>
namespace f4m_1425d0ef0 {
class BSCreationClubManager;

// Closure captured by value: the owning manager and the completion callback.
struct CreationClubCallbackClosure
{
    BSCreationClubManager* pManager;
    std::function<void(bool)> fnCallback;

    CreationClubCallbackClosure(const CreationClubCallbackClosure& __that);
};

// src: PC_PDB_2019 0x1425d0ef0
CreationClubCallbackClosure::CreationClubCallbackClosure(const CreationClubCallbackClosure& __that)
    : pManager(__that.pManager), fnCallback(__that.fnCallback)
{
}
}   // namespace f4m_1425d0ef0

// @f4 0x1425d0f70
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &)> >::BSAsyncRequest<std::function<void __cdecl(e   bsasyncrequest.h:167
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425d0f80 {
#define _VARIADIC_MAX 10

extern "C" __declspec(dllimport) __int64 __cdecl _Xtime_get_ticks();

template <class T, class Allocator>
class BSTArray;

class BSFixedString
{
public:
	BSFixedString();
	~BSFixedString();

	const char* pData;
};

namespace bnet
{
	class AsyncOperationProxy
	{
	public:
		unsigned char m_observer[0x18];
		unsigned __int64 m_operationId;
	};
}

namespace BSPlatform
{
	enum BNetResult
	{
	};

	// The request's async proxy, moved in by the SDK's move constructor (no symbol yet).
	class AsyncProxyHolder
	{
	public:
		explicit AsyncProxyHolder(bnet::AsyncOperationProxy&& arProxy) { bnet_AsyncOperationProxy_ctor(static_cast<bnet::AsyncOperationProxy&&>(arProxy)); }
		~AsyncProxyHolder();

		void bnet_AsyncOperationProxy_ctor(bnet::AsyncOperationProxy&& arProxy);

		bnet::AsyncOperationProxy Proxy;
	};

	class BSAsyncRequestBase
	{
	public:
		__forceinline explicit BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy) :
			AsyncProxy(static_cast<bnet::AsyncOperationProxy&&>(aAsyncProxy)),
			uiStartTime(0),
			uiStatus(0)
		{
			uiStartTime = _Xtime_get_ticks() / 10000;
		}
		virtual ~BSAsyncRequestBase();

		AsyncProxyHolder AsyncProxy;
		unsigned __int64 uiStartTime;
		BSFixedString sName;
		unsigned int uiStatus;
	};

	template <class Callback>
	class BSAsyncRequest : public BSAsyncRequestBase
	{
	public:
		BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, Callback&& aCallback);
		virtual ~BSAsyncRequest() {}

		Callback fCallback;
	};
}

// src: PC_PDB_2019 0x1425d0f80
template <class Callback>
BSPlatform::BSAsyncRequest<Callback>::BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, Callback&& aCallback) :
	BSAsyncRequestBase(static_cast<bnet::AsyncOperationProxy&&>(aAsyncProxy)),
	fCallback(static_cast<Callback&&>(aCallback))
{
}

template class BSPlatform::BSAsyncRequest<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<unsigned int, BSTArrayHeapAllocator>&)> >;
}   // namespace f4m_1425d0f80
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425d23d0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager> >::UniquePtr<bnet::CallbackBind<bnet::Callback<bne   uniqueptrfactory.h:89
namespace f4m_1425d23e0 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_8(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && bnet_impl_OnAssertFail(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425d23e0

// @f4 0x1425d25d0
// std::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>   xrefwrap:409
namespace f4m_1425d25e0 {
struct Base
{
    virtual Base *clone(void *outer);
};
struct FuncBase
{
    char pad0[0x18];
    Base *member;     // +0x18
    ~FuncBase();
};
struct Func : FuncBase
{
    Func(const Func &src)
    {
        Base *m = src.member;
        if (!m)
            member = 0;
        else
        {
            if (m == (Base *)&src)
                member = m->clone(this);
            else
                member = m->clone(0);
        }
    }
};
struct Holder
{
    Func func;
    void *tail;       // +0x20
    Holder(const Holder &src);
};
Holder::Holder(const Holder &src) : func(src.func), tail(src.tail)
{
}
}   // namespace f4m_1425d25e0

// @f4 0x1425d2630
// std::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>   xrefwrap:404
namespace f4m_1425d2640 {

struct FunctionImpl
{
    virtual FunctionImpl* Clone(void* space);
};

// The stored call; its base is what gets destroyed when a clone throws.
struct FunctionBase
{
    FunctionBase() {}
    ~FunctionBase();

    char space[0x18];
    FunctionImpl* impl;
};

struct Function : FunctionBase
{
    __forceinline Function(const Function& other)
    {
        if (!other.impl)
            impl = 0;
        else if (other.impl == (FunctionImpl*)&other)
            impl = other.impl->Clone(this);
        else
            impl = other.impl->Clone(0);
    }
};

struct Holder
{
    Function function;
    void* tail;

    __forceinline Holder(const Function& aFunction, void* const& aTail) : function(aFunction), tail(aTail) {}
};

// src: reasoned (copy constructor of an object holding a cloned pointer member)
Holder* std_Callable_base_ctor_3(Holder* dst, Holder* src)
{
    dst->Holder::Holder(src->function, src->tail);
    return dst;
}

}   // namespace f4m_1425d2640

// @f4 0x1425d2950
// std::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>   xrefwrap:409
namespace f4m_1425d2960 {
struct Base
{
    virtual Base *clone(Base *outer);
};

struct InnerBase
{
    ~InnerBase();

    char pad0[0x18];
    Base *member;     // +0x18
};

struct Inner : InnerBase
{
    __forceinline Inner(const Inner &src)
    {
        Base *m = src.member;
        if (!m)
            member = 0;
        else
        {
            if (m == (Base *)&src)
                member = m->clone((Base *)this);
            else
                member = m->clone(0);
        }
    }
};

struct Outer
{
    __forceinline Outer(const Outer &src) : header(src.header), inner(src.inner) {}

    void *header;     // +0
    Inner inner;      // +8
};

// src: reasoned (copy constructor of a derived object holding a cloned pointer)
Outer *std_Callable_obj_ctor_2(Outer *dst, Outer *src)
{
    dst->Outer::Outer(*src);
    return dst;
}
}   // namespace f4m_1425d2960

// @f4 0x1425d29b0
// std::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>   xrefwrap:404
namespace f4m_1425d29c0 {
// src: PC_PDB_2019 0x1425d29c0
// BSPlatform/BSCreationClubManager.cpp: copy constructor of the std::function wrapper
// (std::_Callable_obj) around a lambda that captures a pointer and a std::function.

// The wrapped lambda's captures.
struct FUN_1425d29c0_Lambda
{
    void*                 pCapture;  // 0x00
    std::function<void()> callback;  // 0x08
};

// std::_Callable_obj<lambda, 0>
class std_Callable_obj_ctor_3
{
public:
    std_Callable_obj_ctor_3(std_Callable_obj_ctor_3& _Right);

    FUN_1425d29c0_Lambda _Object;
};

std_Callable_obj_ctor_3::std_Callable_obj_ctor_3(std_Callable_obj_ctor_3& _Right)
    : _Object(_Right._Object)
{
}
}   // namespace f4m_1425d29c0

// @f4 0x1425d2af0
// std::_Func_impl<std::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d2b00 {

namespace BSPlatform {
enum BNetResult {
    kBNetResult_Ok = 0
};
struct BSCreation;
}

struct CreationCallbackBase {
    CreationCallbackBase() {}
    virtual ~CreationCallbackBase();
};

struct CreationCallbackCapture {
    std::function<void()> callback;
    uint64_t context;

    CreationCallbackCapture(const CreationCallbackCapture& other)
        : callback(other.callback), context(other.context) {}
};

template <class Callable>
struct CallableWrapper {
    Callable obj;
    CallableWrapper(Callable&& val) : obj(std::forward<Callable>(val)) {}
};

// src: PC_PDB_2019 0x1425d2b00
struct std_Func_impl_ctor : public CreationCallbackBase {
    CallableWrapper<CreationCallbackCapture> callee;

    std_Func_impl_ctor(CreationCallbackCapture&& val, const void* alloc);
    virtual ~std_Func_impl_ctor();
};

std_Func_impl_ctor::std_Func_impl_ctor(CreationCallbackCapture&& val, const void* alloc)
    : CreationCallbackBase()
    , callee(std::forward<CreationCallbackCapture>(val)) {
    (void)alloc;
}
}   // namespace f4m_1425d2b00

// @f4 0x1425d2d30
// std::_Func_impl<std::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllo   functional:239
namespace f4m_1425d2d40 {
// src: PC_PDB_2019 0x1425d2d40

extern "C" const void* const DAT_143048cb8;

struct _Func_base {
    ~_Func_base();
};

struct Lambda_f0b55f18912cae1fd1caa24112611e2d {
    void* m_this;
    std::function<void(int, unsigned long long, const void*)> m_callback;
};

struct _Func_impl : _Func_base {
    const void* _Vptr;
    Lambda_f0b55f18912cae1fd1caa24112611e2d _Callee;

    _Func_impl(Lambda_f0b55f18912cae1fd1caa24112611e2d&& val, void* alloc);
};

_Func_impl::_Func_impl(Lambda_f0b55f18912cae1fd1caa24112611e2d&& val, void* alloc)
    : _Vptr(&DAT_143048cb8), _Callee(static_cast<Lambda_f0b55f18912cae1fd1caa24112611e2d&&>(val))
{
}
}   // namespace f4m_1425d2d40

// @f4 0x1425d31d0
// bnet::UgcCreationInfo::UgcCreationInfo   ugccreationinfo.h:161
namespace f4m_1425d31e0 {
extern void (*DAT_142c176f8)(void *);
extern const char *bnet_LanguageEnumToString(int language);

namespace bnet {
enum Platform : int;
namespace _impl {
template <class T> class StdAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef StdAllocator<U> other;
  };
  void deallocate(T *, size_t);
  T *allocate(size_t);
};
namespace _detail {
template <class T, int Capacity, int Dynamic, int Validate, class Alloc>
class FixedString {
  std::vector<T, Alloc> m_dynamicBuffer;
  size_t m_length;
  T m_buffer[Capacity];
  void Append(const T *);

public:
  FixedString() : m_length(0) {
    m_buffer[0] = 0;
    DAT_142c176f8(&m_dynamicBuffer);
    m_dynamicBuffer.clear();
  }
  FixedString(const T *value) : m_length(0) {
    m_buffer[0] = 0;
    DAT_142c176f8(&m_dynamicBuffer);
    m_dynamicBuffer.clear();
    Append(value);
  }
};
} // namespace _detail
template <int N, int D = 1, int V = 1, class A = StdAllocator<char>>
class FixedString : public _detail::FixedString<char, N, D, V, A> {
  typedef _detail::FixedString<char, N, D, V, A> Base;

public:
  FixedString() {}
  FixedString(const char *s) : Base(s) {}
};
template <class T, int N, int Dynamic = 1, class A = StdAllocator<T>>
class FixedVector : private std::vector<T, A> {
  size_t m_size;
  unsigned char m_buffer[sizeof(T) * N];
  void CopyStaticToDynamic(size_t newSize);

public:
  FixedVector() : m_size(0) {}
  ~FixedVector();
  void PushBack(const T &value) {
    if (!this->empty()) {
      this->std::vector<T, A>::push_back(value);
      m_size = this->size();
    } else {
      size_t n = m_size + 1;
      if (n > N) {
        CopyStaticToDynamic(n);
        this->std::vector<T, A>::push_back(value);
        m_size = this->size();
      } else {
        ::new (m_buffer + (n - 1) * sizeof(T)) T(value);
        ++m_size;
      }
    }
  }
};
} // namespace _impl
template <class T, int> struct Optional {
  T m_value;
  bool m_set;
  Optional() : m_set(false) {}
  ~Optional();
};
class UgcCreationInfo {
  _impl::FixedString<128> m_title;
  _impl::FixedString<512, 1, 0> m_description;
  bool m_notesSet;
  _impl::FixedString<256> m_notes;
  _impl::FixedVector<_impl::FixedString<64>, 40> m_categories;
  bool m_langSet;
  _impl::FixedString<50> m_lang;
  bool m_productNameSet;
  _impl::FixedString<128> m_productName;
  _impl::FixedVector<Platform, 10> m_platforms;
  _impl::FixedVector<_impl::FixedString<10>, 16> m_requiredMods;
  _impl::FixedVector<_impl::FixedString<32>, 16> m_requiredDlcs;
  Optional<bool, 1> m_wip, m_cc_isCreationClubContent, m_isBundle;
  _impl::FixedString<96> m_cc_authorEmail;

public:
  UgcCreationInfo(const char *, const char *, Platform);
};

// src: PC_PDB_2019 0x1425d31e0
UgcCreationInfo::UgcCreationInfo(const char *title, const char *description,
                                 Platform platform)
    : m_title(title), m_description(description), m_notesSet(false),
      m_langSet(false), m_lang(bnet_LanguageEnumToString(2)), m_productNameSet(false) {
  m_platforms.PushBack(platform);
}
} // namespace bnet
}   // namespace f4m_1425d31e0

// @f4 0x1425d3440
// <lambda_0fb5607cc13ade26aa5aae69ef117f05>::~<lambda_0fb5607cc13ade26aa5aae69ef117f05>
namespace f4m_1425d3450 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void lambda_0fb5607c_dtor();
};

void ObjectStub::lambda_0fb5607c_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1425d3450

// @f4 0x1425d3490
// <lambda_f0b55f18912cae1fd1caa24112611e2d>::~<lambda_f0b55f18912cae1fd1caa24112611e2d>
namespace f4m_1425d34a0 {
extern "C" void lambda_f0b55f18_dtor(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(p, p != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtable = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(q, q != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}
}   // namespace f4m_1425d34a0

// @f4 0x1425d34e0
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &)> >::~BSAsyncRequest<std::function<void __cdecl(
namespace f4m_1425d34f0 {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425d34f0)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void impl_Observer_Release(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { impl_Observer_Release(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void BSPlatform_BSAsyncRequest_dtor(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_1425d34f0

// @f4 0x1425d3560
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &)> >::~BSAsyncRequest<std::function<voi
namespace f4m_1425d3570 {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor_2 (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425d3570)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void impl_Observer_Release(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { impl_Observer_Release(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void BSPlatform_BSAsyncRequest_dtor_2(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_1425d3570

// @f4 0x1425d35e0
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &)> >::~BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetR
namespace f4m_1425d35f0 {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor_3 (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425d35f0)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void impl_Observer_Release(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { impl_Observer_Release(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void BSPlatform_BSAsyncRequest_dtor_3(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_1425d35f0

// @f4 0x1425d3660
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,int)> >::~BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,int)
namespace f4m_1425d3670 {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor_4 (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425d3670)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void impl_Observer_Release(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { impl_Observer_Release(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void BSPlatform_BSAsyncRequest_dtor_4(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_1425d3670

// @f4 0x1425d39b0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager>::~CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationRes   callbackbind.h:52
namespace f4m_1425d39c0 {
struct CallbackBase_1425d39c0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425d39c0() {}
};

struct Callback_1425d39c0 : public CallbackBase_1425d39c0 {
    virtual ~Callback_1425d39c0();
};

// src: PC_PDB_2019 0x1425d39c0
Callback_1425d39c0::~Callback_1425d39c0() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425d39c0

// @f4 0x1425d3ce0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager> >::~UniquePtr<bnet::CallbackBind<bnet::Callback<bn   uniqueptr.h:53
namespace f4m_1425d3cf0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_10(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425d3cf0

// @f4 0x1425d3e60
// std::_Callable_base<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>::~_Callable_base<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>
namespace f4m_1425d3e70 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_Callable_base_dtor();
};

void ObjectStub::std_Callable_base_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1425d3e70

// @f4 0x1425d3eb0
// std::_Callable_base<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>::~_Callable_base<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>
namespace f4m_1425d3ec0 {
extern "C" void std_Callable_base_dtor_2(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(p, p != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtable = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(q, q != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}
}   // namespace f4m_1425d3ec0

// @f4 0x1425d3f00
// std::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>::~_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>
namespace f4m_1425d3f10 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_Callable_obj_dtor();
};

void ObjectStub::std_Callable_obj_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1425d3f10

// @f4 0x1425d3f50
// std::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>::~_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>
namespace f4m_1425d3f60 {
extern "C" void std_Callable_obj_dtor_2(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(p, p != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtable = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(q, q != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}
}   // namespace f4m_1425d3f60

// @f4 0x1425d3fa0
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,s   functional:148
namespace f4m_1425d3fb0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430488f8[];
}

void std_Func_base_dtor(void* self)
{
    *(void**)self = DAT_1430488f8;
}
}   // namespace f4m_1425d3fb0

// @f4 0x1425d3fb0
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,s   functional:148
namespace f4m_1425d3fc0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430488b8[];
}

void std_Func_base_dtor_2(void* self)
{
    *(void**)self = DAT_1430488b8;
}
}   // namespace f4m_1425d3fc0

// @f4 0x1425d3fc0
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_base   functional:148
namespace f4m_1425d3fd0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143048838[];
}

void std_Func_base_dtor_3(void* self)
{
    *(void**)self = DAT_143048838;
}
}   // namespace f4m_1425d3fd0

// @f4 0x1425d3fd0
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_base<void,enum BSPlatform::BNet   functional:148
namespace f4m_1425d3fe0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143048878[];
}

void std_Func_base_dtor_4(void* self)
{
    *(void**)self = DAT_143048878;
}
}   // namespace f4m_1425d3fe0

// @f4 0x1425d3fe0
// std::_Func_impl<std::_Callable_obj<<lambda_0334f48246e016c65176d35a1707687d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_N   functional:239
namespace f4m_1425d3ff0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143048838[];
}

void std_Func_impl_dtor(void* self)
{
    *(void**)self = DAT_143048838;
}
}   // namespace f4m_1425d3ff0

// @f4 0x1425d3ff0
// std::_Func_impl<std::_Callable_obj<<lambda_07bd1a2a24b5297104651f958fd07edd>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d4000 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14303b8b8[];
}

void std_Func_impl_dtor_2(void* self)
{
    *(void**)self = DAT_14303b8b8;
}
}   // namespace f4m_1425d4000

// @f4 0x1425d4000
// std::_Func_impl<std::_Callable_obj<<lambda_0bac696f8a7e0d598f906fcbb5de76d4>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d4010 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14303b8b8[];
}

void std_Func_impl_dtor_3(void* self)
{
    *(void**)self = DAT_14303b8b8;
}
}   // namespace f4m_1425d4010

// @f4 0x1425d4010
// std::_Func_impl<std::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d4020 {
extern "C" void* DAT_143048cf8;
extern "C" void* DAT_1430488b8;

struct Cls_1425d4020 {
    void* vtable;
    uint8_t unk08[0x18];
    void* unk20;
};

extern "C" void std_Func_impl_dtor_4(Cls_1425d4020* self)
{
    void** rbx = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    self->vtable = &DAT_143048cf8;
    void* rcx = rbx[3];
    if (rcx != nullptr) {
        void** rax = *reinterpret_cast<void***>(rcx);
        bool dl = (rcx != rbx);
        reinterpret_cast<void(__fastcall*)(void*, bool)>(rax[4])(rcx, dl);
        rbx[3] = nullptr;
    }
    rcx = rbx[3];
    if (rcx != nullptr) {
        void** rax = *reinterpret_cast<void***>(rcx);
        bool dl = (rcx != rbx);
        reinterpret_cast<void(__fastcall*)(void*, bool)>(rax[4])(rcx, dl);
        rbx[3] = nullptr;
    }
    self->vtable = &DAT_1430488b8;
}
}   // namespace f4m_1425d4020

// @f4 0x1425d4160
// std::_Func_impl<std::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllo   functional:239
namespace f4m_1425d4170 {
extern "C" void* DAT_143048cb8;
extern "C" void* DAT_1430488f8;

struct Cls_1425d4170 {
    void* vtable;
    uint8_t unk08[8];
    void* unk10;
    uint8_t unk18[8];
    void* unk20;
};

extern "C" void std_Func_impl_dtor_5(Cls_1425d4170* self)
{
    void* rbx = reinterpret_cast<uint8_t*>(self) + 0x10;
    self->vtable = &DAT_143048cb8;
    void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x18);
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        bool dl = (rcx != rbx);
        reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(rcx, dl);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x18) = nullptr;
    }
    rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x18);
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        bool dl = (rcx != rbx);
        reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(rcx, dl);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x18) = nullptr;
    }
    self->vtable = &DAT_1430488f8;
}
}   // namespace f4m_1425d4170

// @f4 0x1425d41e0
// bnet::_impl::FixedString<96,1,1,bnet::_impl::StdAllocator<char> >::operator=   fixedstring.h:78
namespace f4m_1425d41f0 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_1425d41f0
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer_1425d41f0& impl_FixedString_op_assign(const char* a_string);
	void detail_FixedString_Append(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (detail_FixedString_Append); returns
// *this.
ByteBuffer_1425d41f0& ByteBuffer_1425d41f0::impl_FixedString_op_assign(const char* a_string)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	detail_FixedString_Append(a_string);
	return *this;
}
}   // namespace f4m_1425d41f0

// @f4 0x1425d4230
// bnet::_impl::_detail::FixedString<char,96,1,1,bnet::_impl::StdAllocator<char> >::operator=   fixedstring.h:146
namespace f4m_1425d4240 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_1425d4240
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer_1425d4240& detail_FixedString_op_assign(const char* a_string);
	void detail_FixedString_Append(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (detail_FixedString_Append); returns
// *this.
ByteBuffer_1425d4240& ByteBuffer_1425d4240::detail_FixedString_op_assign(const char* a_string)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	detail_FixedString_Append(a_string);
	return *this;
}
}   // namespace f4m_1425d4240

// @f4 0x1425d4460
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425d4470 {
namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call(); }

struct FuncImpl_1425d4470 {
    virtual void dummy0();
    virtual void dummy1();
    virtual void Invoke(uint32_t* a, void** b);
};

struct Holder_1425d4470 {
    char pad[0x18];
    FuncImpl_1425d4470* impl;
};

void std_Func_class_op_call_2(Holder_1425d4470* self, uint32_t a, void* b) {
    if (!self->impl)
        std::_Xbad_function_call();
    self->impl->Invoke(&a, &b);
}
}   // namespace f4m_1425d4470

// @f4 0x1425d44a0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425d44b0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apA, void* apB);
};

void std_Func_class_op_call_3(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace f4m_1425d44b0

// @f4 0x1425d44e0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:516
namespace f4m_1425d44f0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apA, void* apB);
};

void std_Func_class_op_call_4(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace f4m_1425d44f0

// @f4 0x1425d4520
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:516
namespace f4m_1425d4530 {
// The callable behind a std::function: slot 2 invokes it with each argument by reference.
struct Callable_1425d4530
{
    virtual void unk00();
    virtual void unk01();
    virtual void Invoke(uint32_t& a, void*& b, uint32_t& c); // slot 2
};

struct Function_1425d4530
{
    void std_Func_class_op_call_5(uint32_t a, void* b, uint32_t c);

    uint8_t             unk00[0x18];
    Callable_1425d4530* impl; // 0x18
};

// std::function call operator: throws bad_function_call when empty.
void Function_1425d4530::std_Func_class_op_call_5(uint32_t a, void* b, uint32_t c)
{
    if (!impl)
    {
        std::_Xbad_function_call();
    }
    impl->Invoke(a, b, c);
}
}   // namespace f4m_1425d4530

// @f4 0x1425d4560
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &)> >::`scalar deleting destructor'
namespace f4m_1425d4570 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ManagedObject;
void BSPlatform_BSAsyncRequest_dtor(ManagedObject* function);

struct ManagedObject
{
    ManagedObject* BSPlatform_BSAsyncRequest_scalar_deleting_destructor(uint32_t deletionFlags);
};

ManagedObject* ManagedObject::BSPlatform_BSAsyncRequest_scalar_deleting_destructor(uint32_t deletionFlags)
{
    BSPlatform_BSAsyncRequest_dtor(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1425d4570

// @f4 0x1425d45c0
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &)> >::`scalar deleting destructor'
namespace f4m_1425d45d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_2(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_2(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1425d45d0

// @f4 0x1425d4620
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &)> >::`scalar deleting destructor'
namespace f4m_1425d4630 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_3(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_3(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1425d4630

// @f4 0x1425d4680
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,int)> >::`scalar deleting destructor'
namespace f4m_1425d4690 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_4(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_4(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1425d4690

// @f4 0x1425d4bb0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager>::`scalar deleting destructor'
namespace f4m_1425d4bc0 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_1425d4bc0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425d4bc0() {}
};

struct Callback_1425d4bc0 : public CallbackBase_1425d4bc0 {
    virtual ~Callback_1425d4bc0() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425d4bc0
void* scalar_dtor_1425d4bc0(Callback_1425d4bc0* p, unsigned int flags) {
    p->Callback_1425d4bc0::~Callback_1425d4bc0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425d4bc0

// @f4 0x1425d4d60
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,s
namespace f4m_1425d4d70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430488f8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_1430488f8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d4d70

// @f4 0x1425d4db0
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,s
namespace f4m_1425d4dc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430488b8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_1430488b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d4dc0

// @f4 0x1425d4e00
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar del
namespace f4m_1425d4e10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143048838[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    *self = DAT_143048838;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d4e10

// @f4 0x1425d4e50
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_1425d4e60 {
struct MemoryManager;

struct PlatformResultCallbackBase
{
    const void* vtable;
};

extern const void* DAT_143048878[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

PlatformResultCallbackBase* std_Func_base_scalar_deleting_destructor_4(PlatformResultCallbackBase* handler, uint32_t destructionFlags)
{
    handler->vtable = DAT_143048878;
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, handler, false);
    }
    return handler;
}
}   // namespace f4m_1425d4e60

// @f4 0x1425d4ea0
// std::_Func_impl<std::_Callable_obj<<lambda_0334f48246e016c65176d35a1707687d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_N
namespace f4m_1425d4eb0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143048838[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143048838;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d4eb0

// @f4 0x1425d4ef0
// std::_Func_impl<std::_Callable_obj<<lambda_07bd1a2a24b5297104651f958fd07edd>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni
namespace f4m_1425d4f00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8b8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_14303b8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d4f00

// @f4 0x1425d4f40
// std::_Func_impl<std::_Callable_obj<<lambda_0bac696f8a7e0d598f906fcbb5de76d4>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni
namespace f4m_1425d4f50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8b8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    *self = DAT_14303b8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d4f50

// @f4 0x1425d4f90
// std::_Func_impl<std::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr
namespace f4m_1425d4fa0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned);
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// The stored callable of a std::function, as far as this function uses it.
struct FunctionImpl_1425d4fa0
{
    void  std_Func_impl_dtor_4(); // destructor
    void* std_Func_impl_scalar_deleting_destructor_4(uint32_t flags);
};

// The deleting destructor, written out by hand.
void* FunctionImpl_1425d4fa0::std_Func_impl_scalar_deleting_destructor_4(uint32_t flags)
{
    std_Func_impl_dtor_4();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1425d4fa0

// @f4 0x1425d4ff0
// std::_Func_impl<std::_Callable_obj<<lambda_19d063effc045d3b08475b14b55c3c64>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr
namespace f4m_1425d5000 {
struct MemoryManager;
struct CallbackDispatch;

struct CreationResultsCallback
{
    const CallbackDispatch* dispatch;
};

extern const CallbackDispatch DAT_1430488b8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CreationResultsCallback* std_Func_impl_scalar_deleting_destructor_5(CreationResultsCallback* callback, uint32_t flags)
{
    callback->dispatch = &DAT_1430488b8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, callback, false);
    }
    return callback;
}
}   // namespace f4m_1425d5000

// @f4 0x1425d5040
// std::_Func_impl<std::_Callable_obj<<lambda_4af6dde34eba7b7ab79d5897fc243ab8>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr
namespace f4m_1425d5050 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430488b8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_6(void** self, uint32_t flags) {
    *self = DAT_1430488b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d5050

// @f4 0x1425d5090
// std::_Func_impl<std::_Callable_obj<<lambda_5168267b0012478f3bc13e73ddfdb0ac>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr
namespace f4m_1425d50a0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_1430488b8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1425d50a0 {
    const void* const* vftable;

    EventSink1425d50a0* std_Func_impl_scalar_deleting_destructor_7(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1425d50a0* EventSink1425d50a0::std_Func_impl_scalar_deleting_destructor_7(uint32_t flags)
{
    vftable = DAT_1430488b8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1425d50a0

// @f4 0x1425d50e0
// std::_Func_impl<std::_Callable_obj<<lambda_5e1d78085d6cfb76254daab0334336da>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::
namespace f4m_1425d50f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8f8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_8(void** self, uint32_t flags) {
    *self = DAT_14303b8f8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d50f0

// @f4 0x1425d5130
// std::_Func_impl<std::_Callable_obj<<lambda_686312c712459af8e284b8c88446107a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni
namespace f4m_1425d5140 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8b8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_9(void** self, uint32_t flags) {
    *self = DAT_14303b8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d5140

// @f4 0x1425d5180
// std::_Func_impl<std::_Callable_obj<<lambda_72b2a86752ade662ef1830fca3318a49>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr
namespace f4m_1425d5190 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430488b8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_10(void** self, uint32_t flags) {
    *self = DAT_1430488b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d5190

// @f4 0x1425d51d0
// std::_Func_impl<std::_Callable_obj<<lambda_7f629fda89b801fdf6de6977c634dbfe>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni
namespace f4m_1425d51e0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_14303b8b8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1425d51e0 {
    const void* const* vftable;

    EventSink1425d51e0* std_Func_impl_scalar_deleting_destructor_11(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1425d51e0* EventSink1425d51e0::std_Func_impl_scalar_deleting_destructor_11(uint32_t flags)
{
    vftable = DAT_14303b8b8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1425d51e0

// @f4 0x1425d5220
// std::_Func_impl<std::_Callable_obj<<lambda_95f5adb313c553bd8033fb5afcf6ba4d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni
namespace f4m_1425d5230 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8b8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_12(void** self, uint32_t flags) {
    *self = DAT_14303b8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d5230

// @f4 0x1425d5270
// std::_Func_impl<std::_Callable_obj<<lambda_a48f425a71cf820f5ea84b6e8daacfed>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni
namespace f4m_1425d5280 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8b8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_13(void** self, uint32_t flags) {
    *self = DAT_14303b8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d5280

// @f4 0x1425d52c0
// std::_Func_impl<std::_Callable_obj<<lambda_a4dff8aef94e3969d67ebf3e1c581996>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni
namespace f4m_1425d52d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8b8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_14(void** self, uint32_t flags) {
    *self = DAT_14303b8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d52d0

// @f4 0x1425d5310
// std::_Func_impl<std::_Callable_obj<<lambda_a9ebd384ee3271b6300721ad3ed6fe19>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni
namespace f4m_1425d5320 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8b8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_15(void** self, uint32_t flags) {
    *self = DAT_14303b8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d5320

// @f4 0x1425d5360
// std::_Func_impl<std::_Callable_obj<<lambda_ac270bf75cbdbacc5d93f5465f5a2a6f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemo
namespace f4m_1425d5370 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b9b8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_16(void** self, uint32_t flags) {
    *self = DAT_14303b9b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d5370

// @f4 0x1425d53b0
// std::_Func_impl<std::_Callable_obj<<lambda_d0a2a575e716eb88f726263bec9b909f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr
namespace f4m_1425d53c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430488b8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_17(void** self, uint32_t flags) {
    *self = DAT_1430488b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d53c0

// @f4 0x1425d5400
// std::_Func_impl<std::_Callable_obj<<lambda_e3889e3fd67be681b38effba84b8c044>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std:
namespace f4m_1425d5410 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_143048878[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1425d5410 {
    const void* const* vftable;

    EventSink1425d5410* std_Func_impl_scalar_deleting_destructor_18(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1425d5410* EventSink1425d5410::std_Func_impl_scalar_deleting_destructor_18(uint32_t flags)
{
    vftable = DAT_143048878;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1425d5410

// @f4 0x1425d5450
// std::_Func_impl<std::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllo
namespace f4m_1425d5460 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void std_Func_impl_dtor_5(void*, int);

void* std_Func_impl_scalar_deleting_destructor_19(void* apArg1, int apArg2)
{
    std_Func_impl_dtor_5(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1425d5460

// @f4 0x1425d54b0
// std::_Func_impl<std::_Callable_obj<<lambda_fe01bf3e01c516b8dcf06685b35eeaa0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllo
namespace f4m_1425d54c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430488f8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_20(void** self, uint32_t flags) {
    *self = DAT_1430488f8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d54c0

// @f4 0x1425d5bb0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager>::Call   callbackbind.h:59
namespace f4m_1425d5bc0 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425d5bc0 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425d5bc0() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425d5bc0() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425d5bc0 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425d5bc0
void CallbackBind_1425d5bc0::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425d5bc0 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425d5bc0

// @f4 0x1425d6060
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager>::Clone   callbackbind.h:68
namespace f4m_1425d6070 {
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > Clone() const = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> Clone() const;
};

// src: PC_PDB_2019 0x1425d6070
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::Clone() const {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, const CallbackBind<Cb, Listener>&>(*this));
}

template UniquePtr<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSCreationClubManager>::Clone() const;

}
}   // namespace f4m_1425d6070

// @f4 0x1425d61f0
// bnet::VCCS::Catalog::Item::GetFulfillments   catalogtype.h:131
namespace f4m_1425d6200 {
// A two-pointer cursor handed back to the caller.
struct Cursor
{
    void* first;
    void* second;
};

// A large owner object: a current entry pointer at 0x3BF0, a limit at 0x3BF8,
// a value pointer at 0x3C08 and an inline sentinel at 0x3C10.
class CursorOwner;

// Builds a cursor: the first field is the current entry, or the inline
// sentinel when the current entry is the end marker.
Cursor* Catalog_Item_GetFulfillments(CursorOwner* self, Cursor* out)
{
    unsigned char* base = (unsigned char*)self;
    void* current = *(void**)(base + 0x3BF0);
    void* value = *(void**)(base + 0x3C08);
    if (current == *(void**)(base + 0x3BF8))
        current = base + 0x3C10;
    out->first = current;
    out->second = value;
    return out;
}
}   // namespace f4m_1425d6200

// @f4 0x1425d6290
// bnet::VCCS::Fulfillment::Details::GetType   fulfillmenttype.h:119
namespace f4m_1425d62a0 {
struct Obj {
    char m_pad_0x0[0x238];
    int m_value;
};

int Fulfillment_Details_GetType(Obj* self) { return self->m_value; }
}   // namespace f4m_1425d62a0

// @f4 0x1425d62a0
// bnet::VCCS::Fulfillment::Item::GetType   fulfillmenttype.h:180
namespace f4m_1425d62b0 {
struct Obj {
    char m_pad_0x0[0x270];
    int m_value;
};

int Fulfillment_Item_GetType(Obj* self) { return self->m_value; }
}   // namespace f4m_1425d62b0

// @f4 0x1425d65b0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager>::MakePtr   callbackbind.h:76
namespace f4m_1425d65c0 {
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > MakePtr() = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> MakePtr();
};

// src: PC_PDB_2019 0x1425d65c0
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::MakePtr() {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, CallbackBind<Cb, Listener> >(
            static_cast<CallbackBind<Cb, Listener>&&>(*this)));
}

template UniquePtr<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSCreationClubManager>::MakePtr();

}
}   // namespace f4m_1425d65c0

// @f4 0x1425d6830
// bnet::UgcCreationInfo::SetCreationClubAuthorEmail   ugccreationinfo.h:117
namespace f4m_1425d6840 {
extern "C" void* DAT_142c176f8;
extern "C" void detail_FixedString_Append(void* self, void* ptr);

struct Cls_1425d6840 {
    void* data;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

extern "C" void bnet_UgcCreationInfo_SetCreationClubAuthorEmail(uint8_t* self, void* ptr)
{
    Cls_1425d6840* sub = reinterpret_cast<Cls_1425d6840*>(self + 0x1ba0);
    void* p = ptr;
    sub->unk18 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    sub->unk20 = 0;
    reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c176f8)(sub);
    void* d = sub->data;
    sub->unk08 = d;
    detail_FixedString_Append(sub, p);
}
}   // namespace f4m_1425d6840

// @f4 0x1425d6880
// bnet::UgcCreationInfo::SetCreationClubContent   ugccreationinfo.h:114
namespace f4m_1425d6890 {
// bnet_UgcCreationInfo_SetCreationClubContent: 47 bytes.
// Lazy byte slot setter: the object carries a two-byte slot (value
// plus an initialized flag) at offset 0x1b9a. Once the slot has been
// initialized, the byte is written through the pointer the resolver
// detail_Optional_GetRefData returns for the slot; on first use the value and
// the flag are stored directly. Only the slot is modelled; the
// shared headers do not define the enclosing class yet.

struct LazyByteSlotObject
{
    char reserved[0x1b9a];
    unsigned char slotValue;
    unsigned char slotInitialized;
};

unsigned char* detail_Optional_GetRefData(unsigned char* slot);

void bnet_UgcCreationInfo_SetCreationClubContent(LazyByteSlotObject* object, unsigned char value)
{
    unsigned char* slot = &object->slotValue;
    if (slot[1])
    {
        *detail_Optional_GetRefData(slot) = value;
    }
    else
    {
        slot[0] = value;
        slot[1] = 1;
    }
}
}   // namespace f4m_1425d6890

// @f4 0x1425d68b0
// bnet::_detail::UgcFilterInfo::SetCreationClubContent   ugcfilterinfo.h:97
namespace f4m_1425d68c0 {
// detail_UgcFilterInfo_SetCreationClubContent: 47 bytes.
// Lazy byte slot setter: the object carries a two-byte slot (value
// plus an initialized flag) at offset 0x1250. Once the slot has been
// initialized, the byte is written through the pointer the resolver
// detail_Optional_GetRefData returns for the slot; on first use the value and
// the flag are stored directly. Only the slot is modelled; the
// shared headers do not define the enclosing class yet.

struct LazyByteSlotObject
{
    char reserved[0x1250];
    unsigned char slotValue;
    unsigned char slotInitialized;
};

unsigned char* detail_Optional_GetRefData(unsigned char* slot);

void detail_UgcFilterInfo_SetCreationClubContent(LazyByteSlotObject* object, unsigned char value)
{
    unsigned char* slot = &object->slotValue;
    if (slot[1])
    {
        *detail_Optional_GetRefData(slot) = value;
    }
    else
    {
        slot[0] = value;
        slot[1] = 1;
    }
}
}   // namespace f4m_1425d68c0

// @f4 0x1425d68e0
// bnet::UgcCreationInfo::SetIsBundle   ugccreationinfo.h:120
namespace f4m_1425d68f0 {
// bnet_UgcCreationInfo_SetIsBundle: 47 bytes.
// Lazy byte slot setter: the object carries a two-byte slot (value
// plus an initialized flag) at offset 0x1b9c. Once the slot has been
// initialized, the byte is written through the pointer the resolver
// detail_Optional_GetRefData returns for the slot; on first use the value and
// the flag are stored directly. Only the slot is modelled; the
// shared headers do not define the enclosing class yet.

struct LazyByteSlotObject
{
    char reserved[0x1b9c];
    unsigned char slotValue;
    unsigned char slotInitialized;
};

unsigned char* detail_Optional_GetRefData(unsigned char* slot);

void bnet_UgcCreationInfo_SetIsBundle(LazyByteSlotObject* object, unsigned char value)
{
    unsigned char* slot = &object->slotValue;
    if (slot[1])
    {
        *detail_Optional_GetRefData(slot) = value;
    }
    else
    {
        slot[0] = value;
        slot[1] = 1;
    }
}
}   // namespace f4m_1425d68f0

// @f4 0x1425d6910
// std::_Func_impl<std::_Callable_obj<<lambda_0334f48246e016c65176d35a1707687d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_N   functional:239
namespace f4m_1425d6920 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048938;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048938;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d6920

// @f4 0x1425d6990
// std::_Func_impl<std::_Callable_obj<<lambda_07bd1a2a24b5297104651f958fd07edd>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d69a0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048af8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_2(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048af8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d69a0

// @f4 0x1425d6a00
// std::_Func_impl<std::_Callable_obj<<lambda_0bac696f8a7e0d598f906fcbb5de76d4>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d6a10 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_1430489f8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_3(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_1430489f8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d6a10

// @f4 0x1425d6a70
// std::_Func_impl<std::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d6a80 {
// src: PC_PDB_2019 0x1425d6a80

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool aligned);   // 0x141b0efd0
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return (MemoryManager*)DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* manager, unsigned int* state);                 // 0x141b0f450
};

namespace std {
__declspec(dllimport, noreturn) void _Xbad_alloc();
}

// std::function storage as VC2012 lays it out: the local space, then the pointer to the implementation.
struct FuncBase_1425d6a80 {
    virtual FuncBase_1425d6a80* Copy(void* where) = 0;
    virtual void Delete(bool deallocate) = 0;
};

struct FunctionBase_1425d6a80 {
    FunctionBase_1425d6a80() {}
    ~FunctionBase_1425d6a80()
    {
        if (impl != 0) {
            impl->Delete(!Local());
            impl = 0;
        }
    }

    void Set(FuncBase_1425d6a80* value)
    {
        impl = value;
    }
    bool Local() const
    {
        return (void*)impl == (void*)&space;
    }
    void Reset(const FunctionBase_1425d6a80& right)
    {
        if (right.impl == 0)
            Set(0);
        else if (right.Local())
            Set(right.impl->Copy((void*)&space));
        else
            Set(right.impl->Copy(0));
    }

    void* space[3];
    FuncBase_1425d6a80* impl;
};

struct Function_1425d6a80 : FunctionBase_1425d6a80 {
    Function_1425d6a80(const Function_1425d6a80& right)
    {
        Reset(right);
    }
};

struct Lambda_1425d6a80 {
    Function_1425d6a80 next;
    unsigned __int64 value;
};


struct Callable_1425d6a80 {
    Lambda_1425d6a80 callee;
};

struct Allocator_1425d6a80 {
    void* allocate(unsigned __int64 count)
    {
        void* ptr = MemoryManager::GetInstance()->Allocate(count * 0x38, 0, false);
        if (ptr == 0)
            std::_Xbad_alloc();
        return ptr;
    }
};

struct ImplBase_1425d6a80 {
    ImplBase_1425d6a80() {}
    virtual ~ImplBase_1425d6a80();
};

struct FuncImpl_1425d6a80 : ImplBase_1425d6a80 {
    FuncImpl_1425d6a80(Callable_1425d6a80&& value, const Allocator_1425d6a80& al = Allocator_1425d6a80()) : callee(static_cast<Callable_1425d6a80&&>(value)), alloc(al) {}

    virtual ~FuncImpl_1425d6a80();

    Callable_1425d6a80 callee;
    Allocator_1425d6a80 alloc;
};

void* std_Func_impl_Copy_4(FuncImpl_1425d6a80* self, void* where)
{
    if (where == 0)
        where = self->alloc.allocate(1);
    ::new (where) FuncImpl_1425d6a80(static_cast<Callable_1425d6a80&&>(self->callee));
    return where;
}
}   // namespace f4m_1425d6a80

// @f4 0x1425d6b30
// std::_Func_impl<std::_Callable_obj<<lambda_19d063effc045d3b08475b14b55c3c64>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d6b40 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048bb8;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_5(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_5(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048bb8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d6b40

// @f4 0x1425d6bb0
// std::_Func_impl<std::_Callable_obj<<lambda_4af6dde34eba7b7ab79d5897fc243ab8>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d6bc0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048c38;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_6(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_6(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048c38;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d6bc0

// @f4 0x1425d6c30
// std::_Func_impl<std::_Callable_obj<<lambda_5168267b0012478f3bc13e73ddfdb0ac>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d6c40 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048b78;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_7(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_7(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048b78;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d6c40

// @f4 0x1425d6cb0
// std::_Func_impl<std::_Callable_obj<<lambda_5e1d78085d6cfb76254daab0334336da>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_1425d6cc0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048d38;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_8(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_8(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048d38;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d6cc0

// @f4 0x1425d6d30
// std::_Func_impl<std::_Callable_obj<<lambda_686312c712459af8e284b8c88446107a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d6d40 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048a38;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_9(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048a38;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d6d40

// @f4 0x1425d6da0
// std::_Func_impl<std::_Callable_obj<<lambda_72b2a86752ade662ef1830fca3318a49>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d6db0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048b38;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_10(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_10(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048b38;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d6db0

// @f4 0x1425d6e20
// std::_Func_impl<std::_Callable_obj<<lambda_7f629fda89b801fdf6de6977c634dbfe>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d6e30 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048ab8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_11(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048ab8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d6e30

// @f4 0x1425d6e90
// std::_Func_impl<std::_Callable_obj<<lambda_95f5adb313c553bd8033fb5afcf6ba4d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d6ea0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048a78;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_12(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048a78;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d6ea0

// @f4 0x1425d6f00
// std::_Func_impl<std::_Callable_obj<<lambda_a48f425a71cf820f5ea84b6e8daacfed>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d6f10 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048978;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_13(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048978;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d6f10

// @f4 0x1425d6f70
// std::_Func_impl<std::_Callable_obj<<lambda_a4dff8aef94e3969d67ebf3e1c581996>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d6f80 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048d78;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_14(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048d78;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d6f80

// @f4 0x1425d6fe0
// std::_Func_impl<std::_Callable_obj<<lambda_a9ebd384ee3271b6300721ad3ed6fe19>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d6ff0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048db8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_15(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048db8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d6ff0

// @f4 0x1425d7050
// std::_Func_impl<std::_Callable_obj<<lambda_ac270bf75cbdbacc5d93f5465f5a2a6f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemo   functional:239
namespace f4m_1425d7060 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048bf8;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_16(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_16(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048bf8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d7060

// @f4 0x1425d70d0
// std::_Func_impl<std::_Callable_obj<<lambda_d0a2a575e716eb88f726263bec9b909f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d70e0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048df8;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_17(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_17(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048df8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d70e0

// @f4 0x1425d7150
// std::_Func_impl<std::_Callable_obj<<lambda_e3889e3fd67be681b38effba84b8c044>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_1425d7160 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern const unsigned char DAT_1430489b8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

__int64 MemoryManager_Allocate(__int64, int, int, int);  // MemoryManager::Allocate
void MemoryManager_UpdateInitState(__int64, __int64);  // MemoryManager::UpdateInitState

// A bound functor holds its vftable followed by the captured call arguments.
struct BoundFunctor
{
    __int64 vftable;
    __int64 result;
    __int64 balance;
};

void* std_Func_impl_Copy_18(BoundFunctor* source, void* where)
{
    void* dest = where;
    if (!dest)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState((__int64)(void*)DAT_1438cc980, (__int64)(void*)&DAT_1438cce00);
        dest = (void*)MemoryManager_Allocate((__int64)(void*)DAT_1438cc980, 0x20, 0, 0);
        if (!dest)
            std::_Xbad_alloc();
    }
    // The vftable identifies this functor implementation.
    *(void**)dest = (void*)DAT_1430489b8;
    BoundFunctor* target = (BoundFunctor*)dest;
    target->result = source->result;
    target->balance = source->balance;
    return dest;
}
}   // namespace f4m_1425d7160

// @f4 0x1425d71d0
// std::_Func_impl<std::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllo   functional:239
namespace f4m_1425d71e0 {
// src: RTTI
namespace BSPlatform {
enum BNetResult : int;
class BSCreation;
class BSCreationClubManager;
}

template <class T, class Allocator>
class BSTArray;

typedef BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> CreationList;
typedef std::function<void(BSPlatform::BNetResult, uint64_t, const CreationList&)> CreationListCallback;

// src: reasoned name, the type-erased callable and its captures.
struct CallbackImplBase {
    CallbackImplBase() {}
    virtual ~CallbackImplBase();
};

struct CreationClubCallbackImpl : CallbackImplBase {
    virtual ~CreationClubCallbackImpl();

    BSPlatform::BSCreationClubManager* receiver;
    CreationListCallback continuation;
    std::allocator<CreationClubCallbackImpl> allocator;

    inline CreationClubCallbackImpl(const CreationClubCallbackImpl& source,
        const std::allocator<CreationClubCallbackImpl>& allocator)
        : receiver(source.receiver), continuation(source.continuation),
          allocator(allocator)
    {
    }
};

// src: reasoned name, the engine allocation path used by the callback allocator.
inline void* AllocateCallback(size_t size)
{
    void* memory = MemoryManager::Instance().Allocate(size, 0, false);
    if (!memory)
        std::_Xbad_alloc();
    return memory;
}

// src: PC_PDB_2019 0x1425d71e0
CreationClubCallbackImpl* std_Func_impl_Copy_19(const CreationClubCallbackImpl* source, void* where)
{
    std::allocator<CreationClubCallbackImpl> allocator(source->allocator);
    if (!where)
        where = AllocateCallback(sizeof(CreationClubCallbackImpl));

    allocator.construct(static_cast<CreationClubCallbackImpl*>(where), *source, allocator);
    return static_cast<CreationClubCallbackImpl*>(where);
}
}   // namespace f4m_1425d71e0

// @f4 0x1425d72a0
// std::_Func_impl<std::_Callable_obj<<lambda_fe01bf3e01c516b8dcf06685b35eeaa0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllo   functional:239
namespace f4m_1425d72b0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048c78;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_20(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_20(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048c78;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d72b0

// @f4 0x1425d7320
// std::_Func_impl<std::_Callable_obj<<lambda_0334f48246e016c65176d35a1707687d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_N   functional:239
namespace f4m_1425d7330 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0334f482...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambda0334f482FuncImpl
{
    virtual Lambda0334f482FuncImpl* _Copy(void* where) = 0;
    virtual Lambda0334f482FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0334f482FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda0334f482FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7330

// @f4 0x1425d7380
// std::_Func_impl<std::_Callable_obj<<lambda_07bd1a2a24b5297104651f958fd07edd>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d7390 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_07bd1a2a...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambda07bd1a2aFuncImpl
{
    virtual Lambda07bd1a2aFuncImpl* _Copy(void* where) = 0;
    virtual Lambda07bd1a2aFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda07bd1a2aFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda07bd1a2aFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7390

// @f4 0x1425d73e0
// std::_Func_impl<std::_Callable_obj<<lambda_0bac696f8a7e0d598f906fcbb5de76d4>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d73f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0bac696f...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambda0bac696fFuncImpl
{
    virtual Lambda0bac696fFuncImpl* _Copy(void* where) = 0;
    virtual Lambda0bac696fFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0bac696fFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda0bac696fFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d73f0

// @f4 0x1425d7440
// std::_Func_impl<std::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d7450 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0fb5607c...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambda0fb5607cFuncImpl
{
    virtual Lambda0fb5607cFuncImpl* _Copy(void* where) = 0;
    virtual Lambda0fb5607cFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0fb5607cFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda0fb5607cFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7450

// @f4 0x1425d74a0
// std::_Func_impl<std::_Callable_obj<<lambda_19d063effc045d3b08475b14b55c3c64>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d74b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_19d063ef...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambda19d063efFuncImpl
{
    virtual Lambda19d063efFuncImpl* _Copy(void* where) = 0;
    virtual Lambda19d063efFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda19d063efFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda19d063efFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d74b0

// @f4 0x1425d7500
// std::_Func_impl<std::_Callable_obj<<lambda_4af6dde34eba7b7ab79d5897fc243ab8>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d7510 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_4af6dde3...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambda4af6dde3FuncImpl
{
    virtual Lambda4af6dde3FuncImpl* _Copy(void* where) = 0;
    virtual Lambda4af6dde3FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda4af6dde3FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda4af6dde3FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7510

// @f4 0x1425d7560
// std::_Func_impl<std::_Callable_obj<<lambda_5168267b0012478f3bc13e73ddfdb0ac>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d7570 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_5168267b...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambda5168267bFuncImpl
{
    virtual Lambda5168267bFuncImpl* _Copy(void* where) = 0;
    virtual Lambda5168267bFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda5168267bFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda5168267bFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7570

// @f4 0x1425d75c0
// std::_Func_impl<std::_Callable_obj<<lambda_5e1d78085d6cfb76254daab0334336da>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_1425d75d0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_5e1d7808...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambda5e1d7808FuncImpl
{
    virtual Lambda5e1d7808FuncImpl* _Copy(void* where) = 0;
    virtual Lambda5e1d7808FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda5e1d7808FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda5e1d7808FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d75d0

// @f4 0x1425d7620
// std::_Func_impl<std::_Callable_obj<<lambda_686312c712459af8e284b8c88446107a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d7630 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_686312c7...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambda686312c7FuncImpl
{
    virtual Lambda686312c7FuncImpl* _Copy(void* where) = 0;
    virtual Lambda686312c7FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda686312c7FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda686312c7FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7630

// @f4 0x1425d7680
// std::_Func_impl<std::_Callable_obj<<lambda_72b2a86752ade662ef1830fca3318a49>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d7690 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_72b2a867...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambda72b2a867FuncImpl
{
    virtual Lambda72b2a867FuncImpl* _Copy(void* where) = 0;
    virtual Lambda72b2a867FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda72b2a867FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda72b2a867FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7690

// @f4 0x1425d76e0
// std::_Func_impl<std::_Callable_obj<<lambda_7f629fda89b801fdf6de6977c634dbfe>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d76f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_7f629fda...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambda7f629fdaFuncImpl
{
    virtual Lambda7f629fdaFuncImpl* _Copy(void* where) = 0;
    virtual Lambda7f629fdaFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda7f629fdaFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda7f629fdaFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d76f0

// @f4 0x1425d7740
// std::_Func_impl<std::_Callable_obj<<lambda_95f5adb313c553bd8033fb5afcf6ba4d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d7750 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_95f5adb3...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambda95f5adb3FuncImpl
{
    virtual Lambda95f5adb3FuncImpl* _Copy(void* where) = 0;
    virtual Lambda95f5adb3FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda95f5adb3FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda95f5adb3FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7750

// @f4 0x1425d77a0
// std::_Func_impl<std::_Callable_obj<<lambda_a48f425a71cf820f5ea84b6e8daacfed>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d77b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a48f425a...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdaa48f425aFuncImpl
{
    virtual Lambdaa48f425aFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa48f425aFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa48f425aFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaa48f425aFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d77b0

// @f4 0x1425d7800
// std::_Func_impl<std::_Callable_obj<<lambda_a4dff8aef94e3969d67ebf3e1c581996>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d7810 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a4dff8ae...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdaa4dff8aeFuncImpl
{
    virtual Lambdaa4dff8aeFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa4dff8aeFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa4dff8aeFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaa4dff8aeFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7810

// @f4 0x1425d7860
// std::_Func_impl<std::_Callable_obj<<lambda_a9ebd384ee3271b6300721ad3ed6fe19>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d7870 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a9ebd384...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdaa9ebd384FuncImpl
{
    virtual Lambdaa9ebd384FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa9ebd384FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa9ebd384FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaa9ebd384FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7870

// @f4 0x1425d78c0
// std::_Func_impl<std::_Callable_obj<<lambda_ac270bf75cbdbacc5d93f5465f5a2a6f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemo   functional:239
namespace f4m_1425d78d0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ac270bf7...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdaac270bf7FuncImpl
{
    virtual Lambdaac270bf7FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaac270bf7FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaac270bf7FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaac270bf7FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d78d0

// @f4 0x1425d7920
// std::_Func_impl<std::_Callable_obj<<lambda_d0a2a575e716eb88f726263bec9b909f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d7930 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d0a2a575...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdad0a2a575FuncImpl
{
    virtual Lambdad0a2a575FuncImpl* _Copy(void* where) = 0;
    virtual Lambdad0a2a575FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdad0a2a575FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdad0a2a575FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7930

// @f4 0x1425d7980
// std::_Func_impl<std::_Callable_obj<<lambda_e3889e3fd67be681b38effba84b8c044>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_1425d7990 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_e3889e3f...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdae3889e3fFuncImpl
{
    virtual Lambdae3889e3fFuncImpl* _Copy(void* where) = 0;
    virtual Lambdae3889e3fFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdae3889e3fFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdae3889e3fFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7990

// @f4 0x1425d79e0
// std::_Func_impl<std::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllo   functional:239
namespace f4m_1425d79f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_f0b55f18...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdaf0b55f18FuncImpl
{
    virtual Lambdaf0b55f18FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaf0b55f18FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaf0b55f18FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaf0b55f18FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d79f0

// @f4 0x1425d7a40
// std::_Func_impl<std::_Callable_obj<<lambda_fe01bf3e01c516b8dcf06685b35eeaa0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllo   functional:239
namespace f4m_1425d7a50 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fe01bf3e...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdafe01bf3eFuncImpl
{
    virtual Lambdafe01bf3eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdafe01bf3eFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdafe01bf3eFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdafe01bf3eFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7a50

// @f4 0x1425d7aa0
// std::_Func_impl<std::_Callable_obj<<lambda_0334f48246e016c65176d35a1707687d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_N   functional:239
namespace f4m_1425d7ab0 {
struct Captures_1425d7ab0 {
    void* vtable;
    int* result;
    void* target;
};

void BSPlatform_BSCreation_op_assign(void* target, void* value);

// Stores the result code; on success (0) also hands the value to the captured target (BSPlatform_BSCreation_op_assign).
void std_Func_impl_Do_call(Captures_1425d7ab0* captures, const int* code, void* unused, void* value)
{
    int result = *code;
    *captures->result = result;
    if (result == 0) {
        BSPlatform_BSCreation_op_assign(captures->target, value);
    }
}
}   // namespace f4m_1425d7ab0

// @f4 0x1425d7ac0
// std::_Func_impl<std::_Callable_obj<<lambda_07bd1a2a24b5297104651f958fd07edd>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d7ad0 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* unknown008;
};

void std_Func_impl_Do_call_2(Object* object, const uint32_t& value)
{
    *object->unknown008 = value;
}
}   // namespace f4m_1425d7ad0

// @f4 0x1425d7ad0
// std::_Func_impl<std::_Callable_obj<<lambda_0bac696f8a7e0d598f906fcbb5de76d4>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d7ae0 {
struct Object_1425d7ae0
{
    void std_Func_impl_Do_call_3(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object_1425d7ae0::std_Func_impl_Do_call_3(const uint32_t& value) const
{
    *target = value;
}
}   // namespace f4m_1425d7ae0

// @f4 0x1425d7ae0
// std::_Func_impl<std::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d7af0 {
void lambda_0fb5607c_op_call(void* self, int value, void* ptr);

void std_Func_impl_Do_call_4(void* self, int* arg1, void** arg2)
{
    lambda_0fb5607c_op_call((char*)self + 8, *arg1, *arg2);
}
}   // namespace f4m_1425d7af0

// @f4 0x1425d7af0
// std::_Func_impl<std::_Callable_obj<<lambda_19d063effc045d3b08475b14b55c3c64>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d7b00 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void BSTArray_CopyTo(void* context, void* data);

void std_Func_impl_Do_call_5(Object* object, const uint32_t& value, uint32_t flags, void* context)
{
    uint32_t current = value;
    *object->valuePointer = current;
    if (current == 0)
        BSTArray_CopyTo(context, object->unknown010);
}
}   // namespace f4m_1425d7b00

// @f4 0x1425d7b10
// std::_Func_impl<std::_Callable_obj<<lambda_4af6dde34eba7b7ab79d5897fc243ab8>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d7b20 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void BSTArray_CopyTo(void* context, void* data);

void std_Func_impl_Do_call_6(Object* object, const uint32_t& value, uint32_t flags, void* context)
{
    uint32_t current = value;
    *object->valuePointer = current;
    if (current == 0)
        BSTArray_CopyTo(context, object->unknown010);
}
}   // namespace f4m_1425d7b20

// @f4 0x1425d7b30
// std::_Func_impl<std::_Callable_obj<<lambda_5168267b0012478f3bc13e73ddfdb0ac>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d7b40 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void BSTArray_CopyTo(void* context, void* data);

void std_Func_impl_Do_call_7(Object* object, const uint32_t& value, uint32_t flags, void* context)
{
    uint32_t current = value;
    *object->valuePointer = current;
    if (current == 0)
        BSTArray_CopyTo(context, object->unknown010);
}
}   // namespace f4m_1425d7b40

// @f4 0x1425d7b50
// std::_Func_impl<std::_Callable_obj<<lambda_5e1d78085d6cfb76254daab0334336da>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_1425d7b60 {
struct FUN_1425d7b60_Target;
void BSStringT_Set(FUN_1425d7b60_Target* target, void* value, void* extra);

// Reasoned: stores the result code; on success (0) forwards the value to the target (0x10).
struct FUN_1425d7b60_Object
{
    void std_Func_impl_Do_call_8(const int32_t* result, void* unused, void* const* value);

    uint64_t              unk00;
    int32_t*              out;    // 0x08
    FUN_1425d7b60_Target* target; // 0x10
};

void FUN_1425d7b60_Object::std_Func_impl_Do_call_8(const int32_t* result, void* unused, void* const* value)
{
    void* v = *value;
    int32_t r = *result;
    *out = r;
    if (r == 0)
        BSStringT_Set(target, v, NULL);
}
}   // namespace f4m_1425d7b60

// @f4 0x1425d7b80
// std::_Func_impl<std::_Callable_obj<<lambda_686312c712459af8e284b8c88446107a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d7b90 {
struct Object_1425d7b90
{
    void std_Func_impl_Do_call_9(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object_1425d7b90::std_Func_impl_Do_call_9(const uint32_t& value) const
{
    *target = value;
}
}   // namespace f4m_1425d7b90

// @f4 0x1425d7b90
// std::_Func_impl<std::_Callable_obj<<lambda_72b2a86752ade662ef1830fca3318a49>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d7ba0 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void BSTArray_CopyTo(void* context, void* data);

void std_Func_impl_Do_call_10(Object* object, const uint32_t& value, uint32_t flags, void* context)
{
    uint32_t current = value;
    *object->valuePointer = current;
    if (current == 0)
        BSTArray_CopyTo(context, object->unknown010);
}
}   // namespace f4m_1425d7ba0

// @f4 0x1425d7bb0
// std::_Func_impl<std::_Callable_obj<<lambda_7f629fda89b801fdf6de6977c634dbfe>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d7bc0 {
struct Object_1425d7bc0
{
    void std_Func_impl_Do_call_11(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object_1425d7bc0::std_Func_impl_Do_call_11(const uint32_t& value) const
{
    *target = value;
}
}   // namespace f4m_1425d7bc0

// @f4 0x1425d7bc0
// std::_Func_impl<std::_Callable_obj<<lambda_95f5adb313c553bd8033fb5afcf6ba4d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d7bd0 {
void std_Func_impl_Do_call_12(void *object, const uint32_t *source) {
  char *bytes = static_cast<char *>(object);
  uint32_t *destination = *reinterpret_cast<uint32_t **>(bytes + 8);
  *destination = *source;
}
}   // namespace f4m_1425d7bd0

// @f4 0x1425d7bd0
// std::_Func_impl<std::_Callable_obj<<lambda_a48f425a71cf820f5ea84b6e8daacfed>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d7be0 {
struct Object_1425d7be0
{
    void std_Func_impl_Do_call_13(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object_1425d7be0::std_Func_impl_Do_call_13(const uint32_t& value) const
{
    *target = value;
}
}   // namespace f4m_1425d7be0

// @f4 0x1425d7be0
// std::_Func_impl<std::_Callable_obj<<lambda_a4dff8aef94e3969d67ebf3e1c581996>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d7bf0 {
struct Object_1425d7bf0
{
    void std_Func_impl_Do_call_14(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object_1425d7bf0::std_Func_impl_Do_call_14(const uint32_t& value) const
{
    *target = value;
}
}   // namespace f4m_1425d7bf0

// @f4 0x1425d7bf0
// std::_Func_impl<std::_Callable_obj<<lambda_a9ebd384ee3271b6300721ad3ed6fe19>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d7c00 {
struct Object_1425d7c00
{
    void std_Func_impl_Do_call_15(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object_1425d7c00::std_Func_impl_Do_call_15(const uint32_t& value) const
{
    *target = value;
}
}   // namespace f4m_1425d7c00

// @f4 0x1425d7c00
// std::_Func_impl<std::_Callable_obj<<lambda_ac270bf75cbdbacc5d93f5465f5a2a6f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemo   functional:239
namespace f4m_1425d7c10 {
struct Context1425d7c10 {
    void* unk00;
    int32_t* result;
    void* target;
};

void BSTArray_CopyTo_2(void* owner, void* target);

// Stores the result and, when it is zero, hands the target on to the owner.
void std_Func_impl_Do_call_16(Context1425d7c10* context, const int32_t* result, void* unused, void* owner)
{
    int32_t value = *result;
    *context->result = value;
    if (value == 0)
        BSTArray_CopyTo_2(owner, context->target);
}
}   // namespace f4m_1425d7c10

// @f4 0x1425d7c20
// std::_Func_impl<std::_Callable_obj<<lambda_d0a2a575e716eb88f726263bec9b909f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d7c30 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void BSTArray_CopyTo(void* context, void* data);

void std_Func_impl_Do_call_17(Object* object, const uint32_t& value, uint32_t flags, void* context)
{
    uint32_t current = value;
    *object->valuePointer = current;
    if (current == 0)
        BSTArray_CopyTo(context, object->unknown010);
}
}   // namespace f4m_1425d7c30

// @f4 0x1425d7c40
// std::_Func_impl<std::_Callable_obj<<lambda_e3889e3fd67be681b38effba84b8c044>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_1425d7c50 {
// Virtual slot 2 (call) of a std::function holding a lambda that records a BNet result through its first capture
// and, on success, the reported value through its second.

struct ResultLambda
{
	void operator()(int32_t a_result, uint64_t, int32_t a_value) const
	{
		*resultOut = a_result;
		if (a_result == 0)
			*valueOut = a_value;
	}

	int32_t* resultOut;  // 00
	int32_t* valueOut;   // 08
};

struct ResultCallback
{
	virtual void Unk00();

	void std_Func_impl_Do_call_18(const int32_t& a_result, const uint64_t& a_unused, const int32_t& a_value);

	ResultLambda callable;  // 08
};

void ResultCallback::std_Func_impl_Do_call_18(const int32_t& a_result, const uint64_t& a_unused, const int32_t& a_value)
{
	callable(a_result, a_unused, a_value);
}
}   // namespace f4m_1425d7c50

// @f4 0x1425d7c60
// std::_Func_impl<std::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllo   functional:239
namespace f4m_1425d7c70 {
void lambda_f0b55f18_op_call(void* self, int value, void* ptr);

void std_Func_impl_Do_call_19(void* self, int* arg1, void** arg2)
{
    lambda_f0b55f18_op_call((char*)self + 8, *arg1, *arg2);
}
}   // namespace f4m_1425d7c70

// @f4 0x1425d7c70
// std::_Func_impl<std::_Callable_obj<<lambda_fe01bf3e01c516b8dcf06685b35eeaa0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllo   functional:239
namespace f4m_1425d7c80 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void BSTArray_CopyTo_3(void* context, void* data);

void std_Func_impl_Do_call_20(Object* object, const uint32_t& value, uint32_t flags, void* context)
{
    uint32_t current = value;
    *object->valuePointer = current;
    if (current == 0)
        BSTArray_CopyTo_3(context, object->unknown010);
}
}   // namespace f4m_1425d7c80

// @f4 0x1425d7c90
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425d7ca0 {
class NiRefObject {
public:
    bool std_Func_class_Empty();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty()
{
    return reference == 0;
}
}   // namespace f4m_1425d7ca0

// @f4 0x1425d7ca0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425d7cb0 {
class NiRefObject {
public:
    bool std_Func_class_Empty_2();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_2()
{
    return reference == 0;
}
}   // namespace f4m_1425d7cb0

// @f4 0x1425d7cb0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Empty   functional:516
namespace f4m_1425d7cc0 {
class NiRefObject {
public:
    bool std_Func_class_Empty_3();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_3()
{
    return reference == 0;
}
}   // namespace f4m_1425d7cc0

// @f4 0x1425d7cc0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Empty   functional:516
namespace f4m_1425d7cd0 {
class NiRefObject {
public:
    bool std_Func_class_Empty_4();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_4()
{
    return reference == 0;
}
}   // namespace f4m_1425d7cd0

// @f4 0x1425d7cd0
// std::_Callable_base<<lambda_0334f48246e016c65176d35a1707687d>,0>::_Get   xrefwrap:326
namespace f4m_1425d7ce0 {
struct Holder;

Holder *std_Callable_base_Get(Holder *self)
{
    return self;
}
}   // namespace f4m_1425d7ce0

// @f4 0x1425d7ce0
// std::_Callable_base<<lambda_0334f48246e016c65176d35a1707687d>,0>::_Get   xrefwrap:321
namespace f4m_1425d7cf0 {
struct Holder;

Holder *std_Callable_base_Get_2(Holder *self)
{
    return self;
}
}   // namespace f4m_1425d7cf0

// @f4 0x1425d7cf0
// std::_Callable_base<<lambda_07bd1a2a24b5297104651f958fd07edd>,0>::_Get   xrefwrap:326
namespace f4m_1425d7d00 {
void* std_Callable_base_Get_3(void* value)
{
    return value;
}
}   // namespace f4m_1425d7d00

// @f4 0x1425d7d00
// std::_Callable_base<<lambda_07bd1a2a24b5297104651f958fd07edd>,0>::_Get   xrefwrap:321
namespace f4m_1425d7d10 {
void* std_Callable_base_Get_4(void* value)
{
    return value;
}
}   // namespace f4m_1425d7d10

// @f4 0x1425d7d10
// std::_Callable_base<<lambda_0bac696f8a7e0d598f906fcbb5de76d4>,0>::_Get   xrefwrap:326
namespace f4m_1425d7d20 {
void* std_Callable_base_Get_5(void* value)
{
    return value;
}
}   // namespace f4m_1425d7d20

// @f4 0x1425d7d20
// std::_Callable_base<<lambda_0bac696f8a7e0d598f906fcbb5de76d4>,0>::_Get   xrefwrap:321
namespace f4m_1425d7d30 {
// Returns its argument unchanged.
void* std_Callable_base_Get_6(void* object)
{
    return object;
}
}   // namespace f4m_1425d7d30

// @f4 0x1425d7d30
// std::_Callable_base<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>::_Get   xrefwrap:326
namespace f4m_1425d7d40 {
void* std_Callable_base_Get_7(void* value)
{
    return value;
}
}   // namespace f4m_1425d7d40

// @f4 0x1425d7d40
// std::_Callable_base<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>::_Get   xrefwrap:321
namespace f4m_1425d7d50 {
void* std_Callable_base_Get_8(void* value)
{
    return value;
}
}   // namespace f4m_1425d7d50

// @f4 0x1425d7d50
// std::_Callable_base<<lambda_19d063effc045d3b08475b14b55c3c64>,0>::_Get   xrefwrap:326
namespace f4m_1425d7d60 {
// Returns its argument unchanged.
void* std_Callable_base_Get_9(void* object)
{
    return object;
}
}   // namespace f4m_1425d7d60

// @f4 0x1425d7d60
// std::_Callable_base<<lambda_19d063effc045d3b08475b14b55c3c64>,0>::_Get   xrefwrap:321
namespace f4m_1425d7d70 {
void* std_Callable_base_Get_10(void* value)
{
    return value;
}
}   // namespace f4m_1425d7d70

// @f4 0x1425d7d70
// std::_Callable_base<<lambda_4af6dde34eba7b7ab79d5897fc243ab8>,0>::_Get   xrefwrap:326
namespace f4m_1425d7d80 {
void* std_Callable_base_Get_11(void* value)
{
    return value;
}
}   // namespace f4m_1425d7d80

// @f4 0x1425d7d80
// std::_Callable_base<<lambda_4af6dde34eba7b7ab79d5897fc243ab8>,0>::_Get   xrefwrap:321
namespace f4m_1425d7d90 {
// Returns the pointer it is given (an identity accessor).
void* std_Callable_base_Get_12(void* object)
{
    return object;
}
}   // namespace f4m_1425d7d90

// @f4 0x1425d7d90
// std::_Callable_base<<lambda_5168267b0012478f3bc13e73ddfdb0ac>,0>::_Get   xrefwrap:326
namespace f4m_1425d7da0 {
void* std_Callable_base_Get_13(void* value)
{
    return value;
}
}   // namespace f4m_1425d7da0

// @f4 0x1425d7da0
// std::_Callable_base<<lambda_5168267b0012478f3bc13e73ddfdb0ac>,0>::_Get   xrefwrap:321
namespace f4m_1425d7db0 {
// Returns its argument unchanged.
void* std_Callable_base_Get_14(void* object)
{
    return object;
}
}   // namespace f4m_1425d7db0

// @f4 0x1425d7db0
// std::_Callable_base<<lambda_5e1d78085d6cfb76254daab0334336da>,0>::_Get   xrefwrap:326
namespace f4m_1425d7dc0 {
struct Holder;

// Returns the object pointer unchanged.
Holder* std_Callable_base_Get_15(Holder* self)
{
    return self;
}
}   // namespace f4m_1425d7dc0

// @f4 0x1425d7dc0
// std::_Callable_base<<lambda_5e1d78085d6cfb76254daab0334336da>,0>::_Get   xrefwrap:321
namespace f4m_1425d7dd0 {
void* std_Callable_base_Get_16(void* value)
{
    return value;
}
}   // namespace f4m_1425d7dd0

// @f4 0x1425d7dd0
// std::_Callable_base<<lambda_686312c712459af8e284b8c88446107a>,0>::_Get   xrefwrap:326
namespace f4m_1425d7de0 {
void* std_Callable_base_Get_17(void* value)
{
    return value;
}
}   // namespace f4m_1425d7de0

// @f4 0x1425d7de0
// std::_Callable_base<<lambda_686312c712459af8e284b8c88446107a>,0>::_Get   xrefwrap:321
namespace f4m_1425d7df0 {
void* std_Callable_base_Get_18(void* value)
{
    return value;
}
}   // namespace f4m_1425d7df0

// @f4 0x1425d7df0
// std::_Callable_base<<lambda_72b2a86752ade662ef1830fca3318a49>,0>::_Get   xrefwrap:326
namespace f4m_1425d7e00 {
// Returns its argument unchanged.
void* std_Callable_base_Get_19(void* object)
{
    return object;
}
}   // namespace f4m_1425d7e00

// @f4 0x1425d7e00
// std::_Callable_base<<lambda_72b2a86752ade662ef1830fca3318a49>,0>::_Get   xrefwrap:321
namespace f4m_1425d7e10 {
void* std_Callable_base_Get_20(void* value)
{
    return value;
}
}   // namespace f4m_1425d7e10

// @f4 0x1425d7e10
// std::_Callable_base<<lambda_7f629fda89b801fdf6de6977c634dbfe>,0>::_Get   xrefwrap:326
namespace f4m_1425d7e20 {
// src: reasoned name unavailable; returns its argument unchanged
void* std_Callable_base_Get_21(void* object)
{
    return object;
}
}   // namespace f4m_1425d7e20

// @f4 0x1425d7e20
// std::_Callable_base<<lambda_7f629fda89b801fdf6de6977c634dbfe>,0>::_Get   xrefwrap:321
namespace f4m_1425d7e30 {
void* std_Callable_base_Get_22(void* value)
{
    return value;
}
}   // namespace f4m_1425d7e30

// @f4 0x1425d7e30
// std::_Callable_base<<lambda_95f5adb313c553bd8033fb5afcf6ba4d>,0>::_Get   xrefwrap:326
namespace f4m_1425d7e40 {
// Returns its argument unchanged.
void* std_Callable_base_Get_23(void* object)
{
    return object;
}
}   // namespace f4m_1425d7e40

// @f4 0x1425d7e40
// std::_Callable_base<<lambda_95f5adb313c553bd8033fb5afcf6ba4d>,0>::_Get   xrefwrap:321
namespace f4m_1425d7e50 {
void* std_Callable_base_Get_24(void* value)
{
    return value;
}
}   // namespace f4m_1425d7e50

// @f4 0x1425d7e50
// std::_Callable_base<<lambda_a48f425a71cf820f5ea84b6e8daacfed>,0>::_Get   xrefwrap:326
namespace f4m_1425d7e60 {
// Returns the pointer it is handed, unchanged: an identity accessor.  src: reasoned name
void* IdentityPointer(void* object)
{
    return object;
}
}   // namespace f4m_1425d7e60

// @f4 0x1425d7e60
// std::_Callable_base<<lambda_a48f425a71cf820f5ea84b6e8daacfed>,0>::_Get   xrefwrap:321
namespace f4m_1425d7e70 {
void* std_Callable_base_Get_25(void* value)
{
    return value;
}
}   // namespace f4m_1425d7e70

// @f4 0x1425d7e70
// std::_Callable_base<<lambda_a4dff8aef94e3969d67ebf3e1c581996>,0>::_Get   xrefwrap:326
namespace f4m_1425d7e80 {
void* std_Callable_base_Get_26(void* value)
{
    return value;
}
}   // namespace f4m_1425d7e80

// @f4 0x1425d7e80
// std::_Callable_base<<lambda_a4dff8aef94e3969d67ebf3e1c581996>,0>::_Get   xrefwrap:321
namespace f4m_1425d7e90 {
// Returns its argument unchanged.
void* std_Callable_base_Get_27(void* object)
{
    return object;
}
}   // namespace f4m_1425d7e90

// @f4 0x1425d7e90
// std::_Callable_base<<lambda_a9ebd384ee3271b6300721ad3ed6fe19>,0>::_Get   xrefwrap:326
namespace f4m_1425d7ea0 {
void* std_Callable_base_Get_28(void* value)
{
    return value;
}
}   // namespace f4m_1425d7ea0

// @f4 0x1425d7ea0
// std::_Callable_base<<lambda_a9ebd384ee3271b6300721ad3ed6fe19>,0>::_Get   xrefwrap:321
namespace f4m_1425d7eb0 {
void* std_Callable_base_Get_29(void* value)
{
    return value;
}
}   // namespace f4m_1425d7eb0

// @f4 0x1425d7eb0
// std::_Callable_base<<lambda_ac270bf75cbdbacc5d93f5465f5a2a6f>,0>::_Get   xrefwrap:326
namespace f4m_1425d7ec0 {
void* std_Callable_base_Get_30(void* value)
{
    return value;
}
}   // namespace f4m_1425d7ec0

// @f4 0x1425d7ec0
// std::_Callable_base<<lambda_ac270bf75cbdbacc5d93f5465f5a2a6f>,0>::_Get   xrefwrap:321
namespace f4m_1425d7ed0 {
// Returns its argument unchanged.
void* std_Callable_base_Get_31(void* object)
{
    return object;
}
}   // namespace f4m_1425d7ed0

// @f4 0x1425d7ed0
// std::_Callable_base<<lambda_d0a2a575e716eb88f726263bec9b909f>,0>::_Get   xrefwrap:326
namespace f4m_1425d7ee0 {
void* std_Callable_base_Get_32(void* value)
{
    return value;
}
}   // namespace f4m_1425d7ee0

// @f4 0x1425d7ee0
// std::_Callable_base<<lambda_d0a2a575e716eb88f726263bec9b909f>,0>::_Get   xrefwrap:321
namespace f4m_1425d7ef0 {
void* std_Callable_base_Get_33(void* value)
{
    return value;
}
}   // namespace f4m_1425d7ef0

// @f4 0x1425d7ef0
// std::_Callable_base<<lambda_e3889e3fd67be681b38effba84b8c044>,0>::_Get   xrefwrap:326
namespace f4m_1425d7f00 {
// Returns its argument unchanged.
void* std_Callable_base_Get_34(void* object)
{
    return object;
}
}   // namespace f4m_1425d7f00

// @f4 0x1425d7f00
// std::_Callable_base<<lambda_e3889e3fd67be681b38effba84b8c044>,0>::_Get   xrefwrap:321
namespace f4m_1425d7f10 {
void* std_Callable_base_Get_35(void* value)
{
    return value;
}
}   // namespace f4m_1425d7f10

// @f4 0x1425d7f10
// std::_Callable_base<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>::_Get   xrefwrap:326
namespace f4m_1425d7f20 {
void* std_Callable_base_Get_36(void* value)
{
    return value;
}
}   // namespace f4m_1425d7f20

// @f4 0x1425d7f20
// std::_Callable_base<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>::_Get   xrefwrap:321
namespace f4m_1425d7f30 {
void* std_Callable_base_Get_37(void* value)
{
    return value;
}
}   // namespace f4m_1425d7f30

// @f4 0x1425d7f30
// std::_Callable_base<<lambda_fe01bf3e01c516b8dcf06685b35eeaa0>,0>::_Get   xrefwrap:326
namespace f4m_1425d7f40 {
// Returns its argument unchanged.
void* std_Callable_base_Get_38(void* object)
{
    return object;
}
}   // namespace f4m_1425d7f40

// @f4 0x1425d7f40
// std::_Callable_base<<lambda_fe01bf3e01c516b8dcf06685b35eeaa0>,0>::_Get   xrefwrap:321
namespace f4m_1425d7f50 {
void* std_Callable_base_Get_39(void* value)
{
    return value;
}
}   // namespace f4m_1425d7f50

// @f4 0x1425d7f50
// std::_Func_impl<std::_Callable_obj<<lambda_0334f48246e016c65176d35a1707687d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_N   functional:239
namespace f4m_1425d7f60 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7f60

// @f4 0x1425d7f60
// std::_Func_impl<std::_Callable_obj<<lambda_07bd1a2a24b5297104651f958fd07edd>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d7f70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7f70

// @f4 0x1425d7f70
// std::_Func_impl<std::_Callable_obj<<lambda_0bac696f8a7e0d598f906fcbb5de76d4>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d7f80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7f80

// @f4 0x1425d7f80
// std::_Func_impl<std::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d7f90 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7f90

// @f4 0x1425d7f90
// std::_Func_impl<std::_Callable_obj<<lambda_19d063effc045d3b08475b14b55c3c64>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d7fa0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7fa0

// @f4 0x1425d7fa0
// std::_Func_impl<std::_Callable_obj<<lambda_4af6dde34eba7b7ab79d5897fc243ab8>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d7fb0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7fb0

// @f4 0x1425d7fb0
// std::_Func_impl<std::_Callable_obj<<lambda_5168267b0012478f3bc13e73ddfdb0ac>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d7fc0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7fc0

// @f4 0x1425d7fc0
// std::_Func_impl<std::_Callable_obj<<lambda_5e1d78085d6cfb76254daab0334336da>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_1425d7fd0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_8(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7fd0

// @f4 0x1425d7fd0
// std::_Func_impl<std::_Callable_obj<<lambda_686312c712459af8e284b8c88446107a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d7fe0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_9(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7fe0

// @f4 0x1425d7fe0
// std::_Func_impl<std::_Callable_obj<<lambda_72b2a86752ade662ef1830fca3318a49>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d7ff0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7ff0

// @f4 0x1425d7ff0
// std::_Func_impl<std::_Callable_obj<<lambda_7f629fda89b801fdf6de6977c634dbfe>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d8000 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_11(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d8000

// @f4 0x1425d8000
// std::_Func_impl<std::_Callable_obj<<lambda_95f5adb313c553bd8033fb5afcf6ba4d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d8010 {
// std::_Func_impl holding a BSPlatform::BNetResult(uint64_t) completion lambda.
class BNetResultCallbackImpl_95f5adb3 {
public:
    const void* _Get() const;

    const void* const* vtable; // 00
    void* callable;            // 08 (the stored lambda)
};

// src: RTTI std::_Func_impl<...BNetResult...>::_Get (virtual slot 6): address of the stored callable
const void* BNetResultCallbackImpl_95f5adb3::_Get() const
{
    return &callable;
}
}   // namespace f4m_1425d8010

// @f4 0x1425d8010
// std::_Func_impl<std::_Callable_obj<<lambda_a48f425a71cf820f5ea84b6e8daacfed>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d8020 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_12(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d8020

// @f4 0x1425d8020
// std::_Func_impl<std::_Callable_obj<<lambda_a4dff8aef94e3969d67ebf3e1c581996>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d8030 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_13(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d8030

// @f4 0x1425d8030
// std::_Func_impl<std::_Callable_obj<<lambda_a9ebd384ee3271b6300721ad3ed6fe19>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d8040 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_14(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d8040

// @f4 0x1425d8040
// std::_Func_impl<std::_Callable_obj<<lambda_ac270bf75cbdbacc5d93f5465f5a2a6f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemo   functional:239
namespace f4m_1425d8050 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_15(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d8050

// @f4 0x1425d8050
// std::_Func_impl<std::_Callable_obj<<lambda_d0a2a575e716eb88f726263bec9b909f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d8060 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_16(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d8060

// @f4 0x1425d8060
// std::_Func_impl<std::_Callable_obj<<lambda_e3889e3fd67be681b38effba84b8c044>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_1425d8070 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_17(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d8070

// @f4 0x1425d8070
// std::_Func_impl<std::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllo   functional:239
namespace f4m_1425d8080 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_18(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d8080

// @f4 0x1425d8080
// std::_Func_impl<std::_Callable_obj<<lambda_fe01bf3e01c516b8dcf06685b35eeaa0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllo   functional:239
namespace f4m_1425d8090 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_19(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d8090

// @f4 0x1425d8090
// std::_Func_impl<std::_Callable_obj<<lambda_0334f48246e016c65176d35a1707687d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_N   functional:239
namespace f4m_1425d80a0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048938;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048938;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d80a0

// @f4 0x1425d8110
// std::_Func_impl<std::_Callable_obj<<lambda_07bd1a2a24b5297104651f958fd07edd>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d8120 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048af8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_2(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048af8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d8120

// @f4 0x1425d8180
// std::_Func_impl<std::_Callable_obj<<lambda_0bac696f8a7e0d598f906fcbb5de76d4>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d8190 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_1430489f8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_3(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_1430489f8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d8190

// @f4 0x1425d81f0
// std::_Func_impl<std::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d8200 {
// src: PC_PDB_2019 0x1425d8200

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool aligned);   // 0x141b0efd0
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return (MemoryManager*)DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* manager, unsigned int* state);                 // 0x141b0f450
};

namespace std {
__declspec(dllimport, noreturn) void _Xbad_alloc();
}

// std::function storage as VC2012 lays it out: the local space, then the pointer to the implementation.
struct FuncBase_1425d8200 {
    virtual FuncBase_1425d8200* Copy(void* where) = 0;
    virtual void Delete(bool deallocate) = 0;
};

struct FunctionBase_1425d8200 {
    FunctionBase_1425d8200() {}
    ~FunctionBase_1425d8200()
    {
        if (impl != 0) {
            impl->Delete(!Local());
            impl = 0;
        }
    }

    void Set(FuncBase_1425d8200* value)
    {
        impl = value;
    }
    bool Local() const
    {
        return (void*)impl == (void*)&space;
    }
    void Reset(const FunctionBase_1425d8200& right)
    {
        if (right.impl == 0)
            Set(0);
        else if (right.Local())
            Set(right.impl->Copy((void*)&space));
        else
            Set(right.impl->Copy(0));
    }

    void* space[3];
    FuncBase_1425d8200* impl;
};

struct Function_1425d8200 : FunctionBase_1425d8200 {
    Function_1425d8200(const Function_1425d8200& right)
    {
        Reset(right);
    }
};

struct Lambda_1425d8200 {
    Function_1425d8200 next;
    unsigned __int64 value;
};


struct Callable_1425d8200 {
    Lambda_1425d8200 callee;
};

struct Allocator_1425d8200 {
    void* allocate(unsigned __int64 count)
    {
        void* ptr = MemoryManager::GetInstance()->Allocate(count * 0x38, 0, false);
        if (ptr == 0)
            std::_Xbad_alloc();
        return ptr;
    }
};

struct ImplBase_1425d8200 {
    ImplBase_1425d8200() {}
    virtual ~ImplBase_1425d8200();
};

struct FuncImpl_1425d8200 : ImplBase_1425d8200 {
    FuncImpl_1425d8200(Callable_1425d8200&& value, const Allocator_1425d8200& al = Allocator_1425d8200()) : callee(static_cast<Callable_1425d8200&&>(value)), alloc(al) {}

    virtual ~FuncImpl_1425d8200();

    Callable_1425d8200 callee;
    Allocator_1425d8200 alloc;
};

void* std_Func_impl_Move_4(FuncImpl_1425d8200* self, void* where)
{
    if (where == 0)
        where = self->alloc.allocate(1);
    ::new (where) FuncImpl_1425d8200(static_cast<Callable_1425d8200&&>(self->callee));
    return where;
}
}   // namespace f4m_1425d8200

// @f4 0x1425d82b0
// std::_Func_impl<std::_Callable_obj<<lambda_19d063effc045d3b08475b14b55c3c64>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d82c0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048bb8;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_5(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_5(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048bb8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d82c0

// @f4 0x1425d8330
// std::_Func_impl<std::_Callable_obj<<lambda_4af6dde34eba7b7ab79d5897fc243ab8>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d8340 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048c38;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_6(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_6(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048c38;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d8340

// @f4 0x1425d83b0
// std::_Func_impl<std::_Callable_obj<<lambda_5168267b0012478f3bc13e73ddfdb0ac>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d83c0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048b78;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_7(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_7(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048b78;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d83c0

// @f4 0x1425d8430
// std::_Func_impl<std::_Callable_obj<<lambda_5e1d78085d6cfb76254daab0334336da>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_1425d8440 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048d38;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_8(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_8(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048d38;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d8440

// @f4 0x1425d84b0
// std::_Func_impl<std::_Callable_obj<<lambda_686312c712459af8e284b8c88446107a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d84c0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048a38;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_9(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048a38;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d84c0

// @f4 0x1425d8520
// std::_Func_impl<std::_Callable_obj<<lambda_72b2a86752ade662ef1830fca3318a49>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d8530 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048b38;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_10(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_10(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048b38;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d8530

// @f4 0x1425d85a0
// std::_Func_impl<std::_Callable_obj<<lambda_7f629fda89b801fdf6de6977c634dbfe>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d85b0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048ab8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_11(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048ab8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d85b0

// @f4 0x1425d8610
// std::_Func_impl<std::_Callable_obj<<lambda_95f5adb313c553bd8033fb5afcf6ba4d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d8620 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048a78;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_12(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048a78;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d8620

// @f4 0x1425d8680
// std::_Func_impl<std::_Callable_obj<<lambda_a48f425a71cf820f5ea84b6e8daacfed>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d8690 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048978;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_13(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048978;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d8690

// @f4 0x1425d86f0
// std::_Func_impl<std::_Callable_obj<<lambda_a4dff8aef94e3969d67ebf3e1c581996>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d8700 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048d78;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_14(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048d78;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d8700

// @f4 0x1425d8760
// std::_Func_impl<std::_Callable_obj<<lambda_a9ebd384ee3271b6300721ad3ed6fe19>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d8770 {
struct MemoryManager;
struct RequestContext;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_143048db8[];

void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);

struct CompletionCallable {
    const void* dispatch;
    RequestContext* context;
    size_t allocatorState;

    explicit CompletionCallable(const CompletionCallable& source)
        : dispatch(DAT_143048db8), context(source.context)
    {
    }
};

CompletionCallable* std_Func_impl_Move_15(const CompletionCallable* source, void* storage)
{
    if (!storage) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(CompletionCallable), 0, false);
        if (!storage)
            std::_Xbad_alloc();
    }
    return new (storage) CompletionCallable(*source);
}
}   // namespace f4m_1425d8770

// @f4 0x1425d87d0
// std::_Func_impl<std::_Callable_obj<<lambda_ac270bf75cbdbacc5d93f5465f5a2a6f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemo   functional:239
namespace f4m_1425d87e0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048bf8;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_16(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_16(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048bf8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d87e0

// @f4 0x1425d8850
// std::_Func_impl<std::_Callable_obj<<lambda_d0a2a575e716eb88f726263bec9b909f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d8860 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048df8;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_17(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_17(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048df8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d8860

// @f4 0x1425d88d0
// std::_Func_impl<std::_Callable_obj<<lambda_e3889e3fd67be681b38effba84b8c044>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_1425d88e0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_1430489b8;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_18(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_18(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_1430489b8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d88e0

// @f4 0x1425d8950
// std::_Func_impl<std::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllo   functional:239
namespace f4m_1425d8960 {
// std::_Func_impl<_Callable_obj<lambda,0>, allocator<...>, void, BSPlatform::BNetResult, unsigned __int64, const BSTArray<unsigned int>&>::_Copy
// written after the VC11 <functional> _Func_impl::_Copy and _Func_class::_Reset(const _Myt&); the lambda captures a pointer and a std::function

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

inline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}
inline void operator delete(void* p)
{
    MemoryManager::Instance().Deallocate(p, false);
}
inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

// the captured std::function (its _Impl at +0x18)
struct FuncBase
{
    virtual FuncBase* _Copy(void* where) = 0;
};

struct FuncClass
{
    __forceinline FuncClass() {}
    ~FuncClass() { _Tidy(); }
    void _Tidy();
    void _Set(FuncBase* p) { _Impl = p; }
    bool _Local() const { return (void*)_Impl == (void*)&_Space; }
    __forceinline void _Reset_copy(const FuncClass& rhs)
    {
        if (rhs._Impl == 0)
            _Set(0);
        else if (rhs._Local())
            _Set(rhs._Impl->_Copy((void*)&_Space));
        else
            _Set(rhs._Impl->_Copy(0));
    }

    union { void* _Pfn; char _Pad[0x18]; } _Space;
    FuncBase* _Impl;
};

struct InnerFunction : FuncClass
{
    __forceinline InnerFunction(const InnerFunction& rhs) { this->_Reset_copy(rhs); }
};

struct Lambda
{
    void* pCapture;
    InnerFunction kCallback;
};


template <class T>
struct Alloc
{
    Alloc() {}
    template <class U> Alloc(const Alloc<U>&) {}
    T* allocate(size_t n)
    {
        void* p = 0;
        if (n == 0)
            ;
        else if (((size_t)(-1) / sizeof(T) < n) || (p = ::operator new(n * sizeof(T))) == 0)
            std::_Xbad_alloc();
        return (T*)p;
    }
};

struct ImplBase
{
    __forceinline ImplBase() {}
    virtual ~ImplBase();
};

struct FuncImpl : ImplBase
{
    virtual ~FuncImpl();
    __forceinline FuncImpl(const Lambda& val, const Alloc<FuncImpl>& ax = Alloc<FuncImpl>()) : _Callee(val), _Myal(ax) {}
    FuncBase* std_Func_impl_Move_19(void* _Where);

    Lambda _Callee;
    Alloc<FuncImpl> _Myal;
};

FuncBase* FuncImpl::std_Func_impl_Move_19(void* _Where)
{
    if (_Where == 0)
        _Where = _Myal.allocate(1);
    ::new (_Where) FuncImpl(_Callee);
    return (FuncBase*)_Where;
}
}   // namespace f4m_1425d8960

// @f4 0x1425d8a20
// std::_Func_impl<std::_Callable_obj<<lambda_fe01bf3e01c516b8dcf06685b35eeaa0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllo   functional:239
namespace f4m_1425d8a30 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048c78;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_20(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_20(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048c78;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d8a30

// @f4 0x1425d8aa0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425d8ab0 {
class Impl_1425d8ab0
{
public:
    virtual void Unknown00();
    virtual Impl_1425d8ab0* Copy(void* buffer);                 // slot 1 (0x08)
    virtual Impl_1425d8ab0* CopyHeap();
    virtual void Move(void* buffer);
    virtual void Destroy(bool freeMemory);                      // slot 4 (0x20)
};

struct Function_1425d8ab0
{
    char buffer[0x18];
    Impl_1425d8ab0* impl;       // 0x18

    void std_Func_class_Resetm(Function_1425d8ab0* other);
};

void Function_1425d8ab0::std_Func_class_Resetm(Function_1425d8ab0* other)
{
    if (!other->impl)
    {
        impl = 0;
    }
    else if (other->impl == (Impl_1425d8ab0*)other)
    {
        impl = other->impl->Copy(this);
        if (other->impl)
        {
            other->impl->Destroy(other->impl != (Impl_1425d8ab0*)other);
            other->impl = 0;
        }
    }
    else
    {
        impl = other->impl;
        other->impl = 0;
    }
}
}   // namespace f4m_1425d8ab0

// @f4 0x1425d8b20
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425d8b30 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_2(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace f4m_1425d8b30

// @f4 0x1425d8ba0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Resetm   functional:516
namespace f4m_1425d8bb0 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_3(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace f4m_1425d8bb0

// @f4 0x1425d8c20
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Resetm   functional:516
namespace f4m_1425d8c30 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_4(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace f4m_1425d8c30

// @f4 0x1425d8ca0
// std::_Func_impl<std::_Callable_obj<<lambda_0334f48246e016c65176d35a1707687d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_N   functional:239
namespace f4m_1425d8cb0 {
// src: reasoned name

extern unsigned char DAT_1438b2b40[];

void* std_Func_impl_Target_type()
{
    return DAT_1438b2b40;
}
}   // namespace f4m_1425d8cb0

// @f4 0x1425d8cb0
// std::_Func_impl<std::_Callable_obj<<lambda_07bd1a2a24b5297104651f958fd07edd>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d8cc0 {
// src: reasoned name

extern unsigned char DAT_1438b2d00[];

void* std_Func_impl_Target_type_2()
{
    return DAT_1438b2d00;
}
}   // namespace f4m_1425d8cc0

// @f4 0x1425d8cc0
// std::_Func_impl<std::_Callable_obj<<lambda_0bac696f8a7e0d598f906fcbb5de76d4>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d8cd0 {
// src: reasoned name

extern unsigned char DAT_1438b2c00[];

void* std_Func_impl_Target_type_3()
{
    return DAT_1438b2c00;
}
}   // namespace f4m_1425d8cd0

// @f4 0x1425d8cd0
// std::_Func_impl<std::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d8ce0 {
// src: reasoned name

extern unsigned char DAT_1438b2f00[];

void* std_Func_impl_Target_type_4()
{
    return DAT_1438b2f00;
}
}   // namespace f4m_1425d8ce0

// @f4 0x1425d8ce0
// std::_Func_impl<std::_Callable_obj<<lambda_19d063effc045d3b08475b14b55c3c64>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d8cf0 {
// src: reasoned name

extern unsigned char DAT_1438b2dc0[];

void* std_Func_impl_Target_type_5()
{
    return DAT_1438b2dc0;
}
}   // namespace f4m_1425d8cf0

// @f4 0x1425d8cf0
// std::_Func_impl<std::_Callable_obj<<lambda_4af6dde34eba7b7ab79d5897fc243ab8>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d8d00 {
// src: reasoned name

extern unsigned char DAT_1438b2e40[];

void* std_Func_impl_Target_type_6()
{
    return DAT_1438b2e40;
}
}   // namespace f4m_1425d8d00

// @f4 0x1425d8d00
// std::_Func_impl<std::_Callable_obj<<lambda_5168267b0012478f3bc13e73ddfdb0ac>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d8d10 {
// src: reasoned name

extern unsigned char DAT_1438b2d80[];

void* std_Func_impl_Target_type_7()
{
    return DAT_1438b2d80;
}
}   // namespace f4m_1425d8d10

// @f4 0x1425d8d10
// std::_Func_impl<std::_Callable_obj<<lambda_5e1d78085d6cfb76254daab0334336da>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_1425d8d20 {
// src: reasoned name

extern unsigned char DAT_1438b2f40[];

void* std_Func_impl_Target_type_8()
{
    return DAT_1438b2f40;
}
}   // namespace f4m_1425d8d20

// @f4 0x1425d8d20
// std::_Func_impl<std::_Callable_obj<<lambda_686312c712459af8e284b8c88446107a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d8d30 {
// src: reasoned name

extern unsigned char DAT_1438b2c40[];

void* std_Func_impl_Target_type_9()
{
    return DAT_1438b2c40;
}
}   // namespace f4m_1425d8d30

// @f4 0x1425d8d30
// std::_Func_impl<std::_Callable_obj<<lambda_72b2a86752ade662ef1830fca3318a49>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d8d40 {
// src: RTTI â€” type descriptor ??_R0?AV<lambda_72b2a86752ade662ef1830fca3318a49>@@@8
// std::_Func_impl::_Target_type(): hands back the stored callable's type descriptor.
extern "C" const char DAT_1438b2d40;

const char* std_Func_impl_Target_type_10()
{
    return &DAT_1438b2d40;
}
}   // namespace f4m_1425d8d40

// @f4 0x1425d8d40
// std::_Func_impl<std::_Callable_obj<<lambda_7f629fda89b801fdf6de6977c634dbfe>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d8d50 {
// src: reasoned name

extern unsigned char DAT_1438b2cc0[];

void* std_Func_impl_Target_type_11()
{
    return DAT_1438b2cc0;
}
}   // namespace f4m_1425d8d50

// @f4 0x1425d8d50
// std::_Func_impl<std::_Callable_obj<<lambda_95f5adb313c553bd8033fb5afcf6ba4d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d8d60 {
// src: reasoned name

extern unsigned char DAT_1438b2c80[];

void* std_Func_impl_Target_type_12()
{
    return DAT_1438b2c80;
}
}   // namespace f4m_1425d8d60

// @f4 0x1425d8d60
// std::_Func_impl<std::_Callable_obj<<lambda_a48f425a71cf820f5ea84b6e8daacfed>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d8d70 {
// src: reasoned name

extern unsigned char DAT_1438b2b80[];

void* std_Func_impl_Target_type_13()
{
    return DAT_1438b2b80;
}
}   // namespace f4m_1425d8d70

// @f4 0x1425d8d70
// std::_Func_impl<std::_Callable_obj<<lambda_a4dff8aef94e3969d67ebf3e1c581996>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d8d80 {
// src: reasoned name

extern unsigned char DAT_1438b2f80[];

void* std_Func_impl_Target_type_14()
{
    return DAT_1438b2f80;
}
}   // namespace f4m_1425d8d80

// @f4 0x1425d8d80
// std::_Func_impl<std::_Callable_obj<<lambda_a9ebd384ee3271b6300721ad3ed6fe19>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1425d8d90 {
// src: reasoned name

extern unsigned char DAT_1438b2fc0[];

void* std_Func_impl_Target_type_15()
{
    return DAT_1438b2fc0;
}
}   // namespace f4m_1425d8d90

// @f4 0x1425d8d90
// std::_Func_impl<std::_Callable_obj<<lambda_ac270bf75cbdbacc5d93f5465f5a2a6f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemo   functional:239
namespace f4m_1425d8da0 {
// src: reasoned name

extern unsigned char DAT_1438b2e00[];

void* std_Func_impl_Target_type_16()
{
    return DAT_1438b2e00;
}
}   // namespace f4m_1425d8da0

// @f4 0x1425d8da0
// std::_Func_impl<std::_Callable_obj<<lambda_d0a2a575e716eb88f726263bec9b909f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArr   functional:239
namespace f4m_1425d8db0 {
// src: reasoned name

extern unsigned char DAT_1438b3000[];

void* std_Func_impl_Target_type_17()
{
    return DAT_1438b3000;
}
}   // namespace f4m_1425d8db0

// @f4 0x1425d8db0
// std::_Func_impl<std::_Callable_obj<<lambda_e3889e3fd67be681b38effba84b8c044>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_1425d8dc0 {
// src: reasoned name

extern unsigned char DAT_1438b2bc0[];

void* std_Func_impl_Target_type_18()
{
    return DAT_1438b2bc0;
}
}   // namespace f4m_1425d8dc0

// @f4 0x1425d8dc0
// std::_Func_impl<std::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllo   functional:239
namespace f4m_1425d8dd0 {
// src: reasoned name

extern unsigned char DAT_1438b2ec0[];

void* std_Func_impl_Target_type_19()
{
    return DAT_1438b2ec0;
}
}   // namespace f4m_1425d8dd0

// @f4 0x1425d8dd0
// std::_Func_impl<std::_Callable_obj<<lambda_fe01bf3e01c516b8dcf06685b35eeaa0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllo   functional:239
namespace f4m_1425d8de0 {
// src: reasoned name

extern unsigned char DAT_1438b2e80[];

void* std_Func_impl_Target_type_20()
{
    return DAT_1438b2e80;
}
}   // namespace f4m_1425d8de0

// @f4 0x1425d8de0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_0334f48246e016c65176d35a1707687d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation    xmemory0:590
namespace f4m_1425d8df0 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425d8df0

// @f4 0x1425d8e50
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_07bd1a2a24b5297104651f958fd07edd>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:590
namespace f4m_1425d8e60 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_1425d8e60(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_1425d8e60

// @f4 0x1425d8ec0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_0bac696f8a7e0d598f906fcbb5de76d4>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:590
namespace f4m_1425d8ed0 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_1425d8ed0(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_1425d8ed0

// @f4 0x1425d8f30
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:590
namespace f4m_1425d8f40 {
// std_allocator_allocate_2: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425d8f40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425d8f40(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1425d8f40 {
    Item_1425d8f40* std_allocator_allocate_2(size_t a_count);
};

Item_1425d8f40* Allocator_1425d8f40::std_allocator_allocate_2(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425d8f40) < a_count ||
               (block = HeapAllocate_1425d8f40(a_count * sizeof(Item_1425d8f40))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425d8f40*>(block);
}
}   // namespace f4m_1425d8f40

// @f4 0x1425d8fa0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_19d063effc045d3b08475b14b55c3c64>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:590
namespace f4m_1425d8fb0 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_3(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425d8fb0

// @f4 0x1425d9010
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_4af6dde34eba7b7ab79d5897fc243ab8>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:590
namespace f4m_1425d9020 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_4(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425d9020

// @f4 0x1425d9080
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_5168267b0012478f3bc13e73ddfdb0ac>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:590
namespace f4m_1425d9090 {
namespace std {
__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Allocates storage for the given number of 32-byte elements; throws std::bad_alloc when too large or out of memory.
void* std_allocator_allocate_5(void* unused, size_t count)
{
    void* result = 0;
    if (count) {
        if (count <= 0x7ffffffffffffff) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            result = MemoryManager_Allocate(&DAT_1438cc980, count * 32, 0, 0);
        }
        if (!result) {
            std::_Xbad_alloc();
        }
    }
    return result;
}
}   // namespace f4m_1425d9090

// @f4 0x1425d90f0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_5e1d78085d6cfb76254daab0334336da>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,   xmemory0:590
namespace f4m_1425d9100 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_6(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425d9100

// @f4 0x1425d9160
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_686312c712459af8e284b8c88446107a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:590
namespace f4m_1425d9170 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_1425d9170(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_1425d9170

// @f4 0x1425d91d0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_72b2a86752ade662ef1830fca3318a49>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:590
namespace f4m_1425d91e0 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_7(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425d91e0

// @f4 0x1425d9240
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_7f629fda89b801fdf6de6977c634dbfe>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:590
namespace f4m_1425d9250 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_1425d9250(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_1425d9250

// @f4 0x1425d92b0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_95f5adb313c553bd8033fb5afcf6ba4d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:590
namespace f4m_1425d92c0 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_1425d92c0(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_1425d92c0

// @f4 0x1425d9320
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_a48f425a71cf820f5ea84b6e8daacfed>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:590
namespace f4m_1425d9330 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_1425d9330(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_1425d9330

// @f4 0x1425d9390
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_a4dff8aef94e3969d67ebf3e1c581996>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:590
namespace f4m_1425d93a0 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_1425d93a0(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_1425d93a0

// @f4 0x1425d9400
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_a9ebd384ee3271b6300721ad3ed6fe19>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:590
namespace f4m_1425d9410 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_1425d9410(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_1425d9410

// @f4 0x1425d9470
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_ac270bf75cbdbacc5d93f5465f5a2a6f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char   xmemory0:590
namespace f4m_1425d9480 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_8(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425d9480

// @f4 0x1425d94e0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_d0a2a575e716eb88f726263bec9b909f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:590
namespace f4m_1425d94f0 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_9(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425d94f0

// @f4 0x1425d9550
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_e3889e3fd67be681b38effba84b8c044>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil   xmemory0:590
namespace f4m_1425d9560 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_10(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425d9560

// @f4 0x1425d95c0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,B   xmemory0:590
namespace f4m_1425d95d0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Returns the memory manager, setting it up first if needed.
inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

// A 0x38-byte element kept in a standard container.
struct Element
{
    uint8_t data[0x38];
};

// Standard-library allocator backed by the game heap.
struct GameHeapAllocator
{
    Element* std_allocator_allocate_11(size_t count);
};

// allocate: room for count elements; throws bad_alloc on overflow or when the heap is exhausted.
Element* GameHeapAllocator::std_allocator_allocate_11(size_t count)
{
    void* memory = 0;
    if (count != 0 && ((size_t)-1 / sizeof(Element) < count ||
                       (memory = MemoryManager_Allocate(GetMemoryManager(), count * sizeof(Element), 0, false)) == 0))
        std::_Xbad_alloc();
    return static_cast<Element*>(memory);
}
}   // namespace f4m_1425d95d0

// @f4 0x1425d9630
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_fe01bf3e01c516b8dcf06685b35eeaa0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,B   xmemory0:590
namespace f4m_1425d9640 {
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void* MemoryManager_Allocate(void* allocator, size_t size, unsigned int alignment, bool aligned);

// src: REASONED allocates storage for fixed-size elements and throws on failure.
void* AllocateElements32(void*, size_t count) {
    const size_t elementSize = 32;
    void* storage = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            storage = MemoryManager_Allocate(DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!storage) {
            std::_Xbad_alloc();
        }
    }
    return storage;
}
}   // namespace f4m_1425d9640

// @f4 0x1425d9700
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_0334f48246e016c65176d35a1707687d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation    xmemory0:585
namespace f4m_1425d9710 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d9710

// @f4 0x1425d9740
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_07bd1a2a24b5297104651f958fd07edd>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:585
namespace f4m_1425d9750 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d9750

// @f4 0x1425d9780
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_0bac696f8a7e0d598f906fcbb5de76d4>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:585
namespace f4m_1425d9790 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d9790

// @f4 0x1425d97c0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_0fb5607cc13ade26aa5aae69ef117f05>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:585
namespace f4m_1425d97d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d97d0

// @f4 0x1425d9800
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_19d063effc045d3b08475b14b55c3c64>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:585
namespace f4m_1425d9810 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d9810

// @f4 0x1425d9840
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_4af6dde34eba7b7ab79d5897fc243ab8>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:585
namespace f4m_1425d9850 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_6(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d9850

// @f4 0x1425d9880
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_5168267b0012478f3bc13e73ddfdb0ac>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:585
namespace f4m_1425d9890 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_7(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d9890

// @f4 0x1425d98c0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_5e1d78085d6cfb76254daab0334336da>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,   xmemory0:585
namespace f4m_1425d98d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_8(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d98d0

// @f4 0x1425d9900
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_686312c712459af8e284b8c88446107a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:585
namespace f4m_1425d9910 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_9(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d9910

// @f4 0x1425d9940
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_72b2a86752ade662ef1830fca3318a49>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:585
namespace f4m_1425d9950 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_10(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d9950

// @f4 0x1425d9980
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_7f629fda89b801fdf6de6977c634dbfe>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:585
namespace f4m_1425d9990 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_11(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d9990

// @f4 0x1425d99c0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_95f5adb313c553bd8033fb5afcf6ba4d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:585
namespace f4m_1425d99d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_12(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d99d0

// @f4 0x1425d9a00
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_a48f425a71cf820f5ea84b6e8daacfed>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:585
namespace f4m_1425d9a10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_13(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d9a10

// @f4 0x1425d9a40
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_a4dff8aef94e3969d67ebf3e1c581996>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:585
namespace f4m_1425d9a50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_14(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d9a50

// @f4 0x1425d9a80
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_a9ebd384ee3271b6300721ad3ed6fe19>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:585
namespace f4m_1425d9a90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_15(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d9a90

// @f4 0x1425d9ac0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_ac270bf75cbdbacc5d93f5465f5a2a6f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char   xmemory0:585
namespace f4m_1425d9ad0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_16(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d9ad0

// @f4 0x1425d9b00
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_d0a2a575e716eb88f726263bec9b909f>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:585
namespace f4m_1425d9b10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_17(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d9b10

// @f4 0x1425d9b40
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_e3889e3fd67be681b38effba84b8c044>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil   xmemory0:585
namespace f4m_1425d9b50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_18(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d9b50

// @f4 0x1425d9b80
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_f0b55f18912cae1fd1caa24112611e2d>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,B   xmemory0:585
namespace f4m_1425d9b90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_19(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d9b90

// @f4 0x1425d9bc0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_fe01bf3e01c516b8dcf06685b35eeaa0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,B   xmemory0:585
namespace f4m_1425d9bd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_20(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425d9bd0

// @f4 0x1425d9e80
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager> >::reset   uniqueptr.h:196
namespace f4m_1425d9e90 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_10(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425d9e90

// @f4 0x1429843c0
// ``dynamic initializer for 'uiEditorNumSearchResults'''::`1'::dtor$0
namespace f4m_142b45a30 {
void uiEditorNumSearchResults_f();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b45a30()
{
    return atexit_f(uiEditorNumSearchResults_f);
}
}   // namespace f4m_142b45a30

// @f4 0x1429843cc
// ``dynamic initializer for 'uiEditorNumSearchResults'''::`1'::dtor$1
namespace f4m_142b45a40 {
extern void* std_num_put_id;

void init_uiEditorNumSearchResults_1_dtor_1()
{
    std_num_put_id = 0;
}
}   // namespace f4m_142b45a40

// @f4 0x1429843e0
// ``dynamic atexit destructor for 'uiEditorNumSearchResults'''::`1'::dtor$0
namespace f4m_142b45a20 {
void uiEditorNumSearchResults_2();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b45a20()
{
    return atexit_f(uiEditorNumSearchResults_2);
}
}   // namespace f4m_142b45a20

// @f4 0x1429843e0
// ``dynamic atexit destructor for 'uiEditorNumSearchResults'''::`1'::dtor$0
namespace f4m_142b45a50 {
extern void* std_num_put_id_2;

void destroy_uiEditorNumSearchResults_1_dtor_0()
{
    std_num_put_id_2 = 0;
}
}   // namespace f4m_142b45a50

// @f4 0x142c04b90
// `dynamic atexit destructor for 'uiEditorNumSearchResults''
namespace f4m_142c04ba0 {
// `dynamic atexit destructor for 'uiEditorNumSearchResults'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04ba0
// The object (key "uiEditorNumSearchResults:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> uiEditorNumSearchResults_3;

void destroy_uiEditorNumSearchResults()
{
    uiEditorNumSearchResults_3.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c04ba0
