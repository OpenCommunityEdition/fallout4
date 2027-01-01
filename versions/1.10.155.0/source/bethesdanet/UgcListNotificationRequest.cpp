#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <new>

// @f4 0x142638210
// ??$Create@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$FixedVector@VUgcNotification@bnet
namespace f4m_142638220 {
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
}   // namespace f4m_142638220

// @f4 0x142638250
// ??$Delete@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@Memory@_impl@bnet@@SAXPEAV?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAlloc
namespace f4m_142638260 {
extern void* DAT_1465a34c0;

void impl_FixedVector_dtor(void* apArg1);

void impl_Memory_Delete(void* apArg1)
{
    if (apArg1 != 0)
    {
        impl_FixedVector_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142638260

// @f4 0x142638280
// ??$Deleter@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@Memory@_impl@bnet@@SAXPEAV?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllo
namespace f4m_142638290 {
extern void* DAT_1465a34c0;

void impl_FixedVector_dtor(void* apArg1);

void impl_Memory_Deleter(void* apArg1)
{
    if (apArg1 != 0)
    {
        impl_FixedVector_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142638290

// @f4 0x1426382b0
// ??$New@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@Memory@_impl@bnet@@SAPEAV?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator
namespace f4m_1426382c0 {
extern void* (*impl_Memory_s_allocator)(size_t size);
struct Block_142692c40 {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x1568];
};

// Clears the block's first four pointers.
inline Block_142692c40* InitBlock_142692c40(Block_142692c40* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x2820-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_142692c40* impl_Memory_New()
{
    void* memory = impl_Memory_s_allocator(0x2820);
    return memory ? InitBlock_142692c40(static_cast<Block_142692c40*>(memory)) : 0;
}
}   // namespace f4m_1426382c0

// @f4 0x142638310
// ??$SetData@V?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@bnet@@@?$Callback@V?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@
namespace f4m_142638320 {
struct MovePair_142638320 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_142638320& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_142638320 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_142638320 pair;

    void bnet_Callback_SetData(MovePair_142638320* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_142638320::bnet_Callback_SetData(MovePair_142638320* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_142638320

// @f4 0x142638360
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$U
namespace f4m_142638370 {
namespace bnet {

class BaseTarget_142638370 {};
class DerivedSource_142638370 : public BaseTarget_142638370 {};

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
bnet::UniquePtr<bnet::BaseTarget_142638370> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142638370>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142638370*))
{
    bnet::UniquePtr<bnet::DerivedSource_142638370> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142638370>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142638370>(static_cast<bnet::BaseTarget_142638370*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142638370

// @f4 0x142638390
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Uni
namespace f4m_1426383a0 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_1426383a0

// @f4 0x1426383c0
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VUgcNotification@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVUgcNotification@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VUgcNotification@bnet@@@_impl@bnet@@@0@
namespace f4m_1426383d0 {
typedef uint8_t SlotStorage200[0x200];
extern void bnet_UgcNotification_dtor(SlotStorage200*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride200(SlotStorage200* begin, SlotStorage200* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_UgcNotification_dtor(begin);
        }
    }
}
}   // namespace f4m_1426383d0

// @f4 0x142638400
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VUgcNotification@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVUgcNotification@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VUgcNotification@bnet@@@_impl@bnet@@@0@
namespace f4m_142638410 {
typedef uint8_t SlotStorage200[0x200];
extern void bnet_UgcNotification_dtor(SlotStorage200*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride200_142638410(SlotStorage200* begin, SlotStorage200* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_UgcNotification_dtor(begin);
        }
    }
}
}   // namespace f4m_142638410

// @f4 0x142638510
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNe
namespace f4m_142638520 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142638520;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_142638520* self, size_t cap);
void std_vector_push_back(SmallVec_142638520* self, const char* const* val);

struct SmallVec_142638520 {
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

struct CbSlot_142638520 {
    uint8_t unk00[0x18];
    ~CbSlot_142638520();
};

struct CbBase_142638520 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142638520 Clone() const;
};

struct Member215d8_142638520;
void impl_JsonBuilder_ctor(Member215d8_142638520* self);
struct Member215d8_142638520 {
    uint8_t unk00[0x1070];
    Member215d8_142638520() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_142638520();
};

struct HttpRequestBase_142638520;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142638520* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142638520 {
    virtual ~HttpRequestBase_142638520();
    uint8_t unk08[0x1158];
    SmallVec_142638520 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142638520(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142638d80 { void AddUserAgentHeader(const void* globalInfo); };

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
class UgcNotification;
template <class Cb>
class HttpRequest : public HttpRequestBase_142638520 {
public:
    Member215d8_142638520 m_215d8;
    CbSlot_142638520 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142638520& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcNotification, 20, 1, bnet::_impl::StdAllocator<bnet::UgcNotification> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142638520& cb, bool a7)
    : HttpRequestBase_142638520(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142638d80*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_142638520

// @f4 0x142638780
// ??1?$FixedString@$0BE@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_142638790 {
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
}   // namespace f4m_142638790

// @f4 0x1426387b0
// ??1?$FixedString@$0O@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1426387c0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedString_dtor_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426387c0

// @f4 0x1426387e0
// ??1?$FixedString@D$0BE@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_1426387f0 {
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
}   // namespace f4m_1426387f0

// @f4 0x142638810
// ??1?$FixedString@D$0O@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_142638820 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142638820

// @f4 0x142638840
// ??1?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_142638850 {
void bnet_UgcNotification_dtor(void* entry);
void impl_FixedVector_clear(void* owner);

// One 512-byte entry.
struct Entry {
    ~Entry() { bnet_UgcNotification_dtor(this); }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
};

// The library's release hook for heap blocks.
extern void (*DAT_1465a34c0)(void* block);

// Destroys an object in place.
template <class T>
inline void DestroyObject(T* object)
{
    if (object) {
        object->~T();
    }
}

// Destroys the objects in [first, last).
template <class T>
inline void DestroyRange(T* first, T* last)
{
    for (; first != last; ++first) {
        DestroyObject(first);
    }
}

// Owns an array of entries.
class EntryList {
public:
    void Release();

    Entry* first;
    Entry* last;
    Entry* end;
};

// src: reasoned name (destroys every entry and frees the array)
// Releases the list and every entry in it.
void EntryList::Release()
{
    impl_FixedVector_clear(this);
    if (first) {
        DestroyRange(first, last);
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_142638850

// @f4 0x1426388b0
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_1426388c0 {
struct Member_1426388c0 {
    ~Member_1426388c0();   // 0x14260c2a0
};

struct Base_1426388c0 {
    virtual ~Base_1426388c0();   // 0x14260c030
};

struct HttpRequest_1426388c0 : public Base_1426388c0 {
    char unk08[0x215d0];
    Member_1426388c0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426388c0();
};

// src: PDB 1.10.155
HttpRequest_1426388c0::~HttpRequest_1426388c0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426388c0

// @f4 0x142638910
// ??1?$UniquePtr@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142638920 {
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
}   // namespace f4m_142638920

// @f4 0x142638950
// ??1?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@bnet@@QEAA@XZ
namespace f4m_142638960 {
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
}   // namespace f4m_142638960

// @f4 0x142638990
// ??1?$vector@VUgcNotification@bnet@@V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@std@@QEAA@XZ
namespace f4m_1426389a0 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_1426389a0 {
    uint64_t raw[0x200 / 8];
};

struct Vec_1426389a0 {
    Elem_1426389a0* first;
    Elem_1426389a0* last;
    Elem_1426389a0* end;

    void std_vector_dtor();
};

void bnet_UgcNotification_dtor(Elem_1426389a0* p);

// src: reasoned name (destroy and free element range)
void Vec_1426389a0::std_vector_dtor() {
    Elem_1426389a0* p = first;
    if (p) {
        for (Elem_1426389a0* q = last; p != q; ++p) {
            if (p) {
                bnet_UgcNotification_dtor(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_1426389a0

// @f4 0x142638a00
// ??1UgcListNotificationRequest@bnet@@UEAA@XZ
namespace f4m_142638a10 {
struct Member_142638a10 {
    ~Member_142638a10();   // 0x14260c2a0
};

struct Base_142638a10 {
    virtual ~Base_142638a10();   // 0x14260c030
};

struct HttpRequest_142638a10 : public Base_142638a10 {
    char unk08[0x215d0];
    Member_142638a10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142638a10();
};

// src: PDB 1.10.155
HttpRequest_142638a10::~HttpRequest_142638a10() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142638a10

// @f4 0x142638a60
// ??1UgcNotification@bnet@@QEAA@XZ
namespace f4m_142638a70 {
struct Block_142638a70 {
    void* data;
    void* end;
    void* capacity;
};

struct Holder_142638a70 {
    Block_142638a70 blockA;           // 0x00
    uint8_t unk18[0x18];
    Block_142638a70 blockB;           // 0x30
    uint8_t unk48[0x20];
    Block_142638a70 blockC;           // 0x68
    uint8_t unk80[0x108];
    Block_142638a70 blockD;           // 0x188
    uint8_t unk1A0[0x30];
    Block_142638a70 blockE;           // 0x1d0
};

extern void (*DAT_1465a34c0)(void*);

static inline void Release_142638a70(Block_142638a70* block)
{
    if (block->data != 0) {
        DAT_1465a34c0(block->data);
        block->data = 0;
        block->end = 0;
        block->capacity = 0;
    }
}

void bnet_UgcNotification_dtor(void* object)
{
    Holder_142638a70* holder = (Holder_142638a70*)object;
    Release_142638a70(&holder->blockE);
    Release_142638a70(&holder->blockD);
    Release_142638a70(&holder->blockC);
    Release_142638a70(&holder->blockB);
    Release_142638a70(&holder->blockA);
}
}   // namespace f4m_142638a70

// @f4 0x142638b20
// ??4?$FixedString@$0EAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEBD@Z
namespace f4m_142638b30 {
struct BnetBuffer_142638b30;
void detail_FixedString_Append(BnetBuffer_142638b30* self);
struct BnetBuffer_142638b30 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_142638b30& Reset();
};
BnetBuffer_142638b30& BnetBuffer_142638b30::Reset() { Clear(); detail_FixedString_Append(this); return *this; }
}   // namespace f4m_142638b30

// @f4 0x142638b50
// ??4?$FixedString@D$0EAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@PEBD@Z
namespace f4m_142638b60 {
// Appends text to the object's fixed string after clearing its cached state.
void detail_FixedString_Append(void* fixedString, const char* text);

struct AppendState {
    void* volatile value;
    void* volatile cachedValue;
    void* reserved10;
    void* tracker;
    bool volatile dirty;
};

AppendState* detail_FixedString_op_assign(AppendState* self, const char* text) {
    self->tracker = 0;
    self->dirty = false;
    self->cachedValue = self->value;
    detail_FixedString_Append(self, text);
    return self;
}
}   // namespace f4m_142638b60

// @f4 0x142638b80
// ??4?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_142638b90 {
struct CallbackOwnedPointer142638b90 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142638b90* MoveCallbackOwnedPointer_142638b90(CallbackOwnedPointer142638b90* destination, CallbackOwnedPointer142638b90* source)
{
    const CallbackOwnedPointer142638b90::Release sourceRelease = source->release;
    const CallbackOwnedPointer142638b90::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142638b90::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142638b90

// @f4 0x142638c10
// ??_G?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@QEAAPEAXI@Z
namespace f4m_142638c20 {
void impl_FixedVector_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142638c10(void* apArg1, int apArg2)
{
    impl_FixedVector_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142638c20

// @f4 0x142638c40
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI
namespace f4m_142638c50 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142638c50 {
    ~Member_142638c50();   // 0x14260c2a0
};

struct Base_142638c50 {
    virtual ~Base_142638c50();   // 0x14260c030
};

struct HttpRequest_142638c50 : public Base_142638c50 {
    char unk08[0x215d0];
    Member_142638c50 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142638c50() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142638c50(HttpRequest_142638c50* p, unsigned int flags) {
    p->HttpRequest_142638c50::~HttpRequest_142638c50();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142638c50

// @f4 0x142638cc0
// ??_GUgcListNotificationRequest@bnet@@UEAAPEAXI@Z
namespace f4m_142638cd0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142638cd0 {
    ~Member_142638cd0();   // 0x14260c2a0
};

struct Base_142638cd0 {
    virtual ~Base_142638cd0();   // 0x14260c030
};

struct HttpRequest_142638cd0 : public Base_142638cd0 {
    char unk08[0x215d0];
    Member_142638cd0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142638cd0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142638cd0(HttpRequest_142638cd0* p, unsigned int flags) {
    p->HttpRequest_142638cd0::~HttpRequest_142638cd0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142638cd0

// @f4 0x142638d40
// ??_GUgcNotification@bnet@@QEAAPEAXI@Z
namespace f4m_142638d50 {
void bnet_UgcNotification_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142638d40(void* apArg1, int apArg2)
{
    bnet_UgcNotification_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142638d50

// @f4 0x1426392a0
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEA
namespace f4m_1426392b0 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void impl_UniquePtrFactory_StaticCast(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    impl_UniquePtrFactory_StaticCast(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_1426392b0

// @f4 0x142639440
// ?SetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet
namespace f4m_142639450 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142639450

// @f4 0x142639450
// ?SetStatus@?$Callback@V?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAVHttpResponseI
namespace f4m_142639460 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_op_assign(void*);

void bnet_Callback_SetStatus(Object* apArg1)
{
    bnet_HttpResponseInfo_op_assign(&apArg1->m30);
}
}   // namespace f4m_142639460

// @f4 0x142639460
// ?StaticBuffer@?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@AEAAPEAVUgcNotification@3@_K@Z
namespace f4m_142639470 {
struct FUN_142639470_Entry
{
    uint8_t data[0x200];
};

// Reasoned: the entry at an index of the inline array at 0x20.
struct FUN_142639470_Table
{
    FUN_142639470_Entry* impl_FixedVector_StaticBuffer(uint64_t index);

    uint8_t      unk00[0x20];
    FUN_142639470_Entry entries[1]; // 0x20
};

FUN_142639470_Entry* FUN_142639470_Table::impl_FixedVector_StaticBuffer(uint64_t index)
{
    return &entries[index];
}
}   // namespace f4m_142639470

// @f4 0x142639470
// ?_Destroy@?$vector@VUgcNotification@bnet@@V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@std@@IEAAXPEAVUgcNotification@bnet@@0@Z
namespace f4m_142639480 {
struct Element_142691c20 {
    char data[0x200];
};
void bnet_UgcNotification_dtor(Element_142691c20* element);

// Destroys the element (when there is one).
inline void Destroy_142691c20(Element_142691c20* element)
{
    if (element) {
        bnet_UgcNotification_dtor(element);
    }
}

// Destroys the elements of [first, last).
void std_vector_Destroy(void* allocator, Element_142691c20* first, Element_142691c20* last)
{
    for (; first != last; ++first) {
        Destroy_142691c20(first);
    }
}
}   // namespace f4m_142639480

// @f4 0x1426395b0
// ?clear@?$vector@VUgcNotification@bnet@@V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@std@@QEAAXXZ
namespace f4m_1426395c0 {
struct BlockRange_1426395c0 {
    uint8_t* begin;  
    uint8_t* end;    
};

void bnet_UgcNotification_dtor(void* block);

void std_vector_clear(BlockRange_1426395c0* range)
{
    uint8_t* end = range->end;
    uint8_t* cursor = range->begin;
    if (cursor != end) {
        do {
            if (cursor != 0)
                bnet_UgcNotification_dtor(cursor);
            cursor += 0x200;
        } while (cursor != end);
        range->end = range->begin;
    } else {
        range->end = cursor;
    }
}
}   // namespace f4m_1426395c0

// @f4 0x142639680
// ?reset@?$UniquePtr@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142639690 {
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
}   // namespace f4m_142639690

// @f4 0x1426396c0
// ?reset@?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426396d0 {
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
}   // namespace f4m_1426396d0
