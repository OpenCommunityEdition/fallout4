#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x142605ff0
// ??$New@VConsumeRequest@Entitlements@bnet@@AEBVUser@3@VGlobalInfo@3@AEAHAEAPEBDAEBV?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@3@@Memory@_impl@bnet@@SAPEAVConsumeRequest@Entitle
namespace f4m_142606000 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_142672860 { public: _FUN_142672860(void*,void*,unsigned int,void*,void*); };
_FUN_142672860* impl_Memory_New(void* first,void* second,const unsigned int& third,void* const& fourth,void* fifth) {
 return new(impl_Memory_s_allocator(0x22668)) _FUN_142672860(first,second,third,fourth,fifth);
}
}   // namespace f4m_142606000

// @f4 0x142606080
// ??$New@VListRequest@Entitlements@bnet@@AEBVUser@3@VGlobalInfo@3@AEBHAEBV?$Callback@V?$UniquePtr@V?$Vector@VItem@Entitlements@bnet@@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Memory@_impl@bnet@@SAPEAV
namespace f4m_142606090 {
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction impl_Memory_s_allocator;   // the library's allocation hook

struct Context_FUN_142606090;
struct Settings_FUN_142606090;
struct Listener_FUN_142606090;

// A large object of the library, built through the library's allocation hooks.
class Instance_FUN_142670bf0 {
public:
    Instance_FUN_142670bf0(Context_FUN_142606090* context, Settings_FUN_142606090* settings, int id, Listener_FUN_142606090* listener);

    uint8_t data[0x22668];
};

// Creates an instance; null when the allocation fails.
Instance_FUN_142670bf0* impl_Memory_New_2(Context_FUN_142606090* context, Settings_FUN_142606090* settings, const int& id, Listener_FUN_142606090* listener)
{
    return new (impl_Memory_s_allocator(sizeof(Instance_FUN_142670bf0))) Instance_FUN_142670bf0(context, settings, id, listener);
}
}   // namespace f4m_142606090

// @f4 0x142606100
// ??$New@VSearchRequest@Entitlements@bnet@@AEBVUser@3@VGlobalInfo@3@AEBVSearchParameters@23@AEBV?$Callback@V?$UniquePtr@V?$Vector@VItem@Entitlements@bnet@@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Mem
namespace f4m_142606110 {
extern void* (*impl_Memory_s_allocator)(size_t);

class Object_FUN_142674510
{
public:
    Object_FUN_142674510(void* a, void* b, void* c, void* d);

    char data[0x22668];
};

Object_FUN_142674510* impl_Memory_New_3(void* a, void* b, void* c, void* d)
{
    return new (impl_Memory_s_allocator(sizeof(Object_FUN_142674510))) Object_FUN_142674510(a, b, c, d);
}
}   // namespace f4m_142606110

// @f4 0x142606210
// ?ConsumeMapping@Entitlements@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@$$QEAVItem@12@AEBV?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@2@@Z
namespace f4m_142606220 {
extern "C" void* bnet_Entitlements_ConsumeMapping(void* a1, void* a2, int a3, int a4, void* a5);

struct Item
{
    char pad00[8];
    int field;
};

struct ZeroLocal
{
    volatile int value;
    char pad[12];
};

// src: PDB 1.10.155
void* bnet_Entitlements_ConsumeMapping_2(void* a1, void* a2, Item* a3, void* a4)
{
    ZeroLocal zero;
    zero.value = 0;
    bnet_Entitlements_ConsumeMapping(a1, a2, a3->field, 0, a4);
    return a1;
}
}   // namespace f4m_142606220

// @f4 0x142606240
// ?ConsumeMapping@Entitlements@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@$$QEAVItem@12@PEBDAEBV?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@2@@Z
namespace f4m_142606250 {
struct Buffer {
    const void* data;
    uint32_t size;
};

struct Handle {
    void* object;
    ~Handle();
};

Handle bnet_Entitlements_ConsumeMapping(void* owner, uint32_t size, void* context, void* callback);

Handle bnet_Entitlements_ConsumeMapping_3(void* owner, const Buffer& buffer, void* context, void* callback)
{
    return bnet_Entitlements_ConsumeMapping(owner, buffer.size, context, callback);
}
}   // namespace f4m_142606250

// @f4 0x142606270
// ?ConsumeMapping@Entitlements@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@HAEBV?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@2@@Z
namespace f4m_142606280 {
struct RequestHandle
{
    void* request;
    ~RequestHandle();
};

RequestHandle bnet_Entitlements_ConsumeMapping(void* owner, uint32_t size, void* context, void* callback);

RequestHandle bnet_Entitlements_ConsumeMapping_4(void* owner, uint32_t size, void* callback)
{
    return bnet_Entitlements_ConsumeMapping(owner, size, 0, callback);
}
}   // namespace f4m_142606280

// @f4 0x1426062a0
// ?ConsumeMapping@Entitlements@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@HPEBDAEBV?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@2@@Z
namespace f4m_1426062b0 {
// src: inferred bnet request helper 0x1426062b0
namespace bnet {
class AsyncOperationProxy {
public:
    void* a;
    void* b;
    void* c;
    void* d;
    ~AsyncOperationProxy();
};
}

namespace {
struct Temp {
    Temp() {}
};
}

namespace impl_UniquePtrFactory_Create {
struct Holder {
    void* obj;
    void (*fn)(void*);
    Holder(void* p);
    ~Holder() { if (fn) fn(obj); obj = 0; }
};
}

extern "C" {
    extern void* (*impl_Memory_s_allocator)(unsigned long long);
}

struct Global {
    bnet::AsyncOperationProxy bnet_Network_Push(const impl_UniquePtrFactory_Create::Holder& r);
};
extern Global* bnet_g_bnet;

namespace Entitlements_ConsumeRequest_ctor {
struct Obj {
    Obj(void* b, const Temp& t, unsigned int c, void* d, void* e);
};
}

bnet::AsyncOperationProxy bnet_Entitlements_ConsumeMapping(void* b, unsigned int c, void* d, void* e)
{
    return bnet_g_bnet->bnet_Network_Push(
        impl_UniquePtrFactory_Create::Holder(
            new (impl_Memory_s_allocator(0x22668)) Entitlements_ConsumeRequest_ctor::Obj(b, Temp(), c, d, e)));
}
}   // namespace f4m_1426062b0

// @f4 0x1426063c0
// ?List@Entitlements@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@HAEBV?$Callback@V?$UniquePtr@V?$Vector@VItem@Entitlements@bnet@@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1426063d0 {
extern void* (*impl_Memory_s_allocator)(size_t);

void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    uint64_t data[2];

    ~AsyncOperationProxy();
};
}

struct EmptyTag {
};

namespace Entitlements_ListRequest_ctor {
struct RequestObject {
    uint8_t storage[0x22668];

    void* operator new(size_t, void* memory) {
        return memory;
    }

    RequestObject(const void* requestData, const EmptyTag* tag, uint32_t flags, const void* callback);
};
}

namespace impl_UniquePtrFactory_Create {
struct ScopedRequest {
    void* ptr;
    void (*deleter)(void*);

    ScopedRequest(Entitlements_ListRequest_ctor::RequestObject* obj);

    ~ScopedRequest() {
        if (deleter) {
            deleter(ptr);
        }
    }
};
}


struct FlowManager {
    bnet::AsyncOperationProxy bnet_Network_Push(const impl_UniquePtrFactory_Create::ScopedRequest& request);
};

extern FlowManager* bnet_g_bnet;

bnet::AsyncOperationProxy bnet_Entitlements_List(const void* requestData, uint32_t flags, const void* callback) {
    EmptyTag tag;
    return bnet_g_bnet->bnet_Network_Push(
        impl_UniquePtrFactory_Create::ScopedRequest(
            new (impl_Memory_s_allocator(sizeof(Entitlements_ListRequest_ctor::RequestObject)))
                Entitlements_ListRequest_ctor::RequestObject(requestData, &tag, flags, callback)));
}
}   // namespace f4m_1426063d0

// @f4 0x142606480
// ?Search@Entitlements@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@AEBVSearchParameters@12@AEBV?$Callback@V?$UniquePtr@V?$Vector@VItem@Entitlements@bnet@@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_142606490 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace Entitlements_SearchRequest_ctor
    {
        struct Job
        {
            Job(const void* apArg1, Tag akTag, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using Entitlements_SearchRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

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
AsyncOperationProxy bnet_Entitlements_Search(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(apArg1, Tag(), apArg2, apArg3)));
}
}
}   // namespace f4m_142606490

// @f4 0x142606540
// ?StatusStringToEnum@EntitlementsType@bnet@@YA?AV?$Optional@W4Status@EntitlementsType@bnet@@$00@2@PEBD@Z
namespace f4m_142606550 {
int impl_StringUtil_AsciiCaseCompare(const char* str, const char* ref);

extern const char DAT_142f0f440[];
extern const char DAT_142c71b68[];
extern const char DAT_142d16da4[];

struct Match {
    int result;
    uint8_t matched;
};

struct Scratch {
    volatile int v;
    int a;
    int b;
    int c;
};

void* bnet_EntitlementsType_StatusStringToEnum(void* self, const char* ref)
{
    Match* match = (Match*)self;
    Scratch s;
    s.v = 0;
    int r;

    r = impl_StringUtil_AsciiCaseCompare(DAT_142f0f440, ref);
    if (r == 0) {
        match->matched = 1;
        (&match->result)[0] = r;
        return match;
    }

    r = impl_StringUtil_AsciiCaseCompare(DAT_142c71b68, ref);
    if (r == 0) {
        (&match->matched)[0] = 1;
        match->result = 1;
        return match;
    }

    r = impl_StringUtil_AsciiCaseCompare(DAT_142d16da4, ref);
    if (r == 0) {
        (&match->matched)[0] = 1;
        match->result = 2;
        return match;
    }

    match->matched = 0;
    return match;
}
}   // namespace f4m_142606550
