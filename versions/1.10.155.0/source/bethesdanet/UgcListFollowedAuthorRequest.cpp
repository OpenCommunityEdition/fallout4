#include "f4_common.h"
#include <vector>
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <memory>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x142636f50
// ??$Create@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAl
namespace f4m_142636f60 {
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
}   // namespace f4m_142636f60

// @f4 0x142636f90
// ??$Delete@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@Memory@_impl@bnet@@SAXPEAV?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bn
namespace f4m_142636fa0 {
extern void (*DAT_1465a34c0)(void* memory);   // free routine

class Base_FUN_142637fb0
{
public:
    ~Base_FUN_142637fb0();
    char* m_first;      // 0x00
    char* m_last;       // 0x08
};

class Holder_142636fa0 : public Base_FUN_142637fb0
{
public:
    ~Holder_142636fa0() {}
};

class Node_142636fa0 : public Holder_142636fa0
{
public:
    ~Node_142636fa0();
    void impl_FixedVector_ClearStaticBuffer();
    void std_vector_clear();
    static void operator delete(void* p) { DAT_1465a34c0(p); }

    char pad10[8];
    void* m_extra;      // 0x18
};

Node_142636fa0::~Node_142636fa0()
{
    if (m_first == m_last)
        impl_FixedVector_ClearStaticBuffer();
    else
        std_vector_clear();
    m_extra = 0;
}

void impl_Memory_Delete(Node_142636fa0* p)
{
    if (p)
    {
        p->~Node_142636fa0();
        Node_142636fa0::operator delete(p);
    }
}
}   // namespace f4m_142636fa0

// @f4 0x142636fe0
// ??$Deleter@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@Memory@_impl@bnet@@SAXPEAV?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@b
namespace f4m_142636ff0 {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*DAT_1465a34c0)(void* p); // bnet free function

void std_vector_Tidy(void* v); // std::vector::~vector

struct Vector_142636ff0
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void std_vector_clear(); // std::vector::clear
    ~Vector_142636ff0() { std_vector_Tidy(this); }
};

struct Obj_142636ff0
{
    Vector_142636ff0 items;
    unsigned __int64 count;
    ~Obj_142636ff0();
};

void impl_FixedVector_ClearStaticBuffer(Obj_142636ff0* self);

inline Obj_142636ff0::~Obj_142636ff0()
{
    if (items.empty())
        impl_FixedVector_ClearStaticBuffer(this);
    else
        items.std_vector_clear();
    count = 0;
}

void impl_Memory_Deleter(Obj_142636ff0* p)
{
    if (p)
    {
        p->~Obj_142636ff0();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_142636ff0

// @f4 0x142637030
// ??$New@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@Memory@_impl@bnet@@SAPEAV?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@
namespace f4m_142637040 {
// The engine allocator the object is obtained from.  src: reasoned name
extern "C" void* (*impl_Memory_s_allocator)(uint32_t size);

// A large engine object whose first four pointer members are cleared.  src: reasoned name
struct AllocatedObject {
    void* field00;                        // 0x000
    void* field08;                        // 0x008
    void* field10;                        // 0x010
    void* field18;                        // 0x018
    unsigned char remainder[0x5c0 - 0x20];  // 0x020

    AllocatedObject()
        : field00(0)
        , field08(0)
        , field10(0)
        , field18(0)
    {
    }

    static void* operator new(size_t size) { return impl_Memory_s_allocator((uint32_t)size); }
};

// Allocates and constructs the object.  src: reasoned name
AllocatedObject* impl_Memory_New()
{
    return new AllocatedObject();
}
}   // namespace f4m_142637040

// @f4 0x142637070
// ??$PlacementDelete@VUgcAuthor@bnet@@@Memory@_impl@bnet@@SAXPEAVUgcAuthor@2@@Z
namespace f4m_142637080 {
struct OwnedBlock_142637080
{
    void* data;       
    void* unk08;      
    void* unk10;      
};

extern void (*DAT_1465a34c0)(void*);

void impl_Memory_PlacementDelete(OwnedBlock_142637080* block)
{
    if (block != nullptr)
    {
        if (block->data != nullptr)
        {
            DAT_1465a34c0(block->data);
            block->data = nullptr;
            block->unk08 = nullptr;
            block->unk10 = nullptr;
        }
    }
}
}   // namespace f4m_142637080

// @f4 0x1426370b0
// ??$SetData@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@@?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAll
namespace f4m_1426370c0 {
struct MovePair_1426370c0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_1426370c0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_1426370c0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_1426370c0 pair;

    void bnet_Callback_SetData(MovePair_1426370c0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_1426370c0::bnet_Callback_SetData(MovePair_1426370c0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_1426370c0

// @f4 0x142637100
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$
namespace f4m_142637110 {
namespace bnet {

class BaseTarget_142637110 {};
class DerivedSource_142637110 : public BaseTarget_142637110 {};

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
bnet::UniquePtr<bnet::BaseTarget_142637110> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142637110>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142637110*))
{
    bnet::UniquePtr<bnet::DerivedSource_142637110> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142637110>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142637110>(static_cast<bnet::BaseTarget_142637110*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142637110

// @f4 0x142637130
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactor
namespace f4m_142637140 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_142637140

// @f4 0x142637160
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVUgcAuthor@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@bnet@@@0@@Z
namespace f4m_142637170 {
extern "C" void (__fastcall* DAT_1465a34c0)(void* p);

struct _142637170_Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x30];
};

// src: reasoned name
void __fastcall DestroyRange_142637170(_142637170_Item* first, _142637170_Item* last) {
    for (_142637170_Item* it = first; it != last; ++it) {
        if (it && it->a) {
            DAT_1465a34c0(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace f4m_142637170

// @f4 0x1426371c0
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVUgcAuthor@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@bnet@@@0@U_Nonscalar_ptr_it
namespace f4m_1426371d0 {
extern "C" void (__fastcall* DAT_1465a34c0)(void* p);

struct _1426371d0_Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x30];
};

// src: reasoned name
void __fastcall DestroyRange_1426371d0(_1426371d0_Item* first, _1426371d0_Item* last) {
    for (_1426371d0_Item* it = first; it != last; ++it) {
        if (it && it->a) {
            DAT_1465a34c0(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace f4m_1426371d0

// @f4 0x142637220
// ??$_Fn@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@bnet@@VUgcAuthor@3@@_Alloc_destroy@std@@SAXHAEAV?$StdAllocator@VUgcAuthor@bnet@@@_impl@bnet@@PEAVUgcAuthor@4@@Z
namespace f4m_142637230 {
extern unsigned __int64 DAT_1465a34c0;

// src: reasoned
// Returns a fixed-capacity vector's buffer to the allocator and empties its header.
void ReleaseFixedVectorStorage(unsigned __int64 param1, unsigned __int64 param2, __int64* fields)
{
    if (fields != nullptr && fields[0] != 0)
    {
        ((void (*)(__int64))DAT_1465a34c0)(fields[0]);
        fields[0] = 0;
        fields[1] = 0;
        fields[2] = 0;
    }
}
}   // namespace f4m_142637230

// @f4 0x142637260
// ??$destroy@VUgcAuthor@bnet@@@?$_Wrap_alloc@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@bnet@@@std@@QEAAXPEAVUgcAuthor@bnet@@@Z
namespace f4m_142637270 {
extern void* DAT_1465a34c0;

void std_Wrap_alloc_destroy(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace f4m_142637270

// @f4 0x142637290
// ??$destroy@VUgcAuthor@bnet@@@?$allocator_traits@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VUgcAuthor@bnet@@@_impl@bnet@@PEAVUgcAuthor@4@@Z
namespace f4m_1426372a0 {
extern void* DAT_1465a34c0;

void std_allocator_traits_destroy(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace f4m_1426372a0

// @f4 0x142637310
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AE
namespace f4m_142637320 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142637320;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_142637320* self, size_t cap);
void std_vector_push_back(SmallVec_142637320* self, const char* const* val);

struct SmallVec_142637320 {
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

struct CbSlot_142637320 {
    uint8_t unk00[0x18];
    ~CbSlot_142637320();
};

struct CbBase_142637320 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142637320 Clone() const;
};

struct Member215d8_142637320;
void impl_JsonBuilder_ctor(Member215d8_142637320* self);
struct Member215d8_142637320 {
    uint8_t unk00[0x1070];
    Member215d8_142637320() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_142637320();
};

struct HttpRequestBase_142637320;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142637320* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142637320 {
    virtual ~HttpRequestBase_142637320();
    uint8_t unk08[0x1158];
    SmallVec_142637320 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142637320(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142637930 { void AddUserAgentHeader(const void* globalInfo); };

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
class UgcAuthor;
template <class Cb>
class HttpRequest : public HttpRequestBase_142637320 {
public:
    Member215d8_142637320 m_215d8;
    CbSlot_142637320 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142637320& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcAuthor, 20, 1, bnet::_impl::StdAllocator<bnet::UgcAuthor> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142637320& cb, bool a7)
    : HttpRequestBase_142637320(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142637930*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_142637320

// @f4 0x1426374a0
// ??0UgcListFollowedAuthorRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@
namespace f4m_1426374b0 {
struct CbBase_142637320;
extern const char* bnet_UgcListFollowedAuthorRequest_ENDPOINT;

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class UgcAuthor;
typedef _impl::FixedVector<UgcAuthor, 20, true, _impl::StdAllocator<UgcAuthor> > UgcAuthorList;
typedef UniquePtr<UgcAuthorList> UgcAuthorResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<UgcAuthorResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142637320&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken(const void* options, bool enabled);
};
typedef HttpRequest<Callback<UgcAuthorResultType,HttpResponseInfo> > UgcListFollowedAuthorRequestBase;
class UgcListFollowedAuthorRequest : public UgcListFollowedAuthorRequestBase {
public:
    UgcListFollowedAuthorRequest(const void* options, const void* service, const CbBase_142637320& callback);
};

// src: RTTI for bnet::UgcListFollowedAuthorRequest and the bound HTTP base constructor.
UgcListFollowedAuthorRequest::UgcListFollowedAuthorRequest(const void* options, const void* service, const CbBase_142637320& callback)
    : UgcListFollowedAuthorRequestBase(6, service, bnet_UgcListFollowedAuthorRequest_ENDPOINT, 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken(options, true);
}
}
}   // namespace f4m_1426374b0

// @f4 0x142637520
// ??1?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_142637530 {
struct EntryStorage;
void std_vector_Tidy(EntryStorage*);
struct EntryStorage {
    void* begin;
    void* end;
    void* capacityEnd;
    ~EntryStorage() { std_vector_Tidy(this); }
};

struct InlineEntryList {
    EntryStorage heap;
    size_t inlineSize;
    ~InlineEntryList();
};
void impl_FixedVector_ClearStaticBuffer(InlineEntryList*);
void std_vector_clear(InlineEntryList*);

// src: reasoned from inline and heap element destruction followed by storage release
InlineEntryList::~InlineEntryList() {
    if (heap.begin == heap.end)
        impl_FixedVector_ClearStaticBuffer(this);
    else
        std_vector_clear(this);
    inlineSize = 0;
}
}   // namespace f4m_142637530

// @f4 0x142637560
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_142637570 {
struct Member_142637570 {
    ~Member_142637570();   // 0x14260c2a0
};

struct Base_142637570 {
    virtual ~Base_142637570();   // 0x14260c030
};

struct HttpRequest_142637570 : public Base_142637570 {
    char unk08[0x215d0];
    Member_142637570 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142637570();
};

// src: PDB 1.10.155
HttpRequest_142637570::~HttpRequest_142637570() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142637570

// @f4 0x1426375c0
// ??1?$UniquePtr@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_1426375d0 {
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
}   // namespace f4m_1426375d0

// @f4 0x142637600
// ??1?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@QEAA@XZ
namespace f4m_142637610 {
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
}   // namespace f4m_142637610

// @f4 0x142637640
// ??1?$vector@VUgcAuthor@bnet@@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@std@@QEAA@XZ
namespace f4m_142637650 {
void std_vector_Tidy();

void std_vector_dtor(void)
{
    std_vector_Tidy();
    return;
}
}   // namespace f4m_142637650

// @f4 0x142637650
// ??1UgcAuthor@bnet@@QEAA@XZ
namespace f4m_142637660 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_UgcAuthor_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142637660

// @f4 0x142637680
// ??1UgcListFollowedAuthorRequest@bnet@@UEAA@XZ
namespace f4m_142637690 {
struct Member_142637690 {
    ~Member_142637690();   // 0x14260c2a0
};

struct Base_142637690 {
    virtual ~Base_142637690();   // 0x14260c030
};

struct HttpRequest_142637690 : public Base_142637690 {
    char unk08[0x215d0];
    Member_142637690 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142637690();
};

// src: PDB 1.10.155
HttpRequest_142637690::~HttpRequest_142637690() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142637690

// @f4 0x1426376e0
// ??4?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426376f0 {
struct CallbackOwnedPointer1426376f0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1426376f0* MoveCallbackOwnedPointer_1426376f0(CallbackOwnedPointer1426376f0* destination, CallbackOwnedPointer1426376f0* source)
{
    const CallbackOwnedPointer1426376f0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1426376f0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1426376f0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1426376f0

// @f4 0x142637770
// ??_G?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@QEAAPEAXI@Z
namespace f4m_142637780 {
extern void impl_FixedVector_ClearStaticBuffer(void*);
extern void std_vector_clear(void*);
extern void std_vector_Tidy(void*);

struct SBase {
    ~SBase() {
        std_vector_Tidy(this);
    }
};

struct S : SBase {
    void* f0;
    void* f8;
    void* f10;
    void* f18;

    ~S() {
        if (f0 == f8) {
            impl_FixedVector_ClearStaticBuffer(this);
        } else {
            std_vector_clear(this);
        }
        f18 = nullptr;
    }
};

void* FUN_142637770(S* self, uint32_t flags) {
    self->~S();
    if (flags & 1) {
        ::operator delete(self);
    }
    return self;
}
}   // namespace f4m_142637780

// @f4 0x1426377d0
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_1426377e0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426377e0 {
    ~Member_1426377e0();   // 0x14260c2a0
};

struct Base_1426377e0 {
    virtual ~Base_1426377e0();   // 0x14260c030
};

struct HttpRequest_1426377e0 : public Base_1426377e0 {
    char unk08[0x215d0];
    Member_1426377e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426377e0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426377e0(HttpRequest_1426377e0* p, unsigned int flags) {
    p->HttpRequest_1426377e0::~HttpRequest_1426377e0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426377e0

// @f4 0x142637850
// ??_GUgcAuthor@bnet@@QEAAPEAXI@Z
namespace f4m_142637860 {
// src: reasoned name -- destroys a three-pointer holder through a registered
// cleanup callback and optionally releases the holder's own storage.
void FreeDefaultAlignedAllocation(void* ptr);

typedef void (*CleanupFn)(void*);
extern CleanupFn DAT_1465a34c0;

class Holder {
public:
    void* object;
    void* field08;
    void* field10;

    Holder* destroy(uint32_t flags);
};

Holder* Holder::destroy(uint32_t flags)
{
    if (this->object) {
        DAT_1465a34c0(this->object);
        this->object = nullptr;
        this->field08 = nullptr;
        this->field10 = nullptr;
    }
    if (flags & 1) {
        FreeDefaultAlignedAllocation(this);
    }
    return this;
}
}   // namespace f4m_142637860

// @f4 0x1426378a0
// ??_GUgcListFollowedAuthorRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426378b0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426378b0 {
    ~Member_1426378b0();   // 0x14260c2a0
};

struct Base_1426378b0 {
    virtual ~Base_1426378b0();   // 0x14260c030
};

struct HttpRequest_1426378b0 : public Base_1426378b0 {
    char unk08[0x215d0];
    Member_1426378b0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426378b0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426378b0(HttpRequest_1426378b0* p, unsigned int flags) {
    p->HttpRequest_1426378b0::~HttpRequest_1426378b0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426378b0

// @f4 0x142637bf0
// ?ClearStaticBuffer@?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@AEAAXXZ
namespace f4m_142637c00 {
extern "C" void* DAT_1465a34c0;

struct Cls_142637c00 {
    uint8_t unk00[0x18];
    uint64_t count;
    uint8_t unk20[0x48];
};

extern "C" void impl_FixedVector_ClearStaticBuffer(Cls_142637c00* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x20;
        do {
            void* ptr = *reinterpret_cast<void**>(p);
            if (ptr != nullptr) {
                reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(ptr);
                *reinterpret_cast<void**>(p) = nullptr;
                *reinterpret_cast<void**>(p + 8) = nullptr;
                *reinterpret_cast<void**>(p + 0x10) = nullptr;
            }
            ++i;
            p += 0x48;
        } while (i < self->count);
    }
}
}   // namespace f4m_142637c00

// @f4 0x142637c50
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBAPE
namespace f4m_142637c60 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace f4m_142637c60

// @f4 0x142637c70
// ?GetBody@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_142637c80 {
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
}   // namespace f4m_142637c80

// @f4 0x142637c90
// ?GetBodySize@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_142637ca0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_142637ca0

// @f4 0x142637ca0
// ?GetOperationId@?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEBA_KXZ
namespace f4m_142637cb0 {
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId(void** block)
{
    return block[1];
}
}   // namespace f4m_142637cb0

// @f4 0x142637cb0
// ?GetOperationId@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_142637cc0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142637cc0

// @f4 0x142637cc0
// ?GetRefDynamicBuffer@?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@AEAAAEAV?$vector@VUgcAuthor@bnet@@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@std@@XZ
namespace f4m_142637cd0 {
// Returns its argument unchanged.
void* impl_FixedVector_GetRefDynamicBuffer(void* object)
{
    return object;
}
}   // namespace f4m_142637cd0

// @f4 0x142637cd0
// ?GetRefDynamicBuffer@?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@AEBAAEBV?$vector@VUgcAuthor@bnet@@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@std@@XZ
namespace f4m_142637ce0 {
void* impl_FixedVector_GetRefDynamicBuffer_2(void* value)
{
    return value;
}
}   // namespace f4m_142637ce0

// @f4 0x142637ce0
// ?GetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA?AW4BN
namespace f4m_142637cf0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142637cf0

// @f4 0x142637cf0
// ?GetStatus@?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAAEAVHttpResponseInfo@2@XZ
namespace f4m_142637d00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_142637d00

// @f4 0x142637d00
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@
namespace f4m_142637d10 {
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
}   // namespace f4m_142637d10

// @f4 0x142637d10
// ?IsUsingDynamicBuffer@?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@AEBA_NXZ
namespace f4m_142637d20 {
class TESForm {
public:
    bool impl_FixedVector_IsUsingDynamicBuffer();

    void* vtable;
    void* unk08;
};

bool TESForm::impl_FixedVector_IsUsingDynamicBuffer()
{
    return vtable != unk08;
}
}   // namespace f4m_142637d20

// @f4 0x142637d20
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXP
namespace f4m_142637d30 {
void detail_FixedString_Append(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    detail_FixedString_Append(apArg1);
}
}   // namespace f4m_142637d30

// @f4 0x142637d50
// ?SetError@?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_142637d60 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_142637d60

// @f4 0x142637d60
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$Unique
namespace f4m_142637d70 {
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
}   // namespace f4m_142637d70

// @f4 0x142638020
// ?clear@?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@QEAAXXZ
namespace f4m_142638030 {
void impl_FixedVector_ClearStaticBuffer();
void std_vector_clear(void* a1);

void impl_FixedVector_clear(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        impl_FixedVector_ClearStaticBuffer();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_clear(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace f4m_142638030

// @f4 0x142638100
// ?destroy@?$StdAllocator@VUgcAuthor@bnet@@@_impl@bnet@@QEAAXPEAVUgcAuthor@3@@Z
namespace f4m_142638110 {
extern void* DAT_1465a34c0;

void impl_StdAllocator_destroy(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace f4m_142638110

// @f4 0x142638160
// ?reset@?$UniquePtr@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142638170 {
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
}   // namespace f4m_142638170

// @f4 0x1426381a0
// ?reset@?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426381b0 {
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
}   // namespace f4m_1426381b0
