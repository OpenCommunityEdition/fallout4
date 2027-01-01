#include "f4_common.h"
#include <stdexcept>
#include <vector>
#include <new>
#include <string.h>
#include <stddef.h>
#include <algorithm>
#include <cstring>
#include <stdint.h>

// @f4 0x142672560
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@2@@?$UniquePtr@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@
namespace f4m_142672570 {
namespace bnet {

class BaseTarget_142672570 {};
class DerivedSource_142672570 : public BaseTarget_142672570 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_142672570> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142672570>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142672570*))
{
    bnet::UniquePtr<bnet::DerivedSource_142672570> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142672570>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142672570>(static_cast<bnet::BaseTarget_142672570*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142672570

// @f4 0x142672590
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$UniquePtr@V?$Call
namespace f4m_1426725a0 {
struct Request1426725a0;
// The completion callback.
void impl_Memory_Deleter(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request1426725a0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426725a0 {
    Request1426725a0* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter as its callback.
Request1426725a0* Request1426725a0::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter, context, 0);
    return this;
}
}   // namespace f4m_1426725a0

// @f4 0x142672630
// ??0?$HttpRequest@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@VConsumeResponse@Entitlements@
namespace f4m_142672640 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142672640;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_142672640* self, size_t cap);
void std_vector_push_back(SmallVec_142672640* self, const char* const* val);

struct SmallVec_142672640 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_push_back(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                impl_FixedVector_CopyStaticToDynamic(this, next);
                std_vector_push_back(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_142672640 {
    uint8_t unk00[0x18];
    ~CbSlot_142672640();
};

struct CbBase_142672640 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142672640 Clone() const;
};

struct Member215d8_142672640;
void impl_JsonBuilder_ctor(Member215d8_142672640* self);
struct Member215d8_142672640 {
    uint8_t unk00[0x1070];
    Member215d8_142672640() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_142672640();
};

struct HttpRequestBase_142672640;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142672640* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142672640 {
    virtual ~HttpRequestBase_142672640();
    uint8_t unk08[0x1158];
    SmallVec_142672640 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142672640(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142673b20 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
namespace Entitlements { class ConsumeResponse; }
template <class Cb>
class HttpRequest : public HttpRequestBase_142672640 {
public:
    Member215d8_142672640 m_215d8;
    CbSlot_142672640 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142672640& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::Entitlements::ConsumeResponse, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142672640& cb, bool a7)
    : HttpRequestBase_142672640(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142673b20*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_142672640

// @f4 0x142672730
// ??0BaseMapping@EntitlementsType@bnet@@QEAA@XZ
namespace f4m_142672740 {
struct Pool_142672740 {
    uint64_t data;
    uint64_t cursor;
    uint64_t end;
    uint64_t limit;
    uint8_t flag;
    void Init() throw() { uint64_t* d = &data; *d = 0; cursor = 0; end = 0; limit = 0; flag = 0; cursor = *d; }
};
void EntitlementsType_Entitlement_ctor(void* self) throw();

struct Sub_142672740 {
    char d[0x538 - 0x68];
};

struct Obj_142672740 {
    char pad00[0x10];
    Pool_142672740 pool0;
    char pad[0x68 - 0x10 - sizeof(Pool_142672740)];
    Sub_142672740 sub;
    Pool_142672740 pool1;
    char padA[0x588 - 0x538 - sizeof(Pool_142672740)];
    Pool_142672740 pool2;
    char padB[0x5d0 - 0x588 - sizeof(Pool_142672740)];
    Pool_142672740 pool3;
    char padC[0x620 - 0x5d0 - sizeof(Pool_142672740)];
    uint64_t tail;
    uint8_t tailFlag;
};

extern "C" Obj_142672740* EntitlementsType_BaseMapping_ctor(Obj_142672740* self)
{
    self->pool0.Init();
    EntitlementsType_Entitlement_ctor(self->sub.d);
    self->pool1.Init();
    self->pool2.Init();
    self->pool3.Init();
    self->tail = 0;
    self->tailFlag = 0;
    return self;
}
}   // namespace f4m_142672740

// @f4 0x1426729a0
// ??0ConsumeResponse@Entitlements@bnet@@QEAA@XZ
namespace f4m_1426729b0 {
// bnet::Entitlements::ConsumeResponse constructor (src: PDB 1.10.155).
// Growable string buffer: dynamic vector header followed by an inline
// character buffer.  Laid out to match the 0x48-byte stride used by the object.
struct GrowBuffer
{
    char* volatile begin;
    char* volatile end;
    char* capacityEnd;
    unsigned __int64 length;
    char inlineData[40];
};

struct ConsumeResponse
{
    unsigned char base[0x730];
    GrowBuffer date;
    GrowBuffer source;
};

extern "C" void EntitlementsType_BaseMapping_ctor(ConsumeResponse* self);

// bnet::Entitlements::ConsumeResponse::ConsumeResponse  // src: PDB 1.10.155
ConsumeResponse* Entitlements_ConsumeResponse_ctor(ConsumeResponse* self)
{
    EntitlementsType_BaseMapping_ctor(self);

    self->date.begin = nullptr;
    self->date.end = nullptr;
    self->date.capacityEnd = nullptr;
    self->date.length = 0;
    self->date.inlineData[0] = 0;
    self->date.end = self->date.begin;

    self->source.begin = nullptr;
    self->source.end = nullptr;
    self->source.capacityEnd = nullptr;
    self->source.length = 0;
    self->source.inlineData[0] = 0;
    self->source.end = self->source.begin;

    return self;
}
}   // namespace f4m_1426729b0

// @f4 0x142672c60
// ??1?$FixedString@$0DC@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_142672c70 {
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*DAT_1465a34c0)(void*);

// Releases the owned block and clears the three pointers.
void impl_FixedString_dtor(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_142672c70

// @f4 0x142672c90
// ??1?$FixedString@D$0DC@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_142672ca0 {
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
}   // namespace f4m_142672ca0

// @f4 0x142672cc0
// ??1?$HttpRequest@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEAA@XZ
namespace f4m_142672cd0 {
struct Member_142672cd0 {
    ~Member_142672cd0();   // 0x14260c2a0
};

struct Base_142672cd0 {
    virtual ~Base_142672cd0();   // 0x14260c030
};

struct HttpRequest_142672cd0 : public Base_142672cd0 {
    char unk08[0x215d0];
    Member_142672cd0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142672cd0();
};

// src: PDB 1.10.155
HttpRequest_142672cd0::~HttpRequest_142672cd0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142672cd0

// @f4 0x142672d20
// ??1?$UniquePtr@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142672d30 {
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
}   // namespace f4m_142672d30

// @f4 0x142672d60
// ??1BaseMapping@EntitlementsType@bnet@@QEAA@XZ
namespace f4m_142672d70 {
extern void (*DAT_1465a34c0)(void* memory);   // free routine

struct Buffer_142672d70
{
    Buffer_142672d70() : data(0), size(0), capacity(0) {}
    ~Buffer_142672d70()
    {
        if (data)
        {
            DAT_1465a34c0(data);
            data = 0;
            size = 0;
            capacity = 0;
        }
    }

    void* data;
    uint64_t size;
    uint64_t capacity;
};

class Member_FUN_142672f70
{
public:
    ~Member_FUN_142672f70();
    char data[0x538 - 0x68];
};

class Object_142672d70
{
public:
    ~Object_142672d70();

    char pad00[0x10];
    Buffer_142672d70 buf10;
    char pad28[0x68 - 0x28];
    Member_FUN_142672f70 member68;
    Buffer_142672d70 buf538;
    char pad550[0x588 - 0x550];
    Buffer_142672d70 buf588;
    char pad5a0[0x5d0 - 0x5a0];
    Buffer_142672d70 buf5d0;
};

Object_142672d70::~Object_142672d70()
{
}
}   // namespace f4m_142672d70

// @f4 0x142672e30
// ??1Category@EntitlementsType@bnet@@QEAA@XZ
namespace f4m_142672e40 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
    void* field4;
};

void EntitlementsType_Category_dtor(Object* apArg1)
{
    void* ptr = apArg1->field2;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
        apArg1->field4 = nullptr;
    }
}
}   // namespace f4m_142672e40

// @f4 0x142672e60
// ??1ConsumeRequest@Entitlements@bnet@@UEAA@XZ
namespace f4m_142672e70 {
struct Member_142672e70 {
    ~Member_142672e70();   // 0x14260c2a0
};

struct Base_142672e70 {
    virtual ~Base_142672e70();   // 0x14260c030
};

struct HttpRequest_142672e70 : public Base_142672e70 {
    char unk08[0x215d0];
    Member_142672e70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142672e70();
};

// src: PDB 1.10.155
HttpRequest_142672e70::~HttpRequest_142672e70() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142672e70

// @f4 0x142672ec0
// ??1ConsumeResponse@Entitlements@bnet@@QEAA@XZ
namespace f4m_142672ed0 {
extern "C" void EntitlementsType_BaseMapping_dtor(void* self);
extern "C" void* DAT_1465a34c0;

struct Cls_142672ed0 {
    uint8_t unk00[0x730];
    void* unk730;
    void* unk738;
    void* unk740;
    uint8_t unk748[0x30];
    void* unk778;
    void* unk780;
    void* unk788;
};

extern "C" void Entitlements_ConsumeResponse_dtor(Cls_142672ed0* self)
{
    void* p = self->unk778;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        self->unk778 = nullptr;
        self->unk780 = nullptr;
        self->unk788 = nullptr;
    }
    void* q = self->unk730;
    if (q != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(q);
        self->unk730 = nullptr;
        self->unk738 = nullptr;
        self->unk740 = nullptr;
    }
    EntitlementsType_BaseMapping_dtor(self);
}
}   // namespace f4m_142672ed0

// @f4 0x142672f30
// ??1Data@EntitlementsType@bnet@@QEAA@XZ
namespace f4m_142672f40 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
    void* field4;
};

void EntitlementsType_Data_dtor(Object* apArg1)
{
    void* ptr = apArg1->field2;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
        apArg1->field4 = nullptr;
    }
}
}   // namespace f4m_142672f40

// @f4 0x142672f60
// ??1Entitlement@EntitlementsType@bnet@@QEAA@XZ
namespace f4m_142672f70 {
extern void (*DAT_1465a34c0)(void* p);   // the Bethesda.net free function

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    public:
        typedef T value_type;
        typedef T* pointer;
        typedef const T* const_pointer;
        typedef T& reference;
        typedef const T& const_reference;
        typedef size_t size_type;
        typedef ptrdiff_t difference_type;

        template <class U>
        struct rebind
        {
            typedef StdAllocator<U> other;
        };

        StdAllocator() {}
        template <class U>
        StdAllocator(const StdAllocator<U>&) {}

        T* allocate(size_t count);
        void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
    };
}
}

typedef std::vector<char, bnet::_impl::StdAllocator<char> > HeapChars;

// Reasoned: a fixed-capacity string whose destructor empties it first (heap vector, length).
struct ClearedString
{
    ~ClearedString()
    {
        if (m_heap.begin() != m_heap.end())
            m_heap.clear();
        m_length = 0;
    }

    HeapChars m_heap;     // 00
    size_t m_length;      // 18
};

// Reasoned: a Bethesda.net record of fixed-capacity strings; only the heap parts matter to its destructor.
// A string of one of the capacities.
template <int kPart>
struct HeapText
{
    HeapChars m_heap;
};

// A number and the name that goes with it.
template <int kPart>
struct Identifier
{
    uint64_t m_id;
    HeapChars m_name;
    char pad020[0x40];
};

struct Record_142672f70
{
    __forceinline ~Record_142672f70() {}

    Identifier<0> m_s000;       // 000
    HeapText<0> m_s060;         // 060
    char pad078[0x148 - 0x78];
    Identifier<1> m_s148;       // 148
    Identifier<2> m_s1a8;       // 1a8
    Identifier<3> m_s208;       // 208
    Identifier<4> m_s268;       // 268
    HeapText<1> m_s2c8;         // 2c8
    char pad2e0[0x450 - 0x2e0];
    ClearedString m_s450;       // 450
    char pad470[0x490 - 0x470];
    ClearedString m_s490;       // 490
};

// src: reasoned. Destroys the record's strings (the record's destructor).
void EntitlementsType_Entitlement_dtor(Record_142672f70* apRecord)
{
    apRecord->Record_142672f70::~Record_142672f70();
}
}   // namespace f4m_142672f70

// @f4 0x142673100
// ??1Franchise@EntitlementsType@bnet@@QEAA@XZ
namespace f4m_142673110 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
    void* field4;
};

void EntitlementsType_Franchise_dtor(Object* apArg1)
{
    void* ptr = apArg1->field2;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
        apArg1->field4 = nullptr;
    }
}
}   // namespace f4m_142673110

// @f4 0x142673130
// ??1Product@EntitlementsType@bnet@@QEAA@XZ
namespace f4m_142673140 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
    void* field4;
};

void EntitlementsType_Product_dtor(Object* apArg1)
{
    void* ptr = apArg1->field2;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
        apArg1->field4 = nullptr;
    }
}
}   // namespace f4m_142673140

// @f4 0x142673160
// ??1Publisher@EntitlementsType@bnet@@QEAA@XZ
namespace f4m_142673170 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
    void* field4;
};

void EntitlementsType_Publisher_dtor(Object* apArg1)
{
    void* ptr = apArg1->field2;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
        apArg1->field4 = nullptr;
    }
}
}   // namespace f4m_142673170

// @f4 0x142673190
// ??4?$FixedString@$0BAA@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_1426731a0 {
void detail_FixedString_Append(void*, void*, void*);

void* impl_FixedString_op_assign(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    detail_FixedString_Append(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1426731a0

// @f4 0x1426731c0
// ??4?$FixedString@$0DC@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_1426731d0 {
// A text buffer with 50 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1426731d0
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[50];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void detail_FixedString_Append_2(const char* a_text, unsigned long long a_length);
	TextBuffer_1426731d0* impl_FixedString_op_assign_2(const TextBuffer_1426731d0& a_other);
};

TextBuffer_1426731d0* TextBuffer_1426731d0::impl_FixedString_op_assign_2(const TextBuffer_1426731d0& a_other)
{
	Clear();
	detail_FixedString_Append_2(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1426731d0

// @f4 0x142673210
// ??4?$FixedString@$0FA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_142673220 {
struct BnetBuffer_142673220;
void detail_FixedString_Append_3(BnetBuffer_142673220* self, const char* data, size_t size);
struct BnetBuffer_142673220 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_142673220& Assign(const BnetBuffer_142673220& o);
};
BnetBuffer_142673220& BnetBuffer_142673220::Assign(const BnetBuffer_142673220& o) { Clear(); size_t n = o.size; detail_FixedString_Append_3(this, o.Data(), n); return *this; }
}   // namespace f4m_142673220

// @f4 0x142673260
// ??4?$FixedString@$0MI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_142673270 {
// A text buffer with 200 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_142673270
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[200];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void detail_FixedString_Append_4(const char* a_text, unsigned long long a_length);
	TextBuffer_142673270* impl_FixedString_op_assign_3(const TextBuffer_142673270& a_other);
};

TextBuffer_142673270* TextBuffer_142673270::impl_FixedString_op_assign_3(const TextBuffer_142673270& a_other)
{
	Clear();
	detail_FixedString_Append_4(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_142673270

// @f4 0x1426732b0
// ??4?$FixedString@D$0BAA@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_1426732c0 {
void detail_FixedString_Append(void*, void*, void*);

void* detail_FixedString_op_assign(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    detail_FixedString_Append(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1426732c0

// @f4 0x1426732e0
// ??4?$FixedString@D$0DC@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_1426732f0 {
// A text buffer with 50 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1426732f0
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[50];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void detail_FixedString_Append_2(const char* a_text, unsigned long long a_length);
	TextBuffer_1426732f0* detail_FixedString_op_assign_2(const TextBuffer_1426732f0& a_other);
};

TextBuffer_1426732f0* TextBuffer_1426732f0::detail_FixedString_op_assign_2(const TextBuffer_1426732f0& a_other)
{
	Clear();
	detail_FixedString_Append_2(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1426732f0

// @f4 0x142673330
// ??4?$FixedString@D$0FA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_142673340 {
// A text buffer with 80 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_142673340
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[80];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void detail_FixedString_Append_3(const char* a_text, unsigned long long a_length);
	TextBuffer_142673340* detail_FixedString_op_assign_3(const TextBuffer_142673340& a_other);
};

TextBuffer_142673340* TextBuffer_142673340::detail_FixedString_op_assign_3(const TextBuffer_142673340& a_other)
{
	Clear();
	detail_FixedString_Append_3(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_142673340

// @f4 0x142673380
// ??4?$FixedString@D$0MI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_142673390 {
// A text buffer with 200 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_142673390
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[200];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void detail_FixedString_Append_4(const char* a_text, unsigned long long a_length);
	TextBuffer_142673390* detail_FixedString_op_assign_4(const TextBuffer_142673390& a_other);
};

TextBuffer_142673390* TextBuffer_142673390::detail_FixedString_op_assign_4(const TextBuffer_142673390& a_other)
{
	Clear();
	detail_FixedString_Append_4(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_142673390

// @f4 0x1426733d0
// ??4BaseMapping@EntitlementsType@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_1426733e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    uint8_t pad18[0x8];
    void* m20; // +0x20
    void* m28; // +0x28
    unsigned char m30; // +0x30
    uint8_t pad31[0x37];
    unsigned char m68; // +0x68
    uint8_t pad69[0x4cf];
    void* m538; // +0x538
    uint8_t pad540[0x8];
    void* m548; // +0x548
    void* m550; // +0x550
    unsigned char m558; // +0x558
    uint8_t pad559[0x27];
    int m580; // +0x580
    uint8_t pad584[0x4];
    void* m588; // +0x588
    uint8_t pad590[0x8];
    void* m598; // +0x598
    void* m5a0; // +0x5a0
    unsigned char m5a8; // +0x5a8
    uint8_t pad5a9[0x27];
    void* m5d0; // +0x5d0
    uint8_t pad5d8[0x8];
    void* m5e0; // +0x5e0
    void* m5e8; // +0x5e8
    unsigned char m5f0; // +0x5f0
    uint8_t pad5f1[0x2f];
    void* m620; // +0x620
    unsigned char m628; // +0x628
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    uint8_t pad11[0x57];
    unsigned char m68; // +0x68
    uint8_t pad69[0x4cf];
    unsigned char m538; // +0x538
    uint8_t pad539[0x47];
    int m580; // +0x580
    uint8_t pad584[0x4];
    unsigned char m588; // +0x588
    uint8_t pad589[0x47];
    unsigned char m5d0; // +0x5d0
    uint8_t pad5d1[0x47];
    unsigned char m618; // +0x618
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object5
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object6
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object7
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

void detail_FixedString_Append(Object7*, void*, void*);
void detail_FixedString_Append_5(Object4*, void*, void*);
void detail_FixedString_Append_6(void*, void*, void*);
void EntitlementsType_Entitlement_op_assign(void*, void*);
void detail_FixedString_Append_2(Object3*, void*, void*);

Object2* EntitlementsType_BaseMapping_op_assign(Object2* apArg1, Object* apArg2)
{
    (&apArg1->m0)[0] = (&apArg2->m0)[0];
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    Object3* sub = (Object3*)&apArg1->m10;
    sub->m18 = 0;
    sub->m20 = 0;
    sub->m8 = (&sub->m0)[0];
    void* value3 = apArg2->m10;
    if ((void*)apArg2->m20 == (void*)apArg2->m10)
    {
        value3 = &apArg2->m30;
    }
    detail_FixedString_Append_2(sub, value3, apArg2->m28);
    EntitlementsType_Entitlement_op_assign(&apArg1->m68, &apArg2->m68);
    Object4* sub2 = (Object4*)&apArg1->m538;
    sub2->m18 = 0;
    sub2->m20 = 0;
    sub2->m8 = (&sub2->m0)[0];
    void* value5 = apArg2->m538;
    if ((void*)apArg2->m548 == (void*)apArg2->m538)
    {
        value5 = &apArg2->m558;
    }
    detail_FixedString_Append_5(sub2, value5, apArg2->m550);
    apArg1->m580 = apArg2->m580;
    Object5* sub3 = (Object5*)&apArg1->m588;
    sub3->m18 = 0;
    sub3->m20 = 0;
    sub3->m8 = (&sub3->m0)[0];
    void* value8 = apArg2->m588;
    if ((void*)apArg2->m598 == (void*)apArg2->m588)
    {
        value8 = &apArg2->m5a8;
    }
    detail_FixedString_Append_6(sub3, value8, apArg2->m5a0);
    Object6* sub4 = (Object6*)&apArg1->m5d0;
    sub4->m18 = 0;
    sub4->m20 = 0;
    sub4->m8 = (&sub4->m0)[0];
    void* value10 = apArg2->m5d0;
    if ((void*)apArg2->m5e0 == (void*)apArg2->m5d0)
    {
        value10 = &apArg2->m5f0;
    }
    detail_FixedString_Append_6(sub4, value10, apArg2->m5e8);
    Object7* sub5 = (Object7*)&apArg1->m618;
    sub5->m8 = 0;
    sub5->m10 = 0;
    detail_FixedString_Append(sub5, &apArg2->m628, apArg2->m620);
    return apArg1;
}
}   // namespace f4m_1426733e0

// @f4 0x142673520
// ??4Category@EntitlementsType@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_142673530 {
// Fixed-capacity string with a heap fallback (bnet).
struct DynFixedString_142673c00
{
    char* first;        // 00
    char* last;         // 08
    char* end;          // 10
    uint64_t length;    // 18
    char buffer[50];    // 20

    void Append(const char* text, uint64_t count);

    uint64_t Capacity() const { return end - first; }
    const char* c_str() const { return Capacity() != 0 ? first : buffer; }
    uint64_t GetLength() const { return length; }
    void Assign(const DynFixedString_142673c00& o)
    {
        length = 0;
        buffer[0] = 0;
        last = first;
        Append(o.c_str(), o.GetLength());
    }
};

struct EntitlementData
{
    int32_t status;                 // 00
    int32_t id;                     // 04
    DynFixedString_142673c00 name;  // 08

    EntitlementData* EntitlementsType_Category_op_assign(const EntitlementData& other);
};

EntitlementData* EntitlementData::EntitlementsType_Category_op_assign(const EntitlementData& other)
{
    status = other.status;
    id = other.id;
    name.Assign(other.name);
    return this;
}
}   // namespace f4m_142673530

// @f4 0x142673570
// ??4ConsumeResponse@Entitlements@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_142673580 {
extern "C" void EntitlementsType_BaseMapping_op_assign(void* self, void* other);
extern "C" void detail_FixedString_Append_6(void* self, void* a, void* b);
extern "C" void detail_FixedString_Append_5(void* self, void* a, void* b);

struct Cls_142673580 {
    uint8_t unk00[0x728];
    uint8_t unk728;
    uint8_t unk729[7];
    uint8_t unk730[0x48];
    uint8_t unk778[0x48];
};

struct Src_142673580 {
    uint8_t unk00[0x728];
    uint8_t unk728;
    uint8_t unk729[7];
    uint8_t unk730[0x10];
    void* unk740;
    void* unk748;
    uint8_t unk750[0x28];
    uint8_t unk778[0x10];
    void* unk788;
    void* unk790;
    uint8_t unk798[0x28];
};

extern "C" Cls_142673580* Entitlements_ConsumeResponse_op_assign(Cls_142673580* self, Src_142673580* other)
{
    EntitlementsType_BaseMapping_op_assign(self, other);
    self->unk728 = other->unk728;

    uint8_t* dst1 = self->unk730;
    *reinterpret_cast<void**>(dst1 + 0x18) = nullptr;
    dst1[0x20] = 0;
    *reinterpret_cast<void**>(dst1 + 8) = *reinterpret_cast<void**>(dst1);

    void* rdx1 = *reinterpret_cast<void**>(other->unk730);
    if (other->unk740 == rdx1) {
        rdx1 = other->unk750;
    }
    detail_FixedString_Append_6(dst1, rdx1, other->unk748);

    uint8_t* dst2 = self->unk778;
    *reinterpret_cast<void**>(dst2 + 0x18) = nullptr;
    dst2[0x20] = 0;
    *reinterpret_cast<void**>(dst2 + 8) = *reinterpret_cast<void**>(dst2);

    void* rdx2 = *reinterpret_cast<void**>(other->unk778);
    void* r8b = other->unk790;
    if (other->unk788 != rdx2) {
        detail_FixedString_Append_5(dst2, rdx2, r8b);
    } else {
        detail_FixedString_Append_5(dst2, other->unk798, r8b);
    }

    return self;
}
}   // namespace f4m_142673580

// @f4 0x142673620
// ??4Data@EntitlementsType@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_142673630 {
// Fixed-capacity string with a heap fallback (bnet).
struct DynFixedString_142673c00
{
    char* first;        // 00
    char* last;         // 08
    char* end;          // 10
    uint64_t length;    // 18
    char buffer[50];    // 20

    void Append(const char* text, uint64_t count);

    uint64_t Capacity() const { return end - first; }
    const char* c_str() const { return Capacity() != 0 ? first : buffer; }
    uint64_t GetLength() const { return length; }
    void Assign(const DynFixedString_142673c00& o)
    {
        length = 0;
        buffer[0] = 0;
        last = first;
        Append(o.c_str(), o.GetLength());
    }
};

struct EntitlementData
{
    int32_t status;                 // 00
    int32_t id;                     // 04
    DynFixedString_142673c00 name;  // 08

    EntitlementData* EntitlementsType_Data_op_assign(const EntitlementData& other);
};

EntitlementData* EntitlementData::EntitlementsType_Data_op_assign(const EntitlementData& other)
{
    status = other.status;
    id = other.id;
    name.Assign(other.name);
    return this;
}
}   // namespace f4m_142673630

// @f4 0x142673670
// ??4Entitlement@EntitlementsType@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_142673680 {
template <size_t N> struct BNetText {
  std::vector<char> buffer;
  size_t length;
  char local[N];
  const char *text() const { return buffer.capacity() ? buffer.data() : local; }
  void append(const char *, size_t);
  BNetText &operator=(const BNetText &rhs) {
    length = 0;
    local[0] = 0;
    buffer.clear();
    append(rhs.text(), rhs.length);
    return *this;
  }
};
void detail_FixedString_Append_2(BNetText<50> *, const char *, size_t);
void detail_FixedString_Append_4(BNetText<200> *, const char *, size_t);
void detail_FixedString_Append_3(BNetText<80> *, const char *, size_t);
template <> inline void BNetText<50>::append(const char *s, size_t n) {
  detail_FixedString_Append_2(this, s, n);
}
template <> inline void BNetText<200>::append(const char *s, size_t n) {
  detail_FixedString_Append_4(this, s, n);
}
template <> inline void BNetText<80>::append(const char *s, size_t n) {
  detail_FixedString_Append_3(this, s, n);
}
struct EntitlementIdentifier {
  unsigned status, id;
  BNetText<50> name;
};
struct BNetFixedString {
  void *type;
  size_t used;
  char text[256];
  void detail_FixedString_Append(const char *, size_t);
  BNetFixedString &operator=(const BNetFixedString &rhs) {
    used = 0;
    text[0] = 0;
    detail_FixedString_Append(rhs.text, rhs.used);
    return *this;
  }
};
struct RecordList {
  void *first, *last, *limit;
  size_t count;
  char storage[32];
};
void impl_FixedVector_op_assign(RecordList *, const RecordList *);
void impl_FixedVector_op_assign_2(RecordList *, const RecordList *);
struct Entitlement {
  EntitlementIdentifier entitlementID;
  BNetText<200> description;
  EntitlementIdentifier categoryID, publisherID, productID, franchiseID;
  BNetText<80> businessID;
  BNetFixedString inGameID;
  unsigned status;
  bool stackable, consumable, expired;
  RecordList platformIDs, platforms;
};
Entitlement *EntitlementsType_Entitlement_op_assign(Entitlement *dest, const Entitlement *src) {
  dest->entitlementID = src->entitlementID;
  dest->description = src->description;
  dest->categoryID = src->categoryID;
  dest->publisherID = src->publisherID;
  dest->productID = src->productID;
  dest->franchiseID = src->franchiseID;
  dest->businessID = src->businessID;
  dest->inGameID = src->inGameID;
  dest->status = src->status;
  dest->stackable = src->stackable;
  dest->consumable = src->consumable;
  dest->expired = src->expired;
  impl_FixedVector_op_assign(&dest->platformIDs, &src->platformIDs);
  impl_FixedVector_op_assign_2(&dest->platforms, &src->platforms);
  return dest;
}
}   // namespace f4m_142673680

// @f4 0x142673900
// ??4Franchise@EntitlementsType@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_142673910 {
// Fixed-capacity string with a heap fallback (bnet).
struct DynFixedString_142673c00
{
    char* first;        // 00
    char* last;         // 08
    char* end;          // 10
    uint64_t length;    // 18
    char buffer[50];    // 20

    void Append(const char* text, uint64_t count);

    uint64_t Capacity() const { return end - first; }
    const char* c_str() const { return Capacity() != 0 ? first : buffer; }
    uint64_t GetLength() const { return length; }
    void Assign(const DynFixedString_142673c00& o)
    {
        length = 0;
        buffer[0] = 0;
        last = first;
        Append(o.c_str(), o.GetLength());
    }
};

struct EntitlementData
{
    int32_t status;                 // 00
    int32_t id;                     // 04
    DynFixedString_142673c00 name;  // 08

    EntitlementData* EntitlementsType_Franchise_op_assign(const EntitlementData& other);
};

EntitlementData* EntitlementData::EntitlementsType_Franchise_op_assign(const EntitlementData& other)
{
    status = other.status;
    id = other.id;
    name.Assign(other.name);
    return this;
}
}   // namespace f4m_142673910

// @f4 0x142673950
// ??4Product@EntitlementsType@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_142673960 {
// Fixed-capacity string with a heap fallback (bnet).
struct DynFixedString_142673c00
{
    char* first;        // 00
    char* last;         // 08
    char* end;          // 10
    uint64_t length;    // 18
    char buffer[50];    // 20

    void Append(const char* text, uint64_t count);

    uint64_t Capacity() const { return end - first; }
    const char* c_str() const { return Capacity() != 0 ? first : buffer; }
    uint64_t GetLength() const { return length; }
    void Assign(const DynFixedString_142673c00& o)
    {
        length = 0;
        buffer[0] = 0;
        last = first;
        Append(o.c_str(), o.GetLength());
    }
};

struct EntitlementData
{
    int32_t status;                 // 00
    int32_t id;                     // 04
    DynFixedString_142673c00 name;  // 08

    EntitlementData* EntitlementsType_Product_op_assign(const EntitlementData& other);
};

EntitlementData* EntitlementData::EntitlementsType_Product_op_assign(const EntitlementData& other)
{
    status = other.status;
    id = other.id;
    name.Assign(other.name);
    return this;
}
}   // namespace f4m_142673960

// @f4 0x1426739a0
// ??4Publisher@EntitlementsType@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_1426739b0 {
// Fixed-capacity string with a heap fallback (bnet).
struct DynFixedString_142673c00
{
    char* first;        // 00
    char* last;         // 08
    char* end;          // 10
    uint64_t length;    // 18
    char buffer[50];    // 20

    void Append(const char* text, uint64_t count);

    uint64_t Capacity() const { return end - first; }
    const char* c_str() const { return Capacity() != 0 ? first : buffer; }
    uint64_t GetLength() const { return length; }
    void Assign(const DynFixedString_142673c00& o)
    {
        length = 0;
        buffer[0] = 0;
        last = first;
        Append(o.c_str(), o.GetLength());
    }
};

struct EntitlementData
{
    int32_t status;                 // 00
    int32_t id;                     // 04
    DynFixedString_142673c00 name;  // 08

    EntitlementData* EntitlementsType_Publisher_op_assign(const EntitlementData& other);
};

EntitlementData* EntitlementData::EntitlementsType_Publisher_op_assign(const EntitlementData& other)
{
    status = other.status;
    id = other.id;
    name.Assign(other.name);
    return this;
}
}   // namespace f4m_1426739b0

// @f4 0x142673a10
// ??_G?$HttpRequest@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_142673a20 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142673a20 {
    ~Member_142673a20();   // 0x14260c2a0
};

struct Base_142673a20 {
    virtual ~Base_142673a20();   // 0x14260c030
};

struct HttpRequest_142673a20 : public Base_142673a20 {
    char unk08[0x215d0];
    Member_142673a20 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142673a20() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142673a20(HttpRequest_142673a20* p, unsigned int flags) {
    p->HttpRequest_142673a20::~HttpRequest_142673a20();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142673a20

// @f4 0x142673a90
// ??_GConsumeRequest@Entitlements@bnet@@UEAAPEAXI@Z
namespace f4m_142673aa0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142673aa0 {
    ~Member_142673aa0();   // 0x14260c2a0
};

struct Base_142673aa0 {
    virtual ~Base_142673aa0();   // 0x14260c030
};

struct HttpRequest_142673aa0 : public Base_142673aa0 {
    char unk08[0x215d0];
    Member_142673aa0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142673aa0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142673aa0(HttpRequest_142673aa0* p, unsigned int flags) {
    p->HttpRequest_142673aa0::~HttpRequest_142673aa0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142673aa0

// @f4 0x142673bf0
// ?Append@?$FixedString@D$0DC@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD_K@Z
namespace f4m_142673c00 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char DAT_1430383c0[];
extern void bnet_Logger_Log(int32_t level, const char* tag, const char* msg);

struct DynFixedString_142673c00 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x32];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x31);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_resize(DynFixedString_142673c00* self, size_t needed);

void DynFixedString_142673c00::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace f4m_142673c00

// @f4 0x142674180
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@MEBAPEBDHH@Z
namespace f4m_142674190 {
struct TargetStruct
{
    uint8_t unk00[0x22648];
    void* unk22648;
};

extern "C" void* bnet_BaseHttpRequest_GetAdditionalInfo(void* self);

extern "C" void* bnet_HttpRequest_GetAdditionalInfo(TargetStruct* self)
{
    void* ptr = self->unk22648;

    if (ptr != nullptr)
    {
        return (void*)((uintptr_t)ptr + 0xA08);
    }

    return bnet_BaseHttpRequest_GetAdditionalInfo(self);
}
}   // namespace f4m_142674190

// @f4 0x1426741a0
// ?GetBody@?$HttpRequest@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_1426741b0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426741b0

// @f4 0x1426741c0
// ?GetBodySize@?$HttpRequest@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426741d0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426741d0

// @f4 0x1426741d0
// ?GetOperationId@?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@QEBA_KXZ
namespace f4m_1426741e0 {
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId(void** block)
{
    return block[1];
}
}   // namespace f4m_1426741e0

// @f4 0x1426741e0
// ?GetOperationId@?$HttpRequest@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426741f0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426741f0

// @f4 0x1426741f0
// ?GetSetupError@?$HttpRequest@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_142674200 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142674200

// @f4 0x142674200
// ?GetStatus@?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@QEAAAEAVHttpResponseInfo@2@XZ
namespace f4m_142674210 {
struct Obj { char m_pad[1]; };
Obj* bnet_Callback_GetStatus(Obj* self) { return (Obj*)((char*)self + 0x7e0); }
}   // namespace f4m_142674210

// @f4 0x142674210
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@MEBA_NXZ
namespace f4m_142674220 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace f4m_142674220

// @f4 0x142674220
// ?IsUsingDynamicBuffer@?$FixedString@D$0DC@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEBA_NXZ
namespace f4m_142674230 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool detail_FixedString_IsUsingDynamicBuffer() const;
};

// True once the cursor has moved from where it started.
bool Cursor::detail_FixedString_IsUsingDynamicBuffer() const
{
    return current - start != 0;
}
}   // namespace f4m_142674230

// @f4 0x142674230
// ?Reset@?$FixedString@D$0DC@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@IEAAXXZ
namespace f4m_142674240 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void detail_FixedString_Reset(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace f4m_142674240

// @f4 0x142674250
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_142674260 {
// name: vtable bnet::Entitlements::ConsumeRequest slot 6

void detail_FixedString_Append_7(void* sub);

// src: reasoned name (clears a sub-object of the manager stored at this+0x22648, then tail-calls its reset)
void ConsumeRequest_ResetResponse(void* self)
{
    char* manager = *(char**)((char*)self + 0x22648);
    if (*(void**)(manager + 0xa00) != 0)
        return;
    char* sub = manager + 0x9f8;
    *(void**)(sub + 8) = 0;
    *(uint8_t*)(sub + 0x10) = 0;
    detail_FixedString_Append_7(sub);
}
}   // namespace f4m_142674260

// @f4 0x142674280
// ?SetError@?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_142674290 {
struct Obj {
    char m_pad_0x0[0x7d8];
    void* m_value;
};

void bnet_Callback_SetError(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142674290

// @f4 0x142674290
// ?SetError@?$HttpRequest@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_1426742a0 {
uint64_t impl_UniquePtrFactory_StaticCast(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t bnet_HttpRequest_SetError(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x7d8) = arg3;
    impl_UniquePtrFactory_StaticCast(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}
}   // namespace f4m_1426742a0

// @f4 0x142674440
// ?SetSetupError@?$HttpRequest@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_142674450 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142674450

// @f4 0x142674450
// ?SetStatus@?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_142674460 {
struct Object;

struct Object
{
    uint8_t pad0[0x7e0];
    unsigned char m7e0; // +0x7e0
};

void bnet_HttpResponseInfo_op_assign(void*);

void bnet_Callback_SetStatus(Object* apArg1)
{
    bnet_HttpResponseInfo_op_assign(&apArg1->m7e0);
}
}   // namespace f4m_142674460

// @f4 0x142674460
// ?c_str@?$FixedString@D$0DC@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEBAPEBDXZ
namespace f4m_142674470 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* detail_FixedString_c_str(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_142674470

// @f4 0x142674470
// ?capacity@?$FixedString@D$0DC@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEBA_KXZ
namespace f4m_142674480 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr31(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x31;
}
}   // namespace f4m_142674480

// @f4 0x142674490
// ?get@?$UniquePtr@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@QEBAPEAV?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@2@XZ
namespace f4m_1426744a0 {
struct Object_1426744a0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get(const Object_1426744a0* object)
{
    return object->value;
}
}   // namespace f4m_1426744a0

// @f4 0x1426744a0
// ?length@?$FixedString@D$0DC@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEBA_KXZ
namespace f4m_1426744b0 {
// detail_FixedString_length: 8-byte field getter at offset 0x18.
// src: reasoned â€” plain qword getter shape.
struct Self1426744b0 {
    long long f00, f08, f10;
    long long value;
};

long long detail_FixedString_length(Self1426744b0* self) {
    return self->value;
}
}   // namespace f4m_1426744b0

// @f4 0x1426744b0
// ?reset@?$UniquePtr@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426744c0 {
// A resource handle paired with the function that releases it.
struct ReleasableHandle1426744c0 {
    void* handle;
    void (*release)(void* handle);
};

// Releases the handle through its callback, if any, and clears it.
void bnet_UniquePtr_reset(ReleasableHandle1426744c0* resource)
{
    if (resource->release)
        resource->release(resource->handle);
    resource->handle = 0;
}
}   // namespace f4m_1426744c0
