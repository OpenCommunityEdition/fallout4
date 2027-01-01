#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <memory>
#include <string.h>
#include <utility>
#include <vector>
#include <stdexcept>

// @f4 0x14266fe00
// ??$Create@V?$Vector@VItem@Entitlements@bnet@@@_impl@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$Vector@VItem@Entitlements@bnet@@@_impl@bnet@@@2@PEAV?$Vector@VItem@Entitlements@bnet@@@12@@Z
namespace f4m_14266fe10 {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void impl_Memory_Deleter(BNetOwnedObject* object);

typedef std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> BNetOwnedObjectPtr;

// src: reasoned name (bnet object pointer wrapped with its delete function)
BNetOwnedObjectPtr MakeBNetUniquePtr_14266fe10(BNetOwnedObject* object)
{
    return BNetOwnedObjectPtr(object, impl_Memory_Deleter);
}
}   // namespace f4m_14266fe10

// @f4 0x14266fed0
// ??$New@V?$Vector@VItem@Entitlements@bnet@@@_impl@bnet@@@Memory@_impl@bnet@@SAPEAV?$Vector@VItem@Entitlements@bnet@@@12@XZ
namespace f4m_14266fee0 {
extern void* (*impl_Memory_s_allocator)(size_t size);
struct Block_14268d730 {
    void* a;
    void* b;
    void* c;
};

// Clears the block's three pointers.
inline Block_14268d730* InitBlock_14268d730(Block_14268d730* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    return block;
}

// Allocates a cleared three-pointer block through the function at 0x1465a34b8.
Block_14268d730* impl_Memory_New()
{
    void* memory = impl_Memory_s_allocator(0x18);
    return memory ? InitBlock_14268d730(static_cast<Block_14268d730*>(memory)) : 0;
}
}   // namespace f4m_14266fee0

// @f4 0x14266ff20
// ??$PlacementNew@VItem@Entitlements@bnet@@V123@@Memory@_impl@bnet@@SAPEAVItem@Entitlements@2@PEAX$$QEAV342@@Z
namespace f4m_14266ff30 {
namespace Entitlements_Item_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

Entitlements_Item_ctor::Entitlement* impl_Memory_PlacementNew(void* ptr, const Entitlements_Item_ctor::Entitlement& value)
{
    return ::new (ptr) Entitlements_Item_ctor::Entitlement(value);
}
}   // namespace f4m_14266ff30

// @f4 0x14266ff60
// ??$SetData@V?$UniquePtr@V?$Vector@VItem@Entitlements@bnet@@@_impl@bnet@@@bnet@@@?$Callback@V?$UniquePtr@V?$Vector@VItem@Entitlements@bnet@@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$U
namespace f4m_14266ff70 {
struct MovePair_14266ff70 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_14266ff70& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_14266ff70 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_14266ff70 pair;

    void bnet_Callback_SetData(MovePair_14266ff70* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_14266ff70::bnet_Callback_SetData(MovePair_14266ff70* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_14266ff70

// @f4 0x14266ffb0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$Vector@VItem@Entitlements@bnet@@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@V?$Vector@VItem@Entitleme
namespace f4m_14266ffc0 {
namespace bnet {

class BaseTarget_14266ffc0 {};
class DerivedSource_14266ffc0 : public BaseTarget_14266ffc0 {};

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
bnet::UniquePtr<bnet::BaseTarget_14266ffc0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14266ffc0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14266ffc0*))
{
    bnet::UniquePtr<bnet::DerivedSource_14266ffc0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14266ffc0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14266ffc0>(static_cast<bnet::BaseTarget_14266ffc0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14266ffc0

// @f4 0x14266ffe0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$Vector@VItem@Entitlements@bnet@@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bn
namespace f4m_14266fff0 {
struct Request14266fff0;
// The completion callback.
void impl_Memory_Deleter_2(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request14266fff0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14266fff0 {
    Request14266fff0* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_2 as its callback.
Request14266fff0* Request14266fff0::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_2, context, 0);
    return this;
}
}   // namespace f4m_14266fff0

// @f4 0x142670010
// ??$_Copy_impl@PEAW4Platform@bnet@@PEAW412@@std@@YAPEAW4Platform@bnet@@PEAW412@00@Z
namespace f4m_142670020 {
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *std_Copy_impl(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}
}   // namespace f4m_142670020

// @f4 0x142670050
// ??$_Copy_impl@PEAW4Platform@bnet@@PEAW412@@std@@YAPEAW4Platform@bnet@@PEAW412@00U_Scalar_ptr_iterator_tag@0@@Z
namespace f4m_142670060 {
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *std_Copy_impl_2(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}
}   // namespace f4m_142670060

// @f4 0x142670090
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VItem@Entitlements@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVItem@Entitlements@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VItem@Entitlements@bnet@@@_impl@bne
namespace f4m_1426700a0 {
typedef uint8_t SlotStorage518[0x518];
extern void Entitlements_Item_dtor(SlotStorage518*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride518(SlotStorage518* begin, SlotStorage518* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            Entitlements_Item_dtor(begin);
        }
    }
}
}   // namespace f4m_1426700a0

// @f4 0x1426700d0
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VItem@Entitlements@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVItem@Entitlements@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VItem@Entitlements@bnet@@@_impl@bne
namespace f4m_1426700e0 {
typedef uint8_t SlotStorage518[0x518];
extern void Entitlements_Item_dtor(SlotStorage518*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride518_1426700e0(SlotStorage518* begin, SlotStorage518* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            Entitlements_Item_dtor(begin);
        }
    }
}
}   // namespace f4m_1426700e0

// @f4 0x142670130
// ??$_Fn@V?$StdAllocator@VItem@Entitlements@bnet@@@_impl@bnet@@VItem@Entitlements@3@V453@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VItem@Entitlements@bnet@@@_impl@bnet@@PEAVItem@Entitlements@4@$$QEA
namespace f4m_142670140 {
// The element type; its constructor from another element is Entitlements_Item_ctor.
struct Element_142670140;

Element_142670140* Entitlements_Item_ctor(Element_142670140* a_this, Element_142670140& a_source);

struct Element_142670140
{
    void* m_unk00;

    Element_142670140(Element_142670140&& a_source) { Entitlements_Item_ctor(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_142670140
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn(std::_Wrap_int, ElementAllocator_142670140&, Element_142670140* a_where, Element_142670140&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_142670140(std::forward<Element_142670140>(a_value));
}
}   // namespace f4m_142670140

// @f4 0x142670170
// ??$_Umove@PEAVItem@Entitlements@bnet@@@?$vector@VItem@Entitlements@bnet@@V?$StdAllocator@VItem@Entitlements@bnet@@@_impl@3@@std@@IEAAPEAVItem@Entitlements@bnet@@PEAV234@00@Z
namespace f4m_142670180 {
struct Tag
{
};
void std_Uninit_move(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142670180

// @f4 0x1426701b0
// ??$_Uninit_move@PEAVItem@Entitlements@bnet@@PEAV123@V?$StdAllocator@VItem@Entitlements@bnet@@@_impl@3@V123@@std@@YAPEAVItem@Entitlements@bnet@@PEAV123@00AEAU?$_Wrap_alloc@V?$StdAllocator@VItem@Entitle
namespace f4m_1426701c0 {
// src: PDB 1.10.155

struct Elem_1426701c0 {
    uint8_t unk00[0x518];
    __forceinline Elem_1426701c0(Elem_1426701c0& o);
    ~Elem_1426701c0();
};
void Entitlements_Item_ctor(Elem_1426701c0* dst, Elem_1426701c0* src);
inline Elem_1426701c0::Elem_1426701c0(Elem_1426701c0& o) { Entitlements_Item_ctor(this, &o); }

// src: exception rollback destroys a constructed element only when its slot is non-null.
void DestroyElement_FUN_142670eb0(Elem_1426701c0* element);

struct Alloc_1426701c0 {
    void destroy(Elem_1426701c0* p) { if (p) DestroyElement_FUN_142670eb0(p); }
};

Elem_1426701c0* UninitMove_1426701c0(Elem_1426701c0* _First, Elem_1426701c0* _Last, Elem_1426701c0* _Dest, Alloc_1426701c0& _Al) {
    Elem_1426701c0* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Elem_1426701c0(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.destroy(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace f4m_1426701c0

// @f4 0x142670210
// ??$_Uninitialized_move@PEAVItem@Entitlements@bnet@@PEAV123@U?$_Wrap_alloc@V?$StdAllocator@VItem@Entitlements@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVItem@Entitlements@bnet@@PEAV123@00AEAU?$_Wrap_alloc@V?
namespace f4m_142670220 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_142670220 {
};

void std_Uninit_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_142670220 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_142670220 tag;
    std_Uninit_move(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_142670220

// @f4 0x142670250
// ??$construct@VItem@Entitlements@bnet@@V123@@?$_Wrap_alloc@V?$StdAllocator@VItem@Entitlements@bnet@@@_impl@bnet@@@std@@QEAAXPEAVItem@Entitlements@bnet@@$$QEAV234@@Z
namespace f4m_142670260 {
// src: placeholder name std_Wrap_alloc_construct (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void Entitlements_Item_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { Entitlements_Item_ctor(this, &other); }
};

void std_Wrap_alloc_construct(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_142670260

// @f4 0x142670280
// ??$construct@VItem@Entitlements@bnet@@V123@@?$allocator_traits@V?$StdAllocator@VItem@Entitlements@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VItem@Entitlements@bnet@@@_impl@bnet@@PEAVItem@Entitlem
namespace f4m_142670290 {
// src: PC_PDB_2019 0x142670290 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void Entitlements_Item_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { Entitlements_Item_ctor(this, &other); }
};

void std_allocator_traits_construct(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_142670290

// @f4 0x142670300
// ??0?$FixedString@$0CB@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_142670310 {
// Copy constructor (append function detail_FixedString_Append unnamed) of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class DynFixedString_14263ebe0
{
public:
    DynFixedString_14263ebe0(const DynFixedString_14263ebe0& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void detail_FixedString_Append(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

DynFixedString_14263ebe0::DynFixedString_14263ebe0(const DynFixedString_14263ebe0& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    detail_FixedString_Append(other.c_str(), length);
}
}   // namespace f4m_142670310

// @f4 0x1426703a0
// ??0?$FixedString@$0MI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_1426703b0 {
// Copy constructor (append function detail_FixedString_Append_2 unnamed) of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class DynFixedString_1426715f0
{
public:
    DynFixedString_1426715f0(const DynFixedString_1426715f0& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void detail_FixedString_Append_2(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

DynFixedString_1426715f0::DynFixedString_1426715f0(const DynFixedString_1426715f0& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    detail_FixedString_Append_2(other.c_str(), length);
}
}   // namespace f4m_1426703b0

// @f4 0x142670420
// ??0?$FixedString@D$0CB@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_142670430 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append (detail_FixedString_Append) is not in the symbol map, so the buffer size is unknown.
class FixedString_142670430
{
public:
    FixedString_142670430(const FixedString_142670430& that);

private:
    void detail_FixedString_Append(const char* ptr, size_t len);     // Append
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

FixedString_142670430::FixedString_142670430(const FixedString_142670430& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    detail_FixedString_Append(that.c_str(), that.length());
}
}   // namespace f4m_142670430

// @f4 0x1426704c0
// ??0?$FixedString@D$0MI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_1426704d0 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class InlineString200 {
    StringHeapStorage heap;
    size_t length;
    char local[200];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void detail_FixedString_Append_2(const char*, size_t);
    InlineString200(const InlineString200& other);
};

// src: reasoned from inline character capacity and string append
InlineString200::InlineString200(const InlineString200& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    detail_FixedString_Append_2(other.data(), other.size());
}
}   // namespace f4m_1426704d0

// @f4 0x142670540
// ??0?$FixedVector@H$07$00V?$StdAllocator@H@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_142670550 {
// src: PC_PDB_2019 0x142670550
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_142670550 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_142670550(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_142670550::FixedVectorImpl_142670550(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign(this, apFirst, apLast);
}
}   // namespace f4m_142670550

// @f4 0x1426705a0
// ??0?$FixedVector@W4Platform@bnet@@$07$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_1426705b0 {
// src: PC_PDB_2019 0x1426705b0
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1426705b0 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1426705b0(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign_2(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426705b0::FixedVectorImpl_1426705b0(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign_2(this, apFirst, apLast);
}
}   // namespace f4m_1426705b0

// @f4 0x142670600
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@V?$Vector@VItem@Entitlements@bnet@@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callbac
namespace f4m_142670610 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142670610;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_142670610* self, size_t cap);
void std_vector_push_back(SmallVec_142670610* self, const char* const* val);

struct SmallVec_142670610 {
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

struct CbSlot_142670610 {
    uint8_t unk00[0x18];
    ~CbSlot_142670610();
};

struct CbBase_142670610 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142670610 Clone() const;
};

struct Member215d8_142670610;
void impl_JsonBuilder_ctor(Member215d8_142670610* self);
struct Member215d8_142670610 {
    uint8_t unk00[0x1070];
    Member215d8_142670610() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_142670610();
};

struct HttpRequestBase_142670610;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142670610* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142670610 {
    virtual ~HttpRequestBase_142670610();
    uint8_t unk08[0x1158];
    SmallVec_142670610 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142670610(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142671510 { void AddUserAgentHeader(const void* globalInfo); };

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
namespace Entitlements { class Item; }
template <class Cb>
class HttpRequest : public HttpRequestBase_142670610 {
public:
    Member215d8_142670610 m_215d8;
    CbSlot_142670610 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142670610& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142670610& cb, bool a7)
    : HttpRequestBase_142670610(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142671510*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_142670610

// @f4 0x1426707d0
// ??0Item@Entitlements@bnet@@QEAA@AEBV012@@Z
namespace f4m_1426707e0 {
void detail_FixedString_Append_3(void*, const void*, void*);
void detail_FixedString_Append_4(void*, const void*, void*);
void detail_FixedString_Append_2(void*, const void*, void*);
void detail_FixedString_Append_5(void*, const void*, void*);
void detail_FixedString_Append(void*, const void*, void*);
void detail_FixedString_Append_6(void*, const void*, void*);
void impl_FixedVector_op_assign(void*, const void*);
void impl_FixedVector_op_assign_2(void*, const void*);

struct FixedStr256
{
    void* m0;
    void* m8;
    char buf[0x100];

    FixedStr256(const FixedStr256& other)
    {
        m8 = 0;
        buf[0] = 0;
        detail_FixedString_Append_3(this, other.buf, other.m8);
    }
};

// The heap block of a string or list, freed when copying the content fails.
template <class Owner>
struct DynBlock
{
    void* volatile m0;
    void* volatile m8;
    void* m10;

    DynBlock()
    {
        m0 = 0;
        m8 = 0;
        m10 = 0;
    }
    ~DynBlock();
};

template <int N, void (*AppendFn)(void*, const void*, void*)>
struct DynStr
{
    DynBlock<char> block;
    void* m18;
    char buf[N];
    DynStr(const DynStr& other) : m18(0)
    {
        buf[0] = 0;
        block.m8 = block.m0;
        const char* p = (const char*)other.block.m0;
        if (other.block.m10 == p)
            p = other.buf;
        AppendFn(this, p, other.m18);
    }
    ~DynStr();
};

template <int N, void (*AssignFn)(void*, const void*)>
struct DynVec
{
    DynBlock<DynVec> block;
    void* m18;
    uint8_t buf[N];
    DynVec(const DynVec& other) : m18(0)
    {
        AssignFn(this, &other);
    }
    ~DynVec();
};

struct Entitlements_Item_ctor
{
    int m0;
    int m4;
    int m8;
    int mc;
    FixedStr256 s1;
    DynStr<0x38, detail_FixedString_Append_4> s2;
    DynStr<0xc8, detail_FixedString_Append_2> s3;
    DynStr<0x50, detail_FixedString_Append_5> s4;
    int m2d0;
    int m2d4;
    int m2d8;
    int m2dc;
    int m2e0;
    DynStr<0x28, detail_FixedString_Append> s5;
    uint8_t m330;
    uint8_t m331;
    uint8_t m332;
    void* m338;
    DynStr<0x28, detail_FixedString_Append_6> s6;
    FixedStr256 s7;
    DynVec<0x20, impl_FixedVector_op_assign> v1;
    DynVec<0x20, impl_FixedVector_op_assign_2> v2;

    Entitlements_Item_ctor(const Entitlements_Item_ctor& other);
};

Entitlements_Item_ctor::Entitlements_Item_ctor(const Entitlements_Item_ctor& other)
    : m0(other.m0)
    , m4(other.m4)
    , m8(other.m8)
    , mc(other.mc)
    , s1(other.s1)
    , s2(other.s2)
    , s3(other.s3)
    , s4(other.s4)
    , m2d0(other.m2d0)
    , m2d4(other.m2d4)
    , m2d8(other.m2d8)
    , m2dc(other.m2dc)
    , m2e0(other.m2e0)
    , s5(other.s5)
    , m330(other.m330)
    , m331(other.m331)
    , m332(other.m332)
    , m338(other.m338)
    , s6(other.s6)
    , s7(other.s7)
    , v1(other.v1)
    , v2(other.v2)
{
}
}   // namespace f4m_1426707e0

// @f4 0x142670a90
// ??0Item@Entitlements@bnet@@QEAA@XZ
namespace f4m_142670aa0 {
// src: reasoned
struct RangeBuf {
    volatile uint64_t pBegin, pCur; uint64_t pEnd, pCap;
    volatile uint8_t bFlag;
    void Init() { pBegin = 0; pCur = 0; pEnd = 0; pCap = 0; bFlag = 0; pCur = pBegin; }
};
// src: reasoned
struct Small {
    uint64_t v; uint8_t f;
    void Init() { v = 0; f = 0; }
};
// src: reasoned
struct Quad {
    uint64_t a, b, c, d;
    void Init() { a = 0; b = 0; c = 0; d = 0; }
};
struct Holder {
    char pad0[0x18];
    Small s0;
    char pad1[0x120 - 0x18 - sizeof(Small)];
    RangeBuf r0;
    char pad2[0x178 - 0x120 - sizeof(RangeBuf)];
    RangeBuf r1;
    char pad3[0x260 - 0x178 - sizeof(RangeBuf)];
    RangeBuf r2;
    char pad4[0x2e8 - 0x260 - sizeof(RangeBuf)];
    RangeBuf r3;
    char pad5[0x340 - 0x2e8 - sizeof(RangeBuf)];
    RangeBuf r4;
    char pad6[0x390 - 0x340 - sizeof(RangeBuf)];
    Small s1;
    char pad7[0x498 - 0x390 - sizeof(Small)];
    Quad q0;
    char pad8[0x4d8 - 0x498 - sizeof(Quad)];
    Quad q1;
};

Holder* Entitlements_Item_ctor_2(Holder* self) {
    self->s0.Init();
    self->r0.Init();
    self->r1.Init();
    self->r2.Init();
    self->r3.Init();
    self->r4.Init();
    self->s1.Init();
    self->q0.Init();
    self->q1.Init();
    return self;
}
}   // namespace f4m_142670aa0

// @f4 0x142670cc0
// ??1?$FixedVector@H$07$00V?$StdAllocator@H@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_142670cd0 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void impl_FixedVector_dtor(ArrayBuffer* buffer)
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
}   // namespace f4m_142670cd0

// @f4 0x142670d10
// ??1?$FixedVector@W4Platform@bnet@@$07$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_142670d20 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void impl_FixedVector_dtor_2(ArrayBuffer* buffer)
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
}   // namespace f4m_142670d20

// @f4 0x142670d60
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@V?$Vector@VItem@Entitlements@bnet@@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_142670d70 {
struct Member_142670d70 {
    ~Member_142670d70();   // 0x14260c2a0
};

struct Base_142670d70 {
    virtual ~Base_142670d70();   // 0x14260c030
};

struct HttpRequest_142670d70 : public Base_142670d70 {
    char unk08[0x215d0];
    Member_142670d70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142670d70();
};

// src: PDB 1.10.155
HttpRequest_142670d70::~HttpRequest_142670d70() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142670d70

// @f4 0x142670dc0
// ??1?$Vector@VItem@Entitlements@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_142670dd0 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_142670dd0 {
    uint64_t raw[0x518 / 8];
};

struct Vec_142670dd0 {
    Elem_142670dd0* first;
    Elem_142670dd0* last;
    Elem_142670dd0* end;

    void impl_Vector_dtor();
};

void Entitlements_Item_dtor(Elem_142670dd0* p);

// src: reasoned name (destroy and free element range)
void Vec_142670dd0::impl_Vector_dtor() {
    Elem_142670dd0* p = first;
    if (p) {
        for (Elem_142670dd0* q = last; p != q; ++p) {
            if (p) {
                Entitlements_Item_dtor(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_142670dd0

// @f4 0x142670e30
// ??1?$vector@VItem@Entitlements@bnet@@V?$StdAllocator@VItem@Entitlements@bnet@@@_impl@3@@std@@QEAA@XZ
namespace f4m_142670e40 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_142670e40 {
    uint64_t raw[0x518 / 8];
};

struct Vec_142670e40 {
    Elem_142670e40* first;
    Elem_142670e40* last;
    Elem_142670e40* end;

    void std_vector_dtor();
};

void Entitlements_Item_dtor(Elem_142670e40* p);

// src: reasoned name (destroy and free element range)
void Vec_142670e40::std_vector_dtor() {
    Elem_142670e40* p = first;
    if (p) {
        for (Elem_142670e40* q = last; p != q; ++p) {
            if (p) {
                Entitlements_Item_dtor(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_142670e40

// @f4 0x142670ea0
// ??1Item@Entitlements@bnet@@QEAA@XZ
namespace f4m_142670eb0 {
extern void (*DAT_1465a34c0)(void*);

// The heap block of a string, freed when it has one.
struct TextBlock
{
    void* first;
    void* last;
    void* limit;
    unsigned __int64 length;

    ~TextBlock()
    {
        if (first) {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }
};

template <int kBytes, int kPart>
struct FixedText
{
    TextBlock block;
    char text[kBytes];
};

template <int kPart>
struct FixedList
{
    TextBlock block;
    char items[0x20];

    ~FixedList()
    {
        if (block.first != block.last)
            block.last = block.first;
        block.length = 0;
    }
};

struct Record
{
    char unk000[0x120];
    FixedText<0x38, 0> text120;
    FixedText<0xc8, 1> text178;
    FixedText<0x50, 2> text260;
    char unk2d0[0x18];
    FixedText<0x28, 3> text2e8;
    char unk330[0x10];
    FixedText<0x28, 4> text340;
    char unk388[0x110];
    FixedList<0> list498;
    FixedList<1> list4d8;

    ~Record();
};

Record::~Record()
{
}
}   // namespace f4m_142670eb0

// @f4 0x142671010
// ??1ListRequest@Entitlements@bnet@@UEAA@XZ
namespace f4m_142671020 {
struct Member_142671020 {
    ~Member_142671020();   // 0x14260c2a0
};

struct Base_142671020 {
    virtual ~Base_142671020();   // 0x14260c030
};

struct HttpRequest_142671020 : public Base_142671020 {
    char unk08[0x215d0];
    Member_142671020 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142671020();
};

// src: PDB 1.10.155
HttpRequest_142671020::~HttpRequest_142671020() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142671020

// @f4 0x142671070
// ??4?$FixedVector@H$07$00V?$StdAllocator@H@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_142671080 {
struct Object
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    uint32_t m20;
};

struct Object2
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
};

extern "C" void std_vector_op_assign(Object* a, Object2* b);

Object& impl_FixedVector_op_assign(Object* a, Object2* b)
{
    void* first = a->m0;
    if (first != a->m8)
        a->m8 = first;
    uint64_t i = 0;
    a->m18 = (void*)i;
    std_vector_op_assign(a, b);
    void* end = b->m8;
    if (b->m0 == end && i < (uint64_t)b->m18)
    {
        uint32_t* dst = (uint32_t*)((uint8_t*)a + 0x20);
        uint64_t delta = (uint8_t*)b - (uint8_t*)a;
        do
        {
            if (dst)
            {
                uint32_t value = *(uint32_t*)((uint8_t*)dst + delta);
                *dst = value;
            }
            ++i;
            dst = (uint32_t*)((uint8_t*)dst + 4);
        } while (i < (uint64_t)b->m18);
    }
    a->m18 = b->m18;
    return *a;
}
}   // namespace f4m_142671080

// @f4 0x1426710f0
// ??4?$FixedVector@W4Platform@bnet@@$07$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_142671100 {
struct Container_142671100
{
    Container_142671100* impl_FixedVector_op_assign_2(const Container_142671100& other);

    char* begin;                // 0x00
    char* end;                  // 0x08
    char pad10[8];
    uint64_t count;             // 0x18
    uint32_t items[1];          // 0x20
};

void std_vector_op_assign_2(Container_142671100* self, const Container_142671100& other);

Container_142671100* Container_142671100::impl_FixedVector_op_assign_2(const Container_142671100& other)
{
    if (begin != end)
        end = begin;
    count = 0;
    std_vector_op_assign_2(this, other);
    if (other.begin == other.end)
    {
        for (uint64_t i = 0; i < other.count; ++i)
            new (&items[i]) uint32_t(other.items[i]);
    }
    count = other.count;
    return this;
}
}   // namespace f4m_142671100

// @f4 0x142671170
// ??4?$vector@W4Platform@bnet@@V?$StdAllocator@W4Platform@bnet@@@_impl@2@@std@@QEAAAEAV01@AEBV01@@Z
namespace f4m_142671180 {
namespace bnet
{
namespace _impl
{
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
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

extern void* (*impl_Memory_s_allocator)(unsigned long long a_size);
extern void (*DAT_1465a34c0)(void* a_ptr);

namespace bnet
{
enum Platform
{
    PlatformNone = 0
};
}

template <>
inline void bnet::_impl::StdAllocator<bnet::Platform>::deallocate(bnet::Platform* ptr, size_t)
{
    DAT_1465a34c0(ptr);
}

typedef std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform> > PlatformVec;

bnet::Platform* std_Copy_impl(bnet::Platform* first, bnet::Platform* last, bnet::Platform* dest);

struct PlatformVectorAssign : PlatformVec
{
    bool std_vector_Buy(size_t count);
    void std_vector_Tidy();
    PlatformVectorAssign& std_vector_op_assign_2(const PlatformVectorAssign& _Right);
};

// src: reasoned (std::vector<bnet::Platform, StdAllocator>::operator= with _Tidy std_vector_Tidy on unwind)
PlatformVectorAssign& PlatformVectorAssign::std_vector_op_assign_2(const PlatformVectorAssign& _Right)
{
    if (this != &_Right)
    {
        if (_Right.empty())
        {
            clear();
        }
        else if (_Right.size() <= size())
        {
            std::_Copy_impl(_Right._Myfirst, _Right._Mylast, this->_Myfirst, std::_Ptr_cat(_Right._Myfirst, this->_Myfirst));
            this->_Mylast = this->_Myfirst + _Right.size();
        }
        else if (_Right.size() <= capacity())
        {
            bnet::Platform* _Ptr = _Right._Myfirst + size();
            std_Copy_impl(_Right._Myfirst, _Ptr, this->_Myfirst);
            _Alty _Alval(this->_Getal());
            this->_Mylast = std::_Uninit_copy(_Ptr, _Right._Mylast, this->_Mylast, _Alval, std::_Nonscalar_ptr_iterator_tag());
        }
        else
        {
            if (this->_Myfirst != 0)
            {
                _Alty _Alval(this->_Getal());
                _Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
            }
            if (std_vector_Buy(_Right.size()))
            {
                _Alty _Alval(this->_Getal());
                try
                {
                    this->_Mylast = std::_Uninit_copy(_Right._Myfirst, _Right._Mylast, this->_Myfirst, _Alval, std::_Nonscalar_ptr_iterator_tag());
                }
                catch (...)
                {
                    std_vector_Tidy();
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace f4m_142671180

// @f4 0x142671340
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@V?$Vector@VItem@Entitlements@bnet@@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_142671350 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142671350 {
    ~Member_142671350();   // 0x14260c2a0
};

struct Base_142671350 {
    virtual ~Base_142671350();   // 0x14260c030
};

struct HttpRequest_142671350 : public Base_142671350 {
    char unk08[0x215d0];
    Member_142671350 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142671350() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142671350(HttpRequest_142671350* p, unsigned int flags) {
    p->HttpRequest_142671350::~HttpRequest_142671350();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142671350

// @f4 0x1426713c0
// ??_G?$Vector@VItem@Entitlements@bnet@@@_impl@bnet@@QEAAPEAXI@Z
namespace f4m_1426713d0 {
void FreeDefaultAlignedAllocation(void* block);

// Releases memory obtained from the engine's allocator.
extern void (*DAT_1465a34c0)(void* memory);

struct Item;
void Entitlements_Item_dtor(Item* item) throw();

// One stored item; its contents are opaque here and are torn down by the engine's own code.
struct Item {
    ~Item() throw() { Entitlements_Item_dtor(this); }

    uint64_t storage[0xA3];
};

// Ends the item at the given place, if there is one.
inline void Destroy(Item* item) throw()
{
    if (item) {
        item->~Item();
    }
}

// Ends every item in a range.
inline void DestroyRange(Item* first, Item* last) throw()
{
    for (; first != last; ++first) {
        Destroy(first);
    }
}

// A growable array of items: first element, one past the last, and end of storage.
struct ItemVector {
    ~ItemVector() throw()
    {
        if (first) {
            DestroyRange(first, last);
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }

    void operator delete(void* block) { FreeDefaultAlignedAllocation(block); }

    Item* first;
    Item* last;
    Item* end;
};

// The function at this address is the one the compiler writes for deleting an ItemVector: it runs the destructor
// above and frees the object when asked to.  Nothing else in this file uses the class, so the template below exists
// only to have that function emitted; it is not game code.
template <class Tag>
void EmitDelete(ItemVector* vector)
{
    delete vector;
}

template void EmitDelete<int>(ItemVector*);
}   // namespace f4m_1426713d0

// @f4 0x142671450
// ??_GItem@Entitlements@bnet@@QEAAPEAXI@Z
namespace f4m_142671460 {
void Entitlements_Item_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142671450(void* apArg1, int apArg2)
{
    Entitlements_Item_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142671460

// @f4 0x142671480
// ??_GListRequest@Entitlements@bnet@@UEAAPEAXI@Z
namespace f4m_142671490 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142671490 {
    ~Member_142671490();   // 0x14260c2a0
};

struct Base_142671490 {
    virtual ~Base_142671490();   // 0x14260c030
};

struct HttpRequest_142671490 : public Base_142671490 {
    char unk08[0x215d0];
    Member_142671490 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142671490() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142671490(HttpRequest_142671490* p, unsigned int flags) {
    p->HttpRequest_142671490::~HttpRequest_142671490();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142671490

// @f4 0x1426715e0
// ?Append@?$FixedString@D$0MI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD_K@Z
namespace f4m_1426715f0 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
void std_vector_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 199;
    }

    void detail_FixedString_Append_2(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[200];
};

void FixedString::detail_FixedString_Append_2(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1426715f0

// @f4 0x142671f30
// ?_Destroy@?$vector@VItem@Entitlements@bnet@@V?$StdAllocator@VItem@Entitlements@bnet@@@_impl@3@@std@@IEAAXPEAVItem@Entitlements@bnet@@0@Z
namespace f4m_142671f40 {
void Entitlements_Item_dtor(void* element);

// Destroys each element in the half-open range.  src: reasoned name
void destroy_entries(void* owner, unsigned char* first, unsigned char* last) {
    for (unsigned char* it = first; it != last; it += 0x518) {
        if (it != nullptr) {
            Entitlements_Item_dtor(it);
        }
    }
}
}   // namespace f4m_142671f40

// @f4 0x142672010
// ?_Reallocate@?$vector@VItem@Entitlements@bnet@@V?$StdAllocator@VItem@Entitlements@bnet@@@_impl@3@@std@@IEAAX_K@Z
namespace f4m_142672020 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);


struct Elem_1426701c0 {
    unsigned long long storage[163];
    void Entitlements_Item_dtor();
    ~Elem_1426701c0() { Entitlements_Item_dtor(); }
};
typedef Elem_1426701c0 Element;
static_assert(sizeof(Element) == 0x518, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* std_Uninit_move(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return std_Uninit_move(begin, end, out, alloc, nullptr, tag);
}
struct Vector_142672020 {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_142672020::std_vector_Reallocate(size_t count) {
    Element* replacement = static_cast<Element*>(impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        DAT_1465a34c0(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace f4m_142672020

// @f4 0x142672100
// ?_Reserve@?$vector@VItem@Entitlements@bnet@@V?$StdAllocator@VItem@Entitlements@bnet@@@_impl@3@@std@@IEAAX_K@Z
namespace f4m_142672110 {
// std::vector<bnet::Entitlements::Item,bnet::_impl::StdAllocator<bnet::Entitlements::Item>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_Entitlements_Item_bnet_impl_StdAllocator_bnet_Entitlements_Item_Vector {
    // bnet::Entitlements::Item,bnet::_impl::StdAllocator<bnet::Entitlements::Item>: 1304 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1304];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_Entitlements_Item_bnet_impl_StdAllocator_bnet_Entitlements_Item_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate(std_vector_Grow_to(size() + count));
    }
}
}   // namespace f4m_142672110

// @f4 0x142672240
// ?_Xlen@?$vector@VItem@Entitlements@bnet@@V?$StdAllocator@VItem@Entitlements@bnet@@@_impl@3@@std@@IEBAXXZ
namespace f4m_142672250 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142672250

// @f4 0x142672340
// ?construct@?$StdAllocator@VItem@Entitlements@bnet@@@_impl@bnet@@QEAAXPEAVItem@Entitlements@3@$$QEAV453@@Z
namespace f4m_142672350 {
void Entitlements_Item_ctor(void* dest, void* src);

struct EntitlementItem {
    EntitlementItem(void* src) { Entitlements_Item_ctor(this, src); }
};

void impl_StdAllocator_construct(void*, void* dest, void* src) {
    ::new (dest) EntitlementItem(src);
}
}   // namespace f4m_142672350

// @f4 0x142672410
// ?push_back@?$vector@VItem@Entitlements@bnet@@V?$StdAllocator@VItem@Entitlements@bnet@@@_impl@3@@std@@QEAAX$$QEAVItem@Entitlements@bnet@@@Z
namespace f4m_142672420 {
// src: PDB 1.10.155

struct Item_142672420;
void Entitlements_Item_ctor(Item_142672420* dst, const Item_142672420* src);

struct Item_142672420 {
    uint8_t unk00[0x518];
    Item_142672420(const Item_142672420& o) { Entitlements_Item_ctor(this, &o); }
};

struct bnet_Entitlements_Item_bnet_impl_StdAllocator_bnet_Entitlements_Item_Vector {
    Item_142672420* _Myfirst;
    Item_142672420* _Mylast;
    Item_142672420* _Myend;
    void _Reserve(size_t _Count);
    void construct(Item_142672420* _Ptr, const Item_142672420& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_142672420(_Val);
    }
    void push_back(const Item_142672420& _Val);
};

void bnet_Entitlements_Item_bnet_impl_StdAllocator_bnet_Entitlements_Item_Vector::push_back(const Item_142672420& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        const Item_142672420& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_142672420
