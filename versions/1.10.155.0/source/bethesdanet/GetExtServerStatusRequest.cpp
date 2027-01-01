#include "f4_common.h"
#include <memory>
#include <type_traits>
#include <new>
#include <cstdint>
#include <utility>
#include <stdint.h>
#include <stdexcept>
#include <vector>
#include <stdarg.h>
#include <cstdarg>

// @f4 0x142694ff0
// ??$Create@VExtServerStatusResult@Status@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VExtServerStatusResult@Status@bnet@@@2@PEAVExtServerStatusResult@Status@2@@Z
namespace f4m_142695000 {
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
}   // namespace f4m_142695000

// @f4 0x142695030
// ??$Delete@VExtServerStatusResult@Status@bnet@@@Memory@_impl@bnet@@SAXPEAVExtServerStatusResult@Status@2@@Z
namespace f4m_142695040 {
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
}   // namespace f4m_142695040

// @f4 0x142695060
// ??$Deleter@VExtServerStatusResult@Status@bnet@@@Memory@_impl@bnet@@SAXPEAVExtServerStatusResult@Status@2@@Z
namespace f4m_142695070 {
struct TaskResource;

extern void (*DAT_1465a34c0)(TaskResource* resource);
void impl_FixedVector_dtor(TaskResource* resource);

void impl_Memory_Deleter(TaskResource* resource)
{
    if (resource)
    {
        impl_FixedVector_dtor(resource);
        DAT_1465a34c0(resource);
    }
}
}   // namespace f4m_142695070

// @f4 0x1426950a0
// ??$New@VExtServerStatusResult@Status@bnet@@@Memory@_impl@bnet@@SAPEAVExtServerStatusResult@Status@2@XZ
namespace f4m_1426950b0 {
extern void* (*impl_Memory_s_allocator)(size_t size);
struct Block_1426950b0 {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x300];
};

// Clears the block's first four pointers.
inline Block_1426950b0* InitBlock_1426950b0(Block_1426950b0* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x320-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_1426950b0* impl_Memory_New()
{
    void* memory = impl_Memory_s_allocator(0x320);
    return memory ? InitBlock_1426950b0(static_cast<Block_1426950b0*>(memory)) : 0;
}
}   // namespace f4m_1426950b0

// @f4 0x1426950e0
// ??$PlacementDelete@VStatusEntry@ExtServerStatusResult@Status@bnet@@@Memory@_impl@bnet@@SAXPEAVStatusEntry@ExtServerStatusResult@Status@2@@Z
namespace f4m_1426950f0 {
extern void (*DAT_1465a34c0)(void* allocation);

struct BufferRange {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;

    void Release()
    {
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

struct BufferWorkspace {
    BufferRange primary;
    std::aligned_storage<0x48, 8>::type workspaceState;
    BufferRange scratch;
};

void impl_Memory_PlacementDelete(BufferWorkspace* workspace)
{
    if (workspace) {
        workspace->scratch.Release();
        workspace->primary.Release();
    }
}
}   // namespace f4m_1426950f0

// @f4 0x142695140
// ??$PlacementNew@VStatusEntry@ExtServerStatusResult@Status@bnet@@V1234@@Memory@_impl@bnet@@SAPEAVStatusEntry@ExtServerStatusResult@Status@2@PEAX$$QEAV3452@@Z
namespace f4m_142695150 {
namespace bnet { namespace Status { struct ExtServerStatusResult { class StatusEntry {
public:
    StatusEntry(const StatusEntry&);
}; }; } }
typedef bnet::Status::ExtServerStatusResult::StatusEntry Entry;
Entry* impl_Memory_PlacementNew(Entry* dest, const Entry* src)
{
    return new (dest) Entry(*src);
}
}   // namespace f4m_142695150

// @f4 0x142695170
// ??$SetData@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VExtServerStatu
namespace f4m_142695180 {
// A value owned together with the routine that releases it.
struct OwnedValue {
    void Swap(OwnedValue& other)
    {
        void (*savedRelease)(void*) = release;
        release = other.release;
        other.release = savedRelease;
        void* savedValue = value;
        value = other.value;
        other.value = savedValue;
    }

    void Reset()
    {
        if (release) {
            release(value);
        }
        value = 0;
    }

    void* value;
    void (*release)(void* value);
};

struct ValueSlot {
    void bnet_Callback_SetData(OwnedValue& incoming);

    uint64_t unk00;
    uint64_t unk08;
    bool filled;
    OwnedValue held;
};

// Takes over the incoming value: the slot is marked filled, the two change places, and what the slot held before
// is released.
void ValueSlot::bnet_Callback_SetData(OwnedValue& incoming)
{
    filled = true;
    held.Swap(incoming);
    incoming.Reset();
}
}   // namespace f4m_142695180

// @f4 0x1426951c0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@
namespace f4m_1426951d0 {
namespace bnet {

class BaseTarget_1426951d0 {};
class DerivedSource_1426951d0 : public BaseTarget_1426951d0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426951d0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_1426951d0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426951d0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426951d0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426951d0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426951d0>(static_cast<bnet::BaseTarget_1426951d0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426951d0

// @f4 0x1426951f0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEA
namespace f4m_142695200 {
struct Request142695200;
// The completion callback.
void impl_Memory_Deleter_2(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request142695200* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142695200 {
    Request142695200* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_2 as its callback.
Request142695200* Request142695200::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_2, context, 0);
    return this;
}
}   // namespace f4m_142695200

// @f4 0x142695330
// ??$_Fn@V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@bnet@@VStatusEntry@ExtServerStatusResult@Status@3@V4563@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VStatusEntry@ExtServ
namespace f4m_142695340 {
namespace bnet {
namespace Status {

class ExtServerStatusResult
{
public:
    class StatusEntry
    {
    public:
        StatusEntry(const StatusEntry& a_rhs);
    };
};

}  // namespace Status
}  // namespace bnet

// The allocator of a container of status entries (stateless, without a construct member of its own).
struct StatusEntryAllocator_142695340
{
};

// std::_Alloc_construct's default path for an allocator without construct: copy-constructs a_value into the
// memory at a_where (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn(std::_Wrap_int, StatusEntryAllocator_142695340&, bnet::Status::ExtServerStatusResult::StatusEntry* a_where, const bnet::Status::ExtServerStatusResult::StatusEntry& a_value)
{
    ::new (static_cast<void*>(a_where)) bnet::Status::ExtServerStatusResult::StatusEntry(a_value);
}
}   // namespace f4m_142695340

// @f4 0x142695370
// ??$_Umove@PEAVStatusEntry@ExtServerStatusResult@Status@bnet@@@?$vector@VStatusEntry@ExtServerStatusResult@Status@bnet@@V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@4@@std@@IE
namespace f4m_142695380 {
struct Tag
{
};
void std_Uninit_move(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142695380

// @f4 0x1426953b0
// ??$_Uninit_move@PEAVStatusEntry@ExtServerStatusResult@Status@bnet@@PEAV1234@V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@4@V1234@@std@@YAPEAVStatusEntry@ExtServerStatusResult
namespace f4m_1426953c0 {
// src: PDB 1.10.155

namespace bnet {
namespace Status {
struct ExtServerStatusResult {
    class StatusEntry {
    public:
        uint8_t unk00[0xc0];
        StatusEntry(const StatusEntry&);
        ~StatusEntry();
    };
};
}
}

struct Alloc_1426953c0 {
    // src: rollback invokes the allocator with the element slot.
    void destroy_FUN_1426954d0(bnet::Status::ExtServerStatusResult::StatusEntry* p);
};

bnet::Status::ExtServerStatusResult::StatusEntry* UninitMove_1426953c0(
    bnet::Status::ExtServerStatusResult::StatusEntry* _First,
    bnet::Status::ExtServerStatusResult::StatusEntry* _Last,
    bnet::Status::ExtServerStatusResult::StatusEntry* _Dest,
    Alloc_1426953c0& _Al)
{
    bnet::Status::ExtServerStatusResult::StatusEntry* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) bnet::Status::ExtServerStatusResult::StatusEntry(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.destroy_FUN_1426954d0(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace f4m_1426953c0

// @f4 0x142695420
// ??$_Uninitialized_move@PEAVStatusEntry@ExtServerStatusResult@Status@bnet@@PEAV1234@U?$_Wrap_alloc@V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVStatusE
namespace f4m_142695430 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_142695430 {
};

void std_Uninit_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_142695430 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_142695430 tag;
    std_Uninit_move(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_142695430

// @f4 0x142695460
// ??$construct@VStatusEntry@ExtServerStatusResult@Status@bnet@@V1234@@?$_Wrap_alloc@V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@bnet@@@std@@QEAAXPEAVStatusEntry@ExtServerStatu
namespace f4m_142695470 {
namespace bnet {
namespace Status {

class ExtServerStatusResult
{
public:
    class StatusEntry
    {
    public:
        StatusEntry(const StatusEntry& a_rhs);
    };
};

}  // namespace Status
}  // namespace bnet

// The allocator of a container of status entries (it holds no state).
struct StatusEntryAllocator_142695470 {
    void std_Wrap_alloc_construct(bnet::Status::ExtServerStatusResult::StatusEntry* a_where, const bnet::Status::ExtServerStatusResult::StatusEntry& a_value);
};

// Copy-constructs a_value into the memory at a_where (nothing when a_where is null).
void StatusEntryAllocator_142695470::std_Wrap_alloc_construct(bnet::Status::ExtServerStatusResult::StatusEntry* a_where, const bnet::Status::ExtServerStatusResult::StatusEntry& a_value)
{
    ::new (static_cast<void*>(a_where)) bnet::Status::ExtServerStatusResult::StatusEntry(a_value);
}
}   // namespace f4m_142695470

// @f4 0x142695490
// ??$construct@VStatusEntry@ExtServerStatusResult@Status@bnet@@V1234@@?$allocator_traits@V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VStatusE
namespace f4m_1426954a0 {
// src: placeholder name std_allocator_traits_construct (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void ExtServerStatusResult_StatusEntry_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { ExtServerStatusResult_StatusEntry_ctor(this, &other); }
};

void std_allocator_traits_construct(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426954a0

// @f4 0x142695610
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@V?$UniqueP
namespace f4m_142695620 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142695620;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_142695620* self, size_t cap);
void std_vector_push_back(SmallVec_142695620* self, const char* const* val);

struct SmallVec_142695620 {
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

struct CbSlot_142695620 {
    uint8_t unk00[0x18];
    ~CbSlot_142695620();
};

struct CbBase_142695620 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142695620 Clone() const;
};

struct Member215d8_142695620;
void impl_JsonBuilder_ctor(Member215d8_142695620* self);
struct Member215d8_142695620 {
    uint8_t unk00[0x1070];
    Member215d8_142695620() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_142695620();
};

struct HttpRequestBase_142695620;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142695620* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142695620 {
    virtual ~HttpRequestBase_142695620();
    uint8_t unk08[0x1158];
    SmallVec_142695620 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142695620(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142695cb0 { void AddUserAgentHeader(const void* globalInfo); };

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
namespace Status { class ExtServerStatusResult; }
template <class Cb>
class HttpRequest : public HttpRequestBase_142695620 {
public:
    Member215d8_142695620 m_215d8;
    CbSlot_142695620 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142695620& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142695620& cb, bool a7)
    : HttpRequestBase_142695620(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142695cb0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_142695620

// @f4 0x1426958e0
// ??1?$FixedString@$0BA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1426958f0 {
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
}   // namespace f4m_1426958f0

// @f4 0x142695910
// ??1?$FixedString@D$0BA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_142695920 {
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
}   // namespace f4m_142695920

// @f4 0x142695940
// ??1?$FixedVector@VStatusEntry@ExtServerStatusResult@Status@bnet@@$03$00V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@4@@_impl@bnet@@QEAA@XZ
namespace f4m_142695950 {

extern void (*DAT_1465a34c0)(void*);

struct HeapVector;
struct _Elem_142696860;
void impl_FixedVector_ClearStaticBuffer(HeapVector* self);
void DestroyRange_142696860(HeapVector* self, _Elem_142696860* first, _Elem_142696860* last);

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            DestroyRange_142696860(this, first, last);
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    _Elem_142696860* first;
    _Elem_142696860* last;
    _Elem_142696860* limit;
};

struct ElementContainer
{
    __forceinline ~ElementContainer()
    {
        _Elem_142696860* first = heap.first;
        _Elem_142696860* last = heap.last;
        if (first == last)
            impl_FixedVector_ClearStaticBuffer(&heap);
        else
        {
            DestroyRange_142696860(&heap, first, last);
            heap.last = heap.first;
        }
        count = 0;
    }

    HeapVector heap;
    uint64_t count;
};

// src: reasoned name from the container layout; the target itself stays anonymous.
void impl_FixedVector_dtor(ElementContainer* owner)
{
    owner->~ElementContainer();
}

}   // namespace f4m_142695950

// @f4 0x1426959c0
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_1426959d0 {
struct Member_1426959d0 {
    ~Member_1426959d0();   // 0x14260c2a0
};

struct Base_1426959d0 {
    virtual ~Base_1426959d0();   // 0x14260c030
};

struct HttpRequest_1426959d0 : public Base_1426959d0 {
    char unk08[0x215d0];
    Member_1426959d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426959d0();
};

// src: PDB 1.10.155
HttpRequest_1426959d0::~HttpRequest_1426959d0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426959d0

// @f4 0x142695a20
// ??1?$vector@VStatusEntry@ExtServerStatusResult@Status@bnet@@V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@4@@std@@QEAA@XZ
namespace f4m_142695a30 {
extern void (*DAT_1465a34c0)(void* apMemory);
void std_vector_Destroy(void* apThis, void* apFirst, void* apLast);

void std_vector_dtor(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy(apThis, apThis[0], apThis[1]);
		DAT_1465a34c0(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace f4m_142695a30

// @f4 0x142695a70
// ??1GetExtServerStatusRequest@Status@bnet@@UEAA@XZ
namespace f4m_142695a80 {
struct Member_142695a80 {
    ~Member_142695a80();   // 0x14260c2a0
};

struct Base_142695a80 {
    virtual ~Base_142695a80();   // 0x14260c030
};

struct HttpRequest_142695a80 : public Base_142695a80 {
    char unk08[0x215d0];
    Member_142695a80 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142695a80();
};

// src: PDB 1.10.155
HttpRequest_142695a80::~HttpRequest_142695a80() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142695a80

// @f4 0x142695b00
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_142695b10 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142695b10 {
    ~Member_142695b10();   // 0x14260c2a0
};

struct Base_142695b10 {
    virtual ~Base_142695b10();   // 0x14260c030
};

struct HttpRequest_142695b10 : public Base_142695b10 {
    char unk08[0x215d0];
    Member_142695b10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142695b10() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142695b10(HttpRequest_142695b10* p, unsigned int flags) {
    p->HttpRequest_142695b10::~HttpRequest_142695b10();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142695b10

// @f4 0x142695b80
// ??_GExtServerStatusResult@Status@bnet@@QEAAPEAXI@Z
namespace f4m_142695b90 {
void impl_FixedVector_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142695b80(void* apArg1, int apArg2)
{
    impl_FixedVector_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142695b90

// @f4 0x142695bb0
// ??_GGetExtServerStatusRequest@Status@bnet@@UEAAPEAXI@Z
namespace f4m_142695bc0 {

extern "C" void op_delete(void* p);

struct HttpRequestBase {
    virtual ~HttpRequestBase();

    char pad08[0x215d0];
};

struct JsonBuilder {
    ~JsonBuilder();

    char data[0x1070];
};

struct HttpRequest_142695bc0 : HttpRequestBase {
    virtual ~HttpRequest_142695bc0()
    {
        if (callbackFunction)
            callbackFunction(callbackArgument);
        callbackArgument = 0;
    }

    JsonBuilder jsonBuilder;             // +0x215d8
    void* callbackArgument;              // +0x22648
    void (*callbackFunction)(void*);     // +0x22650
};

// src: PDB 1.10.155
void* FUN_142695bb0(HttpRequest_142695bc0* p, unsigned int flags)
{
    p->HttpRequest_142695bc0::~HttpRequest_142695bc0();
    if (flags & 1)
        op_delete(p);
    return p;
}

}   // namespace f4m_142695bc0

// @f4 0x142695c30
// ??_GStatusEntry@ExtServerStatusResult@Status@bnet@@QEAAPEAXI@Z
namespace f4m_142695c40 {
uint64_t op_delete(uint64_t);
extern uint64_t (*DAT_1465a34c0)(uint64_t);

uint64_t FUN_142695c30(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    if (!(value181 == 0)) {
        DAT_1465a34c0(value181);
        *reinterpret_cast<uint64_t*>(arg1 + 0x60) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x68) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = static_cast<uint64_t>(0);
    }
    const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value491 == 0)) {
        DAT_1465a34c0(value491);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        op_delete(arg1);
    }
    return arg1;
}
}   // namespace f4m_142695c40

// @f4 0x142696080
// ?ClearStaticBuffer@?$FixedVector@VStatusEntry@ExtServerStatusResult@Status@bnet@@$03$00V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@4@@_impl@bnet@@AEAAXXZ
namespace f4m_142696090 {
extern void (*DAT_1465a34c0)(void*);

struct Buffer_142696090
{
    void* data;                 // 0x00
    uint64_t size;              // 0x08
    uint64_t capacity;          // 0x10

    void Clear()
    {
        if (data)
        {
            DAT_1465a34c0(data);
            data = 0;
            size = 0;
            capacity = 0;
        }
    }
};

struct Entry_142696090
{
    Buffer_142696090 first;     // 0x00
    char pad18[0x60 - 0x18];
    Buffer_142696090 second;    // 0x60
    char pad78[0xc0 - 0x78];
};

struct Container_142696090
{
    char pad00[0x18];
    uint64_t count;             // 0x18
    Entry_142696090 entries[1]; // 0x20

    void impl_FixedVector_ClearStaticBuffer();
};

void Container_142696090::impl_FixedVector_ClearStaticBuffer()
{
    uint64_t i = 0;
    for (; i < count; ++i)
    {
        Entry_142696090* e = &entries[i];
        e->second.Clear();
        e->first.Clear();
    }
}
}   // namespace f4m_142696090

// @f4 0x142696420
// ?CopyStaticToDynamic@?$FixedVector@VStatusEntry@ExtServerStatusResult@Status@bnet@@$03$00V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@4@@_impl@bnet@@AEAAX_K@Z
namespace f4m_142696430 {
extern void (*DAT_1465a34c0)(void* memory);

// A vector with a small inline buffer; its heap block goes back through the free hook.
template <int N>
struct InlineVector {
    void* first;
    void* last;
    void* end;
    void* unk18;
    char buffer[N];

    void Release()
    {
        if (first) {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct Element {
    InlineVector<0x38> keys;
    uint32_t unk58;
    InlineVector<0x40> values;

    void Destroy()
    {
        values.Release();
        keys.Release();
    }
};

struct ElementVector {
    Element* first;
    Element* last;
    Element* end;

    void std_vector_Reallocate(size_t count);
    void std_vector_push_back_2(const Element& element);
};

struct ElementList {
    ElementVector heap;
    size_t count;
    Element items[4];

    void impl_FixedVector_CopyStaticToDynamic_2(size_t capacity);
};

// Moves the inline elements into the heap vector once more than four are needed.
void ElementList::impl_FixedVector_CopyStaticToDynamic_2(size_t capacity)
{
    if (static_cast<size_t>(heap.end - heap.first) < capacity) {
        if (capacity > static_cast<size_t>(-1) / sizeof(Element)) {
            std::_Xlength_error("vector<T> too long");
        }
        heap.std_vector_Reallocate(capacity);
    }
    for (size_t i = 0; i < count; ++i) {
        heap.std_vector_push_back_2(items[i]);
    }
    for (size_t i = 0; i < count; ++i) {
        items[i].Destroy();
    }
}
}   // namespace f4m_142696430

// @f4 0x142696520
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBAPEBDHH@Z
namespace f4m_142696530 {
struct Callback142696530 {
    char pad000[0x258];
    char response[8];  // 258
};

// The shared empty response.
void* bnet_BaseHttpRequest_GetAdditionalInfo();

// Stand-in for bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::AccountInfoResult>, bnet::HttpResponseInfo>>.
struct HttpRequest142696530 {
    char pad00000[0x22648];
    Callback142696530* callback;  // 22648

    void* bnet_HttpRequest_GetAdditionalInfo();
};

// src: RTTI - bnet::HttpRequest<...AccountInfoResult...>, virtual function slot 5: the callback's response info,
// or the shared empty one.
void* HttpRequest142696530::bnet_HttpRequest_GetAdditionalInfo()
{
    if (callback != NULL)
    {
        return callback->response;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo();
}
}   // namespace f4m_142696530

// @f4 0x142696540
// ?GetBody@?$HttpRequest@V?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_142696550 {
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
}   // namespace f4m_142696550

// @f4 0x142696560
// ?GetBodySize@?$HttpRequest@V?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_142696570 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_142696570

// @f4 0x142696570
// ?GetKey@ElementNode@bnet@@QEBAAEBV?$BasicSubString@D@2@XZ
namespace f4m_142696580 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* bnet_ElementNode_GetKey(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142696580

// @f4 0x142696580
// ?GetOperationId@?$HttpRequest@V?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_142696590 {
// Callback payload held by the HTTP request; the returned pointer lives at offset 8.
struct ExtServerStatusCallback
{
    void* pad;
    void* result;
};

// Object whose layout supplies the callback pointer at offset 0x22648.
struct ExtServerStatusRequest
{
    char pad[0x22648];
    ExtServerStatusCallback* callback;
};

// Virtual slot 7 of HttpRequest<Callback<UniquePtr<ExtServerStatusResult>>, HttpResponseInfo>.  // src: RTTI
void* bnet_HttpRequest_GetOperationId(ExtServerStatusRequest* request)
{
    return request->callback->result;
}
}   // namespace f4m_142696590

// @f4 0x142696590
// ?GetRefDynamicBuffer@?$FixedVector@VStatusEntry@ExtServerStatusResult@Status@bnet@@$03$00V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@4@@_impl@bnet@@AEAAAEAV?$vector@VStatusE
namespace f4m_1426965a0 {
// Returns its argument unchanged.
void* impl_FixedVector_GetRefDynamicBuffer(void* object)
{
    return object;
}
}   // namespace f4m_1426965a0

// @f4 0x1426965a0
// ?GetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_1426965b0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426965b0

// @f4 0x1426965b0
// ?IsOverflowEnabled@?$FixedVector@VStatusEntry@ExtServerStatusResult@Status@bnet@@$03$00V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@4@@_impl@bnet@@CA_NXZ
namespace f4m_1426965c0 {
// Always true (a trivial override).
bool impl_FixedVector_IsOverflowEnabled()
{
    return true;
}
}   // namespace f4m_1426965c0

// @f4 0x1426965c0
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBA_NXZ
namespace f4m_1426965d0 {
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
}   // namespace f4m_1426965d0

// @f4 0x1426965d0
// ?IsUsingDynamicBuffer@?$FixedString@D$0BA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEBA_NXZ
namespace f4m_1426965e0 {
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
}   // namespace f4m_1426965e0

// @f4 0x1426965e0
// ?Reset@?$FixedString@D$0BA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@IEAAXXZ
namespace f4m_1426965f0 {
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
}   // namespace f4m_1426965f0

// @f4 0x142696600
// ?Set@?$FixedString@$0DC@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAXPEBD_K@Z
namespace f4m_142696610 {
extern "C" void detail_FixedString_Append(void* rcx);

void impl_FixedString_Set(void* rcx) {
    uint64_t* field_18 = (uint64_t*)((uint8_t*)rcx + 0x18);
    *field_18 = 0;

    uint8_t* field_20 = (uint8_t*)((uint8_t*)rcx + 0x20);
    *field_20 = 0;
    
    void* vtable = *(void**)rcx;
    void** field_8 = (void**)((uint8_t*)rcx + 0x8);
    *field_8 = vtable;

    detail_FixedString_Append(rcx);
}
}   // namespace f4m_142696610

// @f4 0x142696620
// ?Set@?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAXPEBD_K@Z
namespace f4m_142696630 {
extern "C" void detail_FixedString_Append_2(void* rcx);

void impl_FixedString_Set_2(void* rcx) {
    uint64_t* field_18 = (uint64_t*)((uint8_t*)rcx + 0x18);
    *field_18 = 0;

    uint8_t* field_20 = (uint8_t*)((uint8_t*)rcx + 0x20);
    *field_20 = 0;
    
    void* vtable = *(void**)rcx;
    void** field_8 = (void**)((uint8_t*)rcx + 0x8);
    *field_8 = vtable;

    detail_FixedString_Append_2(rcx);
}
}   // namespace f4m_142696630

// @f4 0x142696640
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_142696650 {
void detail_FixedString_Append_3(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    detail_FixedString_Append_3(apArg1);
}
}   // namespace f4m_142696650

// @f4 0x142696670
// ?SetError@?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_142696680 {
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
}   // namespace f4m_142696680

// @f4 0x142696680
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_142696690 {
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
}   // namespace f4m_142696690

// @f4 0x142696980
// ?_Reallocate@?$vector@VStatusEntry@ExtServerStatusResult@Status@bnet@@V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@4@@std@@IEAAX_K@Z
namespace f4m_142696990 {
// std::vector<bnet::Status::ExtServerStatusResult::StatusEntry, bnet allocator>::_Reallocate
namespace bnet { namespace Status { class ExtServerStatusResult {
public:
    class StatusEntry
    {
    public:
        char data[0xc0];
    };
}; } }

typedef bnet::Status::ExtServerStatusResult::StatusEntry StatusEntry;

extern void* (*impl_Memory_s_allocator)(unsigned __int64 auiSize); // bnet allocate
extern void (*DAT_1465a34c0)(void* apMem);              // bnet free

struct Alloc_142696990
{
    StatusEntry* allocate(unsigned __int64 _Count) { return (StatusEntry*)impl_Memory_s_allocator(_Count * sizeof(StatusEntry)); }
    void deallocate(StatusEntry* _Ptr, unsigned __int64) { DAT_1465a34c0(_Ptr); }
};
struct NonscalarTag_142696990 {};
inline NonscalarTag_142696990 _Ptr_cat_142696990(StatusEntry*, StatusEntry*)
{
    NonscalarTag_142696990 _Cat;
    return _Cat;
}

class StatusEntryVector;
StatusEntry* std_Uninit_move(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_142696990& _Al, StatusEntry* _Pval, NonscalarTag_142696990 _Tag); // _Uninitialized_move
inline StatusEntry* _Uninitialized_move_142696990(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_142696990& _Al)
{
    return std_Uninit_move(_First, _Last, _Dest, _Al, (StatusEntry*)0, _Ptr_cat_142696990(_First, _Dest));
}
void std_vector_Destroy(StatusEntryVector* apThis, StatusEntry* _First, StatusEntry* _Last) throw(); // _Destroy

class StatusEntryVector
{
public:
    Alloc_142696990 _Getal() const { return Alloc_142696990(); }
    unsigned __int64 size() const { return _Mylast - _Myfirst; }
    StatusEntry* _Umove(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Ptr)
    {
        return _Uninitialized_move_142696990(_First, _Last, _Ptr, _Getal());
    }
    void std_vector_Reallocate(unsigned __int64 _Count); // _Reallocate

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

void StatusEntryVector::std_vector_Reallocate(unsigned __int64 _Count)
{
    Alloc_142696990 _Al = _Getal();
    StatusEntry* _Ptr = _Al.allocate(_Count);
    try
    {
        _Umove(_Myfirst, _Mylast, _Ptr);
    }
    catch (...)
    {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }
    unsigned __int64 _Size = size();
    if (_Myfirst != 0)
    {
        std_vector_Destroy(this, _Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_142696990

// @f4 0x142696a50
// ?_Reserve@?$vector@VStatusEntry@ExtServerStatusResult@Status@bnet@@V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@4@@std@@IEAAX_K@Z
namespace f4m_142696a60 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_142696a60 {
    char data[0xc0];
};
struct Vector_142696a60 {
    Element_142696a60* first;
    Element_142696a60* last;
    Element_142696a60* end;
};
size_t std_vector_Grow_to(Vector_142696a60* vector, size_t count);
void std_vector_Reallocate(Vector_142696a60* vector, size_t capacity);

// Makes room for count more 0xc0-byte elements (growth from std_vector_Grow_to, reallocation by std_vector_Reallocate).
void std_vector_Reserve(Vector_142696a60* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x155555555555555 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, std_vector_Grow_to(vector, size + count));
    }
}
}   // namespace f4m_142696a60

// @f4 0x142696af0
// ?_Tidy@?$vector@VStatusEntry@ExtServerStatusResult@Status@bnet@@V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@4@@std@@IEAAXXZ
namespace f4m_142696b00 {
extern void (*DAT_1465a34c0)(void* apMemory);
void std_vector_Destroy(void* apThis, void* apFirst, void* apLast);

void std_vector_Tidy(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy(apThis, apThis[0], apThis[1]);
		DAT_1465a34c0(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace f4m_142696b00

// @f4 0x142696b60
// ?_Xlen@?$vector@VStatusEntry@ExtServerStatusResult@Status@bnet@@V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@4@@std@@IEBAXXZ
namespace f4m_142696b70 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142696b70

// @f4 0x142696ba0
// ?append@?$FixedString@D$0DC@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_142696bb0 {
void detail_FixedString_Append(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append(apThis);
	return apThis;
}
}   // namespace f4m_142696bb0

// @f4 0x142696c90
// ?clear@?$FixedVector@VStatusEntry@ExtServerStatusResult@Status@bnet@@$03$00V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@4@@_impl@bnet@@QEAAXXZ
namespace f4m_142696ca0 {
struct Range_142696ca0
{
    char* first;                // 0x00
    char* last;                 // 0x08
    char* end;                  // 0x10
    uint64_t marker;            // 0x18
};

void impl_FixedVector_ClearStaticBuffer(Range_142696ca0* range, char* first, char* last);
void std_vector_Destroy(Range_142696ca0* range, char* first, char* last);

// Empties the range: an empty range goes through impl_FixedVector_ClearStaticBuffer, otherwise its items are destroyed by std_vector_Destroy.
void impl_FixedVector_clear(Range_142696ca0* range)
{
    if (range->first == range->last)
    {
        impl_FixedVector_ClearStaticBuffer(range, range->first, range->last);
    }
    else
    {
        std_vector_Destroy(range, range->first, range->last);
        range->last = range->first;
    }
    range->marker = 0;
}
}   // namespace f4m_142696ca0

// @f4 0x142696ce0
// ?clear@?$vector@VStatusEntry@ExtServerStatusResult@Status@bnet@@V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@4@@std@@QEAAXXZ
namespace f4m_142696cf0 {
extern "C" {
    void std_vector_Destroy(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void std_vector_clear(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;
    
    std_vector_Destroy(self, arg_rdx, arg_r8);
    
    self->unk_field_0 = self->unk_field_0; 
    
    
    
    
    self->unk_field_1 = self->unk_field_0;
}
}   // namespace f4m_142696cf0

// @f4 0x142696d10
// ?construct@?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@bnet@@QEAAXPEAVStatusEntry@ExtServerStatusResult@Status@3@$$QEAV4563@@Z
namespace f4m_142696d20 {
namespace bnet { namespace Status {
class ExtServerStatusResult {
public:
    class StatusEntry {
    public:
        StatusEntry(const StatusEntry& other);
            uint64_t unk00;
            uint64_t unk08;
    };
};
}
namespace _impl {
template <class T>
class StdAllocator {
public:
    void impl_StdAllocator_construct(T* p, const T& val);   // construct
};
}
}

typedef bnet::Status::ExtServerStatusResult::StatusEntry StatusEntry;

// bnet::_impl::StdAllocator<StatusEntry>::construct (placement copy)
template <>
void bnet::_impl::StdAllocator<StatusEntry>::impl_StdAllocator_construct(StatusEntry* p, const StatusEntry& val) {
    ::new (static_cast<void*>(p)) StatusEntry(val);
}
}   // namespace f4m_142696d20

// @f4 0x142696de0
// ?format@?$FixedString@D$0BA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBDZZ
namespace f4m_142696df0 {
void detail_FixedString_vFormat(void* apThis, const char* apFormat, va_list aArgs);

void* detail_FixedString_format(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	detail_FixedString_vFormat(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_142696df0

// @f4 0x142696e60
// ?push_back@?$FixedVector@VStatusEntry@ExtServerStatusResult@Status@bnet@@$03$00V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@4@@_impl@bnet@@QEAAX$$QEAVStatusEntry@ExtServerSta
namespace f4m_142696e70 {
// small-buffer container of bnet::Status::ExtServerStatusResult::StatusEntry: add
namespace bnet { namespace Status { class ExtServerStatusResult {
public:
    class StatusEntry
    {
    public:
        StatusEntry(const StatusEntry& rhs);
        char data[0xc0];
    };
}; } }

typedef bnet::Status::ExtServerStatusResult::StatusEntry StatusEntry;

class StatusEntryVector
{
public:
    bool _Inside(const StatusEntry* _Ptr) const
    {
        return (_Ptr < _Mylast && _Myfirst <= _Ptr);
    }
    std::allocator<StatusEntry> _Getal() const { return std::allocator<StatusEntry>(); }
    void std_vector_Reserve(unsigned __int64 _Count); // _Reserve
    void std_vector_push_back_2(const StatusEntry& _Val);  // push_back
    unsigned __int64 size() const { return _Mylast - _Myfirst; }
    bool empty() const { return _Myfirst == _Mylast; }

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

class StatusEntryList
{
public:
    void impl_FixedVector_CopyStaticToDynamic_2(unsigned __int64 auiCount); // move the inline entries to the vector
    void impl_FixedVector_push_back(const StatusEntry& arEntry);

    StatusEntryVector kVector;        // +0x00
    unsigned __int64 uiCount;         // +0x18
    StatusEntry kInline[4];           // +0x20
};

void StatusEntryList::impl_FixedVector_push_back(const StatusEntry& arEntry)
{
    if (!kVector.empty())
    {
        kVector.std_vector_push_back_2(arEntry);
        uiCount = kVector.size();
    }
    else
    {
        unsigned __int64 uiNew = uiCount + 1;
        if (uiNew > 4)
        {
            impl_FixedVector_CopyStaticToDynamic_2(uiNew);
            kVector.std_vector_push_back_2(arEntry);
            uiCount = kVector.size();
        }
        else
        {
            std::allocator<StatusEntry>().construct(&kInline[uiNew - 1], arEntry);
            ++uiCount;
        }
    }
}
}   // namespace f4m_142696e70

// @f4 0x142696f20
// ?push_back@?$vector@VStatusEntry@ExtServerStatusResult@Status@bnet@@V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@4@@std@@QEAAX$$QEAVStatusEntry@ExtServerStatusResult@Status@b
namespace f4m_142696f30 {
// std::vector<bnet::Status::ExtServerStatusResult::StatusEntry>::push_back
namespace bnet { namespace Status { class ExtServerStatusResult {
public:
    class StatusEntry
    {
    public:
        StatusEntry(const StatusEntry& rhs);
        char data[0xc0];
    };
}; } }

typedef bnet::Status::ExtServerStatusResult::StatusEntry StatusEntry;

class StatusEntryVector
{
public:
    bool _Inside(const StatusEntry* _Ptr) const
    {
        return (_Ptr < _Mylast && _Myfirst <= _Ptr);
    }
    std::allocator<StatusEntry> _Getal() const { return std::allocator<StatusEntry>(); }
    void std_vector_Reserve(unsigned __int64 _Count); // _Reserve
    void std_vector_push_back_2(const StatusEntry& _Val);  // push_back

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

void StatusEntryVector::std_vector_push_back_2(const StatusEntry& _Val)
{
    if (_Inside(&_Val))
    {
        unsigned __int64 _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend)
            std_vector_Reserve(1);
        _Getal().construct(_Mylast, _Myfirst[_Idx]);
        ++_Mylast;
    }
    else
    {
        if (_Mylast == _Myend)
            std_vector_Reserve(1);
        _Getal().construct(_Mylast, _Val);
        ++_Mylast;
    }
}
}   // namespace f4m_142696f30

// @f4 0x142696ff0
// ?reserve@?$FixedString@D$0BA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_142697000 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char DAT_1430383c0[];
extern char DAT_14303b180[];
struct Bytes_142697000 {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log(int level, const char* file, const char* message);
void std_vector_Reallocate_2(Bytes_142697000* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x10.
void detail_FixedString_reserve(Bytes_142697000* bytes, size_t count)
{
    if (count > 0x10) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, DAT_14303b180);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate_2(bytes, count);
        }
    }
}
}   // namespace f4m_142697000

// @f4 0x1426970d0
// ?reserve@?$vector@VStatusEntry@ExtServerStatusResult@Status@bnet@@V?$StdAllocator@VStatusEntry@ExtServerStatusResult@Status@bnet@@@_impl@4@@std@@QEAAX_K@Z
namespace f4m_1426970e0 {
// A 192-byte element.  src: reasoned name
struct Element {
    uint8_t m_pad00[0xc0];
};

// A vector of 96-byte elements.  src: reasoned name
struct ElementVector {
    uint8_t* m_begin;     // +0x00
    uint8_t* m_end;       // +0x08
    uint8_t* m_capacity;  // +0x10
};

// Reallocates the vector for the requested element count.  src: reasoned name
extern "C" void std_vector_Reallocate(void* vector, size_t count);

// The standard library's length-error reporter.  src: CRT
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char*);
}

// Grows the vector so it can hold count elements.  src: reasoned name
void ReserveElements(ElementVector* self, size_t count)
{
    ptrdiff_t capacity = (self->m_capacity - self->m_begin) / (ptrdiff_t)sizeof(Element);
    if ((size_t)capacity >= count)
        return;

    if (count > (size_t)-1 / sizeof(Element))
        std::_Xlength_error("vector<T> too long");

    std_vector_Reallocate(self, count);
}
}   // namespace f4m_1426970e0

// @f4 0x142697160
// ?str@?$BasicSubString@D@bnet@@QEBA?AV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@XZ
namespace f4m_142697170 {
// A bnet string value (bnet::_impl::_detail::FixedString storage), built from a pointer and a length and returned by value.
struct Buffer_142697170
{
    void* first;
    void* last;
    void* end;
    Buffer_142697170() : first(0), last(0), end(0) {}
    ~Buffer_142697170();
};

struct String_142697170
{
    Buffer_142697170 buffer;
    void* extra;
    char flags;
    String_142697170(const char* text, unsigned __int64 length) : extra(0), flags(0)
    {
        buffer.last = buffer.first;
        detail_FixedString_Append_4(text, length);
    }
    void detail_FixedString_Append_4(const char* text, unsigned __int64 length); // FixedString::Append
};

struct View_142697170
{
    const char* text;
    unsigned __int64 length;
    String_142697170 bnet_BasicSubString_str() const;
};

String_142697170 View_142697170::bnet_BasicSubString_str() const
{
    return String_142697170(text, length);
}
}   // namespace f4m_142697170

// @f4 0x1426971b0
// ?vFormat@?$FixedString@D$0BA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAHPEBDPEAD@Z
namespace f4m_1426971c0 {
extern int impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_1426971c0 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x10];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0xf);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void detail_FixedString_reserve(DynFixedString_1426971c0* self, size_t needed);

int DynFixedString_1426971c0::FormatV(const char* fmt, va_list args) {
    int needed = impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            detail_FixedString_reserve(this, neededSize + 1);
        }
        int written = impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace f4m_1426971c0
