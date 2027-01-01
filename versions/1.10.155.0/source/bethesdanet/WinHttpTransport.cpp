#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <string.h>
#include <new>
#include <stdint.h>
#include <vector>
#include <windows.h>
#include <winhttp.h>
#include <stdarg.h>
#include <cstdint>
#include <cstdarg>

// @f4 0x1426b6660
// ??$LogResponse@$0BPKA@$0BPKA@@HttpTransport@bnet@@IEAAXAEBVHttpResponse@1@PEBDAEBV?$FixedVector@E$0BPKA@$00V?$StdAllocator@E@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426b6670 {
struct StringSource_1426b6670 {
    const char* text;             
    const char* fallbackText;     
    uint64_t unk10;               
    uint64_t unk18;               
    char inlineBuffer[1];         
};

struct StringView_1426b6670 {
    const char* text;
    uint64_t length;
};

void bnet_HttpTransport_LogResponse(void* a, void* b, void* c, StringView_1426b6670* view);

void bnet_HttpTransport_LogResponse_2(void* a, void* b, void* c, StringSource_1426b6670* source)
{
    StringView_1426b6670 view;
    StringView_1426b6670 copy;
    uint64_t length = source->unk18;
    const char* text = source->text;
    if (text == source->fallbackText)
        text = (const char*)&source->inlineBuffer;
    view.text = text;
    view.length = length;
    copy = view;
    bnet_HttpTransport_LogResponse(a, b, c, &copy);
}
}   // namespace f4m_1426b6670

// @f4 0x1426b6750
// ??0?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEB_W@Z
namespace f4m_1426b6760 {
struct Storage_1426b6760
{
    Storage_1426b6760() { memset(this, 0, offsetof(Storage_1426b6760, owned) + sizeof(owned)); current = begin; }
    ~Storage_1426b6760();

    char* begin;        // 0x00
    char* current;      // 0x08
    char* limit;        // 0x10
    char* end;          // 0x18
    bool owned;         // 0x20
};

struct Buffer_1426b6760
{
    Buffer_1426b6760(const char* string);

    Storage_1426b6760 storage;
};

size_t impl_StringUtil_CodePointLength(const char* string);
void impl_FixedString_Set(Buffer_1426b6760* buffer, const char* data, size_t size);

Buffer_1426b6760::Buffer_1426b6760(const char* string)
{
    impl_FixedString_Set(this, string, impl_StringUtil_CodePointLength(string) + 1);
}
}   // namespace f4m_1426b6760

// @f4 0x1426b67f0
// ??0?$FixedString@_W$0IA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEB_W_K@Z
namespace f4m_1426b6800 {
void detail_FixedString_Append(void* self);

struct Buffer_1426b6800
{
    void* first;
    void* last;
    void* end;
    Buffer_1426b6800() : first(0), last(0), end(0) {}
    ~Buffer_1426b6800();
};

struct Obj_1426b6800
{
    Buffer_1426b6800 buffer;
    void* extra;
    short flags;
    Obj_1426b6800();
};

Obj_1426b6800::Obj_1426b6800() : extra(0), flags(0)
{
    buffer.last = buffer.first;
    detail_FixedString_Append(this);
}
}   // namespace f4m_1426b6800

// @f4 0x1426b68a0
// ??0?$FixedWString@$0IA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@PEB_W_K@Z
namespace f4m_1426b68b0 {
void detail_FixedString_Append(void* self);

struct Buffer_1426b68b0
{
    void* first;
    void* last;
    void* end;
    Buffer_1426b68b0() : first(0), last(0), end(0) {}
    ~Buffer_1426b68b0();
};

struct Obj_1426b68b0
{
    Buffer_1426b68b0 buffer;
    void* extra;
    short flags;
    Obj_1426b68b0();
};

Obj_1426b68b0::Obj_1426b68b0() : extra(0), flags(0)
{
    buffer.last = buffer.first;
    detail_FixedString_Append(this);
}
}   // namespace f4m_1426b68b0

// @f4 0x1426b6910
// ??0HttpTransport@bnet@@QEAA@$$QEAV?$UniquePtr@VBaseHttpRequest@bnet@@@1@AEBVOnOperationCompleted@1@V?$Optional@V?$duration@_JU?$ratio@$00$0DOI@@std@@@chrono@std@@$00@1@@Z
namespace f4m_1426b6920 {
namespace bnet_Job_ctor {
    struct Base { Base(); virtual ~Base(); void* unk08; void* unk10; };
}
namespace impl_Observable_ctor {
    struct Obs { Obs(); virtual ~Obs(); void* ptr; void* unk10; void* unk18; void* unk20; };
}

struct OptionalNumber {
    unsigned value;
    bool flag;

    OptionalNumber() : flag(false) {}
    ~OptionalNumber();
};

// Takes the client over from the caller.
struct ClientPtr {
    void* p0;
    void* p1;

    ClientPtr(ClientPtr&& other) : p0(other.p0), p1(other.p1)
    {
        other.p0 = 0;
        other.p1 = 0;
    }
    ~ClientPtr();
};

struct Src3 { void* p0; };

struct OptionalPointer {
    void* p0;
    bool flag;

    OptionalPointer(const OptionalPointer& other)
    {
        flag = other.flag;
        if (other.flag)
            p0 = other.p0;
    }
    ~OptionalPointer() { if (flag) flag = false; }
};

typedef void (*PFN)(void*, void*);

namespace bnet_HttpTransport_ctor {
struct HttpTransport : bnet_Job_ctor::Base, impl_Observable_ctor::Obs {
    OptionalNumber m_number;
    ClientPtr m_client;
    void* m_b0;
    bool m_f1;
    OptionalPointer m_c0;

    HttpTransport(ClientPtr*, Src3*, OptionalPointer);
    virtual ~HttpTransport();
};
}

// src: RTTI -- bnet::HttpTransport vftables at 0x14306ea78 (Job) and
bnet_HttpTransport_ctor::HttpTransport::HttpTransport(ClientPtr* a2, Src3* a3, OptionalPointer a4)
    : m_client(static_cast<ClientPtr&&>(*a2)), m_b0(a3->p0), m_f1(false), m_c0(a4)
{
    void* p = m_client.p0;
    PFN* vt = *(PFN**)p;
    vt[8](p, ptr);
}
}   // namespace f4m_1426b6920

// @f4 0x1426b69e0
// ??0WinHttpTransport@bnet@@QEAA@$$QEAV?$UniquePtr@VBaseHttpRequest@bnet@@@1@AEBVOnOperationCompleted@1@V?$Optional@V?$duration@_JU?$ratio@$00$0DOI@@std@@@chrono@std@@$00@1@@Z
namespace f4m_1426b69f0 {
struct OptionalTimeout
{
    int64_t duration;
    uint8_t hasValue;

    ~OptionalTimeout()
    {
        if (hasValue != 0)
            hasValue = 0;
    }
};

struct OptionalRaw
{
    int64_t duration;
    uint8_t hasValue;
};

extern char DAT_14306ead0[];
extern char DAT_14306eb08[];

void bnet_HttpTransport_ctor(void*, void*, void*, void*);

void* bnet_WinHttpTransport_ctor(void* self, void* request, void* onOperationCompleted, OptionalTimeout timeout)
{
    OptionalRaw accum;
    accum.hasValue = timeout.hasValue;
    if (accum.hasValue != 0)
        accum.duration = timeout.duration;

    bnet_HttpTransport_ctor(self, request, onOperationCompleted, &accum);

    ((void**)self)[0] = &DAT_14306ead0;
    *(void**)((uint8_t*)self + 0x18) = &DAT_14306eb08;

    int zero = 0;
    *(uint64_t*)((uint8_t*)self + 0x78) = 0;
    _InterlockedExchange((long*)((uint8_t*)self + 0x80), zero);
    *((uint8_t*)self + 0x84) = 0;
    _InterlockedExchange((long*)((uint8_t*)self + 0x88), zero);
    _InterlockedExchange((long*)((uint8_t*)self + 0x8c), zero);
    *(uint32_t*)((uint8_t*)self + 0x90) = 0;
    *(uint64_t*)((uint8_t*)self + 0x98) = 0;
    *(uint64_t*)((uint8_t*)self + 0xa0) = 0;
    *(uint64_t*)((uint8_t*)self + 0xa8) = 0;
    *(uint64_t*)((uint8_t*)self + 0xb0) = 0;
    *(uint64_t*)((uint8_t*)self + 0x1058) = 0;
    *(uint64_t*)((uint8_t*)self + 0x1060) = 0;
    *(uint64_t*)((uint8_t*)self + 0x1068) = 0;
    *(uint64_t*)((uint8_t*)self + 0x1070) = 0;
    *(uint64_t*)((uint8_t*)self + 0x3018) = 0;
    *(uint64_t*)((uint8_t*)self + 0x3020) = 0xa2;
    *(uint32_t*)((uint8_t*)self + 0x3028) = 0xffffffff;

    return self;
}
}   // namespace f4m_1426b69f0

// @f4 0x1426b6ad0
// ??1?$FixedString@$0KA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1426b6ae0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426b6ae0

// @f4 0x1426b6b00
// ??1?$FixedString@D$0KA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_1426b6b10 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426b6b10

// @f4 0x1426b6b30
// ??1?$FixedVector@D$0PKA@$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1426b6b40 {
struct OwnedBlock
{
    void* data;       
    void* end;        
    void* unk10;      
    void* capacity;   
};

extern void (*DAT_1465a34c0)(void*);

void impl_FixedVector_dtor(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_1426b6b40

// @f4 0x1426b6b80
// ??1?$FixedVector@E$0BPKA@$00V?$StdAllocator@E@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1426b6b90 {
extern void (*DAT_1465a34c0)(void*);

struct Buffer
{
    char* begin;
    char* end;
    char* capacityEnd;
    size_t position;
};

void impl_FixedVector_dtor_2(Buffer* buffer)
{
    if (buffer->begin != buffer->end)
        buffer->end = buffer->begin;
    buffer->position = 0;
    if (buffer->begin)
    {
        DAT_1465a34c0(buffer->begin);
        buffer->begin = 0;
        buffer->end = 0;
        buffer->capacityEnd = 0;
    }
}
}   // namespace f4m_1426b6b90

// @f4 0x1426b6bd0
// ??1?$FixedVector@E$0PKA@$00V?$StdAllocator@E@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1426b6be0 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void impl_FixedVector_dtor_3(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace f4m_1426b6be0

// @f4 0x1426b6c20
// ??1HttpResponse@bnet@@QEAA@XZ
namespace f4m_1426b6c30 {
extern void (*DAT_1465a34c0)(void* pBlock);
void impl_Array_dtor(void* pObject);

struct ChannelSet
{
    void* pFirst;

    ~ChannelSet() { impl_Array_dtor(this); }
};

struct BlockArray
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;

    ~BlockArray()
    {
        if (pBegin)
        {
            DAT_1465a34c0(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCapacity = 0;
        }
    }
};

struct PendingList
{
    char* pBegin;
    char* pEnd;
    char* pCapacity;
    uint64_t ulCount;

    ~PendingList()
    {
        if (pBegin != pEnd)
            pEnd = pBegin;
        ulCount = 0;
        if (pBegin)
        {
            DAT_1465a34c0(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCapacity = 0;
        }
    }
};

struct ChannelBlock
{
    BlockArray kBlocks;
    uint8_t ucData[0x17b8 - sizeof(BlockArray)];
    ChannelSet kChannels;
};

class bnet_HttpResponse_dtor
{
public:
    ~bnet_HttpResponse_dtor();

    uint8_t ucHeader[0x230];
    PendingList kPending;
    uint8_t ucMiddle[0x650 - 0x230 - sizeof(PendingList)];
    ChannelBlock kBlock;
};

bnet_HttpResponse_dtor::~bnet_HttpResponse_dtor()
{
}
}   // namespace f4m_1426b6c30

// @f4 0x1426b6cd0
// ??1HttpTransport@bnet@@UEAA@XZ
namespace f4m_1426b6ce0 {
extern char DAT_14306ea78[],DAT_14306eab0[],DAT_14304dc58[],DAT_14304dad0[];
extern void impl_Observable_Destroy(void*);
extern void bnet_Job_dtor(void*);
struct TransportState {unsigned __int64 field00,field08,field10,field18,field20; long active;};
extern TransportState* bnet_HttpTransport_GetDataMapHeap(void*);
struct JobStorage {void* vtable; unsigned __int64 field08,field10; ~JobStorage(){bnet_Job_dtor(this);}};
struct AsyncStorage {void* vtable; ~AsyncStorage(){vtable=DAT_14304dad0;}};
struct ObservableStorage:AsyncStorage {unsigned __int64 field08,field10,field18,field20; ~ObservableStorage(){vtable=DAT_14304dc58;impl_Observable_Destroy(this);}};
struct ActiveFlag {bool active; ~ActiveFlag(){if(active)active=false;}};
struct CallbackHandle {void* pointer; void(*destroy)(void*); ~CallbackHandle(){if(destroy)destroy(pointer);pointer=0;}};
class bnet_HttpTransport_dtor:public JobStorage {public:ObservableStorage operation; unsigned field40; ActiveFlag observerActive; CallbackHandle callback; unsigned __int64 field58; bool registered; unsigned __int64 field68; ActiveFlag requestActive; ~bnet_HttpTransport_dtor();};
// src: RTTI HttpTransport destructor, 0x1426b6ce0
bnet_HttpTransport_dtor::~bnet_HttpTransport_dtor(){vtable=DAT_14306ea78;operation.vtable=DAT_14306eab0;if(registered){_InterlockedExchange(&bnet_HttpTransport_GetDataMapHeap(this)->active,0);registered=false;}}
}   // namespace f4m_1426b6ce0

// @f4 0x1426b6d80
// ??1WinHttpTransport@bnet@@UEAA@XZ
namespace f4m_1426b6d90 {
extern char DAT_14306ead0[],DAT_14306eb08[];
extern void impl_Observable_Destroy(void*);
extern void bnet_HttpTransport_dtor(void*);
extern void (*DAT_1465a34c0)(void*);
struct OperationView {void* vtable; unsigned __int64 field08,field10,field18,field20;};
struct HttpStorage {void* vtable;unsigned __int64 field08,field10;OperationView operation;unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; ~HttpStorage(){bnet_HttpTransport_dtor(this);}};
struct ByteBuffer {char* begin;char* end;char* capacity;unsigned __int64 count;~ByteBuffer(){if(begin!=end)end=begin;count=0;if(begin){DAT_1465a34c0(begin);begin=0;end=0;capacity=0;}}};
class bnet_WinHttpTransport_dtor:public HttpStorage {public:ByteBuffer incoming;char transferBuffer[4000];ByteBuffer outgoing;~bnet_WinHttpTransport_dtor();};
// src: RTTI WinHttpTransport destructor, 0x1426b6d90
bnet_WinHttpTransport_dtor::~bnet_WinHttpTransport_dtor(){vtable=DAT_14306ead0;operation.vtable=DAT_14306eb08;impl_Observable_Destroy(&operation);}
}   // namespace f4m_1426b6d90

// @f4 0x1426b6e50
// ??4?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEB_W@Z
namespace f4m_1426b6e60 {
__int64 impl_StringUtil_CodePointLength(const void* apString);
void impl_FixedString_Set(void* apThis, const void* apString, __int64 aiLength);

void* impl_FixedString_op_assign(void* apThis, const void* apString)
{
	impl_FixedString_Set(apThis, apString, impl_StringUtil_CodePointLength(apString) + 1);
	return apThis;
}
}   // namespace f4m_1426b6e60

// @f4 0x1426b6ec0
// ??_GHttpTransport@bnet@@UEAAPEAXI@Z
namespace f4m_1426b6ed0 {
void bnet_HttpTransport_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426b6ec0(void* apArg1, int apArg2)
{
    bnet_HttpTransport_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426b6ed0

// @f4 0x1426b6ef0
// ??_GWinHttpTransport@bnet@@UEAAPEAXI@Z
namespace f4m_1426b6f00 {
void bnet_WinHttpTransport_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426b6ef0(void* apArg1, int apArg2)
{
    bnet_WinHttpTransport_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426b6f00

// @f4 0x1426b6f20
// ?AbortRequest@WinHttpTransport@bnet@@AEAAXXZ
namespace f4m_1426b6f30 {
extern "C" __declspec(dllimport) int __stdcall WinHttpCloseHandle(void* handle);
extern "C" __declspec(dllimport) uint32_t __stdcall GetLastError();

struct Cls_1426b6f30 {
    uint8_t unk00[0x78];
    void* handle;
    volatile long flag80;
    uint8_t unk84[0x8];
    volatile long flag8c;
    uint32_t err90;
};

extern "C" void bnet_WinHttpTransport_AbortRequest(Cls_1426b6f30* self)
{
    if (self->handle == nullptr) {
        return;
    }
    long prev = _InterlockedExchange(&self->flag80, 1);
    if (prev != 0) {
        return;
    }
    if (WinHttpCloseHandle(self->handle)) {
        return;
    }
    uint32_t err = GetLastError();
    if (self->err90 == 0 && err != 0) {
        self->err90 = err;
        bnet_WinHttpTransport_AbortRequest(self);
    }
    _InterlockedExchange(&self->flag8c, 0);
}
}   // namespace f4m_1426b6f30

// @f4 0x1426b7110
// ?AddHeaders@WinHttpTransport@bnet@@AEAA_NXZ
namespace f4m_1426b7120 {
struct HttpHeader_1426b6fa0 { char data[0x2040]; };

struct HeaderList_1426b6fa0 {
    HttpHeader_1426b6fa0* heapData;
    HttpHeader_1426b6fa0* heapEnd;
    unsigned long long pad10;
    unsigned long long count;
    HttpHeader_1426b6fa0 inlineData[1];

    HttpHeader_1426b6fa0* begin() { return heapData != heapEnd ? heapData : inlineData; }
    HttpHeader_1426b6fa0* end() { return heapData != heapEnd ? heapData + count : inlineData + count; }
};

struct Request_1426b6fa0 {
    char pad[0x1198];
    HeaderList_1426b6fa0 headers;
};

struct WinHttpTransport_1426b6fa0 {
    char pad[0x48];
    Request_1426b6fa0* request;
};

bool WinHttpTransport_AddHeader(WinHttpTransport_1426b6fa0* transport, const HttpHeader_1426b6fa0* header);

bool bnet_WinHttpTransport_AddHeaders(WinHttpTransport_1426b6fa0* transport)
{
    HeaderList_1426b6fa0* list = &transport->request->headers;
    HttpHeader_1426b6fa0* it = list->begin();
    HttpHeader_1426b6fa0* end = list->end();
    for (; it != end; ++it) {
        if (!WinHttpTransport_AddHeader(transport, it))
            return false;
    }
    return true;
}
}   // namespace f4m_1426b7120

// @f4 0x1426b71f0
// ?CheckAcquireDataMapHeap@HttpTransport@bnet@@IEAA_NXZ
namespace f4m_1426b7200 {
// Tries to take the shared lock (state from bnet_HttpTransport_GetDataMapHeap, flag at +0x28) once: on success the state records the
// current holder (+0x20 = +0x10). Returns whether this object holds it (remembered at +0x60). Real names unknown.

struct SharedState1426b7200
{
    bool TryLock() { return _InterlockedExchange(&locked, 1) == 0; }

    char unk00[0x10];
    void* current;        // 10
    char unk18[0x20 - 0x18];
    void* holder;         // 20
    long locked;          // 28
};

SharedState1426b7200* bnet_HttpTransport_GetDataMapHeap();

struct Locker1426b7200
{
    bool TryAcquire();

    char unk00[0x60];
    bool acquired;   // 60
};

bool Locker1426b7200::TryAcquire()
{
    if (!acquired) {
        acquired = bnet_HttpTransport_GetDataMapHeap()->TryLock();
        if (acquired) {
            SharedState1426b7200* state = bnet_HttpTransport_GetDataMapHeap();
            state->holder = state->current;
        }
    }
    return acquired;
}
}   // namespace f4m_1426b7200

// @f4 0x1426b7510
// ?DoAbort@WinHttpTransport@bnet@@MEAAXXZ
namespace f4m_1426b7520 {
extern "C" void* imp_WinHttpCloseHandle;
extern "C" void* imp_GetLastError;
extern "C" void bnet_WinHttpTransport_AbortRequest(void* self);

struct Cls_1426b7520 {
    uint8_t unk00[0x78];
    void* handle;
    volatile long unk80;
    uint8_t unk84[8];
    volatile long unk8c;
    uint32_t unk90;
};

extern "C" void bnet_WinHttpTransport_DoAbort(Cls_1426b7520* self)
{
    if (self->handle != nullptr) {
        long old = _InterlockedExchange(&self->unk80, 1);
        if (old == 0) {
            typedef int(__stdcall* CloseFn)(void*);
            int ok = reinterpret_cast<CloseFn>(imp_WinHttpCloseHandle)(self->handle);
            if (ok != 0) {
                return;
                _InterlockedExchange(&self->unk8c, 0);
            }
            typedef uint32_t(__stdcall* ErrFn)();
            uint32_t err = reinterpret_cast<ErrFn>(imp_GetLastError)();
            if (self->unk90 == 0 && err != 0) {
                self->unk90 = err;
                bnet_WinHttpTransport_AbortRequest(self);
            }
            _InterlockedExchange(&self->unk8c, 0);
        }
    }
}
}   // namespace f4m_1426b7520

// @f4 0x1426b7570
// ?DoIsCompleted@WinHttpTransport@bnet@@MEBA_NXZ
namespace f4m_1426b7580 {
uint32_t bnet_WinHttpTransport_DoIsCompleted(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x84);
}
}   // namespace f4m_1426b7580

// @f4 0x1426b78f0
// ?DoStart@WinHttpTransport@bnet@@MEAAXXZ
namespace f4m_1426b7900 {
namespace bnet {

// src: RTTI
class BaseHttpRequest {
public:
    virtual void UnmappedVirtual0();
    virtual void UnmappedVirtual1();
    virtual void UnmappedVirtual2();
    virtual void UnmappedVirtual3();
    virtual void UnmappedVirtual4();
    virtual const char* GetSetupErrorDetails(int first, int second); // src: setup error message
    virtual void UnmappedVirtual6();
    virtual void UnmappedVirtual7();
    virtual void UnmappedVirtual8();
    virtual void UnmappedVirtual9();
    virtual void UnmappedVirtual10();
    virtual const wchar_t* GetRequestTarget(); // src: setup error message

    // Unmapped request state.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    int method; // src: request label lookup
};

// src: RTTI
class WinHttpTransport {
public:
    virtual void UnmappedVirtual0();
    virtual void StartRequest(); // src: checks setup status before dispatching the request

private:
    int64_t setupError; // src: setup error message
    // Unmapped transport state.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    int64_t dispatchStatus; // src: status saved before dispatch
    uint64_t : 64;
    BaseHttpRequest* request; // src: setup error message
};

} // namespace bnet

extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const wchar_t* const bnet_BaseHttpRequest_METHOD_STR[];

void bnet_HttpTransport_DoStart(bnet::WinHttpTransport* transport);
void bnet_WinHttpTransport_StartRequest(bnet::WinHttpTransport* transport);
const char* bnet_ToString(int64_t error);
void bnet_Logger_Log(int level, const char* format, ...);

void bnet::WinHttpTransport::StartRequest()
{
    bnet_HttpTransport_DoStart(this);
    if (_InterlockedOr64(&setupError, 0) != 0) {
        if (!bnet_Logger_s_logFct || bnet_Logger_s_minSeverity > 1 || bnet_Logger_s_maxDetail < 0) {
            return;
        }
        BaseHttpRequest* currentRequest = request;
        const wchar_t* methodName = bnet_BaseHttpRequest_METHOD_STR[currentRequest->method];
        const int64_t error = _InterlockedOr64(&setupError, 0);
        bnet_Logger_Log(1, "Setup error %s in request [%ls %ls]: %s",
                      bnet_ToString(error), methodName,
                      currentRequest->GetRequestTarget(),
                      currentRequest->GetSetupErrorDetails(0, 0));
    } else {
        dispatchStatus = _InterlockedOr64(&setupError, 0);
        bnet_WinHttpTransport_StartRequest(this);
    }
}
}   // namespace f4m_1426b7900

// @f4 0x1426b7a30
// ?GetChunk@WinHttpTransport@bnet@@AEBAPEBE_K@Z
namespace f4m_1426b7a40 {
class Source_1426b7a40 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual char* Base();  // slot 9
};
struct Object_1426b7a40 {
    char pad00[0x48];
    Source_1426b7a40* source;  // 48
};

// Address of 32 KB page index in the source's memory.
char* bnet_WinHttpTransport_GetChunk(Object_1426b7a40* object, size_t index)
{
    return object->source->Base() + (index << 15);
}
}   // namespace f4m_1426b7a40

// @f4 0x1426b7a50
// ?GetChunkCount@WinHttpTransport@bnet@@AEBA_KXZ
namespace f4m_1426b7a60 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual uint64_t unknown050();
};

struct Container
{
    uint8_t unknown000[0x48];
    Object* object;
};

uint64_t bnet_WinHttpTransport_GetChunkCount(Container* container)
{
    Object* object = container->object;
    uint64_t flags = object->unknown050();
    uint64_t above = (flags & 0x7fff) > 0;
    uint64_t value = object->unknown050();
    return (value >> 0xf) + above;
}
}   // namespace f4m_1426b7a60

// @f4 0x1426b7a90
// ?GetChunkSize@WinHttpTransport@bnet@@AEBA_K_K@Z
namespace f4m_1426b7aa0 {
// Where the data comes from; its eleventh virtual function reports the total size in bytes.
class DataSource {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual void Slot05() throw();
    virtual void Slot06() throw();
    virtual void Slot07() throw();
    virtual void Slot08() throw();
    virtual void Slot09() throw();
    virtual uint64_t GetSize() throw();
};

// The number of 0x8000-byte blocks needed for everything in the source.
static uint64_t CountBlocks(DataSource* source) throw()
{
    return (source->GetSize() >> 15) + ((source->GetSize() & 0x7FFF) > 0 ? 1 : 0);
}

struct BlockReader {
    uint32_t bnet_WinHttpTransport_GetChunkSize(uint64_t block) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    DataSource* source;
};

// The size of the given block: nothing past the end, what is left over for the last block, a full block otherwise.
uint32_t BlockReader::bnet_WinHttpTransport_GetChunkSize(uint64_t block) throw()
{
    uint64_t count = CountBlocks(source);
    if (block >= count) {
        return 0;
    }
    if (block == count - 1) {
        uint32_t rest = static_cast<uint32_t>(source->GetSize()) & 0x7FFF;
        if (rest == 0) {
            rest = 0x8000;
        }
        return rest;
    }
    return 0x8000;
}
}   // namespace f4m_1426b7aa0

// @f4 0x1426b7ce0
// ?GetTimeout@HttpTransport@bnet@@IEBA?AV?$Optional@V?$duration@_JU?$ratio@$00$0DOI@@std@@@chrono@std@@$00@2@XZ
namespace f4m_1426b7cf0 {
struct Source
{
    uint8_t pad0[0x68];
    uint64_t value; // +0x68
    uint8_t hasValue; // +0x70
};

struct Dest
{
    uint64_t value; // +0x0
    uint8_t hasValue; // +0x8
};

struct ZeroCell
{
    volatile int value;
    int a;
    int b;
};

Dest* bnet_HttpTransport_GetTimeout(Source* src, Dest* dst)
{
    ZeroCell cell;
    cell.value = 0;
    dst->hasValue = src->hasValue;
    if (src->hasValue)
    {
        dst->value = src->value;
    }
    return dst;
}
}   // namespace f4m_1426b7cf0

// @f4 0x1426b7db0
// ?OnCompleted@HttpTransport@bnet@@IEAAX$$QEAV?$UniquePtr@VBaseCallback@bnet@@@2@@Z
namespace f4m_1426b7dc0 {
struct Cls_1426b7dc0 {
    void* vtable;
    uint8_t unk08[0x30];
    void* unk38;
    uint8_t unk40[0x18];
    void* unk58;
};

struct Cls_1426b7dc0_arg {
    void* vtable;
};

extern "C" void* bnet_HttpTransport_OnCompleted(Cls_1426b7dc0* self, Cls_1426b7dc0_arg** arg)
{
    void* obj = *reinterpret_cast<void**>(arg);
    void** vtbl = *reinterpret_cast<void***>(obj);
    void* result = reinterpret_cast<void*(*)(void*)>(vtbl[3])(obj);
    self->unk38 = result;
    void* obj2 = *reinterpret_cast<void**>(arg);
    void** vtbl2 = *reinterpret_cast<void***>(obj2);
    void* result2 = reinterpret_cast<void*(*)(void*)>(vtbl2[3])(obj2);
    if (result2 != nullptr) {
        void* obj3 = *reinterpret_cast<void**>(arg);
        void** vtbl3 = *reinterpret_cast<void***>(obj3);
        void* result3 = reinterpret_cast<void*(*)(void*)>(vtbl3[3])(obj3);
        void** selfVtbl = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(void*, void*)>(selfVtbl[4])(self, result3);
    }
    void* p = self->unk58;
    if (p != nullptr) {
        void** vtbl4 = *reinterpret_cast<void***>(p);
        return reinterpret_cast<void*(*)(void*, void*)>(vtbl4[3])(p, arg);
    }
    void* obj4 = *reinterpret_cast<void**>(arg);
    void** vtbl5 = *reinterpret_cast<void***>(obj4);
    return reinterpret_cast<void*(*)(void*)>(vtbl5[1])(obj4);
}
}   // namespace f4m_1426b7dc0

// @f4 0x1426b80c0
// ?OnReadComplete@WinHttpTransport@bnet@@AEAAXK@Z
namespace f4m_1426b80d0 {
extern "C" __declspec(dllimport) int __stdcall WinHttpQueryDataAvailable(void* handle, uint32_t* available);
extern "C" __declspec(dllimport) uint32_t __stdcall GetLastError();
extern "C" void bnet_WinHttpTransport_AbortRequest(void* self);

struct Cls_1426b80d0 {
    uint8_t unk00[0x78];
    void* handle;
    uint8_t unk80[0x10];
    uint32_t lastError;
};

extern "C" void bnet_WinHttpTransport_OnReadComplete(Cls_1426b80d0* self)
{
    if (WinHttpQueryDataAvailable(self->handle, nullptr) == 0) {
        uint32_t err = GetLastError();
        if (self->lastError == 0 && err != 0) {
            self->lastError = err;
            bnet_WinHttpTransport_AbortRequest(self);
        }
    }
}
}   // namespace f4m_1426b80d0

// @f4 0x1426b8320
// ?OnSendRequestComplete@WinHttpTransport@bnet@@AEAAXXZ
namespace f4m_1426b8330 {
extern "C" __declspec(dllimport) int __stdcall WinHttpReceiveResponse(void* request, void* reserved);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
struct Request_1426b8330 {
    char pad00[0x78];
    void* handle;     // 78
    char pad80[0x10];
    uint32_t error;   // 90
};
void bnet_WinHttpTransport_AbortRequest(Request_1426b8330* request);

// Starts receiving the response; on a first failure records the error and reports it (bnet_WinHttpTransport_AbortRequest).
void bnet_WinHttpTransport_OnSendRequestComplete(Request_1426b8330* request)
{
    if (!WinHttpReceiveResponse(request->handle, 0)) {
        unsigned long error = GetLastError();
        if (!request->error && error) {
            request->error = error;
            bnet_WinHttpTransport_AbortRequest(request);
        }
    }
}
}   // namespace f4m_1426b8330

// @f4 0x1426b8380
// ?ReleaseDataMapHeap@HttpTransport@bnet@@IEAAXXZ
namespace f4m_1426b8390 {
uint64_t bnet_HttpTransport_GetDataMapHeap();

void bnet_HttpTransport_ReleaseDataMapHeap(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x60);
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = bnet_HttpTransport_GetDataMapHeap();
    reinterpret_cast<std::atomic<uint32_t>*>(callResult1 + 0x28)->exchange(0);
    *reinterpret_cast<uint8_t*>(arg1 + 0x60) = 0;
    return;
}
}   // namespace f4m_1426b8390

// @f4 0x1426b83f0
// ?Set@?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAXPEB_W@Z
namespace f4m_1426b8400 {
uint64_t impl_StringUtil_CodePointLength(void* source);
uint64_t impl_FixedString_Set(void* object, void* source, uint64_t count);

uint64_t impl_FixedString_Set_2(void* object, void* source)
{
    uint64_t count = impl_StringUtil_CodePointLength(source);
    return impl_FixedString_Set(object, source, count + 1);
}
}   // namespace f4m_1426b8400

// @f4 0x1426b8c20
// ?StatusCallback@WinHttpTransport@bnet@@CAXPEAX_KK0K@Z
namespace f4m_1426b8c30 {
struct Req {
    char pad_00[0x78];
    void* m_handle;
    volatile long m_lock;
    char pad_84[8];
    volatile long m_error;
    char pad_90[0x2f88];
    long long m_total;
    char pad_3020[8];
    long m_received;
};

extern "C" long long bnet_WinHttpTransport_GetChunkSize(Req*, long long);
extern "C" void bnet_WinHttpTransport_OnDataAvailable(Req*, unsigned int);
extern "C" void bnet_WinHttpTransport_OnHeadersAvailable(Req*);
extern "C" void bnet_WinHttpTransport_OnReadComplete(Req*, unsigned int);
extern "C" void bnet_WinHttpTransport_OnRequestError(Req*, void*);
extern "C" void bnet_WinHttpTransport_OnSendRequestComplete(Req*);
extern "C" bool bnet_WinHttpTransport_WriteNextChunk(Req*);

// WinHTTP status callback for an HTTP request: dispatches each status to its handler.
extern "C" void bnet_WinHttpTransport_StatusCallback(void*, Req* request,
                               unsigned int status, void* info,
                               unsigned int infoLength)
{
    if (!request)
        return;

    if (_InterlockedOr(&request->m_lock, 0) != 0 && status != 0x800 && status != 0x200000)
        return;

    switch (status) {
    case 0x40000: bnet_WinHttpTransport_OnDataAvailable(request, *(unsigned int*)info); return;
    case 0x20000: bnet_WinHttpTransport_OnHeadersAvailable(request); return;
    case 0x800:
        if (*(void**)info == request->m_handle) {
            _InterlockedExchange(&request->m_error, 0);
            request->m_handle = 0;
        }
        return;
    case 0x80000: bnet_WinHttpTransport_OnReadComplete(request, infoLength); return;
    case 0x100000:
        request->m_total += bnet_WinHttpTransport_GetChunkSize(request, request->m_received);
        if (!bnet_WinHttpTransport_WriteNextChunk(request)) bnet_WinHttpTransport_OnSendRequestComplete(request);
        return;
    case 0x200000: bnet_WinHttpTransport_OnRequestError(request, info); return;
    case 0x400000:
        if (!bnet_WinHttpTransport_WriteNextChunk(request)) bnet_WinHttpTransport_OnSendRequestComplete(request);
        return;
    default: return;
    }
}
}   // namespace f4m_1426b8c30

// @f4 0x1426b8e90
// ?append@?$FixedString@_W$0HNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEB_W@Z
namespace f4m_1426b8ea0 {
void detail_FixedString_Append_2(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append_2(apThis);
	return apThis;
}
}   // namespace f4m_1426b8ea0

// @f4 0x1426b8eb0
// ?append@?$FixedString@_W$0HNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEB_W_K@Z
namespace f4m_1426b8ec0 {
void detail_FixedString_Append_3(void* apThis);

void* detail_FixedString_append_2(void* apThis)
{
	detail_FixedString_Append_3(apThis);
	return apThis;
}
}   // namespace f4m_1426b8ec0

// @f4 0x1426b9080
// ?format@?$FixedString@D$0KA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBDZZ
namespace f4m_1426b9090 {
void detail_FixedString_vFormat(void* apThis, const char* apFormat, va_list aArgs);

void* detail_FixedString_format(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	detail_FixedString_vFormat(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1426b9090

// @f4 0x1426b90c0
// ?push_back@?$FixedVector@D$0PKA@$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAX$$QEAD@Z
namespace f4m_1426b90d0 {
struct DynArray_1426b7280
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t pad10[8];
    uint64_t count;
};

extern "C" void impl_FixedVector_CopyStaticToDynamic(DynArray_1426b7280* array, uint64_t newCount);
extern "C" void std_vector_push_back(DynArray_1426b7280* array, uint8_t* value);

// src: PC_PDB_2019 0x1426b90d0
void impl_FixedVector_push_back(DynArray_1426b7280* array, uint8_t* value)
{
    uint8_t* end = array->end;
    uint8_t* current = value;

    if (array->begin != end) {
        std_vector_push_back(array, current);
        array->count = (uint64_t)(array->end - array->begin);
        return;
    }

    uint64_t newCount = array->count + 1;
    if (newCount > 0xfa0) {
        impl_FixedVector_CopyStaticToDynamic(array, newCount);
        std_vector_push_back(array, current);
        array->count = (uint64_t)(array->end - array->begin);
        return;
    }

    uint8_t* target = (uint8_t*)array + 0x1f + newCount;
    if (target) {
        *target = *current;
    }
    ++array->count;
}
}   // namespace f4m_1426b90d0

// @f4 0x1426b9130
// ?push_back@?$FixedVector@E$0PKA@$00V?$StdAllocator@E@_impl@bnet@@@_impl@bnet@@QEAAX$$QEAE@Z
namespace f4m_1426b9140 {
// A growable character buffer: two pointers bound the active range, a count
// tracks the number of stored characters, and short content lives inline.
struct CharBuffer {
    char* begin;         // 0x00
    char* end;           // 0x08
    uint64_t reserved;   // 0x10
    uint64_t count;      // 0x18
    char storage[0xFA0]; // 0x20
};

extern "C" {
void std_vector_push_back_2(CharBuffer* buffer, const char* text);
void impl_FixedVector_CopyStaticToDynamic_2(CharBuffer* buffer, uint64_t count);
}

// Appends one character to a buffer, growing it when the inline capacity is
// exceeded.  impl_FixedVector_push_back_2
void impl_FixedVector_push_back_2(CharBuffer* buffer, const char* text)
{
    if (buffer->begin != buffer->end) {
        std_vector_push_back_2(buffer, text);
        buffer->count = (uint64_t)(buffer->end - buffer->begin);
        return;
    }
    uint64_t need = buffer->count + 1;
    if (need > 0xFA0) {
        impl_FixedVector_CopyStaticToDynamic_2(buffer, need);
    } else {
        char* slot = (char*)buffer + need + 0x1f;
        if (slot != nullptr) {
            *slot = *text;
        }
        ++buffer->count;
        return;
    }
    std_vector_push_back_2(buffer, text);
    buffer->count = (uint64_t)(buffer->end - buffer->begin);
}
}   // namespace f4m_1426b9140

// @f4 0x1426b91a0
// ?push_back@?$FixedVector@PEB_W$02$00V?$StdAllocator@PEB_W@_impl@bnet@@@_impl@bnet@@QEAAX$$QEAPEB_W@Z
namespace f4m_1426b91b0 {
extern void impl_FixedVector_CopyStaticToDynamic_3(void* self, uint64_t newCap);
extern void std_vector_push_back_3(void* self, const uint64_t* val);

void impl_FixedVector_push_back_3(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x3) {
            impl_FixedVector_CopyStaticToDynamic_3(self, nextCount);
            std_vector_push_back_3(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_3(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_1426b91b0

// @f4 0x1426b9220
// ?push_back@?$vector@DV?$StdAllocator@D@_impl@bnet@@@std@@QEAAX$$QEAD@Z
namespace f4m_1426b9230 {
extern "C" void std_vector_Reserve(void* self, uint32_t count);

struct Buffer_14261eb30 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void std_vector_push_back(Buffer_14261eb30* self, uint8_t* pos)
{
    uint8_t* end = self->end;
    if (pos < end && self->begin <= pos) {
        uint64_t offset = (uint64_t)(pos - self->begin);
        if (end == self->capacity) {
            std_vector_Reserve(self, 1);
        }
        uint8_t* write = self->end;
        if (write == nullptr) {
            goto tail;
        }
        *write = *(self->begin + offset);
        ++self->end;
        return;
    }
    if (end == self->capacity) {
        std_vector_Reserve(self, 1);
    }
    uint8_t* write = self->end;
    if (write == nullptr) {
        goto tail;
    }
    *write = *pos;
tail:
    ++self->end;
}
}   // namespace f4m_1426b9230

// @f4 0x1426b92b0
// ?reserve@?$FixedString@D$0KA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426b92c0 {
extern "C" {
extern uint64_t bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void bnet_Logger_Log_2(int level, const char* fmt, const char* tag);
void std_vector_Reallocate(void* buf, uint64_t cap);
}

struct _1426b92c0_Buf {
    uint8_t* first;
    uint8_t* last;
    uint8_t* end;
};

// Ensures buffer capacity with threshold logging above 160 bytes.
// src: reasoned name
void ReserveWithLog_1426b92c0(_1426b92c0_Buf* s, uint64_t count) {
    if (count <= 0xa0) return;
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_2(4, DAT_1430383c0, DAT_14303b180);
    }
    if ((uint64_t)(s->end - s->first) < count) {
        if (count > 0xffffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(s, count);
    }
}
}   // namespace f4m_1426b92c0

// @f4 0x1426b9340
// ?resize@?$FixedString@D$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426b9350 {
// String with a 128-byte inline buffer; switches to the heap when it outgrows it.
class SmallString_1426b9350
{
public:
    void std_vector_resize(size_t capacity);    // makes room on the heap for capacity bytes
    void detail_FixedString_resize(size_t length);

    char* data;             // 0x00
    void* pad08;
    char* localData;        // 0x10: points at buffer
    size_t length;          // 0x18
    char buffer[0x80];      // 0x20
};

// Resizes the string to length, zero-filling any growth inside the inline buffer.
void SmallString_1426b9350::detail_FixedString_resize(size_t newLength)
{
    if (localData - data != 0)    // data has moved off the inline buffer
    {
        std_vector_resize(newLength + 1);
    }
    else if (newLength > 0x7F)
    {
        std_vector_resize(newLength + 1);
        memcpy(data, buffer, length + 1);
    }
    else if (newLength > length)
    {
        memset(buffer + length, 0, newLength - length + 1);
    }
    else
    {
        buffer[newLength] = 0;
    }
    length = newLength;
}
}   // namespace f4m_1426b9350

// @f4 0x1426b93f0
// ?resize@?$FixedVector@D$0PKA@$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426b9400 {
namespace bnet { namespace _impl {
    template <class T> class StdAllocator {};
} }

namespace std {
    template <class T, class A>
    class vector
    {
    public:
        void resize(size_t newSize);
        T* first;
        T* last;
        T* end;
    };
}

class DynArray_1426b7280 : public std::vector<char, bnet::_impl::StdAllocator<char> >
{
public:
    void MigrateToDynamic(size_t newSize);
    size_t size;                // 0x18
    char inlineData[0xfa0];     // 0x20
};

void impl_FixedVector_resize(DynArray_1426b7280* self, size_t newSize)
{
    if (self->first == self->last)
    {
        size_t oldSize = self->size;
        if (newSize > oldSize)
        {
            if (newSize > 0xfa0)
            {
                self->MigrateToDynamic(newSize);
                self->resize(newSize);
                self->size = self->last - self->first;
            }
            else
            {
                for (size_t i = oldSize; i < newSize; ++i)
                    ::new (&self->inlineData[i]) char(0);
                self->size = newSize;
            }
        }
        else
            self->size = newSize;
    }
    else
    {
        self->resize(newSize);
        self->size = self->last - self->first;
    }
}
}   // namespace f4m_1426b9400

// @f4 0x1426b9490
// ?resize@?$FixedVector@E$0BPKA@$00V?$StdAllocator@E@_impl@bnet@@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426b94a0 {
struct DynArray_1426b7360
{
    uint8_t* m00;
    uint8_t* m08;
    uint8_t pad10[8];
    uint64_t m18;
    uint8_t data[1];

    void MigrateToDynamic(uint64_t count);
};

void std_vector_resize_2(DynArray_1426b7360* array, uint64_t count);

// src: RTTI
void impl_FixedVector_resize_2(DynArray_1426b7360* array, uint64_t count)
{
    if (array->m00 != array->m08)
    {
        std_vector_resize_2(array, count);
        array->m18 = (uint64_t)(array->m08 - array->m00);
        return;
    }
    uint64_t size = array->m18;
    if (count > size)
    {
        if (count > 0x1fa0)
        {
            array->MigrateToDynamic(count);
            goto call_path;
        }
        if (size < count)
        {
            uint8_t* fill = array->data + size;
            uint64_t remaining = count - size;
            do
            {
                if (fill)
                    *fill = 0;
                ++fill;
                --remaining;
            } while (remaining != 0);
        }
        array->m18 = count;
        return;
    }
    array->m18 = count;
    return;

call_path:
    std_vector_resize_2(array, count);
    array->m18 = (uint64_t)(array->m08 - array->m00);
}
}   // namespace f4m_1426b94a0

// @f4 0x1426b9530
// ?resize@?$FixedVector@E$0PKA@$00V?$StdAllocator@E@_impl@bnet@@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426b9540 {
// src: PDB 1.10.155

struct bnet__impl__StdAllocator_uchar
{
};

struct std__vector_uchar
{
    unsigned char *_Myfirst;
    unsigned char *_Mylast;
    unsigned char *_Myend;
};

struct bnet__impl__FixedVector_uchar_4000 : std__vector_uchar
{
    unsigned __int64 m_size;
    unsigned char m_buffer[4000];
};

void impl_FixedVector_CopyStaticToDynamic_2(bnet__impl__FixedVector_uchar_4000 *vec, unsigned __int64 newSize);
void std_vector_resize_2(std__vector_uchar *vec, unsigned __int64 newSize);

unsigned char *impl_FixedVector_resize_3(bnet__impl__FixedVector_uchar_4000 *vec, unsigned __int64 newSize)
{
    unsigned char *result = vec->_Mylast;
    if (vec->_Myfirst != result)
    {
        std_vector_resize_2(vec, newSize);
        unsigned __int64 count = (unsigned __int64)(vec->_Mylast - vec->_Myfirst);
        vec->m_size = count;
        return (unsigned char *)count;
    }
    unsigned __int64 mSize = vec->m_size;
    if (newSize > mSize)
    {
        if (newSize > 0xFA0)
        {
            impl_FixedVector_CopyStaticToDynamic_2(vec, newSize);
            std_vector_resize_2(vec, newSize);
            unsigned __int64 count = (unsigned __int64)(vec->_Mylast - vec->_Myfirst);
            vec->m_size = count;
            return (unsigned char *)count;
        }
        unsigned char *p = result;
        if (mSize < newSize)
        {
            p = vec->m_buffer + mSize;
            unsigned __int64 count = newSize - mSize;
            do
            {
                if (p)
                    *p = 0;
                p++;
                count--;
            }
            while (count);
        }
        vec->m_size = newSize;
        return p;
    }
    vec->m_size = newSize;
    return result;
}
}   // namespace f4m_1426b9540
