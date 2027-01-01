#include "f4_common.h"
#include <new>
#include <vector>
#include <memory>
#include <utility>
#include <stdint.h>
#include <algorithm>
#include <xmmintrin.h>

// @f4 0x142610db0
// ??$Create@VBalanceRequest@Wallet@VCCS@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBalanceRequest@Wallet@VCCS@bnet@@@2@PEAVBalanceRequest@Wallet@VCCS@2@@Z
namespace f4m_142610dc0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter);
}
}   // namespace f4m_142610dc0

// @f4 0x142610de0
// ??$Create@VPurchaseRequest@Wallet@VCCS@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VPurchaseRequest@Wallet@VCCS@bnet@@@2@PEAVPurchaseRequest@Wallet@VCCS@2@@Z
namespace f4m_142610df0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_2(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_2(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_2);
}
}   // namespace f4m_142610df0

// @f4 0x142610e30
// ??$Delete@VBalanceRequest@Wallet@VCCS@bnet@@@Memory@_impl@bnet@@SAXPEAVBalanceRequest@Wallet@VCCS@2@@Z
namespace f4m_142610e40 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142610e40

// @f4 0x142610e60
// ??$Delete@VPurchaseRequest@Wallet@VCCS@bnet@@@Memory@_impl@bnet@@SAXPEAVPurchaseRequest@Wallet@VCCS@2@@Z
namespace f4m_142610e70 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_2(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142610e70

// @f4 0x142610e90
// ??$Deleter@VBalanceRequest@Wallet@VCCS@bnet@@@Memory@_impl@bnet@@SAXPEAVBalanceRequest@Wallet@VCCS@2@@Z
namespace f4m_142610ea0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142610ea0

// @f4 0x142610ec0
// ??$Deleter@VPurchaseRequest@Wallet@VCCS@bnet@@@Memory@_impl@bnet@@SAXPEAVPurchaseRequest@Wallet@VCCS@2@@Z
namespace f4m_142610ed0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_2(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142610ed0

// @f4 0x142610ef0
// ??$New@VBalanceRequest@Wallet@VCCS@bnet@@AEBVUser@4@VGlobalInfo@4@W4Platform@4@AEAPEBDAEBV?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@4@@Memory@_impl@bnet@@SAPEAVBal
namespace f4m_142610f00 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_142684ef0 { public: _FUN_142684ef0(void*,void*,unsigned int,void*,void*); };
_FUN_142684ef0* impl_Memory_New(void* first,void* second,const unsigned int& third,void* const& fourth,void* fifth) {
 return new(impl_Memory_s_allocator(0x22668)) _FUN_142684ef0(first,second,third,fourth,fifth);
}
}   // namespace f4m_142610f00

// @f4 0x142610f80
// ??$New@VBalanceRequest@Wallet@VCCS@bnet@@AEBVUser@4@VGlobalInfo@4@W4Platform@4@AEAW4Id@Currency@34@AEBV?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@4@@Memory@_impl@bn
namespace f4m_142610f90 {
extern void* (*impl_Memory_s_allocator)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _FUN_142684ff0 { public: _FUN_142684ff0(void*,void*,int,int,void*); };
_FUN_142684ff0* impl_Memory_New_2(void* first,void* second,const int& third,const int& fourth,void* fifth) {
 return new(impl_Memory_s_allocator(0x22668)) _FUN_142684ff0(first,second,third,fourth,fifth);
}
}   // namespace f4m_142610f90

// @f4 0x142611010
// ??$New@VPurchaseRequest@Wallet@VCCS@bnet@@AEBVUser@4@VGlobalInfo@4@AEAW4Id@Price@34@AEAPEBDAEBV?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@4@@Memory@_impl@bne
namespace f4m_142611020 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_142685fd0 { public: _FUN_142685fd0(void*,void*,unsigned int,void*,void*); };
_FUN_142685fd0* impl_Memory_New_3(void* first,void* second,const unsigned int& third,void* const& fourth,void* fifth) {
 return new(impl_Memory_s_allocator(0x22668)) _FUN_142685fd0(first,second,third,fourth,fifth);
}
}   // namespace f4m_142611020

// @f4 0x1426110a0
// ??$New@VPurchaseRequest@Wallet@VCCS@bnet@@AEBVUser@4@VGlobalInfo@4@AEAW4Id@Price@34@AEBV?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@4@@Memory@_impl@bnet@@SAPE
namespace f4m_1426110b0 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

// The constructor has no decorated name in the symbol map; putting the
// placeholder address in a namespace makes its mangled name bind to it.
namespace Wallet_PurchaseRequest_ctor {
struct Obj {
    Obj(void* a1, void* a2, int value, void* a4);
};
}

// impl_Memory_New_4: 116 bytes. Allocate a 0x22668-byte request and construct it.
// src: reasoned -- twin of 0x1425e1dd0 (identical allocation/EH frame); here
// the third parameter points to an int read into the constructor's 4th arg.
void* impl_Memory_New_4(void* a1, void* a2, int const* a3, void* a4)
{
    return ::new (impl_Memory_s_allocator(0x22668)) Wallet_PurchaseRequest_ctor::Obj(a1, a2, *a3, a4);
}
}   // namespace f4m_1426110b0

// @f4 0x142611120
// ??$New@VUgcMtxPurchaseFlow@bnet@@AEBVUser@2@VGlobalInfo@2@AEAW4Id@Price@VCCS@2@AEAV?$ArrayView@PEBD@2@VOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttp
namespace f4m_142611130 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);
namespace bnet_UgcMtxPurchaseFlow_ctor {
struct Stack16 { __m128 m; };
struct Obj { Obj(void* a1, void* a2, unsigned int a3, bnet_UgcMtxPurchaseFlow_ctor::Stack16* s, void* a5, void* a6); };
}
// impl_Memory_New_5: allocate a 0x2e0-byte object, copy a 16-byte stack record, construct in place. src: reasoned
void* impl_Memory_New_5(void* a1, void* a2, unsigned int* a3, void const* a4, void* a5, void* a6)
{
    bnet_UgcMtxPurchaseFlow_ctor::Stack16 s;
    return new (impl_Memory_s_allocator(0x2e0)) bnet_UgcMtxPurchaseFlow_ctor::Obj(
        a1, a2, *a3, (s.m = _mm_loadu_ps((const float*)a4), &s), a5, a6);
}
}   // namespace f4m_142611130

// @f4 0x142611220
// ??1?$UniquePtr@VBalanceRequest@Wallet@VCCS@bnet@@@bnet@@QEAA@XZ
namespace f4m_142611230 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142611230

// @f4 0x142611260
// ??1?$UniquePtr@VPurchaseRequest@Wallet@VCCS@bnet@@@bnet@@QEAA@XZ
namespace f4m_142611270 {
struct OwnedResource
{
    void* resource;
    void (*release)(void* resource);

    void bnet_UniquePtr_dtor_2();
};

void OwnedResource::bnet_UniquePtr_dtor_2()
{
    if (release)
    {
        release(resource);
    }
    resource = 0;
}
}   // namespace f4m_142611270

// @f4 0x1426112a0
// ?GetBalance@Wallet@VCCS@bnet@@YA?AVAsyncOperationProxy@3@AEBVUser@3@PEBDAEBV?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_1426112b0 {
namespace bnet {
class AsyncOperationProxy {
public:

    ~AsyncOperationProxy();
};
}

// What the factory hands back, before it becomes a plain request.
struct NewRequest
{
    void* object;
    void (*destroy)(void*);

    ~NewRequest()
    {
        if (destroy)
            destroy(object);
        object = nullptr;
    }
};

namespace bnet
{
    namespace VCCS
    {
        namespace Wallet
        {
            // src: RTTI
            class BalanceRequest
            {
            public:
                BalanceRequest(const void*, const void*, const void*, const void*, const void*);
            };
        }
    }

    // src: reasoned name for the type-erased request and its deleter
    class Request
    {
    public:
        Request(NewRequest&& other)
            : object(other.object), destroy(other.destroy)
        {
            other.object = nullptr;
            other.destroy = nullptr;
        }

        ~Request()
        {
            if (destroy)
                destroy(object);
            object = nullptr;
        }

    private:
        void* object;
        void (*destroy)(void*);
    };

    // src: reasoned names for the dispatch interface and its result
    

    class RequestDispatcher
    {
    public:
        bnet::AsyncOperationProxy bnet_Network_Push(Request&& request);
    };
}

// src: reasoned name for the constructor argument with no initialization
struct RequestContext
{
};

extern "C" void* (*impl_Memory_s_allocator)(size_t);
extern "C" bnet::RequestDispatcher* bnet_g_bnet;

extern "C" unsigned int bnet_GetCurrentPlatform();
NewRequest impl_UniquePtrFactory_Create(bnet::VCCS::Wallet::BalanceRequest* request);

// src: reasoned interpretation as the wallet balance request dispatcher
bnet::AsyncOperationProxy VCCS_Wallet_GetBalance(const void* account, const void* successCallback, const void* errorCallback)
{
    RequestContext context;
    const void* requestId = reinterpret_cast<const void*>(static_cast<uintptr_t>(bnet_GetCurrentPlatform()));
    return bnet_g_bnet->bnet_Network_Push(bnet::Request(std::move(impl_UniquePtrFactory_Create(new (impl_Memory_s_allocator(0x22668)) bnet::VCCS::Wallet::BalanceRequest(
        account, &context, requestId, successCallback,
        errorCallback)))));
}
}   // namespace f4m_1426112b0

// @f4 0x1426113b0
// ?GetBalance@Wallet@VCCS@bnet@@YA?AVAsyncOperationProxy@3@AEBVUser@3@W4Id@Currency@23@AEBV?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_1426113c0 {
namespace bnet {
class AsyncOperationProxy {
public:
    void* pSource;
    ~AsyncOperationProxy();
};
}

class Base_1426115c0
{
public:
    virtual ~Base_1426115c0();
};

struct Source;

// the value every factory of this unit returns; constructed by the manager


// allocation hooks of the library (malloc/free function pointers)
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

struct CbBase_142625850;

namespace bnet { namespace VCCS { namespace Wallet {
// the 0x22668-byte request object
class BalanceRequest : public Base_1426115c0
{
public:
    BalanceRequest(const void* a1, const void* a2, const void* a3, int a4, const CbBase_142625850& arCallback);
    ~BalanceRequest();

    char pad008[0x22668 - 8];
};
}}}

// owning pointer with a function deleter {object, deleter} (impl_Memory_Deleter_2 = virtual dtor + DAT_1465a34c0 free);
// moved from, the source is cleared. The ctor stand-in in the map types the out flag as __int64, hence the cast.
template <class T>
struct OwnerPtr
{
    template <class U>
    OwnerPtr(OwnerPtr<U>&& arOther) : pObject(arOther.pObject), pfnDelete((void (*)(T*))arOther.pfnDelete) { arOther.pObject = 0; arOther.pfnDelete = 0; }
    OwnerPtr(OwnerPtr&& arOther) : pObject(arOther.pObject), pfnDelete(arOther.pfnDelete) { arOther.pObject = 0; arOther.pfnDelete = 0; }
    ~OwnerPtr() { if (pfnDelete) pfnDelete(pObject); pObject = 0; }

    T* pObject;
    void (*pfnDelete)(T*);
};

// impl_UniquePtrFactory_Create: wraps a new request with its deleter
OwnerPtr<bnet::VCCS::Wallet::BalanceRequest> impl_UniquePtrFactory_Create(bnet::VCCS::Wallet::BalanceRequest* apObject);

unsigned int bnet_GetCurrentPlatform();

class Manager_1425f5910
{
public:
    bnet::AsyncOperationProxy bnet_Network_Push(OwnerPtr<Base_1426115c0>&& arObject);
};
extern Manager_1425f5910* bnet_g_bnet;

// src: unknown (no PDB entry) 0x1426113c0
bnet::AsyncOperationProxy VCCS_Wallet_GetBalance_2(const void* a1, int a2, const CbBase_142625850& arCallback)
{
    bool bResult;
    const void* pValue = (const void*)bnet_GetCurrentPlatform();
    return bnet_g_bnet->bnet_Network_Push(OwnerPtr<Base_1426115c0>(impl_UniquePtrFactory_Create(new (impl_Memory_s_allocator(sizeof(bnet::VCCS::Wallet::BalanceRequest))) bnet::VCCS::Wallet::BalanceRequest(a1, &bResult, pValue, a2, arCallback))));
}
}   // namespace f4m_1426113c0

// @f4 0x1426114c0
// ?Purchase@Wallet@VCCS@bnet@@YA?AVAsyncOperationProxy@3@AEBVUser@3@W4Id@Price@23@AEBV?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_1426114d0 {
void operator delete(void*, void*) throw();


// src: reasoned from the stored resource and its cleanup function.
// What the factory hands back, before it becomes a plain request.
struct NewRequest
{
    void* object;
    void (*destroy)(void*);

    ~NewRequest()
    {
        if (destroy)
            destroy(object);
        object = nullptr;
    }
};

struct RequestOwner {
    void* request;
    void (*destroy)(void*);

    RequestOwner(NewRequest&& other) : request(other.object), destroy(other.destroy)
    {
        other.object = nullptr;
        other.destroy = nullptr;
    }

    ~RequestOwner()
    {
        if (destroy)
            destroy(request);
        request = nullptr;
    }
};

// src: reasoned from the result constructed by the request dispatcher.

// src: reasoned from the global request dispatcher.

namespace bnet {
class AsyncOperationProxy {
public:
    ~AsyncOperationProxy();
};
}

struct RequestDispatcher {
    bnet::AsyncOperationProxy bnet_Network_Push(RequestOwner&& request);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t);
extern RequestDispatcher* bnet_g_bnet;
}

NewRequest impl_UniquePtrFactory_Create_2(void* request);

struct C_142685f00 {
    C_142685f00(int64_t source, int64_t status, int flags, int64_t payload);

    static void* operator new(size_t, void* allocation) throw()
    {
        return allocation;
    }

};

// src: reasoned from the allocation and handoff of an owned request.
bnet::AsyncOperationProxy VCCS_Wallet_Purchase(void* source, int flags, void* payload)
{
    unsigned char status;
    return bnet_g_bnet->bnet_Network_Push(RequestOwner(std::move(impl_UniquePtrFactory_Create_2(
        new (impl_Memory_s_allocator(0x22668))
            C_142685f00(reinterpret_cast<int64_t>(source), reinterpret_cast<int64_t>(&status),
                flags, reinterpret_cast<int64_t>(payload))))));
}
}   // namespace f4m_1426114d0

// @f4 0x1426115b0
// ?Purchase@Wallet@VCCS@bnet@@YA?AVAsyncOperationProxy@3@AEBVUser@3@W4Id@Price@23@PEBDAEBV?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_1426115c0 {
class Base_1426115c0;

// owning pointer with a function deleter {object, deleter}; moved from, the source is cleared.
template <class T>
struct OwnerPtr
{
    template <class U>
    OwnerPtr(OwnerPtr<U>&& arOther) : pObject(arOther.pObject), pfnDelete((void (*)(T*))arOther.pfnDelete) { arOther.pObject = 0; arOther.pfnDelete = 0; }
    OwnerPtr(OwnerPtr&& arOther) : pObject(arOther.pObject), pfnDelete(arOther.pfnDelete) { arOther.pObject = 0; arOther.pfnDelete = 0; }
    ~OwnerPtr() { if (pfnDelete) pfnDelete(pObject); pObject = 0; }

    T* pObject;
    void (*pfnDelete)(T*);
};

namespace bnet
{
class User
{
};
class HttpResponseInfo
{
};
class GlobalInfo
{
};

template <class T>
class UniquePtr
{
};

template <class Result, class Info>
class Callback
{
};

// src: PDB 1.10.155 the operation handle the request queue hands back
class AsyncOperationProxy
{
public:
    ~AsyncOperationProxy();

    void* pSource;
};

class Manager_1425f5910
{
public:
    AsyncOperationProxy bnet_Network_Push(OwnerPtr<Base_1426115c0>&& arRequest);
};

extern Manager_1425f5910* bnet_g_bnet;

namespace VCCS
{
struct Price
{
    typedef unsigned int Id;
};

class Wallet
{
public:
    class PurchaseResult
    {
    };

    static AsyncOperationProxy Purchase(User& arUser, Price::Id id, char* pch,
        Callback<UniquePtr<PurchaseResult>, HttpResponseInfo>& arCallback);
};
} // namespace VCCS
} // namespace bnet

extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

// the 0x22668-byte request the factory builds (stand-in name bound in the symbol map)
class Base_1426115c0
{
public:
    virtual ~Base_1426115c0();
};

class C_142685fd0 : public Base_1426115c0
{
public:
    C_142685fd0(__int64 a1, __int64 a2, int a3, __int64 a4, __int64 a5);
    ~C_142685fd0();

    char pad008[0x22668 - 8];
};

// impl_UniquePtrFactory_Create_2: wraps a new object with its deleter (impl_Memory_Deleter_2)
OwnerPtr<C_142685fd0> impl_UniquePtrFactory_Create_2(C_142685fd0* apObject);

// src: PDB 1.10.155
bnet::AsyncOperationProxy bnet::VCCS::Wallet::Purchase(bnet::User& arUser, bnet::VCCS::Price::Id id, char* pch,
    bnet::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult>, bnet::HttpResponseInfo>& arCallback)
{
    bnet::GlobalInfo kInfo;
    return bnet::bnet_g_bnet->bnet_Network_Push(OwnerPtr<Base_1426115c0>(impl_UniquePtrFactory_Create_2(
        new (impl_Memory_s_allocator(sizeof(C_142685fd0))) C_142685fd0((__int64)&arUser, (__int64)&kInfo, id, (__int64)pch, (__int64)&arCallback))));
}
}   // namespace f4m_1426115c0

// @f4 0x1426116b0
// ?UgcPurchase@Wallet@VCCS@bnet@@YA?AVAsyncOperationProxy@3@AEBVUser@3@W4Id@Price@23@V?$ArrayView@PEBD@3@AEBV?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_1426116c0 {
// The function keeps its placeholder name: no string or symbol names it.
// Creates a Bethesda.net object (0x2e0 bytes) owned by the global manager, hands a smart pointer to the
// manager's registry and returns a handle to the new object.

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Interface;

    namespace impl_UniquePtrFactory_Create_3
    {
        // Owning pointer handed to the registry by value.
        struct ObjectPtr
        {
            ObjectPtr(Interface* apObject);
            ObjectPtr(const ObjectPtr& arOther);
            ~ObjectPtr();
            void* pObject;
            void* pControl;
        };
    }
    using impl_UniquePtrFactory_Create_3::ObjectPtr;

    struct ManagerBase
    {
        virtual ~ManagerBase();
    };

    struct Registry
    {
        virtual void Register(ObjectPtr apObject);
    };

    struct ContextBase
    {
        virtual ~ContextBase();
    };

    struct ManagerContext : ContextBase
    {
        Registry kRegistry;
    };

    struct HeapSource
    {
        void* pImpl;
    };

    struct Manager : ManagerBase, ManagerContext
    {
        char pad18[0x3b0 - 0x18];
        HeapSource kHeapSource;
    };

    struct Handle
    {
        void* pTarget;
    };

    struct Interface : Handle
    {
    };

    namespace bnet_AsyncOperationProxy_ctor
    {
        struct Result
        {
            Result(Handle* apHandle);
            Result(const Result& arOther);
            ~Result();
            void* pData;
            void* pControl;
        };
    }
    using bnet_AsyncOperationProxy_ctor::Result;

    struct Params
    {
        void* pFirst;
        void* pSecond;
    };

    namespace bnet_UgcMtxPurchaseFlow_ctor
    {
        struct Object : Interface
        {
            Object(const void* apArg1, const Tag& arTag, int aiValue, Params akParams, HeapSource* const& arHeapSource,
                   const void* apArg2);
            char data[0x120 - 8];
            Handle kHandle;
            char tail[0x2e0 - 0x128];
        };
    }
    using bnet_UgcMtxPurchaseFlow_ctor::Object;
}

extern bnet::Manager* bnet_g_bnet;

bnet::Result VCCS_Wallet_UgcPurchase(const void* apArg1, int aiValue, bnet::Params akParams, const void* apArg2)
{
    bnet::Tag kTag;
    bnet::HeapSource* pHeapSource = &bnet_g_bnet->kHeapSource;
    bnet::Object* pObject = new (impl_Memory_s_allocator(sizeof(bnet::Object))) bnet::Object(apArg1, kTag, aiValue, akParams, pHeapSource, apArg2);
    bnet::Registry& kRegistry = bnet_g_bnet->kRegistry;
    kRegistry.Register(pObject);
    return bnet::Result(pObject ? &pObject->kHandle : 0);
}
}   // namespace f4m_1426116c0

// @f4 0x1426117b0
// ?reset@?$UniquePtr@VBalanceRequest@Wallet@VCCS@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426117c0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426117c0

// @f4 0x1426117f0
// ?reset@?$UniquePtr@VPurchaseRequest@Wallet@VCCS@bnet@@@bnet@@QEAAXXZ
namespace f4m_142611800 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_2(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142611800
