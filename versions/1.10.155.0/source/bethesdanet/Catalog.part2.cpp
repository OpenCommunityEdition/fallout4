#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <algorithm>
#include <cstring>
#include <memory>

// @f4 0x142612c40
// ??$Create@VGetItemRequest@Catalog@VCCS@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VGetItemRequest@Catalog@VCCS@bnet@@@2@PEAVGetItemRequest@Catalog@VCCS@2@@Z
namespace f4m_142612c50 {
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
}   // namespace f4m_142612c50

// @f4 0x142612c70
// ??$Create@VListItemsRequest@Catalog@VCCS@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VListItemsRequest@Catalog@VCCS@bnet@@@2@PEAVListItemsRequest@Catalog@VCCS@2@@Z
namespace f4m_142612c80 {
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
}   // namespace f4m_142612c80

// @f4 0x142612cc0
// ??$Delete@VGetItemRequest@Catalog@VCCS@bnet@@@Memory@_impl@bnet@@SAXPEAVGetItemRequest@Catalog@VCCS@2@@Z
namespace f4m_142612cd0 {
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
}   // namespace f4m_142612cd0

// @f4 0x142612cf0
// ??$Delete@VListItemsRequest@Catalog@VCCS@bnet@@@Memory@_impl@bnet@@SAXPEAVListItemsRequest@Catalog@VCCS@2@@Z
namespace f4m_142612d00 {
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
}   // namespace f4m_142612d00

// @f4 0x142612d20
// ??$Deleter@VGetItemRequest@Catalog@VCCS@bnet@@@Memory@_impl@bnet@@SAXPEAVGetItemRequest@Catalog@VCCS@2@@Z
namespace f4m_142612d30 {
// Polymorphic object allocated through a replaceable free hook.
class HookedObject
{
public:
    virtual ~HookedObject();
};

extern void (*DAT_1465a34c0)(void* memory);

// Destroys the object and hands its memory to the free hook.
void impl_Memory_Deleter(HookedObject* object)
{
    if (object)
    {
        object->~HookedObject();
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142612d30

// @f4 0x142612d50
// ??$Deleter@VListItemsRequest@Catalog@VCCS@bnet@@@Memory@_impl@bnet@@SAXPEAVListItemsRequest@Catalog@VCCS@2@@Z
namespace f4m_142612d60 {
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
}   // namespace f4m_142612d60

// @f4 0x142612d80
// ??$New@VGetItemRequest@Catalog@VCCS@bnet@@VGlobalInfo@4@AEAPEBDAEAPEBDAEAUIncludeFulfillmentsT@234@AEBV?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@4@@Memory@_impl@bnet
namespace f4m_142612d90 {
extern void* (*impl_Memory_s_allocator)(size_t);
// Opaque request type; its constructor is known by address and the caller supplies the full allocation extent.
class _FUN_14268b730 { public: _FUN_14268b730(void*,void*,void*,bool,void*); };
_FUN_14268b730* impl_Memory_New(void* first,void* const& second,void* const& third,const bool& fourth,void* fifth) {
 return new(impl_Memory_s_allocator(0x22668)) _FUN_14268b730(first,second,third,fourth,fifth);
}
}   // namespace f4m_142612d90

// @f4 0x142612e10
// ??$New@VGetItemRequest@Catalog@VCCS@bnet@@VGlobalInfo@4@AEAPEBDAEAPEBDAEBV?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@4@@Memory@_impl@bnet@@SAPEAVGetItemRequest@Catalo
namespace f4m_142612e20 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_14268b640 { public: _FUN_14268b640(void*,void*,void*,void*); };
_FUN_14268b640* impl_Memory_New_2(void* first,void* const& second,void* const& third,void* fourth) {
 return new(impl_Memory_s_allocator(0x22668)) _FUN_14268b640(first,second,third,fourth);
}
}   // namespace f4m_142612e20

// @f4 0x142612e90
// ??$New@VGetItemRequest@Catalog@VCCS@bnet@@VGlobalInfo@4@AEAPEBDAEAW4CatalogId@234@AEAUIncludeFulfillmentsT@234@AEBV?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@4@@Memor
namespace f4m_142612ea0 {
// src: reasoned. Bethesda.net factory: allocates a VCCS catalog GetItem request job (0x22668 bytes) through the
// library's allocation hook and constructs it from the session, the item id, the count, the flag and the listener.
// The request's constructor is unnamed in the symbol map (its vtable is ??_7GetItemRequest@Catalog@VCCS@bnet@@6B@),
// so the class sits in a FUN_<address> namespace.

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    namespace Catalog_GetItemRequest_ctor
    {
        // The catalog GetItem request job; its constructor is unnamed in the symbol map.
        struct GetItemRequest
        {
            GetItemRequest(void* apSession, const char* apItemId, int aiCount, bool abFlag, void* apListener);

            char data[0x22668];
        };
    }
    using Catalog_GetItemRequest_ctor::GetItemRequest;

    GetItemRequest* impl_Memory_New_3(void* apSession, const char* const& arItemId, const int& arCount, const bool& arFlag,
                                  void* apListener)
    {
        return new (impl_Memory_s_allocator(sizeof(GetItemRequest))) GetItemRequest(apSession, arItemId, arCount, arFlag, apListener);
    }
}
}   // namespace f4m_142612ea0

// @f4 0x142612f20
// ??$New@VGetItemRequest@Catalog@VCCS@bnet@@VGlobalInfo@4@AEAPEBDAEAW4CatalogId@234@AEBV?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@4@@Memory@_impl@bnet@@SAPEAVGetItemRe
namespace f4m_142612f30 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned int);
struct _FUN_14268b830
{
    char storage[0x22668];
    static void* operator new(unsigned __int64 n, void* p) { return p; }
    static void operator delete(void* p, void*) {}
    _FUN_14268b830(void*, void*, unsigned int, void*);
};
_FUN_14268b830* impl_Memory_New_4(void* a1, void** a2, unsigned int* a3, void* a4)
{
    return new (impl_Memory_s_allocator(0x22668u)) _FUN_14268b830(a1, *a2, *a3, a4);
}
}   // namespace f4m_142612f30

// @f4 0x142612fa0
// ??$New@VGetItemRequest@Catalog@VCCS@bnet@@VGlobalInfo@4@AEAW4ItemId@234@AEAUIncludeFulfillmentsT@234@AEBV?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@4@@Memory@_impl@bn
namespace f4m_142612fb0 {
// src: PC_PDB_2019 (custom allocator and construction helper)
extern "C" void* (*impl_Memory_s_allocator)(unsigned int);

struct _FUN_14268bb00
{
    char storage[0x22668];
    static void* operator new(unsigned __int64 n, void* p) { return p; }
    static void operator delete(void* p, void*) {}
    _FUN_14268bb00(void*, unsigned int, unsigned char, void*);
};

// impl_Memory_New_5: real name unknown (flagged: Q9).
_FUN_14268bb00* impl_Memory_New_5(void* a1, unsigned int* a2, unsigned char* a3, void* a4)
{
    return new (impl_Memory_s_allocator(0x22668u)) _FUN_14268bb00(a1, *a2, *a3, a4);
}
}   // namespace f4m_142612fb0

// @f4 0x142613020
// ??$New@VGetItemRequest@Catalog@VCCS@bnet@@VGlobalInfo@4@AEAW4ItemId@234@AEBV?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@4@@Memory@_impl@bnet@@SAPEAVGetItemRequest@Cata
namespace f4m_142613030 {
// src: reasoned. Bethesda.net job factory: allocates a 0x22668-byte request job through the library's allocation hook
// and constructs it from three arguments (the second one an int passed by reference and copied). The job constructor is
// unnamed in the symbol map, so its class sits in a FUN_<address> namespace.

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    namespace Catalog_GetItemRequest_ctor_2
    {
        // The request job; its constructor is unnamed in the symbol map.
        struct Job
        {
            Job(const void* apArg1, int aiArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using Catalog_GetItemRequest_ctor_2::Job;

    Job* impl_Memory_New_6(const void* apArg1, const int& arArg2, const void* apArg3)
    {
        return new (impl_Memory_s_allocator(sizeof(Job))) Job(apArg1, arArg2, apArg3);
    }
}
}   // namespace f4m_142613030

// @f4 0x142613090
// ??$New@VListItemsRequest@Catalog@VCCS@bnet@@VGlobalInfo@4@AEAPEBDAEBVPageInfo@234@AEAUIncludeFulfillmentsT@234@AEBV?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@4@@Memory@_impl@b
namespace f4m_1426130a0 {
extern void* (*impl_Memory_s_allocator)(size_t size);   // allocator hook

// stand-in for the class constructed by Catalog_ListItemsRequest_ctor
class Object_FUN_14268f1f0
{
public:
    Object_FUN_14268f1f0(void* a, uint64_t b, void* c, uint8_t d, void* e);
    static void* operator new(size_t size, void* where) { return where; }
    static void operator delete(void* p, void* where) {}
    char data[0x22678];
};

Object_FUN_14268f1f0* impl_Memory_New_7(void* a, uint64_t* b, void* c, uint8_t* d, void* e)
{
    return new (impl_Memory_s_allocator(sizeof(Object_FUN_14268f1f0))) Object_FUN_14268f1f0(a, *b, c, *d, e);
}
}   // namespace f4m_1426130a0

// @f4 0x142613120
// ??$New@VListItemsRequest@Catalog@VCCS@bnet@@VGlobalInfo@4@AEAPEBDAEBVPageInfo@234@AEBV?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@4@@Memory@_impl@bnet@@SAPEAVListItemsRequest@C
namespace f4m_142613130 {
// Allocate the object through the global big-object allocator function pointer.
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

// The constructor is a raw FUN_<address>; keep it in a namespace so its
// decorated name carries the placeholder address and binds at that address.
// src: reasoned from the allocator call and constructor forwarding sequence.
namespace Catalog_ListItemsRequest_ctor_2 {
struct Obj {
    Obj(void* a, void* b, void* c, void* d);
};
}

void* impl_Memory_New_8(void* a, void** b, void* c, void* d)
{
    Catalog_ListItemsRequest_ctor_2::Obj* p = new (impl_Memory_s_allocator(0x22678))
        Catalog_ListItemsRequest_ctor_2::Obj(a, *b, c, d);
    return p;
}
}   // namespace f4m_142613130

// @f4 0x1426131a0
// ??$New@VListItemsRequest@Catalog@VCCS@bnet@@VGlobalInfo@4@AEAW4CatalogId@234@AEBVPageInfo@234@AEAUIncludeFulfillmentsT@234@AEBV?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@4@@Me
namespace f4m_1426131b0 {
struct GlobalInfo;
struct PageInfo;
struct Callback;

// bnet::VCCS::Catalog::ListItemsRequest: the catalog request object built below. Its constructor is
// Catalog_ListItemsRequest_ctor_3 (src: PDB 1.10.155), so the type keeps that address in its name.
struct ListItemsRequest_FUN_14268f420
{
    ListItemsRequest_FUN_14268f420(GlobalInfo* info, int catalogId, PageInfo* pageInfo, bool includeFulfillments,
                                   Callback* callback);
};

extern "C" void* (*impl_Memory_s_allocator)(unsigned __int64 size);

// Allocates a ListItemsRequest (0x22678 bytes) and constructs it in place; a null allocation yields null.
// src: PDB 1.10.155  bnet::_impl::Memory::New<bnet::VCCS::Catalog::ListItemsRequest>
ListItemsRequest_FUN_14268f420* Memory_New_ListItemsRequest(GlobalInfo* info, int* catalogId, PageInfo* pageInfo,
                                                            bool* includeFulfillments, Callback* callback)
{
    void* memory = impl_Memory_s_allocator(0x22678);
    return new (memory) ListItemsRequest_FUN_14268f420(info, *catalogId, pageInfo, *includeFulfillments,
                                                      callback);
}
}   // namespace f4m_1426131b0

// @f4 0x142613230
// ??$New@VListItemsRequest@Catalog@VCCS@bnet@@VGlobalInfo@4@AEAW4CatalogId@234@AEBVPageInfo@234@AEBV?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@4@@Memory@_impl@bnet@@SAPEAVListIt
namespace f4m_142613240 {
extern void* (*impl_Memory_s_allocator)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _FUN_14268f310 { public: _FUN_14268f310(void*,unsigned int,void*,void*); };
_FUN_14268f310* impl_Memory_New_9(void* first,const unsigned int& second,void* third,void* fourth) {
 return new(impl_Memory_s_allocator(0x22678)) _FUN_14268f310(first,second,third,fourth);
}
}   // namespace f4m_142613240

// @f4 0x142613330
// ??1?$UniquePtr@VGetItemRequest@Catalog@VCCS@bnet@@@bnet@@QEAA@XZ
namespace f4m_142613340 {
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
}   // namespace f4m_142613340

// @f4 0x142613370
// ??1?$UniquePtr@VListItemsRequest@Catalog@VCCS@bnet@@@bnet@@QEAA@XZ
namespace f4m_142613380 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_2(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142613380

// @f4 0x1426133b0
// ?GetItem@Catalog@VCCS@bnet@@YA?AVAsyncOperationProxy@3@PEBD0AEBV?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_1426133c0 {
namespace bnet {
class AsyncOperationProxy {
public:
    void* m0;
    void* m8;
    ~AsyncOperationProxy();
};
}

struct CbBase_142625850;

// src: the object whose address the request takes; its default construction needs no code
struct RequestContext
{
    RequestContext() {}
};



struct UniquePtr2
{
    void* ptr;
    void (*dtor)(void*);

    ~UniquePtr2()
    {
        if (dtor)
        {
            dtor(ptr);
        }
        ptr = 0;
    }
};

struct UniquePtr
{
    void* ptr;
    void (*dtor)(void*);

    UniquePtr(const UniquePtr2& other)
    {
        ptr = other.ptr;
        dtor = other.dtor;
        const_cast<UniquePtr2&>(other).ptr = 0;
        const_cast<UniquePtr2&>(other).dtor = 0;
    }

    ~UniquePtr()
    {
        if (dtor)
        {
            dtor(ptr);
        }
        ptr = 0;
    }
};

namespace bnet
{
    struct CatalogAddress
    {
        CatalogAddress() {}
    };

    namespace VCCS
    {
        class Catalog
        {
        public:
            class GetItemRequest
            {
            public:
                GetItemRequest(const void* data, const CatalogAddress& address, unsigned __int64 size, const CbBase_142625850& callback);
                // src: the game's class-specific placement forms of this class
                void* operator new(size_t size, void* p) { return p; }
            };

            // src: the operation maker of the catalog service (no symbol-map name)
            bnet::AsyncOperationProxy bnet_Network_Push(const UniquePtr& request);
        };
    }
}

// src: the game's global operator new, reached through its import slot
extern void* (*impl_Memory_s_allocator)(size_t);
extern bnet::VCCS::Catalog* bnet_g_bnet;

// src: wraps a request in the unique pointer of the catalog service (no symbol-map name)
UniquePtr2 impl_UniquePtrFactory_Create(bnet::VCCS::Catalog::GetItemRequest* request);

// src: PC_PDB_2019 0x1426133c0 (no symbol-map name)
bnet::AsyncOperationProxy VCCS_Catalog_GetItem(const bnet::CatalogAddress& a, unsigned __int64 b, const CbBase_142625850& c)
{
    RequestContext context;
    // src: sizeof(bnet::VCCS::Catalog::GetItemRequest) in the game's build
    return bnet_g_bnet->bnet_Network_Push(UniquePtr(impl_UniquePtrFactory_Create(
        new ((*impl_Memory_s_allocator)(0x22668)) bnet::VCCS::Catalog::GetItemRequest(&context, a, b, c))));
}
}   // namespace f4m_1426133c0

// @f4 0x1426134a0
// ?GetItem@Catalog@VCCS@bnet@@YA?AVAsyncOperationProxy@3@PEBD0UIncludeFulfillmentsT@123@AEBV?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_1426134b0 {
// src: reasoned bnet request factory 0x1426134b0
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    class Job;

    struct Option
    {
        bool bValue;
    };

    namespace Catalog_GetItemRequest_ctor_3
    {
        struct Request
        {
            Request(Tag akTag, const void* apFirst, const void* apSecond, Option akOption, const void* apExtra);

            char data[0x22668];
        };
    }
    using Catalog_GetItemRequest_ctor_3::Request;

    namespace impl_UniquePtrFactory_Create
    {
        struct RequestPtr
        {
            RequestPtr(Request* apRequest);
            ~RequestPtr()
            {
                if (pDeleter)
                    pDeleter(pRequest);
                pRequest = 0;
            }

            Request* pRequest;
            void (*pDeleter)(Request*);
        };
    }
    using impl_UniquePtrFactory_Create::RequestPtr;

    struct JobPtr
    {
        JobPtr(RequestPtr&& arPtr) :
            pJob((Job*)arPtr.pRequest),
            pDeleter((void (*)(Job*))arPtr.pDeleter)
        {
            arPtr.pRequest = 0;
            arPtr.pDeleter = 0;
        }
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy VCCS_Catalog_GetItem_2(const void* apFirst, const void* apSecond, Option akOption, const void* apExtra)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(RequestPtr(new (impl_Memory_s_allocator(sizeof(Request))) Request(Tag(), apFirst, apSecond, akOption, apExtra))));
}
}
}   // namespace f4m_1426134b0

// @f4 0x1426135a0
// ?GetItem@Catalog@VCCS@bnet@@YA?AVAsyncOperationProxy@3@PEBDW4CatalogId@123@AEBV?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_1426135b0 {
void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    void* value;
    ~AsyncOperationProxy();
};
}

extern void* (*impl_Memory_s_allocator)(size_t size);   // bnet allocator hook
extern void (*DAT_1465a34c0)(void* memory);   // bnet free hook

struct CbBase_142625850;

// Empty tag object (no data); its address is passed to the request.
struct Tag_1426135b0 {
};

namespace bnet { namespace VCCS { namespace Catalog {
class GetItemRequest {
public:
    GetItemRequest(const void* tag, const char* id, unsigned int count, const CbBase_142625850& callback);
    static void* operator new(size_t size, void* memory) { return memory; }
    char storage[0x22668];
};
} } }

struct JobHolder_1426135b0 {
    ~JobHolder_1426135b0()
    {
        if (destroy)
            destroy(object);
    }
    void* object;
    void (*destroy)(void*);
};

struct JobPtr_1426135b0 {
    JobPtr_1426135b0(JobHolder_1426135b0&& other) : object(other.object), destroy(other.destroy)
    {
        other.object = 0;
        other.destroy = 0;
    }
    ~JobPtr_1426135b0()
    {
        if (destroy)
            destroy(object);
        object = 0;
    }
    void* object;
    void (*destroy)(void*);
};



struct Service_1426135b0 {
    bnet::AsyncOperationProxy bnet_Network_Push(JobPtr_1426135b0&& job);
};

extern Service_1426135b0* bnet_g_bnet;

JobHolder_1426135b0 impl_UniquePtrFactory_Create(bnet::VCCS::Catalog::GetItemRequest* request);

bnet::AsyncOperationProxy VCCS_Catalog_GetItem_3(const char* id, unsigned int count, const CbBase_142625850& callback)
{
    Tag_1426135b0 tag;
    void* memory = impl_Memory_s_allocator(sizeof(bnet::VCCS::Catalog::GetItemRequest));
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create(new (memory) bnet::VCCS::Catalog::GetItemRequest(&tag, id, count, callback)));
}
}   // namespace f4m_1426135b0

// @f4 0x142613690
// ?GetItem@Catalog@VCCS@bnet@@YA?AVAsyncOperationProxy@3@PEBDW4CatalogId@123@UIncludeFulfillmentsT@123@AEBV?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_1426136a0 {
// src: PC_PDB_2019 0x1426136a0

struct CbBase_142625850;

extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet {
class AsyncOperationProxy {
public:
    void* unk00;
    AsyncOperationProxy(const AsyncOperationProxy& arOther);
    ~AsyncOperationProxy();
};

namespace VCCS {
namespace Catalog {
class GetItemRequest {
public:
    GetItemRequest(const void* apOwner, const char* apItemId, unsigned int auiCount, bool abFlag, const CbBase_142625850& arCallback);
    static void* operator new(size_t, void* apMem) { return apMem; }
    static void operator delete(void*, void*) {}
    char aRequestData[0x22668];
};
}
}
}

struct ItemRequestHolder {
    void* pObject;
    void (*pfnRelease)(void* apObject);
    ~ItemRequestHolder()
    {
        if (pfnRelease)
            pfnRelease(pObject);
        pObject = 0;
    }
};

struct RequestHolder {
    void* pObject;
    void (*pfnRelease)(void* apObject);
    RequestHolder(ItemRequestHolder&& arOther) : pObject(arOther.pObject), pfnRelease(arOther.pfnRelease)
    {
        arOther.pObject = 0;
        arOther.pfnRelease = 0;
    }
    ~RequestHolder()
    {
        if (pfnRelease)
            pfnRelease(pObject);
        pObject = 0;
    }
};

ItemRequestHolder impl_UniquePtrFactory_Create(bnet::VCCS::Catalog::GetItemRequest* apRequest);

class Context {
public:
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestHolder& arHolder);
};
extern Context* bnet_g_bnet;

struct OptionalBool {
    bool bValue;
    operator bool() const { return bValue; }
};

bnet::AsyncOperationProxy VCCS_Catalog_GetItem_4(const char* apItemId, unsigned int auiCount, OptionalBool abFlag, const CbBase_142625850& arCallback)
{
    char kUnused;
    return bnet_g_bnet->bnet_Network_Push(RequestHolder(impl_UniquePtrFactory_Create(new (impl_Memory_s_allocator(sizeof(bnet::VCCS::Catalog::GetItemRequest))) bnet::VCCS::Catalog::GetItemRequest(&kUnused, apItemId, auiCount, abFlag, arCallback))));
}
}   // namespace f4m_1426136a0

// @f4 0x142613790
// ?GetItem@Catalog@VCCS@bnet@@YA?AVAsyncOperationProxy@3@W4ItemId@123@AEBV?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_1426137a0 {
// src: reasoned bnet request factory 0x1426137a0
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    class Job;

    namespace Catalog_GetItemRequest_ctor_2
    {
        struct Request
        {
            Request(Tag akTag, int aiType, const void* apData);

            char data[0x22668];
        };
    }
    using Catalog_GetItemRequest_ctor_2::Request;

    namespace impl_UniquePtrFactory_Create
    {
        struct RequestPtr
        {
            RequestPtr(Request* apRequest);
            ~RequestPtr()
            {
                if (pDeleter)
                    pDeleter(pRequest);
                pRequest = 0;
            }

            Request* pRequest;
            void (*pDeleter)(Request*);
        };
    }
    using impl_UniquePtrFactory_Create::RequestPtr;

    struct JobPtr
    {
        JobPtr(RequestPtr&& arPtr) :
            pJob((Job*)arPtr.pRequest),
            pDeleter((void (*)(Job*))arPtr.pDeleter)
        {
            arPtr.pRequest = 0;
            arPtr.pDeleter = 0;
        }
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy VCCS_Catalog_GetItem_5(int aiType, const void* apData)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(RequestPtr(new (impl_Memory_s_allocator(sizeof(Request))) Request(Tag(), aiType, apData))));
}
}
}   // namespace f4m_1426137a0

// @f4 0x142613870
// ?GetItem@Catalog@VCCS@bnet@@YA?AVAsyncOperationProxy@3@W4ItemId@123@UIncludeFulfillmentsT@123@AEBV?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_142613880 {
namespace bnet {
class AsyncOperationProxy {
public:
    void* pData[4];
    ~AsyncOperationProxy();
};
}

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

struct CbBase_142625850
{
};

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    class Job;

    namespace VCCS
    {
        namespace Catalog
        {
            struct GetItemFlag
            {
                bool bValue;
            };

            struct GetItemRequest
            {
                GetItemRequest(const void* apData, unsigned int auiType, bool abFlag, const CbBase_142625850& arCb);

                char data[0x22668];
            };
        }
    }

    namespace impl_UniquePtrFactory_Create
    {
        struct RequestPtr
        {
            RequestPtr(VCCS::Catalog::GetItemRequest* apRequest);
            ~RequestPtr()
            {
                if (pDeleter)
                    pDeleter(pRequest);
            }

            VCCS::Catalog::GetItemRequest* pRequest;
            void (*pDeleter)(VCCS::Catalog::GetItemRequest*);
        };
    }
    using impl_UniquePtrFactory_Create::RequestPtr;

    struct JobPtr
    {
        JobPtr(RequestPtr&& arPtr) :
            pJob((Job*)arPtr.pRequest),
            pDeleter((void (*)(Job*))arPtr.pDeleter)
        {
            arPtr.pRequest = 0;
            arPtr.pDeleter = 0;
        }
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };

    

    struct JobManager
    {
        bnet::AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

// src: reasoned (allocates bnet::VCCS::Catalog::GetItemRequest, wraps in RequestPtr/JobPtr, and queues on JobManager)
bnet::AsyncOperationProxy VCCS_Catalog_GetItem_6(unsigned int auiType, bnet::VCCS::Catalog::GetItemFlag akFlag, const CbBase_142625850& arCb)
{
    bnet::Tag kTag;
    return bnet_g_bnet->bnet_Network_Push(
        bnet::JobPtr(
            bnet::RequestPtr(
                new (impl_Memory_s_allocator(sizeof(bnet::VCCS::Catalog::GetItemRequest)))
                    bnet::VCCS::Catalog::GetItemRequest(&kTag, auiType, akFlag.bValue, arCb)
            )
        )
    );
}
}   // namespace f4m_142613880

// @f4 0x142613960
// ?ListItems@Catalog@VCCS@bnet@@YA?AVAsyncOperationProxy@3@PEBDAEBVPageInfo@123@AEBV?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@3@@Z
namespace f4m_142613970 {
// src: RTTI (bnet::VCCS::Catalog::ListItemsRequest) and the string "/catalog/v4/catalog-item/list" in its constructor;
// reasoned name bnet::VCCS::Catalog::ListItems.
// Queues a Bethesda.net catalog item list request (0x22678 bytes) on the global job manager and returns its proxy.

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Job;

    struct JobPtr
    {
        template <class P>
        JobPtr(P&& arOther) : pJob((Job*)arOther.pRequest), pDeleter((void (*)(Job*))arOther.pDeleter)
        {
            arOther.pRequest = 0;
            arOther.pDeleter = 0;
        }
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };

    namespace VCCS { namespace Catalog {
        // src: RTTI (bnet::VCCS::Catalog::ListItemsRequest)
        namespace Catalog_ListItemsRequest_ctor_2
        {
            struct ListItemsRequest
            {
                ListItemsRequest(Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3);

                char data[0x22678];
            };
        }
        using Catalog_ListItemsRequest_ctor_2::ListItemsRequest;

        namespace impl_UniquePtrFactory_Create_2
        {
            struct RequestPtr
            {
                RequestPtr(ListItemsRequest* apRequest);
                ~RequestPtr()
                {
                    if (pDeleter)
                        pDeleter(pRequest);
                    pRequest = 0;
                }

                ListItemsRequest* pRequest;
                void (*pDeleter)(ListItemsRequest*);
            };
        }
        using impl_UniquePtrFactory_Create_2::RequestPtr;
    }}
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet { namespace VCCS { namespace Catalog {

AsyncOperationProxy ListItems(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(RequestPtr(new (impl_Memory_s_allocator(sizeof(ListItemsRequest)))
        ListItemsRequest(Tag(), apArg1, apArg2, apArg3))));
}

}}}
}   // namespace f4m_142613970

// @f4 0x142613a50
// ?ListItems@Catalog@VCCS@bnet@@YA?AVAsyncOperationProxy@3@PEBDAEBVPageInfo@123@UIncludeFulfillmentsT@123@AEBV?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@3@@Z
namespace f4m_142613a60 {
namespace bnet
{
    class AsyncOperationProxy
    {
     public:
        void* m_handle;
        ~AsyncOperationProxy();
    };

    class HttpResponseInfo;

    template <class TResult, class TError>
    class Callback;

    namespace VCCS
    {
        namespace Catalog
        {
            class PageInfo;
            class ListItemsResult;

            struct IncludeFulfillmentsT
            {
                uint8_t value;
            };
        }
    }
}

struct Tag_142613a60
{
    Tag_142613a60() {}
};

struct TempPtr_142613a60
{
    void* obj;
    void (*fn)(void*);

    ~TempPtr_142613a60()
    {
        if (fn)
        {
            fn(obj);
        }
    }
};

struct MovePtr_142613a60
{
    void* obj;
    void (*fn)(void*);

    MovePtr_142613a60(TempPtr_142613a60&& other) : obj(other.obj), fn(other.fn)
    {
        other.obj = 0;
        other.fn = 0;
    }

    ~MovePtr_142613a60()
    {
        if (fn)
        {
            fn(obj);
        }
        obj = 0;
    }
};

struct CatalogManager_142613a60
{
    bnet::AsyncOperationProxy bnet_Network_Push(MovePtr_142613a60&&);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t);
extern CatalogManager_142613a60* bnet_g_bnet;
}

struct ListItemsRequest_FUN_14268f1f0
{
    uint8_t unk00[0x22678];

    ListItemsRequest_FUN_14268f1f0(
        const Tag_142613a60&,
        const char*,
        const bnet::VCCS::Catalog::PageInfo&,
        bnet::VCCS::Catalog::IncludeFulfillmentsT,
        const bnet::Callback<bnet::VCCS::Catalog::ListItemsResult, bnet::HttpResponseInfo>&);

    void* operator new(size_t, void* p)
    {
        return p;
    }

    void operator delete(void*, void*)
    {
    }
};

TempPtr_142613a60 impl_UniquePtrFactory_Create_2(ListItemsRequest_FUN_14268f1f0*);

namespace bnet
{
    namespace VCCS
    {
        namespace Catalog
        {
            // src: PDB 1.10.155
            AsyncOperationProxy ListItems(
                const char* path,
                const PageInfo& pageInfo,
                IncludeFulfillmentsT includeFulfillments,
                const Callback<ListItemsResult, HttpResponseInfo>& callback)
            {
                return bnet_g_bnet->bnet_Network_Push(MovePtr_142613a60(impl_UniquePtrFactory_Create_2(
                    new (impl_Memory_s_allocator(sizeof(ListItemsRequest_FUN_14268f1f0)))
                        ListItemsRequest_FUN_14268f1f0(Tag_142613a60(), path, pageInfo, includeFulfillments, callback))));
            }
        }
    }
}
}   // namespace f4m_142613a60

// @f4 0x142613b50
// ?ListItems@Catalog@VCCS@bnet@@YA?AVAsyncOperationProxy@3@W4CatalogId@123@AEBVPageInfo@123@AEBV?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@3@@Z
namespace f4m_142613b60 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Job;

    struct JobPtr
    {
        template <class P>
        JobPtr(P&& arOther) : pJob((Job*)arOther.pRequest), pDeleter((void (*)(Job*))arOther.pDeleter)
        {
            arOther.pRequest = 0;
            arOther.pDeleter = 0;
        }
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };

    namespace VCCS { namespace Catalog {
        namespace Catalog_ListItemsRequest_ctor_4
        {
            struct CatalogRequest
            {
                CatalogRequest(Tag akTag, unsigned int auiArg1, const void* apArg2, const void* apArg3);

                char data[0x22678];
            };
        }

        namespace impl_UniquePtrFactory_Create_2
        {
            struct CatalogRequestPtr
            {
                CatalogRequestPtr(Catalog_ListItemsRequest_ctor_4::CatalogRequest* apRequest);
                ~CatalogRequestPtr()
                {
                    if (pDeleter)
                        pDeleter(pRequest);
                    pRequest = 0;
                }

                Catalog_ListItemsRequest_ctor_4::CatalogRequest* pRequest;
                void (*pDeleter)(Catalog_ListItemsRequest_ctor_4::CatalogRequest*);
            };
        }
    }}
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet { namespace VCCS { namespace Catalog {

AsyncOperationProxy VCCS_Catalog_ListItems(unsigned int auiArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(impl_UniquePtrFactory_Create_2::CatalogRequestPtr(new (impl_Memory_s_allocator(sizeof(Catalog_ListItemsRequest_ctor_4::CatalogRequest)))
        Catalog_ListItemsRequest_ctor_4::CatalogRequest(Tag(), auiArg1, apArg2, apArg3))));
}

}}}
}   // namespace f4m_142613b60

// @f4 0x142613c40
// ?ListItems@Catalog@VCCS@bnet@@YA?AVAsyncOperationProxy@3@W4CatalogId@123@AEBVPageInfo@123@UIncludeFulfillmentsT@123@AEBV?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@3@@Z
namespace f4m_142613c50 {
struct Items; // src: constructor symbol

namespace bnet
{
    class AsyncOperationProxy // src: catalog function symbols
    {
    public:
        ~AsyncOperationProxy();
    };

    namespace VCCS
    {
        namespace Catalog
        {
            struct IncludeFulfillmentsT // src: neighboring ListItems overload symbol
            {
                bool value;
            };

            class ListItemsRequest // src: RTTI
            {
            public:
                ListItemsRequest(void* context, int count, const Items& items, bool flag, void* options);
            };
        }
    }
}

using bnet::AsyncOperationProxy;
using bnet::VCCS::Catalog::ListItemsRequest;

// src: reasoned names for typed ownership with a type-erased deleter
template <class Request>
struct RequestOwner
{
    Request* request;
    void (*destroy)(void*);

    template <class OtherRequest>
    RequestOwner(RequestOwner<OtherRequest>&& source)
        : request(source.request), destroy(source.destroy)
    {
        source.request = nullptr;
        source.destroy = nullptr;
    }

    ~RequestOwner()
    {
        if (destroy)
            destroy(request);
        request = nullptr;
    }
};

// src: reasoned name for the service that dispatches the request
struct RequestDispatcher
{
    AsyncOperationProxy bnet_Network_Push(const RequestOwner<void>& request);
};

extern "C" void* (*impl_Memory_s_allocator)(size_t size);
extern "C" RequestDispatcher* bnet_g_bnet;

RequestOwner<ListItemsRequest> impl_UniquePtrFactory_Create_2(ListItemsRequest* request);

namespace bnet
{
    namespace VCCS
    {
        namespace Catalog
        {
            // src: reasoned overload name from the ListItemsRequest constructor and neighboring ListItems symbol
            AsyncOperationProxy ListItems(int count, const Items& items, IncludeFulfillmentsT includeFulfillments,
                                          void* options)
            {
                struct RequestContext {} context; // src: reasoned name for the constructor context
                const size_t requestSize = 0x22678;
                void* storage = impl_Memory_s_allocator(requestSize);
                return bnet_g_bnet->bnet_Network_Push(RequestOwner<void>(impl_UniquePtrFactory_Create_2(
                    new (storage) ListItemsRequest(&context, count, items, includeFulfillments.value, options))));
            }
        }
    }
}
}   // namespace f4m_142613c50

// @f4 0x142613d40
// ?reset@?$UniquePtr@VGetItemRequest@Catalog@VCCS@bnet@@@bnet@@QEAAXXZ
namespace f4m_142613d50 {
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
}   // namespace f4m_142613d50

// @f4 0x142613d80
// ?reset@?$UniquePtr@VListItemsRequest@Catalog@VCCS@bnet@@@bnet@@QEAAXXZ
namespace f4m_142613d90 {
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
}   // namespace f4m_142613d90
