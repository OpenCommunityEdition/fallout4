#include "f4_common.h"
#include <vector>
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <stdexcept>
#include <stdint.h>
#include <intrin.h>

// @f4 0x14269cab0
// ??$Create@VCdpKeyResult@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VCdpKeyResult@bnet@@@2@PEAVCdpKeyResult@2@@Z
namespace f4m_14269cac0 {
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
}   // namespace f4m_14269cac0

// @f4 0x14269caf0
// ??$Delete@VCdpKeyResult@bnet@@@Memory@_impl@bnet@@SAXPEAVCdpKeyResult@2@@Z
namespace f4m_14269cb00 {
extern void* DAT_1465a34c0;

void bnet_CdpKeyResult_dtor(void* apArg1);

void impl_Memory_Delete(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_CdpKeyResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14269cb00

// @f4 0x14269cb20
// ??$Deleter@VCdpKeyResult@bnet@@@Memory@_impl@bnet@@SAXPEAVCdpKeyResult@2@@Z
namespace f4m_14269cb30 {
extern void* DAT_1465a34c0;

void bnet_CdpKeyResult_dtor(void* apArg1);

void impl_Memory_Deleter(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_CdpKeyResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14269cb30

// @f4 0x14269cda0
// ??$New@VCdpKeyResult@bnet@@@Memory@_impl@bnet@@SAPEAVCdpKeyResult@2@XZ
namespace f4m_14269cdb0 {
// A list head: first and last entry, count and owner, all cleared on construction.
struct ListHead
{
    void* first;
    void* last;
    void* count;
    void* owner;

    ListHead() : first(0), last(0), count(0), owner(0) {}
};

// Scratch data kept after a list head; not initialized on construction.
struct ListScratch
{
    void* current;
    void* previous;
    void* cursor;
    void* context;
};

// Two lists with their scratch areas, 0x80 bytes.
struct ListPair
{
    ListHead primary;
    ListScratch primaryScratch;
    ListHead secondary;
    ListScratch secondaryScratch;
};

extern void* (*impl_Memory_s_allocator)(size_t size);

// Allocates and constructs a ListPair through the allocation hook; returns null when the allocation fails.
ListPair* impl_Memory_New()
{
    return new (impl_Memory_s_allocator(sizeof(ListPair))) ListPair;
}
}   // namespace f4m_14269cdb0

// @f4 0x14269cdf0
// ??$SetData@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VCdpKeyResult@bnet@@@1@@Z
namespace f4m_14269ce00 {
struct MovePair_14269ce00 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_14269ce00& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_14269ce00 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_14269ce00 pair;

    void bnet_Callback_SetData(MovePair_14269ce00* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_14269ce00::bnet_Callback_SetData(MovePair_14269ce00* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_14269ce00

// @f4 0x14269ce40
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@
namespace f4m_14269ce50 {
namespace bnet {

class BaseTarget_14269ce50 {};
class DerivedSource_14269ce50 : public BaseTarget_14269ce50 {};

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
bnet::UniquePtr<bnet::BaseTarget_14269ce50> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14269ce50>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14269ce50*))
{
    bnet::UniquePtr<bnet::DerivedSource_14269ce50> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14269ce50>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14269ce50>(static_cast<bnet::BaseTarget_14269ce50*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14269ce50

// @f4 0x14269ce70
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$UniquePtr@V?$
namespace f4m_14269ce80 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_14269ce80

// @f4 0x14269cef0
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@V?$UniquePtr@VCdpKeyResult
namespace f4m_14269cf00 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_14269cf00;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_14269cf00* self, size_t cap);
void std_vector_push_back(SmallVec_14269cf00* self, const char* const* val);

struct SmallVec_14269cf00 {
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

struct CbSlot_14269cf00 {
    uint8_t unk00[0x18];
    ~CbSlot_14269cf00();
};

struct CbBase_14269cf00 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14269cf00 Clone() const;
};

struct Member215d8_14269cf00;
void impl_JsonBuilder_ctor(Member215d8_14269cf00* self);
struct Member215d8_14269cf00 {
    uint8_t unk00[0x1070];
    Member215d8_14269cf00() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_14269cf00();
};

struct HttpRequestBase_14269cf00;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_14269cf00* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14269cf00 {
    virtual ~HttpRequestBase_14269cf00();
    uint8_t unk08[0x1158];
    SmallVec_14269cf00 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14269cf00(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14269d520 { void AddUserAgentHeader(const void* globalInfo); };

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
class CdpKeyResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_14269cf00 {
public:
    Member215d8_14269cf00 m_215d8;
    CbSlot_14269cf00 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14269cf00& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CdpKeyResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14269cf00& cb, bool a7)
    : HttpRequestBase_14269cf00(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14269d520*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_14269cf00

// @f4 0x14269d220
// ??1?$FixedVector@H$0CA@$00V?$StdAllocator@H@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_14269d230 {
extern void (*DAT_1465a34c0)(void* buffer);

struct BufferedCollection
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;
    size_t pendingCount;

    void impl_FixedVector_dtor();
};

void BufferedCollection::impl_FixedVector_dtor()
{
    if (begin != end)
        end = begin;
    pendingCount = 0;

    if (begin)
    {
        DAT_1465a34c0(begin);
        begin = 0;
        end = 0;
        capacityEnd = 0;
    }
}
}   // namespace f4m_14269d230

// @f4 0x14269d270
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_14269d280 {
struct Member_14269d280 {
    ~Member_14269d280();   // 0x14260c2a0
};

struct Base_14269d280 {
    virtual ~Base_14269d280();   // 0x14260c030
};

struct HttpRequest_14269d280 : public Base_14269d280 {
    char unk08[0x215d0];
    Member_14269d280 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14269d280();
};

// src: PDB 1.10.155
HttpRequest_14269d280::~HttpRequest_14269d280() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14269d280

// @f4 0x14269d2d0
// ??1CdpKeyRequest@bnet@@UEAA@XZ
namespace f4m_14269d2e0 {
struct Member_14269d2e0 {
    ~Member_14269d2e0();   // 0x14260c2a0
};

struct Base_14269d2e0 {
    virtual ~Base_14269d2e0();   // 0x14260c030
};

struct HttpRequest_14269d2e0 : public Base_14269d2e0 {
    char unk08[0x215d0];
    Member_14269d2e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14269d2e0();
};

// src: PDB 1.10.155
HttpRequest_14269d2e0::~HttpRequest_14269d2e0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14269d2e0

// @f4 0x14269d330
// ??1CdpKeyResult@bnet@@QEAA@XZ
namespace f4m_14269d340 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// bnet_CdpKeyResult_dtor is the compiler's destructor for the small-value pair that Network_ThreadContainer_ctor builds on
// its stack (ThreadContainer_ThreadOptions_ctor constructs it, this frees it).  src: reasoned name (caller/copy constructors)
//
// Each member is a small vector: begin/end/capacityEnd pointers for a heap block, a 64-bit element
// count, and an inline buffer that is used while begin == end.  The destructor drops the heap block
// through the engine's global block free.  src: reasoned name (the copy routines' inline/heap test)
extern void (*DAT_1465a34c0)(void*);

struct Vec8 {
    void* begin;
    void* end;
    void* cap;
    uint64_t count;
    uint64_t items[4];

    ~Vec8() {
        if (begin != end)
            end = begin;
        count = 0;
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            cap = 0;
        }
    }
};

struct Vec4 {
    void* begin;
    void* end;
    void* cap;
    uint64_t count;
    uint32_t items[8];

    ~Vec4() {
        if (begin != end)
            end = begin;
        count = 0;
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            cap = 0;
        }
    }
};

struct SmallVecPair_14269d340 {
    Vec8 a;
    Vec4 b;
    ~SmallVecPair_14269d340();
};

SmallVecPair_14269d340::~SmallVecPair_14269d340()
{
}
}   // namespace f4m_14269d340

// @f4 0x14269d3e0
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_14269d3f0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14269d3f0 {
    ~Member_14269d3f0();   // 0x14260c2a0
};

struct Base_14269d3f0 {
    virtual ~Base_14269d3f0();   // 0x14260c030
};

struct HttpRequest_14269d3f0 : public Base_14269d3f0 {
    char unk08[0x215d0];
    Member_14269d3f0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14269d3f0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14269d3f0(HttpRequest_14269d3f0* p, unsigned int flags) {
    p->HttpRequest_14269d3f0::~HttpRequest_14269d3f0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14269d3f0

// @f4 0x14269d460
// ??_GCdpKeyRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14269d470 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14269d470 {
    ~Member_14269d470();   // 0x14260c2a0
};

struct Base_14269d470 {
    virtual ~Base_14269d470();   // 0x14260c030
};

struct HttpRequest_14269d470 : public Base_14269d470 {
    char unk08[0x215d0];
    Member_14269d470 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14269d470() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14269d470(HttpRequest_14269d470* p, unsigned int flags) {
    p->HttpRequest_14269d470::~HttpRequest_14269d470();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14269d470

// @f4 0x14269d4e0
// ??_GCdpKeyResult@bnet@@QEAAPEAXI@Z
namespace f4m_14269d4f0 {
void bnet_CdpKeyResult_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14269d4e0(void* apArg1, int apArg2)
{
    bnet_CdpKeyResult_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14269d4f0

// @f4 0x14269e140
// ?push_back@?$FixedVector@E$0CA@$00V?$StdAllocator@E@_impl@bnet@@@_impl@bnet@@QEAAX$$QEAE@Z
namespace f4m_14269e150 {
extern "C" void impl_FixedVector_CopyStaticToDynamic_2(void* self, uint64_t count);
extern "C" void std_vector_push_back_2(void* self, void* value);

struct Cls_14269e150 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void impl_FixedVector_push_back(Cls_14269e150* self, uint8_t* value)
{
    uint64_t rax = self->unk08;
    if (self->unk00 != rax) {
        std_vector_push_back_2(self, value);
    } else {
        uint64_t count = self->unk18 + 1;
        if (count > 0x20) {
            impl_FixedVector_CopyStaticToDynamic_2(self, count);
            std_vector_push_back_2(self, value);
        } else {
            uint8_t* dest = reinterpret_cast<uint8_t*>(self) + 0x1f + count;
            if (dest != nullptr) {
                *dest = *value;
            }
            self->unk18 += 1;
            return;
        }
    }
    self->unk18 = self->unk08 - self->unk00;
}
}   // namespace f4m_14269e150

// @f4 0x14269e1b0
// ?push_back@?$FixedVector@H$0CA@$00V?$StdAllocator@H@_impl@bnet@@@_impl@bnet@@QEAAXAEBH@Z
namespace f4m_14269e1c0 {
struct UIntVector
{
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;

    void std_vector_push_back_3(const uint32_t& value);
};

struct SmallUIntVector : UIntVector
{
    size_t count;
    uint32_t local[0x20];

    void impl_FixedVector_CopyStaticToDynamic_3(size_t capacity);
    void impl_FixedVector_push_back_2(const uint32_t& value);
};

void SmallUIntVector::impl_FixedVector_push_back_2(const uint32_t& value)
{
    if (first == last)
    {
        size_t required = count + 1;
        if (required > 0x20)
        {
            impl_FixedVector_CopyStaticToDynamic_3(required);
            std_vector_push_back_3(value);
            count = last - first;
        }
        else
        {
            new (&local[required - 1]) uint32_t(value);
            ++count;
        }
    }
    else
    {
        std_vector_push_back_3(value);
        count = last - first;
    }
}
}   // namespace f4m_14269e1c0

// @f4 0x14269e230
// ?reserve@?$FixedVector@H$0CA@$00V?$StdAllocator@H@_impl@bnet@@@_impl@bnet@@QEAAX_K@Z
namespace f4m_14269e240 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_14269e240 {
    char data[0x4];
};
struct Vector_14269e240 {
    Element_14269e240* first;
    Element_14269e240* last;
    Element_14269e240* end;
};
void std_vector_Reallocate(Vector_14269e240* vector, size_t count);

// Reserves room for count 0x4-byte elements.
inline void Reserve_14269e240(Vector_14269e240* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x3FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (32 when empty).
void impl_FixedVector_reserve(Vector_14269e240* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 32;
    if (count > capacity) {
        Reserve_14269e240(vector, count);
    }
}
}   // namespace f4m_14269e240
