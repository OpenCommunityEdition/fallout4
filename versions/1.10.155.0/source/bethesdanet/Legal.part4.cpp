#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <type_traits>
#include <memory>

// @f4 0x1426007b0
// ??$New@VAcceptLegalDocumentsRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAHAEBV?$Callback@_NVHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVAcceptLegalDocumentsRequest@2@AEBVUser@2@$$QEAVGlobalInfo@2
namespace f4m_1426007c0 {
extern "C" {
    extern void* const impl_Memory_s_allocator;
}

namespace bnet_AcceptLegalDocumentsRequest_ctor {
struct Obj {
    Obj(void*, void*, int, void*);
};
}

// src: reasoned -- placement-new factory, same allocator/placement-new pattern
// as the siblings in f4blk_1425e0000_o2.cpp (0x1425e15e0, 0x1425e1dd0).
// The third argument is dereferenced as a 32-bit value for the constructor.
bnet_AcceptLegalDocumentsRequest_ctor::Obj* impl_Memory_New(void* a, void* b, int const* c, void* d)
{
    return new (((void* (*)(size_t))impl_Memory_s_allocator)(0x22668)) bnet_AcceptLegalDocumentsRequest_ctor::Obj(a, b, *c, d);
}
}   // namespace f4m_1426007c0

// @f4 0x142600830
// ??$New@VListLegalDocumentsFlow@bnet@@AEBVUser@2@VGlobalInfo@2@AEAW4Country@2@AEA_NVOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDo
namespace f4m_142600840 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_14264e5f0 { public: _FUN_14264e5f0(void*,void*,unsigned int,bool,void*,void*); };
_FUN_14264e5f0* impl_Memory_New_2(void* first,void* second,const unsigned int& third,const bool& fourth,void* fifth,void* sixth) {
 return new(impl_Memory_s_allocator(0x178)) _FUN_14264e5f0(first,second,third,fourth,fifth,sixth);
}
}   // namespace f4m_142600840

// @f4 0x1426008d0
// ??$New@VListLegalDocumentsFlow@bnet@@AEBVUser@2@VGlobalInfo@2@AEAW4Language@2@AEAW4Country@2@AEA_NVOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAl
namespace f4m_1426008e0 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_14264ea90 { public: _FUN_14264ea90(void*,void*,unsigned int,unsigned int,bool,void*,void*); };
_FUN_14264ea90* impl_Memory_New_3(void* first,void* second,const unsigned int& third,const unsigned int& fourth,const bool& fifth,void* sixth,void* seventh) {
 return new(impl_Memory_s_allocator(0x178)) _FUN_14264ea90(first,second,third,fourth,fifth,sixth,seventh);
}
}   // namespace f4m_1426008e0

// @f4 0x142600980
// ??$New@VListLegalDocumentsFlow@bnet@@AEBVUser@2@VGlobalInfo@2@AEAW4Language@2@AEBVDocumentFormat@Legal@2@AEAW4Country@2@AEA_NVOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDo
namespace f4m_142600990 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_14264e830 { public: _FUN_14264e830(void*,void*,unsigned int,void*,unsigned int,bool,void*,void*); };
_FUN_14264e830* impl_Memory_New_4(void* first,void* second,const unsigned int& third,void* fourth,const unsigned int& fifth,const bool& sixth,void* seventh,void* eighth) {
 return new(impl_Memory_s_allocator(0x178)) _FUN_14264e830(first,second,third,fourth,fifth,sixth,seventh,eighth);
}
}   // namespace f4m_142600990

// @f4 0x142600a30
// ??$New@VListLegalDocumentsFlow@bnet@@VGlobalInfo@2@AEAW4Country@2@AEA_NVOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet
namespace f4m_142600a40 {
extern void* (*impl_Memory_s_allocator)(size_t);

class Object_FUN_14264df10
{
public:
    Object_FUN_14264df10(void* a, uint32_t b, uint8_t c, void* d, void* e);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x178];
};

Object_FUN_14264df10* impl_Memory_New_5(void* a, uint32_t* b, uint8_t* c, void* d, void* e)
{
    return new (impl_Memory_s_allocator(sizeof(Object_FUN_14264df10))) Object_FUN_14264df10(a, *b, *c, d, e);
}
}   // namespace f4m_142600a40

// @f4 0x142600ac0
// ??$New@VListLegalDocumentsFlow@bnet@@VGlobalInfo@2@AEAW4Language@2@AEAW4Country@2@AEA_NVOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLe
namespace f4m_142600ad0 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

// impl_Memory_New_6: allocate a 0x178-byte object and construct it in place.
// src: reasoned
namespace bnet_ListLegalDocumentsFlow_ctor {
struct Obj {
    Obj(void* a, unsigned int b, unsigned int c, unsigned char d, void* e, void* f);
};
}

void* impl_Memory_New_6(void* a, unsigned int* b, unsigned int* c, unsigned char* d, void* e, void* f)
{
    bnet_ListLegalDocumentsFlow_ctor::Obj* o = new (impl_Memory_s_allocator(0x178))
        bnet_ListLegalDocumentsFlow_ctor::Obj(a, *b, *c, *d, e, f);
    return o;
}
}   // namespace f4m_142600ad0

// @f4 0x142600b60
// ??$New@VListLegalDocumentsFlow@bnet@@VGlobalInfo@2@AEAW4Language@2@AEBVDocumentFormat@Legal@2@AEAW4Country@2@AEA_NVOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet
namespace f4m_142600b70 {
// Allocate a 0x178-byte object through the game's global allocator and
// construct it in place.  src: reasoned from the disassembly (EH home-slot
// prologue + placement-new allocation saves).

extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

namespace bnet_ListLegalDocumentsFlow_ctor_2 {
struct Obj {
    Obj(void* a, unsigned int b, void* c, unsigned int d,
        unsigned char e, void* f, void* g);
};
}

// impl_Memory_New_7: 162 bytes.
void* impl_Memory_New_7(void* p1, unsigned int* p2, void* p3,
                    unsigned int* p4, unsigned char* p5,
                    void* p6, void* p7)
{
    return new (impl_Memory_s_allocator(0x178)) bnet_ListLegalDocumentsFlow_ctor_2::Obj(
        p1, *p2, p3, *p4, *p5, p6, p7);
}
}   // namespace f4m_142600b70

// @f4 0x142600c50
// ?AcceptLegalDocument@Legal@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@HAEBV?$Callback@_NVHttpResponseInfo@bnet@@@2@@Z
namespace f4m_142600c60 {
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

namespace bnet_AcceptLegalDocumentsRequest_ctor {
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

    ScopedRequest(bnet_AcceptLegalDocumentsRequest_ctor::RequestObject* obj);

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

bnet::AsyncOperationProxy bnet_Legal_AcceptLegalDocument(const void* requestData, uint32_t flags, const void* callback) {
    EmptyTag tag;
    return bnet_g_bnet->bnet_Network_Push(
        impl_UniquePtrFactory_Create::ScopedRequest(
            new (impl_Memory_s_allocator(sizeof(bnet_AcceptLegalDocumentsRequest_ctor::RequestObject)))
                bnet_AcceptLegalDocumentsRequest_ctor::RequestObject(requestData, &tag, flags, callback)));
}
}   // namespace f4m_142600c60

// @f4 0x142600ee0
// ?ListLegalDocuments@Legal@bnet@@YA?AVAsyncOperationProxy@2@W4Language@2@W4Country@2@_NAEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@
namespace f4m_142600ef0 {
// The process-wide request allocator and the manager both requests are queued on.
extern void* (*impl_Memory_s_allocator)(size_t);
extern struct RequestManager* bnet_g_bnet;

// Registered Handle constructor parameter.
struct Source
{
    void* state;
};

// Registered constructor symbol.
class Handle
{
public:
    explicit Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

struct RequestOptions { RequestOptions() {} };
struct RequestContext {};

struct RequestContextRef
{
    RequestContext* context;
};

// The request object this entry point allocates before it is queued.
class Request_FUN_14264e3b0
{
public:
    Request_FUN_14264e3b0(const RequestOptions& options, unsigned int id, unsigned int flags, bool flag,
                          const RequestContextRef& context, void* callback);
    std::aligned_storage<0x120, 8>::type requestState;
    Source source;
    std::aligned_storage<0x50, 8>::type responseState;
};



struct PendingRequest
{
    explicit PendingRequest(Request_FUN_14264e3b0* request);
    PendingRequest(PendingRequest&& other);
    ~PendingRequest() {}

    Request_FUN_14264e3b0* request;
    void (*destroy)(Request_FUN_14264e3b0* request);

private:
    PendingRequest(const PendingRequest& other);
};

PendingRequest impl_UniquePtrFactory_Create_2(Request_FUN_14264e3b0* request);

class RequestQueue
{
public:
    virtual void Push(PendingRequest&& request);
};

struct RequestManager
{
    std::aligned_storage<0x10, 8>::type state;
    RequestQueue queue;
    std::aligned_storage<0x398, 8>::type serviceState;
    RequestContext context;
};

// src: PC_PDB_2019 0x142600ef0
Handle bnet_Legal_ListLegalDocuments(unsigned int uiId, unsigned int uiFlags, bool bFlag, void* pCallback)
{
    RequestContextRef context = { &bnet_g_bnet->context };
    Request_FUN_14264e3b0* request = new (impl_Memory_s_allocator(sizeof(Request_FUN_14264e3b0)))
        Request_FUN_14264e3b0(RequestOptions(), uiId, uiFlags, bFlag, context, pCallback);
    // Q14: Capture the manager before constructing the queue argument.
    RequestManager* manager = bnet_g_bnet;
    RequestQueue& queue = manager->queue;
    const auto submit = [&queue](PendingRequest&& pending)
    {
        queue.Push(static_cast<PendingRequest&&>(pending));
    };
    submit(impl_UniquePtrFactory_Create_2(request));
    return Handle(request != nullptr ? &request->source : nullptr);
}
}   // namespace f4m_142600ef0

// @f4 0x142600fd0
// ?ListUnacceptedLegalDocuments@Legal@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@W4Country@2@_NAEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@
namespace f4m_142600fe0 {
// src: reasoned names from the request allocation and submission.
extern void* (*impl_Memory_s_allocator)(size_t);

// src: registered Handle constructor parameter.
struct Source
{
    void* state;
};

// src: registered constructor symbol.
class Handle
{
public:
    explicit Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

struct RequestOptions { RequestOptions() {} };
struct RequestContext {};

struct RequestContextRef
{
    RequestContext* context;
};

class Request_FUN_14264e5f0
{
public:
    Request_FUN_14264e5f0(const char* name, const RequestOptions& options, unsigned int id, bool flag,
                 const RequestContextRef& context, void* callback);

    std::aligned_storage<0x120, 8>::type requestState;
    Source source;
    std::aligned_storage<0x50, 8>::type responseState;
};

struct PendingRequest
{
    explicit PendingRequest(Request_FUN_14264e5f0* request);
    PendingRequest(PendingRequest&& other);
    ~PendingRequest() {}
    Request_FUN_14264e5f0* request;
    void (*destroy)(Request_FUN_14264e5f0* request);

private:
    PendingRequest(const PendingRequest& other);
};

PendingRequest impl_UniquePtrFactory_Create_2(Request_FUN_14264e5f0* request);

class RequestQueue
{
public:
    virtual void Push(PendingRequest&& request);
};

struct RequestManager
{
    std::aligned_storage<0x10, 8>::type state;
    RequestQueue queue;
    std::aligned_storage<0x398, 8>::type serviceState;
    RequestContext context;
};

extern RequestManager* bnet_g_bnet;

// src: reasoned request creation and submission.
Handle bnet_Legal_ListUnacceptedLegalDocuments(const char* name, unsigned int id, bool flag, void* callback)
{
    RequestContextRef context = { &bnet_g_bnet->context };
    Request_FUN_14264e5f0* request = new (impl_Memory_s_allocator(sizeof(Request_FUN_14264e5f0))) Request_FUN_14264e5f0(name, RequestOptions(), id, flag, context, callback);
    // Q14: Capture the manager before constructing the queue argument.
    RequestManager* manager = bnet_g_bnet;
    RequestQueue& queue = manager->queue;
    const auto submit = [&queue](PendingRequest&& pending) {
        queue.Push(static_cast<PendingRequest&&>(pending));
    };
    submit(impl_UniquePtrFactory_Create_2(request));
    return Handle(request ? &request->source : nullptr);
}
}   // namespace f4m_142600fe0

// @f4 0x1426010c0
// ?ListUnacceptedLegalDocuments@Legal@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@W4Language@2@AEBVDocumentFormat@12@W4Country@2@_NAEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V
namespace f4m_1426010d0 {
void operator delete(void*, void*) throw();

// src: Handle constructor signature
struct Source
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
};

class Handle
{
public:
    explicit Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

// src: reasoned names from the construction and registration sequence
struct RequestOptions
{
};

struct CallbackRegistry
{
    void* state;
};

struct RequestContext
{
    CallbackRegistry* callbacks;
};

struct RequestData;

struct RequestFlow_FUN_14264e830
{
    RequestFlow_FUN_14264e830(const RequestData* request, const RequestOptions& options, unsigned int count,
                const void* extra, unsigned int flags, bool enabled, const RequestContext& context, const void* callback);

    static void* operator new(size_t size, void* storage) throw();

    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknownA0;
    uintptr_t unknownA8;
    uintptr_t unknownB0;
    uintptr_t unknownB8;
    uintptr_t unknownC0;
    uintptr_t unknownC8;
    uintptr_t unknownD0;
    uintptr_t unknownD8;
    uintptr_t unknownE0;
    uintptr_t unknownE8;
    uintptr_t unknownF0;
    uintptr_t unknownF8;
    uintptr_t unknown100;
    uintptr_t unknown108;
    uintptr_t unknown110;
    uintptr_t unknown118;
    Source source;
};

typedef RequestFlow_FUN_14264e830 RequestFlow;

class FlowQueue;

struct FlowOwner_FUN_1425aed20
{
    explicit FlowOwner_FUN_1425aed20(RequestFlow* flow);
    void Enqueue(FlowQueue& queue) const;
    RequestFlow* flow;
};

typedef FlowOwner_FUN_1425aed20 FlowOwner;

class FlowQueue
{
public:
    virtual void Submit(const FlowOwner& flow);
};

inline void FlowOwner::Enqueue(FlowQueue& queue) const
{
    queue.Submit(*this);
}

struct RequestManager
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    FlowQueue queue;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknownA0;
    uintptr_t unknownA8;
    uintptr_t unknownB0;
    uintptr_t unknownB8;
    uintptr_t unknownC0;
    uintptr_t unknownC8;
    uintptr_t unknownD0;
    uintptr_t unknownD8;
    uintptr_t unknownE0;
    uintptr_t unknownE8;
    uintptr_t unknownF0;
    uintptr_t unknownF8;
    uintptr_t unknown100;
    uintptr_t unknown108;
    uintptr_t unknown110;
    uintptr_t unknown118;
    uintptr_t unknown120;
    uintptr_t unknown128;
    uintptr_t unknown130;
    uintptr_t unknown138;
    uintptr_t unknown140;
    uintptr_t unknown148;
    uintptr_t unknown150;
    uintptr_t unknown158;
    uintptr_t unknown160;
    uintptr_t unknown168;
    uintptr_t unknown170;
    uintptr_t unknown178;
    uintptr_t unknown180;
    uintptr_t unknown188;
    uintptr_t unknown190;
    uintptr_t unknown198;
    uintptr_t unknown1A0;
    uintptr_t unknown1A8;
    uintptr_t unknown1B0;
    uintptr_t unknown1B8;
    uintptr_t unknown1C0;
    uintptr_t unknown1C8;
    uintptr_t unknown1D0;
    uintptr_t unknown1D8;
    uintptr_t unknown1E0;
    uintptr_t unknown1E8;
    uintptr_t unknown1F0;
    uintptr_t unknown1F8;
    uintptr_t unknown200;
    uintptr_t unknown208;
    uintptr_t unknown210;
    uintptr_t unknown218;
    uintptr_t unknown220;
    uintptr_t unknown228;
    uintptr_t unknown230;
    uintptr_t unknown238;
    uintptr_t unknown240;
    uintptr_t unknown248;
    uintptr_t unknown250;
    uintptr_t unknown258;
    uintptr_t unknown260;
    uintptr_t unknown268;
    uintptr_t unknown270;
    uintptr_t unknown278;
    uintptr_t unknown280;
    uintptr_t unknown288;
    uintptr_t unknown290;
    uintptr_t unknown298;
    uintptr_t unknown2A0;
    uintptr_t unknown2A8;
    uintptr_t unknown2B0;
    uintptr_t unknown2B8;
    uintptr_t unknown2C0;
    uintptr_t unknown2C8;
    uintptr_t unknown2D0;
    uintptr_t unknown2D8;
    uintptr_t unknown2E0;
    uintptr_t unknown2E8;
    uintptr_t unknown2F0;
    uintptr_t unknown2F8;
    uintptr_t unknown300;
    uintptr_t unknown308;
    uintptr_t unknown310;
    uintptr_t unknown318;
    uintptr_t unknown320;
    uintptr_t unknown328;
    uintptr_t unknown330;
    uintptr_t unknown338;
    uintptr_t unknown340;
    uintptr_t unknown348;
    uintptr_t unknown350;
    uintptr_t unknown358;
    uintptr_t unknown360;
    uintptr_t unknown368;
    uintptr_t unknown370;
    uintptr_t unknown378;
    uintptr_t unknown380;
    uintptr_t unknown388;
    uintptr_t unknown390;
    uintptr_t unknown398;
    uintptr_t unknown3A0;
    uintptr_t unknown3A8;
    CallbackRegistry callbacks;
};

extern RequestManager* bnet_g_bnet;
extern void* (*impl_Memory_s_allocator)(size_t size);

inline void* RequestFlow::operator new(size_t, void* storage) throw()
{
    return storage;
}

// bnet_Legal_ListUnacceptedLegalDocuments_2: the overload of 0x1426011d0 that also hands an extra argument to the request flow.
// src: reasoned implementation of request flow creation and registration
Handle bnet_Legal_ListUnacceptedLegalDocuments_2(const RequestData* request, unsigned int count, const void* extra, unsigned int flags,
                     bool enabled, const void* callback)
{
    RequestContext context = {&bnet_g_bnet->callbacks};
    RequestOptions options;
    void* storage = impl_Memory_s_allocator(sizeof(RequestFlow));
    RequestFlow* flow = new (storage) RequestFlow(request, options, count, extra, flags, enabled, context, callback);

    RequestManager* manager = bnet_g_bnet;
    FlowOwner(flow).Enqueue(manager->queue);

    return Handle(flow ? &flow->source : 0);
}
}   // namespace f4m_1426010d0

// @f4 0x1426011c0
// ?ListUnacceptedLegalDocuments@Legal@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@W4Language@2@W4Country@2@_NAEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalD
namespace f4m_1426011d0 {
void operator delete(void*, void*) throw();

// src: Handle constructor signature
struct Source
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
};

class Handle
{
public:
    explicit Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

// src: reasoned names from the construction and registration sequence
struct RequestOptions
{
};

struct CallbackRegistry
{
    void* state;
};

struct RequestContext
{
    CallbackRegistry* callbacks;
};

struct RequestData;

struct RequestFlow_FUN_14264ea90
{
    RequestFlow_FUN_14264ea90(const RequestData* request, const RequestOptions& options, unsigned int count,
                unsigned int flags, bool enabled, const RequestContext& context, const void* callback);

    static void* operator new(size_t size, void* storage) throw();

    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknownA0;
    uintptr_t unknownA8;
    uintptr_t unknownB0;
    uintptr_t unknownB8;
    uintptr_t unknownC0;
    uintptr_t unknownC8;
    uintptr_t unknownD0;
    uintptr_t unknownD8;
    uintptr_t unknownE0;
    uintptr_t unknownE8;
    uintptr_t unknownF0;
    uintptr_t unknownF8;
    uintptr_t unknown100;
    uintptr_t unknown108;
    uintptr_t unknown110;
    uintptr_t unknown118;
    Source source;
};

typedef RequestFlow_FUN_14264ea90 RequestFlow;

class FlowQueue;

struct FlowOwner_FUN_1425aed20
{
    explicit FlowOwner_FUN_1425aed20(RequestFlow* flow);
    void Enqueue(FlowQueue& queue) const;
    RequestFlow* flow;
};

typedef FlowOwner_FUN_1425aed20 FlowOwner;

class FlowQueue
{
public:
    virtual void Submit(const FlowOwner& flow);
};

inline void FlowOwner::Enqueue(FlowQueue& queue) const
{
    queue.Submit(*this);
}

struct RequestManager
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    FlowQueue queue;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknownA0;
    uintptr_t unknownA8;
    uintptr_t unknownB0;
    uintptr_t unknownB8;
    uintptr_t unknownC0;
    uintptr_t unknownC8;
    uintptr_t unknownD0;
    uintptr_t unknownD8;
    uintptr_t unknownE0;
    uintptr_t unknownE8;
    uintptr_t unknownF0;
    uintptr_t unknownF8;
    uintptr_t unknown100;
    uintptr_t unknown108;
    uintptr_t unknown110;
    uintptr_t unknown118;
    uintptr_t unknown120;
    uintptr_t unknown128;
    uintptr_t unknown130;
    uintptr_t unknown138;
    uintptr_t unknown140;
    uintptr_t unknown148;
    uintptr_t unknown150;
    uintptr_t unknown158;
    uintptr_t unknown160;
    uintptr_t unknown168;
    uintptr_t unknown170;
    uintptr_t unknown178;
    uintptr_t unknown180;
    uintptr_t unknown188;
    uintptr_t unknown190;
    uintptr_t unknown198;
    uintptr_t unknown1A0;
    uintptr_t unknown1A8;
    uintptr_t unknown1B0;
    uintptr_t unknown1B8;
    uintptr_t unknown1C0;
    uintptr_t unknown1C8;
    uintptr_t unknown1D0;
    uintptr_t unknown1D8;
    uintptr_t unknown1E0;
    uintptr_t unknown1E8;
    uintptr_t unknown1F0;
    uintptr_t unknown1F8;
    uintptr_t unknown200;
    uintptr_t unknown208;
    uintptr_t unknown210;
    uintptr_t unknown218;
    uintptr_t unknown220;
    uintptr_t unknown228;
    uintptr_t unknown230;
    uintptr_t unknown238;
    uintptr_t unknown240;
    uintptr_t unknown248;
    uintptr_t unknown250;
    uintptr_t unknown258;
    uintptr_t unknown260;
    uintptr_t unknown268;
    uintptr_t unknown270;
    uintptr_t unknown278;
    uintptr_t unknown280;
    uintptr_t unknown288;
    uintptr_t unknown290;
    uintptr_t unknown298;
    uintptr_t unknown2A0;
    uintptr_t unknown2A8;
    uintptr_t unknown2B0;
    uintptr_t unknown2B8;
    uintptr_t unknown2C0;
    uintptr_t unknown2C8;
    uintptr_t unknown2D0;
    uintptr_t unknown2D8;
    uintptr_t unknown2E0;
    uintptr_t unknown2E8;
    uintptr_t unknown2F0;
    uintptr_t unknown2F8;
    uintptr_t unknown300;
    uintptr_t unknown308;
    uintptr_t unknown310;
    uintptr_t unknown318;
    uintptr_t unknown320;
    uintptr_t unknown328;
    uintptr_t unknown330;
    uintptr_t unknown338;
    uintptr_t unknown340;
    uintptr_t unknown348;
    uintptr_t unknown350;
    uintptr_t unknown358;
    uintptr_t unknown360;
    uintptr_t unknown368;
    uintptr_t unknown370;
    uintptr_t unknown378;
    uintptr_t unknown380;
    uintptr_t unknown388;
    uintptr_t unknown390;
    uintptr_t unknown398;
    uintptr_t unknown3A0;
    uintptr_t unknown3A8;
    CallbackRegistry callbacks;
};

extern RequestManager* bnet_g_bnet;
extern void* (*impl_Memory_s_allocator)(size_t size);

inline void* RequestFlow::operator new(size_t, void* storage) throw()
{
    return storage;
}

// src: reasoned implementation of request flow creation and registration
Handle bnet_Legal_ListUnacceptedLegalDocuments_3(const RequestData* request, unsigned int count, unsigned int flags,
                     bool enabled, const void* callback)
{
    RequestContext context = {&bnet_g_bnet->callbacks};
    RequestOptions options;
    void* storage = impl_Memory_s_allocator(sizeof(RequestFlow));
    RequestFlow* flow = new (storage) RequestFlow(request, options, count, flags, enabled, context, callback);

    RequestManager* manager = bnet_g_bnet;
    FlowOwner(flow).Enqueue(manager->queue);

    return Handle(flow ? &flow->source : 0);
}
}   // namespace f4m_1426011d0
