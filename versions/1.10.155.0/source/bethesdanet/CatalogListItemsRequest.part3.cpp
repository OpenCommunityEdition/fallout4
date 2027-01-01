#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>
#include <utility>
#include <vector>
#include <string.h>
#include <type_traits>
#include <algorithm>
#include <cstring>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xutility>

// @f4 0x14268d500
// ??$Create@V?$Vector@VItem@Catalog@VCCS@bnet@@@_impl@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$Vector@VItem@Catalog@VCCS@bnet@@@_impl@bnet@@@2@PEAV?$Vector@VItem@Catalog@VCCS@bnet@@@12@@Z
namespace f4m_14268d510 {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void impl_Memory_Deleter(BNetOwnedObject* object);

typedef std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> BNetOwnedObjectPtr;

// src: reasoned name (bnet object pointer wrapped with its delete function)
BNetOwnedObjectPtr MakeBNetUniquePtr_14268d510(BNetOwnedObject* object)
{
    return BNetOwnedObjectPtr(object, impl_Memory_Deleter);
}
}   // namespace f4m_14268d510

// @f4 0x14268d720
// ??$New@V?$Vector@VItem@Catalog@VCCS@bnet@@@_impl@bnet@@@Memory@_impl@bnet@@SAPEAV?$Vector@VItem@Catalog@VCCS@bnet@@@12@XZ
namespace f4m_14268d730 {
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
}   // namespace f4m_14268d730

// @f4 0x14268d770
// ??$PlacementNew@VAssociatedMedia@VCCS@bnet@@AEBV123@@Memory@_impl@bnet@@SAPEAVAssociatedMedia@VCCS@2@PEAXAEBV342@@Z
namespace f4m_14268d780 {
namespace VCCS_AssociatedMedia_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

VCCS_AssociatedMedia_ctor::Entitlement* impl_Memory_PlacementNew(void* ptr, const VCCS_AssociatedMedia_ctor::Entitlement& value)
{
    return ::new (ptr) VCCS_AssociatedMedia_ctor::Entitlement(value);
}
}   // namespace f4m_14268d780

// @f4 0x14268d7a0
// ??$PlacementNew@VFieldData@LocalizationData@Catalog@VCCS@bnet@@AEBV12345@@Memory@_impl@bnet@@SAPEAVFieldData@LocalizationData@Catalog@VCCS@2@PEAXAEBV34562@@Z
namespace f4m_14268d7b0 {
namespace LocalizationData_FieldData_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

LocalizationData_FieldData_ctor::Entitlement* impl_Memory_PlacementNew_2(void* ptr, const LocalizationData_FieldData_ctor::Entitlement& value)
{
    return ::new (ptr) LocalizationData_FieldData_ctor::Entitlement(value);
}
}   // namespace f4m_14268d7b0

// @f4 0x14268d7d0
// ??$PlacementNew@VItem@Catalog@VCCS@bnet@@V1234@@Memory@_impl@bnet@@SAPEAVItem@Catalog@VCCS@2@PEAX$$QEAV3452@@Z
namespace f4m_14268d7e0 {
namespace Catalog_Item_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

Catalog_Item_ctor::Entitlement* impl_Memory_PlacementNew_3(void* ptr, const Catalog_Item_ctor::Entitlement& value)
{
    return ::new (ptr) Catalog_Item_ctor::Entitlement(value);
}
}   // namespace f4m_14268d7e0

// @f4 0x14268d800
// ??$PlacementNew@VItem@Fulfillment@VCCS@bnet@@AEBV1234@@Memory@_impl@bnet@@SAPEAVItem@Fulfillment@VCCS@2@PEAXAEBV3452@@Z
namespace f4m_14268d810 {
namespace Fulfillment_Item_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

Fulfillment_Item_ctor::Entitlement* impl_Memory_PlacementNew_4(void* ptr, const Fulfillment_Item_ctor::Entitlement& value)
{
    return ::new (ptr) Fulfillment_Item_ctor::Entitlement(value);
}
}   // namespace f4m_14268d810

// @f4 0x14268d830
// ??$PlacementNew@VPrice@VCCS@bnet@@AEBV123@@Memory@_impl@bnet@@SAPEAVPrice@VCCS@2@PEAXAEBV342@@Z
namespace f4m_14268d840 {
namespace VCCS_Price_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

VCCS_Price_ctor::Entitlement* impl_Memory_PlacementNew_5(void* ptr, const VCCS_Price_ctor::Entitlement& value)
{
    return ::new (ptr) VCCS_Price_ctor::Entitlement(value);
}
}   // namespace f4m_14268d840

// @f4 0x14268d870
// ??$SetData@VListItemsResult@Catalog@VCCS@bnet@@@?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@bnet@@QEAAX$$QEAVListItemsResult@Catalog@VCCS@1@@Z
namespace f4m_14268d880 {
struct Object;
struct Object2;

struct Object
{
    char pad0[0x10];
    unsigned char m10; // +0x10
    bool pad11[0x7];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void bnet_Callback_SetData(Object2* apArg2) throw();
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};


void Object::bnet_Callback_SetData(Object2* apArg2)
{
    this->m10 = 1;
    void* value = (&this->m20)[0];
    (&this->m20)[0] = apArg2->m8;
    void* value2 = (&apArg2->m0)[0];
    (&apArg2->m8)[0] = value;
    void* value3 = this->m18;
    this->m18 = value2;
    void* value4 = (&apArg2->m8)[0];
    (&apArg2->m0)[0] = value3;
    if (0 != value4)
    {
        ((void* (*)(void*, Object2*, void*))value4)(value3, apArg2, value);
    }
    apArg2->m0 = 0;
    this->m28 = (&apArg2->m10)[0];
    this->m30 = apArg2->m18;
}
}   // namespace f4m_14268d880

// @f4 0x14268d8d0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@2@@?$UniquePtr@V?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@bnet@@@bnet@@
namespace f4m_14268d8e0 {
namespace bnet {

class BaseTarget_14268d8e0 {};
class DerivedSource_14268d8e0 : public BaseTarget_14268d8e0 {};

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
bnet::UniquePtr<bnet::BaseTarget_14268d8e0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14268d8e0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14268d8e0*))
{
    bnet::UniquePtr<bnet::DerivedSource_14268d8e0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14268d8e0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14268d8e0>(static_cast<bnet::BaseTarget_14268d8e0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14268d8e0

// @f4 0x14268d900
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$UniquePtr@V?$Call
namespace f4m_14268d910 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_14268d910

// @f4 0x14268dc50
// ??$_Copy_impl@PEAVPrice@VCCS@bnet@@PEAV123@@std@@YAPEAVPrice@VCCS@bnet@@PEAV123@00U_Nonscalar_ptr_iterator_tag@0@@Z
namespace f4m_14268dc60 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*impl_Memory_s_allocator)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(impl_Memory_s_allocator(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl
}  // namespace bnet

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;

// A FixedString of 200 characters: the heap vector, the length and the characters in place.
struct Name_14268dc60 {
    Name_14268dc60& operator=(const Name_14268dc60& arOther) {
        Clear();
        detail_FixedString_Append(arOther.c_str(), arOther.size());
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const {
        return kHeap.capacity() ? &*kHeap.begin() : acBuffer;
    }
    unsigned __int64 size() const { return uiLength; }
    void detail_FixedString_Append(const char* apText, unsigned __int64 auiLength);   // Append

    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[200];
};

// The map's StringRecord: three fixed strings (only their heap vectors matter to its destructor).
struct StringRecord_142611f30 {
    StringRecord_142611f30(const StringRecord_142611f30& arOther);
    StringRecord_142611f30& operator=(const StringRecord_142611f30& arOther);

    CharVector kFirst;              // 0x00
    unsigned __int64 uiFirstLength;
    char acFirst[0x10];
    CharVector kSecond;             // 0x30
    unsigned __int64 uiSecondLength;
    char acSecond[0x18];
    CharVector kThird;              // 0x68
    unsigned __int64 uiThirdLength;
    char acThird[0x50];
};

// The map's Optional_1426d7aa0: a StringRecord and whether it holds one.
struct Optional_1426d7aa0 {
    Optional_1426d7aa0& operator=(const Optional_1426d7aa0& arOther) {
        if (bEngaged) {
            if (arOther.bEngaged) {
                Value() = arOther.Value();
            } else {
                Value().StringRecord_142611f30::~StringRecord_142611f30();
                bEngaged = false;
            }
        } else if (arOther.bEngaged) {
            ::new (&Value()) StringRecord_142611f30(arOther.Value());
            bEngaged = true;
        }
        return *this;
    }
    StringRecord_142611f30& Value() { return *reinterpret_cast<StringRecord_142611f30*>(acValue); }
    const StringRecord_142611f30& Value() const { return *reinterpret_cast<const StringRecord_142611f30*>(acValue); }

    unsigned char acValue[sizeof(StringRecord_142611f30)];
    bool bEngaged;
};

// The part of a record assigned out of line (0x518 bytes).
struct Details_14268dc60 {
    Details_14268dc60& impl_FixedVector_op_assign(const Details_14268dc60& arOther);   // its copy assignment

    unsigned char acData[0x518];
};

// The common head of a record: its kind and the fields every record carries.
struct RecordHeader_14268dc60 {
    int iKind;
    __int64 iFirst;
    __int64 iSecond;
    bool bFlag;
};

// The map's RequestRecord (0x710 bytes), assigned member by member.
class RequestRecord : public RecordHeader_14268dc60 {
public:
    RequestRecord(const RequestRecord& arOther);
    RequestRecord& operator=(const RequestRecord& arOther) {
        iKind = arOther.iKind;
        iFirst = arOther.iFirst;
        iSecond = arOther.iSecond;
        bFlag = arOther.bFlag;
        kName = arOther.kName;
        iThird = arOther.iThird;
        iFourth = arOther.iFourth;
        kDetails.impl_FixedVector_op_assign(arOther.kDetails);
        kOptional = arOther.kOptional;
        return *this;
    }

    Name_14268dc60 kName;           // 0x020
    __int64 iThird;                 // 0x108
    __int64 iFourth;                // 0x110
    Details_14268dc60 kDetails;     // 0x118
    Optional_1426d7aa0 kOptional;   // 0x630
};

// src: reasoned name 0x14268dc60: std::copy's loop over the map's RequestRecords (each assigned member by member).
RequestRecord* std_Copy_impl(const RequestRecord* apFirst, const RequestRecord* apLast, RequestRecord* apDest) {
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = *apFirst;
    return apDest;
}
}   // namespace f4m_14268dc60

// @f4 0x14268de00
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVItem@Catalog@VCCS@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@bne
namespace f4m_14268de10 {
typedef uint8_t SlotStorage4BD8[0x4bd8];
extern void Catalog_Item_dtor(SlotStorage4BD8*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride4BD8(SlotStorage4BD8* begin, SlotStorage4BD8* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            Catalog_Item_dtor(begin);
        }
    }
}
}   // namespace f4m_14268de10

// @f4 0x14268de40
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVItem@Catalog@VCCS@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@bne
namespace f4m_14268de50 {
typedef uint8_t SlotStorage4BD8[0x4bd8];
extern void Catalog_Item_dtor(SlotStorage4BD8*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride4BD8_14268de50(SlotStorage4BD8* begin, SlotStorage4BD8* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            Catalog_Item_dtor(begin);
        }
    }
}
}   // namespace f4m_14268de50

// @f4 0x14268de90
// ??$_Fn@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@bnet@@VAssociatedMedia@VCCS@3@AEAV453@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@bnet@@PEAVAssociatedMed
namespace f4m_14268dea0 {
struct Arg_14268dea0;

struct Obj_FUN_14268ec60
{
    Obj_FUN_14268ec60(Arg_14268dea0* arg);
    void* data[2];
};

void std_Alloc_construct_Fn(void* alloc, void* unused, Obj_FUN_14268ec60* dest, Arg_14268dea0* arg)
{
    new (dest) Obj_FUN_14268ec60(arg);
}
}   // namespace f4m_14268dea0

// @f4 0x14268ded0
// ??$_Fn@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@bnet@@VFieldData@LocalizationData@Catalog@VCCS@3@AEAV45673@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VFieldData@Localiz
namespace f4m_14268dee0 {
class Object_FUN_14268ed30
{
public:
    Object_FUN_14268ed30(void* arg);
    static void* operator new(size_t, void* p) throw() { return p; }
    char pad[8];
};

void operator delete(void*, void*) throw();

void std_Alloc_construct_Fn_2(void* unused0, void* unused1, void* mem, void* arg)
{
    new (mem) Object_FUN_14268ed30(arg);
}
}   // namespace f4m_14268dee0

// @f4 0x14268df20
// ??$_Fn@V?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@bnet@@VItem@Catalog@VCCS@3@V4563@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@bnet@@PEAVItem@Catalog@VCCS@4@$$QE
namespace f4m_14268df30 {
// The element type; its constructor from another element is Catalog_Item_ctor.
struct Element_14268df30;

Element_14268df30* Catalog_Item_ctor(Element_14268df30* a_this, Element_14268df30& a_source);

struct Element_14268df30
{
    void* m_unk00;

    Element_14268df30(Element_14268df30&& a_source) { Catalog_Item_ctor(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_14268df30
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_3(std::_Wrap_int, ElementAllocator_14268df30&, Element_14268df30* a_where, Element_14268df30&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_14268df30(std::forward<Element_14268df30>(a_value));
}
}   // namespace f4m_14268df30

// @f4 0x14268df60
// ??$_Fn@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@VItem@Fulfillment@VCCS@3@AEAV4563@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@PEAVItem@Fulf
namespace f4m_14268df70 {
// The element type; its constructor from another element is Fulfillment_Item_ctor.
struct Element_14268df70;

Element_14268df70* Fulfillment_Item_ctor(Element_14268df70* a_this, Element_14268df70& a_source);

struct Element_14268df70
{
    void* m_unk00;

    Element_14268df70(Element_14268df70&& a_source) { Fulfillment_Item_ctor(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_14268df70
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_4(std::_Wrap_int, ElementAllocator_14268df70&, Element_14268df70* a_where, Element_14268df70&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_14268df70(std::forward<Element_14268df70>(a_value));
}
}   // namespace f4m_14268df70

// @f4 0x14268dfa0
// ??$_Fn@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@bnet@@VPrice@VCCS@3@AEAV453@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VPrice@VCCS@bnet@@@_impl@bnet@@PEAVPrice@VCCS@4@AEAV564@@Z
namespace f4m_14268dfb0 {
// The element type; its constructor from another element is VCCS_Price_ctor.
struct Element_14268dfb0;

Element_14268dfb0* VCCS_Price_ctor(Element_14268dfb0* a_this, Element_14268dfb0& a_source);

struct Element_14268dfb0
{
    void* m_unk00;

    Element_14268dfb0(Element_14268dfb0&& a_source) { VCCS_Price_ctor(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_14268dfb0
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_5(std::_Wrap_int, ElementAllocator_14268dfb0&, Element_14268dfb0* a_where, Element_14268dfb0&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_14268dfb0(std::forward<Element_14268dfb0>(a_value));
}
}   // namespace f4m_14268dfb0

// @f4 0x14268dfe0
// ??$_Ucopy@PEAVAssociatedMedia@VCCS@bnet@@@?$vector@VAssociatedMedia@VCCS@bnet@@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@std@@IEAAPEAVAssociatedMedia@VCCS@bnet@@PEAV234@00@Z
namespace f4m_14268dff0 {
struct CopiedRecord;
typedef std::_Wrap_alloc<std::allocator<CopiedRecord> > RecordAllocator;
extern CopiedRecord *std_Uninit_copy(const CopiedRecord *first,
    const CopiedRecord *last, CopiedRecord *destination,
    RecordAllocator &allocator, std::_Nonscalar_ptr_iterator_tag tag);
class UninitializedRangeCopier {
public:
  CopiedRecord *std_vector_Ucopy(const CopiedRecord *first,
      const CopiedRecord *last, CopiedRecord *destination);
};
// src: reasoned allocator-aware non-scalar range-copy dispatch.
CopiedRecord *UninitializedRangeCopier::std_vector_Ucopy(
    const CopiedRecord *first, const CopiedRecord *last,
    CopiedRecord *destination) {
  RecordAllocator allocator;
  std::_Nonscalar_ptr_iterator_tag tag;
  return std_Uninit_copy(first, last, destination, allocator,
                     tag);
}
}   // namespace f4m_14268dff0

// @f4 0x14268e010
// ??$_Ucopy@PEAVFieldData@LocalizationData@Catalog@VCCS@bnet@@@?$vector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@std@@IEAAP
namespace f4m_14268e020 {
struct CopiedRecord;
typedef std::_Wrap_alloc<std::allocator<CopiedRecord> > RecordAllocator;
extern CopiedRecord *std_Uninit_copy_2(const CopiedRecord *first,
    const CopiedRecord *last, CopiedRecord *destination,
    RecordAllocator &allocator, std::_Nonscalar_ptr_iterator_tag tag);
class UninitializedRangeCopier {
public:
  CopiedRecord *std_vector_Ucopy_2(const CopiedRecord *first,
      const CopiedRecord *last, CopiedRecord *destination);
};
// src: reasoned allocator-aware non-scalar range-copy dispatch.
CopiedRecord *UninitializedRangeCopier::std_vector_Ucopy_2(
    const CopiedRecord *first, const CopiedRecord *last,
    CopiedRecord *destination) {
  RecordAllocator allocator;
  std::_Nonscalar_ptr_iterator_tag tag;
  return std_Uninit_copy_2(first, last, destination, allocator,
                     tag);
}
}   // namespace f4m_14268e020

// @f4 0x14268e040
// ??$_Ucopy@PEAVItem@Fulfillment@VCCS@bnet@@@?$vector@VItem@Fulfillment@VCCS@bnet@@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@std@@IEAAPEAVItem@Fulfillment@VCCS@bnet@@PEAV2345@00@Z
namespace f4m_14268e050 {
struct CopiedRecord;
typedef std::_Wrap_alloc<std::allocator<CopiedRecord> > RecordAllocator;
extern CopiedRecord *std_Uninit_copy_3(const CopiedRecord *first,
    const CopiedRecord *last, CopiedRecord *destination,
    RecordAllocator &allocator, std::_Nonscalar_ptr_iterator_tag tag);
class UninitializedRangeCopier {
public:
  CopiedRecord *std_vector_Ucopy_3(const CopiedRecord *first,
      const CopiedRecord *last, CopiedRecord *destination);
};
// src: reasoned allocator-aware non-scalar range-copy dispatch.
CopiedRecord *UninitializedRangeCopier::std_vector_Ucopy_3(
    const CopiedRecord *first, const CopiedRecord *last,
    CopiedRecord *destination) {
  RecordAllocator allocator;
  std::_Nonscalar_ptr_iterator_tag tag;
  return std_Uninit_copy_3(first, last, destination, allocator,
                     tag);
}
}   // namespace f4m_14268e050

// @f4 0x14268e070
// ??$_Ucopy@PEAVPrice@VCCS@bnet@@@?$vector@VPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@IEAAPEAVPrice@VCCS@bnet@@PEAV234@00@Z
namespace f4m_14268e080 {
struct CopiedRecord;
typedef std::_Wrap_alloc<std::allocator<CopiedRecord> > RecordAllocator;
extern CopiedRecord *std_Uninit_copy_4(const CopiedRecord *first,
    const CopiedRecord *last, CopiedRecord *destination,
    RecordAllocator &allocator, std::_Nonscalar_ptr_iterator_tag tag);
class UninitializedRangeCopier {
public:
  CopiedRecord *std_vector_Ucopy_4(const CopiedRecord *first,
      const CopiedRecord *last, CopiedRecord *destination);
};
// src: reasoned allocator-aware non-scalar range-copy dispatch.
CopiedRecord *UninitializedRangeCopier::std_vector_Ucopy_4(
    const CopiedRecord *first, const CopiedRecord *last,
    CopiedRecord *destination) {
  RecordAllocator allocator;
  std::_Nonscalar_ptr_iterator_tag tag;
  return std_Uninit_copy_4(first, last, destination, allocator,
                     tag);
}
}   // namespace f4m_14268e080

// @f4 0x14268e0a0
// ??$_Umove@PEAVItem@Catalog@VCCS@bnet@@@?$vector@VItem@Catalog@VCCS@bnet@@V?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@4@@std@@IEAAPEAVItem@Catalog@VCCS@bnet@@PEAV2345@00@Z
namespace f4m_14268e0b0 {
void std_Uninit_move(uintptr_t a, uintptr_t b, uintptr_t c, uint8_t* d, uint64_t e, uint8_t f);

void std_vector_Umove(uintptr_t a, uintptr_t b, uintptr_t c, uintptr_t d)
{
    uint64_t holder;
    uint8_t* p = reinterpret_cast<uint8_t*>(&holder);
    std_Uninit_move(b, c, d, p, 0, *p);
}
}   // namespace f4m_14268e0b0

// @f4 0x14268e0e0
// ??$_Uninit_copy@PEAVAssociatedMedia@VCCS@bnet@@PEAV123@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@std@@YAPEAVAssociatedMedia@VCCS@bnet@@PEAV123@00AEAU?$_Wrap_alloc@V?$StdAllocator@VAssociat
namespace f4m_14268e0f0 {
void VCCS_AssociatedMedia_ctor(void* dst, void* src);
extern "C" void FUN_142621780(void* alloc, void* elem);

struct Elem_14268e0f0 {
    uint8_t unk00[0x4f8];
    __forceinline Elem_14268e0f0(Elem_14268e0f0& o) { VCCS_AssociatedMedia_ctor(this, &o); }
};

struct Alloc_14268e0f0 {
    void destroy(Elem_14268e0f0* p) { FUN_142621780(this, p); }
};

Elem_14268e0f0* std_Uninit_copy(Elem_14268e0f0* _First, Elem_14268e0f0* _Last, Elem_14268e0f0* _Dest, Alloc_14268e0f0& _Al) {
    Elem_14268e0f0* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Elem_14268e0f0(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.destroy(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace f4m_14268e0f0

// @f4 0x14268e150
// ??$_Uninit_copy@PEAVFieldData@LocalizationData@Catalog@VCCS@bnet@@PEAV12345@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@std@@YAPEAVFieldData@LocalizationData@Catalog@VCCS@
namespace f4m_14268e160 {
extern void (*DAT_1465a34c0)(void* p);   // the Bethesda.net free function

// src: unknown helper called by the original cleanup funclet (no name in f4decomp_symbols.json)
void FUN_14268b180(void* alloc, void* value);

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

        void destroy(T* p) { FUN_14268b180(this, p); }
    };

    // src: RTTI (bnet::_impl::FixedString<N, ..., Alloc>, reduced)
    template <unsigned int N>
    class FixedString
    {
    public:
        ~FixedString()
        {
            if (m_begin)
            {
                DAT_1465a34c0(m_begin);
                m_begin = 0;
                m_end = 0;
                m_capacity = 0;
            }
        }

        char* m_begin;      // 00 heap text once it no longer fits m_local
        char* m_end;        // 08
        char* m_capacity;   // 10
        size_t m_length;    // 18
        char m_local[N];    // 20
    };
}
}

// src: placeholder for the 0x14268ed30 copy constructor (its real symbol is bound to that address)
struct LocalizationData_FieldData_ctor
{
    LocalizationData_FieldData_ctor(const LocalizationData_FieldData_ctor& other);

    bnet::_impl::FixedString<40> m_name;     // 000
    bnet::_impl::FixedString<304> m_value;   // 048
};

namespace bnet
{
    class HttpField : public LocalizationData_FieldData_ctor
    {
    };
}

template bnet::HttpField* std::_Uninit_copy<const bnet::HttpField*, bnet::HttpField*, bnet::_impl::StdAllocator<bnet::HttpField> >(
    const bnet::HttpField*, const bnet::HttpField*, bnet::HttpField*, std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::HttpField> >&,
    std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_14268e160

// @f4 0x14268e1c0
// ??$_Uninit_copy@PEAVItem@Fulfillment@VCCS@bnet@@PEAV1234@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@std@@YAPEAVItem@Fulfillment@VCCS@bnet@@PEAV1234@00AEAU?$_Wrap_alloc@V?$StdAllocator@VIte
namespace f4m_14268e1d0 {
void Fulfillment_Item_ctor(void* dst, void* src);
extern "C" void std_Wrap_alloc_destroy(void* alloc, void* elem);

struct Elem_14268e1d0 {
    uint8_t unk00[0x298];
    __forceinline Elem_14268e1d0(Elem_14268e1d0& o) { Fulfillment_Item_ctor(this, &o); }
};

struct Alloc_14268e1d0 {
    void destroy(Elem_14268e1d0* p) { std_Wrap_alloc_destroy(this, p); }
};

Elem_14268e1d0* std_Uninit_copy_3(Elem_14268e1d0* _First, Elem_14268e1d0* _Last, Elem_14268e1d0* _Dest, Alloc_14268e1d0& _Al) {
    Elem_14268e1d0* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Elem_14268e1d0(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.destroy(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace f4m_14268e1d0

// @f4 0x14268e230
// ??$_Uninit_copy@PEAVPrice@VCCS@bnet@@PEAV123@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@YAPEAVPrice@VCCS@bnet@@PEAV123@00AEAU?$_Wrap_alloc@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@bnet@@@0@U_Non
namespace f4m_14268e240 {
// src: Copy constructor symbol and element stride. Record contents are opaque.
class RequestRecord
{
public:
    RequestRecord(const RequestRecord&);
    ~RequestRecord();

private:
    std::aligned_storage<0x710, 8>::type data;
};

void VCCS_Price_dtor(RequestRecord* record);

// src: PDB 1.10.155
// std::_Uninit_copy for non-scalar pointers. The copy constructor identifies RequestRecord.
RequestRecord* std_Uninit_copy_4(RequestRecord* first, RequestRecord* last,
    RequestRecord* destination, std::_Wrap_alloc<std::allocator<RequestRecord> >& allocator,
    std::_Nonscalar_ptr_iterator_tag)
{
    RequestRecord* begin = destination;
    try
    {
        // Q14: Advance the constructed range before advancing the source.
        for (; first != last; ++destination, ++first)
            allocator.construct(destination, *first);
    }
    catch (...)
    {
        for (; begin != destination; ++begin)
            if (begin)
                VCCS_Price_dtor(begin);
        throw;
    }
    return destination;
}
}   // namespace f4m_14268e240

// @f4 0x14268e290
// ??$_Uninit_move@PEAVItem@Catalog@VCCS@bnet@@PEAV1234@V?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@4@V1234@@std@@YAPEAVItem@Catalog@VCCS@bnet@@PEAV1234@00AEAU?$_Wrap_alloc@V?$StdAllocator@VItem@Cata
namespace f4m_14268e2a0 {
extern "C" void Catalog_Item_dtor(void*);

namespace Catalog_Item_ctor {
struct Elem {
    uint8_t data[0x4bd8];
    Elem(const Elem& other);
    ~Elem() { Catalog_Item_dtor(this); }
};
} // namespace Catalog_Item_ctor

Catalog_Item_ctor::Elem* std_Uninit_move(
    Catalog_Item_ctor::Elem* first,
    Catalog_Item_ctor::Elem* last,
    Catalog_Item_ctor::Elem* dest) {
    Catalog_Item_ctor::Elem* next = dest;
    try {
        for (; first != last; ++dest, ++first) {
            ::new (static_cast<void*>(dest)) Catalog_Item_ctor::Elem(*first);
        }
    } catch (...) {
        for (; next != dest; ++next) {
            if (next) {
                next->~Elem();
            }
        }
        throw;
    }
    return dest;
}
}   // namespace f4m_14268e2a0

// @f4 0x14268e2f0
// ??$_Uninitialized_copy@PEAVAssociatedMedia@VCCS@bnet@@PEAV123@U?$_Wrap_alloc@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVAssociatedMedia@VCCS@bnet@@PEAV123@00AEAU?$_Wrap
namespace f4m_14268e300 {
struct Tag
{
};
void std_Uninit_copy(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_14268e300

// @f4 0x14268e310
// ??$_Uninitialized_copy@PEAVFieldData@LocalizationData@Catalog@VCCS@bnet@@PEAV12345@U?$_Wrap_alloc@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVFieldDat
namespace f4m_14268e320 {
struct Tag
{
};
void std_Uninit_copy_2(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_2(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_2(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_14268e320

// @f4 0x14268e330
// ??$_Uninitialized_copy@PEAVItem@Fulfillment@VCCS@bnet@@PEAV1234@U?$_Wrap_alloc@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVItem@Fulfillment@VCCS@bnet@@PEAV1234@00AEAU?$
namespace f4m_14268e340 {
struct Tag
{
};
void std_Uninit_copy_3(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_3(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_3(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_14268e340

// @f4 0x14268e350
// ??$_Uninitialized_copy@PEAVPrice@VCCS@bnet@@PEAV123@U?$_Wrap_alloc@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVPrice@VCCS@bnet@@PEAV123@00AEAU?$_Wrap_alloc@V?$StdAllocator@VPrice@
namespace f4m_14268e360 {
struct Tag
{
};
void std_Uninit_copy_4(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_4(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_4(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_14268e360

// @f4 0x14268e370
// ??$_Uninitialized_move@PEAVItem@Catalog@VCCS@bnet@@PEAV1234@U?$_Wrap_alloc@V?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVItem@Catalog@VCCS@bnet@@PEAV1234@00AEAU?$_Wrap_alloc@
namespace f4m_14268e380 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_14268e380 {
};

void std_Uninit_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_14268e380 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_14268e380 tag;
    std_Uninit_move(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_14268e380

// @f4 0x14268e3b0
// ??$construct@VAssociatedMedia@VCCS@bnet@@AEAV123@@?$_Wrap_alloc@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@bnet@@@std@@QEAAXPEAVAssociatedMedia@VCCS@bnet@@AEAV234@@Z
namespace f4m_14268e3c0 {
// addr: 0x1426d1710
// src: reasoned

struct S_FUN_14268ec60_1426d1710
{
    S_FUN_14268ec60_1426d1710(const S_FUN_14268ec60_1426d1710& other);
};

void std_Wrap_alloc_construct(void* unused, S_FUN_14268ec60_1426d1710* ptr, const S_FUN_14268ec60_1426d1710& val)
{
    ::new (ptr) S_FUN_14268ec60_1426d1710(val);
}
}   // namespace f4m_14268e3c0

// @f4 0x14268e3e0
// ??$construct@VAssociatedMedia@VCCS@bnet@@AEAV123@@?$allocator_traits@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@bnet@@PEAVA
namespace f4m_14268e3f0 {
// addr: 0x1426d1710
// src: reasoned

struct S_FUN_14268ec60_1426d1710
{
    S_FUN_14268ec60_1426d1710(const S_FUN_14268ec60_1426d1710& other);
};

void std_allocator_traits_construct(void* unused, S_FUN_14268ec60_1426d1710* ptr, const S_FUN_14268ec60_1426d1710& val)
{
    ::new (ptr) S_FUN_14268ec60_1426d1710(val);
}
}   // namespace f4m_14268e3f0

// @f4 0x14268e410
// ??$construct@VFieldData@LocalizationData@Catalog@VCCS@bnet@@AEAV12345@@?$_Wrap_alloc@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@bnet@@@std@@QEAAXPEAVFieldData@LocalizationDa
namespace f4m_14268e420 {
// src: PC_PDB_2019 0x14268e420 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void LocalizationData_FieldData_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { LocalizationData_FieldData_ctor(this, &other); }
};

void std_Wrap_alloc_construct_2(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_14268e420

// @f4 0x14268e440
// ??$construct@VFieldData@LocalizationData@Catalog@VCCS@bnet@@AEAV12345@@?$allocator_traits@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VField
namespace f4m_14268e450 {
// src: PC_PDB_2019 0x14268e450 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void LocalizationData_FieldData_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { LocalizationData_FieldData_ctor(this, &other); }
};

void std_allocator_traits_construct_2(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_14268e450

// @f4 0x14268e470
// ??$construct@VItem@Catalog@VCCS@bnet@@V1234@@?$_Wrap_alloc@V?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@bnet@@@std@@QEAAXPEAVItem@Catalog@VCCS@bnet@@$$QEAV2345@@Z
namespace f4m_14268e480 {
// src: PC_PDB_2019 0x14268e480 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void Catalog_Item_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { Catalog_Item_ctor(this, &other); }
};

void std_Wrap_alloc_construct_3(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_14268e480

// @f4 0x14268e4a0
// ??$construct@VItem@Catalog@VCCS@bnet@@V1234@@?$allocator_traits@V?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@bnet@@PEAVItem@Catalog
namespace f4m_14268e4b0 {
// src: PC_PDB_2019 0x14268e4b0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void Catalog_Item_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { Catalog_Item_ctor(this, &other); }
};

void std_allocator_traits_construct_3(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_14268e4b0

// @f4 0x14268e4d0
// ??$construct@VItem@Fulfillment@VCCS@bnet@@AEAV1234@@?$_Wrap_alloc@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@@std@@QEAAXPEAVItem@Fulfillment@VCCS@bnet@@AEAV2345@@Z
namespace f4m_14268e4e0 {
class Element_FUN_14268f020
{
public:
    Element_FUN_14268f020(const Element_FUN_14268f020& other);
    char data[0x10];
};

class Allocator_14268e4e0
{
public:
    void std_Wrap_alloc_construct_4(Element_FUN_14268f020* ptr, const Element_FUN_14268f020& value);
};

void Allocator_14268e4e0::std_Wrap_alloc_construct_4(Element_FUN_14268f020* ptr, const Element_FUN_14268f020& value)
{
    ::new ((void*)ptr) Element_FUN_14268f020(value);
}
}   // namespace f4m_14268e4e0

// @f4 0x14268e500
// ??$construct@VItem@Fulfillment@VCCS@bnet@@AEAV1234@@?$allocator_traits@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@P
namespace f4m_14268e510 {
// src: PC_PDB_2019 0x14268e510 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void Fulfillment_Item_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { Fulfillment_Item_ctor(this, &other); }
};

void std_allocator_traits_construct_4(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_14268e510

// @f4 0x14268e530
// ??$construct@VPrice@VCCS@bnet@@AEAV123@@?$_Wrap_alloc@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@bnet@@@std@@QEAAXPEAVPrice@VCCS@bnet@@AEAV234@@Z
namespace f4m_14268e540 {
// src: PC_PDB_2019 0x14268e540 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void VCCS_Price_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { VCCS_Price_ctor(this, &other); }
};

void std_Wrap_alloc_construct_5(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_14268e540

// @f4 0x14268e560
// ??$construct@VPrice@VCCS@bnet@@AEAV123@@?$allocator_traits@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VPrice@VCCS@bnet@@@_impl@bnet@@PEAVPrice@VCCS@4@AEAV564@@Z
namespace f4m_14268e570 {
class Elem_FUN_14268f600
{
public:
    Elem_FUN_14268f600(const Elem_FUN_14268f600& other);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char data[0x710];
};

void std_allocator_traits_construct_5(void* unused, Elem_FUN_14268f600* dest, const Elem_FUN_14268f600& src)
{
    new ((void*)dest) Elem_FUN_14268f600(src);
}
}   // namespace f4m_14268e570

// @f4 0x14268e680
// ??0?$FixedString@$0BCM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_14268e690 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class InlineString300 {
    StringHeapStorage heap;
    size_t length;
    char local[300];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void detail_FixedString_Append_2(const char*, size_t);
    InlineString300(const InlineString300& other);
};

// src: reasoned from inline character capacity and string append
InlineString300::InlineString300(const InlineString300& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    detail_FixedString_Append_2(other.data(), other.size());
}
}   // namespace f4m_14268e690

// @f4 0x14268e6e0
// ??0?$FixedString@$0DOI@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_14268e6f0 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append (detail_FixedString_Append_3) is not in the symbol map, so the buffer size is unknown.
class FixedString_14268e6f0
{
public:
    FixedString_14268e6f0(const FixedString_14268e6f0& that);

private:
    void detail_FixedString_Append_3(const char* ptr, size_t len);     // Append
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

FixedString_14268e6f0::FixedString_14268e6f0(const FixedString_14268e6f0& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    detail_FixedString_Append_3(that.c_str(), that.length());
}
}   // namespace f4m_14268e6f0

// @f4 0x14268e740
// ??0?$FixedString@D$0BCM@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_14268e750 {
struct CharVector {
    char* pFirst;
    char* pLast;
    char* pEnd;

    CharVector() : pFirst(0), pLast(0), pEnd(0) {}
    ~CharVector();

    void Clear() {
        pLast = pFirst;
    }

    size_t Capacity() const {
        return static_cast<size_t>(pEnd - pFirst);
    }
};

struct FixedString {
    CharVector kHeap;
    size_t uiLength;
    char cInlineBuf[16];

    const char* CStr() const {
        if (kHeap.Capacity() != 0) {
            return kHeap.pFirst;
        }
        return cInlineBuf;
    }

    void detail_FixedString_Append_2(const char* apStr, size_t auiLen);
    FixedString(const FixedString& arOther);
};

// src: reasoned name (bnet FixedString copy constructor)
FixedString::FixedString(const FixedString& arOther) : kHeap(), uiLength(0) {
    cInlineBuf[0] = 0;
    kHeap.Clear();
    size_t uiLen = arOther.uiLength;
    detail_FixedString_Append_2(arOther.CStr(), uiLen);
}
}   // namespace f4m_14268e750

// @f4 0x14268e7a0
// ??0?$FixedString@D$0DOI@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_14268e7b0 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class DynFixedString_142691140 {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[1000];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void Append(const char*, size_t);
};

class InlineStringValue1000 : public DynFixedString_142691140 {
public:
    InlineStringValue1000(const InlineStringValue1000& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue1000::InlineStringValue1000(const InlineStringValue1000& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    Append(other.data(), other.size());
}
}   // namespace f4m_14268e7b0

// @f4 0x14268e800
// ??0?$FixedVector@VAssociatedMedia@VCCS@bnet@@$00$00V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_14268e810 {
// src: PC_PDB_2019 0x14268e810
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_14268e810 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_14268e810(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_14268e810::FixedVectorImpl_14268e810(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign(this, apFirst, apLast);
}
}   // namespace f4m_14268e810

// @f4 0x14268e840
// ??0?$FixedVector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@$04$00V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_14268e850 {
// src: PC_PDB_2019 0x14268e850
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_14268e850 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_14268e850(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign_2(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_14268e850::FixedVectorImpl_14268e850(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign_2(this, apFirst, apLast);
}
}   // namespace f4m_14268e850

// @f4 0x14268e880
// ??0?$FixedVector@VItem@Fulfillment@VCCS@bnet@@$00$00V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_14268e890 {
// src: PC_PDB_2019 0x14268e890
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_14268e890 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_14268e890(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign_3(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_14268e890::FixedVectorImpl_14268e890(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign_3(this, apFirst, apLast);
}
}   // namespace f4m_14268e890

// @f4 0x14268e8c0
// ??0?$FixedVector@VPrice@VCCS@bnet@@$07$00V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_14268e8d0 {
// src: PC_PDB_2019 0x14268e8d0
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_14268e8d0 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_14268e8d0(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign_4(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_14268e8d0::FixedVectorImpl_14268e8d0(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign_4(this, apFirst, apLast);
}
}   // namespace f4m_14268e8d0

// @f4 0x14268e900
// ??0?$HttpRequest@V?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@VListItemsResult@Catalog@VCCS@
namespace f4m_14268e910 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142625850;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_142625850* self, size_t cap);
void std_vector_push_back(SmallVec_142625850* self, const char* const* val);

struct SmallVec_142625850 {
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

struct CbSlot_142625850 {
    uint8_t unk00[0x18];
    ~CbSlot_142625850();
};

struct CbBase_142625850 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142625850 Clone() const;
};

struct Member215d8_142625850;
void impl_JsonBuilder_ctor(Member215d8_142625850* self);
struct Member215d8_142625850 {
    uint8_t unk00[0x1070];
    Member215d8_142625850() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_142625850();
};

struct HttpRequestBase_142625850;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142625850* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142625850 {
    virtual ~HttpRequestBase_142625850();
    uint8_t unk08[0x1158];
    SmallVec_142625850 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142625850(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142690e70 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector_14268e910 {};
}
class HttpResponseInfo;
class CCS { public: class Wallet { public: class Balance; };
class Catalog { public: class Item; class ListItemsResult; }; };
extern const void* DAT_143069d38;
struct VtStore_142684db0 { VtStore_142684db0(void* self, const void* vt) { *reinterpret_cast<const void**>(self) = vt; } };
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class __declspec(novtable) HttpRequest : public HttpRequestBase_142625850, public VtStore_142684db0 {
public:
    Member215d8_142625850 m_215d8;
    CbSlot_142625850 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::CCS::Catalog::ListItemsResult, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7)
    : HttpRequestBase_142625850(globalInfo, method, a4, a5, a7)
    , VtStore_142684db0(this, &DAT_143069d38)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142690e70*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_14268e910

// @f4 0x14268ea00
// ??0?$Optional@VInfo@Currency@VCCS@bnet@@$00@bnet@@QEAA@AEBV01@@Z
namespace f4m_14268ea10 {
struct StringRecord_142611f30 {
    StringRecord_142611f30(const StringRecord_142611f30&);
};
struct RecordState;
// src: reasoned optional string record copy
RecordState* bnet_Optional_ctor(RecordState* self, const RecordState* other)
{
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(self) + 0xd8) = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(other) + 0xd8);
    if (*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(other) + 0xd8))
        { void* storage = self; new (storage) StringRecord_142611f30(*reinterpret_cast<const StringRecord_142611f30*>(other)); }
    return self;
}
}   // namespace f4m_14268ea10

// @f4 0x14268ea50
// ??0?$Optional@VInfo@Currency@VCCS@bnet@@@detail@bnet@@QEAA@AEBV012@@Z
namespace f4m_14268ea60 {
struct StringRecord_142611f30 {
    StringRecord_142611f30(const StringRecord_142611f30&);
};
struct RecordState;
// src: reasoned optional string record copy
RecordState* detail_Optional_ctor(RecordState* self, const RecordState* other)
{
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(self) + 0xd8) = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(other) + 0xd8);
    if (*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(other) + 0xd8))
        { void* storage = self; new (storage) StringRecord_142611f30(*reinterpret_cast<const StringRecord_142611f30*>(other)); }
    return self;
}
}   // namespace f4m_14268ea60

// @f4 0x14268ec50
// ??0AssociatedMedia@VCCS@bnet@@QEAA@AEBV012@@Z
namespace f4m_14268ec60 {
// src: reasoned name for the heap storage of a fixed string.
struct FixedStringBuffer
{
    char* begin;
    char* end;
    char* capacityEnd;

    FixedStringBuffer() : begin(0), end(0), capacityEnd(0)
    {
    }

    ~FixedStringBuffer();

    void Clear()
    {
        end = begin;
    }
};

// src: reasoned name for the common inline and heap storage.
struct DynFixedString_1426715f0;
void detail_FixedString_Append(DynFixedString_1426715f0* string, const char* text, size_t length);

struct DynFixedString_1426715f0
{
    FixedStringBuffer dynamicBuffer;
    size_t length;
    char buffer[200];

    DynFixedString_1426715f0(const DynFixedString_1426715f0& other) : length(0)
    {
        buffer[0] = '\0';
        dynamicBuffer.Clear();
        detail_FixedString_Append(this, other.Data(), other.length);
    }
    ~DynFixedString_1426715f0();

    const char* Data() const
    {
        const char* text = dynamicBuffer.begin;
        if (dynamicBuffer.capacityEnd == text)
            text = buffer;
        return text;
    }
};

struct DynFixedString_142691140
{
    FixedStringBuffer dynamicBuffer;
    size_t length;
    char buffer[1000];

    DynFixedString_142691140(const DynFixedString_142691140& other) : length(0)
    {
        buffer[0] = '\0';
        dynamicBuffer.Clear();
        const size_t count = other.length;
        const char* text = other.dynamicBuffer.begin;
        if (other.dynamicBuffer.capacityEnd != text)
            Append(text, count);
        else
            Append(other.buffer, count);
    }
    ~DynFixedString_142691140();
    // src: reasoned name for appending a range of characters.
    void Append(const char* text, size_t count);
};

namespace bnet
{
namespace VCCS
{
// src: PDB 1.10.155
struct AssociatedMedia
{
    int id;
    DynFixedString_1426715f0 tag;
    DynFixedString_142691140 url;

    AssociatedMedia(AssociatedMedia& other);
};

AssociatedMedia::AssociatedMedia(AssociatedMedia& other)
    : id(other.id), tag(other.tag), url(other.url)
{
}
}
}
}   // namespace f4m_14268ec60

// @f4 0x14268ed20
// ??0FieldData@LocalizationData@Catalog@VCCS@bnet@@QEAA@AEBV01234@@Z
namespace f4m_14268ed30 {
// Bethesda.net client: copy constructor of a record holding two fixed-capacity strings (bnet::_impl::FixedString:
// heap overflow vector, length, local buffer). Each string starts empty and appends the other's text.
// The record type is unknown.

// src: reasoned (bnet fixed string whose Append is detail_FixedString_Append_4)
class DynFixedString_1425ab850
{
public:
    DynFixedString_1425ab850(const DynFixedString_1425ab850& arOther) : m_uiLength(0)
    {
        m_acBuffer[0] = 0;
        m_kHeap.clear();
        detail_FixedString_Append_4(arOther.c_str(), arOther.m_uiLength);
    }
    ~DynFixedString_1425ab850();

    const char* c_str() const { return m_kHeap.capacity() != 0 ? &m_kHeap[0] : m_acBuffer; }

    void detail_FixedString_Append_4(const char* apText, size_t auiLength);   // Append

    std::vector<char> m_kHeap;      // 00
    uint64_t m_uiLength;            // 18
    char m_acBuffer[0x28];          // 20
};

// src: reasoned (bnet fixed string whose Append is detail_FixedString_Append_2)
class DynFixedString_142690f50
{
public:
    DynFixedString_142690f50(const DynFixedString_142690f50& arOther) : m_uiLength(0)
    {
        m_acBuffer[0] = 0;
        m_kHeap.clear();
        size_t uiLength = arOther.m_uiLength;
        detail_FixedString_Append_2(arOther.c_str(), uiLength);
    }
    ~DynFixedString_142690f50();

    const char* c_str() const { return m_kHeap.capacity() != 0 ? &m_kHeap[0] : m_acBuffer; }

    void detail_FixedString_Append_2(const char* apText, size_t auiLength);   // Append

    std::vector<char> m_kHeap;      // 00
    uint64_t m_uiLength;            // 18
    char m_acBuffer[0x28];          // 20
};

// src: reasoned (the record; its copy constructor is the target, 0x14268ed30)
struct StringPair_14268ed30
{
    StringPair_14268ed30(const StringPair_14268ed30& arOther);

    DynFixedString_1425ab850 kFirst;     // 00
    DynFixedString_142690f50 kSecond;    // 48
};

StringPair_14268ed30::StringPair_14268ed30(const StringPair_14268ed30& arOther) :
    kFirst(arOther.kFirst),
    kSecond(arOther.kSecond)
{
}
}   // namespace f4m_14268ed30

// @f4 0x14268edd0
// ??0Item@Catalog@VCCS@bnet@@QEAA@AEBV0123@@Z
namespace f4m_14268ede0 {
namespace bnet
{
    template <int N> struct FixedStringT;
    template <class T, int STORAGE> struct FixedVecT;
}

void detail_FixedString_Append_5(bnet::FixedStringT<0x50>* apThis, const char* apStr, uint64_t auiLen);   // FixedString::Append
void detail_FixedString_Append_6(bnet::FixedStringT<0x38>* apThis, const char* apStr, uint64_t auiLen);   // FixedString<char,50>::Append
void detail_FixedString_Append_2(bnet::FixedStringT<0x130>* apThis, const char* apStr, uint64_t auiLen);  // FixedString::Append
void detail_FixedString_Append_4(bnet::FixedStringT<0x28>* apThis, const char* apStr, uint64_t auiLen);   // FixedString::Append
void detail_FixedString_Append(bnet::FixedStringT<0xc8>* apThis, const char* apStr, uint64_t auiLen);   // FixedString::Append

namespace bnet
{
    template <int N> __forceinline void AppendT(FixedStringT<N>* apThis, const char* apStr, uint64_t auiLen);
    template <> __forceinline void AppendT<0x50>(FixedStringT<0x50>* p, const char* s, uint64_t n) { detail_FixedString_Append_5(p, s, n); }
    template <> __forceinline void AppendT<0x38>(FixedStringT<0x38>* p, const char* s, uint64_t n) { detail_FixedString_Append_6(p, s, n); }
    template <> __forceinline void AppendT<0x130>(FixedStringT<0x130>* p, const char* s, uint64_t n) { detail_FixedString_Append_2(p, s, n); }
    template <> __forceinline void AppendT<0x28>(FixedStringT<0x28>* p, const char* s, uint64_t n) { detail_FixedString_Append_4(p, s, n); }
    template <> __forceinline void AppendT<0xc8>(FixedStringT<0xc8>* p, const char* s, uint64_t n) { detail_FixedString_Append(p, s, n); }

    // The heap block of a string, freed when copying the text fails.
    struct FixedStringBlock
    {
        FixedStringBlock() : pBegin(0), pEnd(0), pCapacity(0) {}
        ~FixedStringBlock();

        char* pBegin;
        char* pEnd;
        char* pCapacity;
    };

    template <int N>
    struct FixedStringT
    {
        FixedStringT(const FixedStringT& arOther) : uiLength(0)
        {
            cBuffer[0] = 0;
            kBlock.pEnd = kBlock.pBegin;
            const char* pData = arOther.kBlock.pBegin;
            if (arOther.kBlock.pCapacity == pData)
                pData = arOther.cBuffer;
            AppendT<N>(this, pData, arOther.uiLength);
        }
        ~FixedStringT();

        FixedStringBlock kBlock;
        uint64_t uiLength;
        char cBuffer[N];
    };

    template <class T>
    struct FixedVecBlock
    {
        FixedVecBlock() : pBegin(0), pEnd(0), pCapacity(0) {}
        ~FixedVecBlock();

        void* pBegin;
        void* pEnd;
        void* pCapacity;
    };

    template <class T, int STORAGE>
    struct FixedVecT
    {
        FixedVecT(const FixedVecT& arOther) : uiLength(0)
        {
            T::Assign(this, arOther);
        }
        ~FixedVecT();

        FixedVecBlock<T> kBlock;
        uint64_t uiLength;
        uint8_t aInlineStorage[STORAGE];
    };
}

struct VecA; struct VecB; struct VecC; struct VecD;
bnet::FixedVecT<VecA, 0x3b08 - 0x288>& impl_FixedVector_op_assign_4(bnet::FixedVecT<VecA, 0x3b08 - 0x288>* apThis, const bnet::FixedVecT<VecA, 0x3b08 - 0x288>& arOther);
bnet::FixedVecT<VecB, 0x3ea8 - 0x3c10>& impl_FixedVector_op_assign_3(bnet::FixedVecT<VecB, 0x3ea8 - 0x3c10>* apThis, const bnet::FixedVecT<VecB, 0x3ea8 - 0x3c10>& arOther);
bnet::FixedVecT<VecC, 0x43c0 - 0x3ec8>& impl_FixedVector_op_assign(bnet::FixedVecT<VecC, 0x43c0 - 0x3ec8>* apThis, const bnet::FixedVecT<VecC, 0x43c0 - 0x3ec8>& arOther);
bnet::FixedVecT<VecD, 8>& impl_FixedVector_op_assign_2(bnet::FixedVecT<VecD, 8>* apThis, const bnet::FixedVecT<VecD, 8>& arOther);
struct VecA { static __forceinline void Assign(bnet::FixedVecT<VecA, 0x3b08 - 0x288>* p, const bnet::FixedVecT<VecA, 0x3b08 - 0x288>& o) { impl_FixedVector_op_assign_4(p, o); } };
struct VecB { static __forceinline void Assign(bnet::FixedVecT<VecB, 0x3ea8 - 0x3c10>* p, const bnet::FixedVecT<VecB, 0x3ea8 - 0x3c10>& o) { impl_FixedVector_op_assign_3(p, o); } };
struct VecC { static __forceinline void Assign(bnet::FixedVecT<VecC, 0x43c0 - 0x3ec8>* p, const bnet::FixedVecT<VecC, 0x43c0 - 0x3ec8>& o) { impl_FixedVector_op_assign(p, o); } };
struct VecD { static __forceinline void Assign(bnet::FixedVecT<VecD, 8>* p, const bnet::FixedVecT<VecD, 8>& o) { impl_FixedVector_op_assign_2(p, o); } };

struct Catalog_Item_ctor
{
    Catalog_Item_ctor(const Catalog_Item_ctor& arOther);

    int iValue;                                  // 0000
    bnet::FixedStringT<0x50> kStr08;             // 0008
    bnet::FixedStringT<0x38> kStr78;             // 0078
    bnet::FixedStringT<0x130> kStrD0;            // 00d0
    bnet::FixedStringT<0x28> kStr220;            // 0220
    bnet::FixedVecT<VecA, 0x3b08 - 0x288> kVec268;   // 0268
    bnet::FixedStringT<0xc8> kStr3b08;           // 3b08
    bnet::FixedVecT<VecB, 0x3ea8 - 0x3c10> kVec3bf0;              // 3bf0
    bnet::FixedVecT<VecC, 0x43c0 - 0x3ec8> kVec3ea8;              // 3ea8
    bnet::FixedVecT<VecD, 8> kVec43c0;              // 43c0
};

Catalog_Item_ctor::Catalog_Item_ctor(const Catalog_Item_ctor& arOther)
    : iValue(arOther.iValue), kStr08(arOther.kStr08), kStr78(arOther.kStr78), kStrD0(arOther.kStrD0), kStr220(arOther.kStr220),
      kVec268(arOther.kVec268), kStr3b08(arOther.kStr3b08), kVec3bf0(arOther.kVec3bf0), kVec3ea8(arOther.kVec3ea8), kVec43c0(arOther.kVec43c0)
{
}
}   // namespace f4m_14268ede0

// @f4 0x14268f010
// ??0Item@Fulfillment@VCCS@bnet@@QEAA@AEBV0123@@Z
namespace f4m_14268f020 {
// The heap block of a string, freed when anything after it fails.
struct CharBlock
{
    char* pFirst;
    char* pLast;
    char* pEnd;

    CharBlock() : pFirst(0), pLast(0), pEnd(0) {}
    ~CharBlock();
};

struct DynFixedString;

void detail_FixedString_Append_7(DynFixedString* str, const char* text, size_t length);

struct DynFixedString {
    CharBlock m_data;
    size_t m_length;
    char m_inline[16];

    DynFixedString(const DynFixedString& other) : m_length(0) {
        m_inline[0] = 0;
        m_data.pLast = m_data.pFirst;
        const char* src = (other.m_data.pEnd == other.m_data.pFirst)
            ? other.m_inline
            : other.m_data.pFirst;
        detail_FixedString_Append_7(this, src, other.m_length);
    }
    ~DynFixedString();
};

struct SubObject {
    uint8_t m_data[0x240];

    void Fulfillment_Details_ctor(const SubObject& other);
};

struct Fulfillment_Item_ctor {
    uint64_t m_header;
    DynFixedString m_name;
    SubObject m_sub;
    uint64_t m_value278;
    uint8_t m_flag280;
    uint8_t m_pad281[7];
    uint64_t m_optionalValue;
    uint8_t m_hasOptional;

    Fulfillment_Item_ctor(const Fulfillment_Item_ctor& other);
};

Fulfillment_Item_ctor::Fulfillment_Item_ctor(const Fulfillment_Item_ctor& other)
    : m_header(other.m_header),
      m_name(other.m_name) {
    m_sub.Fulfillment_Details_ctor(other.m_sub);
    m_value278 = other.m_value278;
    m_flag280 = other.m_flag280;
    m_hasOptional = other.m_hasOptional;
    if (other.m_hasOptional) {
        m_optionalValue = other.m_optionalValue;
    }
}
}   // namespace f4m_14268f020

// @f4 0x14268f530
// ??0ListItemsResult@Catalog@VCCS@bnet@@QEAA@V?$UniquePtr@V?$Vector@VItem@Catalog@VCCS@bnet@@@_impl@bnet@@@3@AEBVPageInfo@123@@Z
namespace f4m_14268f540 {
struct Callback_14268f540
{
    void* ctx;
    void (*fn)(void*);
    Callback_14268f540(Callback_14268f540& o) : ctx(o.ctx), fn(o.fn) { o.fn = 0; o.ctx = 0; }
    ~Callback_14268f540() { if (fn) fn(ctx); ctx = 0; }
};

struct Pair_14268f540
{
    void* a;
    void* b;
};

struct Holder_14268f540
{
    void* ctx;
    void (*fn)(void*);
    Pair_14268f540 p;
};

Holder_14268f540* Catalog_ListItemsResult_ctor(Holder_14268f540* self, Callback_14268f540 c, const Pair_14268f540& pp)
{
    self->ctx = c.ctx;
    self->fn = c.fn;
    c.fn = 0;
    c.ctx = 0;
    self->p = pp;
    return self;
}
}   // namespace f4m_14268f540

// @f4 0x14268f5b0
// ??0LocalizationData@Catalog@VCCS@bnet@@QEAA@AEBV0123@@Z
namespace f4m_14268f5c0 {

void* impl_FixedVector_op_assign_2(void* arg1, void* arg2);

struct Storage {
	Storage() { first = 0; last = 0; end = 0; }
	~Storage();

	void* first;
	void* last;
	void* end;
};

struct Vector : Storage {
	__forceinline Vector(void* arg2) : size(0) { impl_FixedVector_op_assign_2(this, arg2); }

	void* size;
};

struct Object {
	__forceinline Object(void* arg2) : vector(arg2) {}

	Vector vector;
};

void* Catalog_LocalizationData_ctor(void* arg1, void* arg2)
{
	static_cast<Object*>(arg1)->Object::Object(arg2);
	return arg1;
}

}   // namespace f4m_14268f5c0

// @f4 0x14268f5f0
// ??0Price@VCCS@bnet@@QEAA@AEBV012@@Z
namespace f4m_14268f600 {
// src: reasoned name from the inline character buffer and its allocation state
// The heap block of a string, freed when copying the text fails.
struct StringAllocation
{
    StringAllocation() : begin(nullptr), end(nullptr), capacityEnd(nullptr) {}
    ~StringAllocation();

    char* begin;
    char* end;
    char* capacityEnd;
};

// src: reasoned name from the inline character buffer
class InlineString
{
public:
    InlineString(const InlineString& source);
    ~InlineString();

private:
    const char* Data() const
    {
        return block.capacityEnd == block.begin ? inlineText : block.begin;
    }

    StringAllocation block;
    size_t length;
    char inlineText[200];
};

void detail_FixedString_Append(InlineString* destination, const char* text, size_t length);

inline InlineString::InlineString(const InlineString& source)
    : length(0)
{
    inlineText[0] = 0;
    block.end = block.begin;
    detail_FixedString_Append(this, source.Data(), source.length);
}

// src: reasoned name from the inline storage and allocation state
struct RecordAllocation
{
    RecordAllocation() : begin(nullptr), end(nullptr), capacityEnd(nullptr) {}
    ~RecordAllocation();

    void* begin;
    void* end;
    void* capacityEnd;
};

// src: reasoned name from the array's inline storage
class InlineRecordArray
{
public:
    InlineRecordArray(const InlineRecordArray& source);
    ~InlineRecordArray();

private:
    RecordAllocation block;
    size_t count;
    std::aligned_storage<0x4f8, 8>::type inlineRecords;
};

void impl_FixedVector_op_assign(InlineRecordArray* destination, const InlineRecordArray* source);

inline InlineRecordArray::InlineRecordArray(const InlineRecordArray& source)
    : count(0)
{
    impl_FixedVector_op_assign(this, &source);
}

// src: reasoned name from the string record copy constructor
struct StringRecord_142611f30
{
    StringRecord_142611f30(const StringRecord_142611f30& source);
    ~StringRecord_142611f30();

    std::aligned_storage<0xd8, 8>::type contents;
};

// src: reasoned name from the engagement flag and in-place string record
class OptionalStringRecord
{
public:
    OptionalStringRecord(const OptionalStringRecord& source);

private:
    struct Storage
    {
        void Construct(const Storage& source)
        {
            new (&record) StringRecord_142611f30(
                reinterpret_cast<const StringRecord_142611f30&>(source.record));
        }

        std::aligned_storage<sizeof(StringRecord_142611f30), 8>::type record;
    } storage;
    bool engaged;
};

inline OptionalStringRecord::OptionalStringRecord(const OptionalStringRecord& source)
    : engaged(source.engaged)
{
    if (source.engaged) {
        storage.Construct(source.storage);
    }
}

// src: reasoned name from the copied scalar fields and owned records
class RequestRecord
{
public:
    RequestRecord(const RequestRecord& source);

private:
    uint32_t kind;
    uint64_t identifier;
    uint64_t revision;
    bool active;
    InlineString text;
    uint64_t rangeStart;
    uint64_t rangeEnd;
    InlineRecordArray records;
    OptionalStringRecord details;
};

RequestRecord::RequestRecord(const RequestRecord& source)
    : kind(source.kind),
      identifier(source.identifier),
      revision(source.revision),
      active(source.active),
      text(source.text),
      rangeStart(source.rangeStart),
      rangeEnd(source.rangeEnd),
      records(source.records),
      details(source.details)
{
}
}   // namespace f4m_14268f600

// @f4 0x14268f6f0
// ??1?$HttpRequest@V?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@bnet@@@bnet@@UEAA@XZ
namespace f4m_14268f700 {
struct Member_14268f700 {
    ~Member_14268f700();   // 0x14260c2a0
};

struct Base_14268f700 {
    virtual ~Base_14268f700();   // 0x14260c030
};

struct HttpRequest_14268f700 : public Base_14268f700 {
    char unk08[0x215d0];
    Member_14268f700 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14268f700();
};

// src: PDB 1.10.155
HttpRequest_14268f700::~HttpRequest_14268f700() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14268f700

// @f4 0x14268f750
// ??1?$UniquePtr@V?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14268f760 {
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
}   // namespace f4m_14268f760

// @f4 0x14268f790
// ??1?$UniquePtr@V?$Vector@VItem@Catalog@VCCS@bnet@@@_impl@bnet@@@bnet@@QEAA@XZ
namespace f4m_14268f7a0 {
struct CallbackForRelease {
    void* context;
    void (*release)(void*);
};

// src: REASONED; Releases and clears the callback context.
void bnet_UniquePtr_dtor_2(CallbackForRelease* callback) {
    if (callback->release) {
        callback->release(callback->context);
    }
    callback->context = nullptr;
}
}   // namespace f4m_14268f7a0

// @f4 0x14268f7d0
// ??1?$Vector@PEBVElementNode@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_14268f7e0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_Vector_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14268f7e0

// @f4 0x14268f800
// ??1?$Vector@VItem@Catalog@VCCS@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_14268f810 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_14268f810 {
    uint64_t raw[0x4bd8 / 8];
};

struct Vec_14268f810 {
    Elem_14268f810* first;
    Elem_14268f810* last;
    Elem_14268f810* end;

    void impl_Vector_dtor_2();
};

void Catalog_Item_dtor(Elem_14268f810* p);

// src: reasoned name (destroy and free element range)
void Vec_14268f810::impl_Vector_dtor_2() {
    Elem_14268f810* p = first;
    if (p) {
        for (Elem_14268f810* q = last; p != q; ++p) {
            if (p) {
                Catalog_Item_dtor(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_14268f810

// @f4 0x14268f870
// ??1?$vector@VItem@Catalog@VCCS@bnet@@V?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@4@@std@@QEAA@XZ
namespace f4m_14268f880 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_14268f880 {
    uint64_t raw[0x4bd8 / 8];
};

struct Vec_14268f880 {
    Elem_14268f880* first;
    Elem_14268f880* last;
    Elem_14268f880* end;

    void std_vector_dtor();
};

void Catalog_Item_dtor(Elem_14268f880* p);

// src: reasoned name (destroy and free element range)
void Vec_14268f880::std_vector_dtor() {
    Elem_14268f880* p = first;
    if (p) {
        for (Elem_14268f880* q = last; p != q; ++p) {
            if (p) {
                Catalog_Item_dtor(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_14268f880

// @f4 0x14268f8e0
// ??1ListItemsRequest@Catalog@VCCS@bnet@@UEAA@XZ
namespace f4m_14268f8f0 {
struct Member_14268f8f0 {
    ~Member_14268f8f0();   // 0x14260c2a0
};

struct Base_14268f8f0 {
    virtual ~Base_14268f8f0();   // 0x14260c030
};

struct HttpRequest_14268f8f0 : public Base_14268f8f0 {
    char unk08[0x215d0];
    Member_14268f8f0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14268f8f0();
};

// src: PDB 1.10.155
HttpRequest_14268f8f0::~HttpRequest_14268f8f0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14268f8f0

// @f4 0x14268f940
// ??1ListItemsResult@Catalog@VCCS@bnet@@QEAA@XZ
namespace f4m_14268f950 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void Catalog_ListItemsResult_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14268f950

// @f4 0x14268f980
// ??4?$FixedString@$0BA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_14268f990 {
// A text buffer with 16 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_14268f990
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[16];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void detail_FixedString_Append_7(const char* a_text, unsigned long long a_length);
	TextBuffer_14268f990* impl_FixedString_op_assign(const TextBuffer_14268f990& a_other);
};

TextBuffer_14268f990* TextBuffer_14268f990::impl_FixedString_op_assign(const TextBuffer_14268f990& a_other)
{
	Clear();
	detail_FixedString_Append_7(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_14268f990

// @f4 0x14268f9d0
// ??4?$FixedString@$0BCM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_14268f9e0 {
// A text buffer with 300 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_14268f9e0
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[300];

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
	TextBuffer_14268f9e0* impl_FixedString_op_assign_2(const TextBuffer_14268f9e0& a_other);
};

TextBuffer_14268f9e0* TextBuffer_14268f9e0::impl_FixedString_op_assign_2(const TextBuffer_14268f9e0& a_other)
{
	Clear();
	detail_FixedString_Append_2(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_14268f9e0

// @f4 0x14268fa20
// ??4?$FixedString@$0DOI@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_14268fa30 {
// A text buffer with 1000 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_14268fa30
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[1000];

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
	TextBuffer_14268fa30* impl_FixedString_op_assign_3(const TextBuffer_14268fa30& a_other);
};

TextBuffer_14268fa30* TextBuffer_14268fa30::impl_FixedString_op_assign_3(const TextBuffer_14268fa30& a_other)
{
	Clear();
	detail_FixedString_Append_3(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_14268fa30

// @f4 0x14268fa70
// ??4?$FixedString@D$0BA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_14268fa80 {
struct BnetBuffer_14268fa80;
void detail_FixedString_Append_7(BnetBuffer_14268fa80* self, const char* data, size_t size);
struct BnetBuffer_14268fa80 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_14268fa80& Assign(const BnetBuffer_14268fa80& o);
};
BnetBuffer_14268fa80& BnetBuffer_14268fa80::Assign(const BnetBuffer_14268fa80& o) { Clear(); size_t n = o.size; detail_FixedString_Append_7(this, o.Data(), n); return *this; }
}   // namespace f4m_14268fa80

// @f4 0x14268fac0
// ??4?$FixedString@D$0BCM@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_14268fad0 {
struct BnetBuffer_14268fad0;
void detail_FixedString_Append_2(BnetBuffer_14268fad0* self, const char* data, size_t size);
struct BnetBuffer_14268fad0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_14268fad0& Assign(const BnetBuffer_14268fad0& o);
};
BnetBuffer_14268fad0& BnetBuffer_14268fad0::Assign(const BnetBuffer_14268fad0& o) { Clear(); size_t n = o.size; detail_FixedString_Append_2(this, o.Data(), n); return *this; }
}   // namespace f4m_14268fad0

// @f4 0x14268fb10
// ??4?$FixedString@D$0DOI@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_14268fb20 {
struct BnetBuffer_14268fb20;
void detail_FixedString_Append_3(BnetBuffer_14268fb20* self, const char* data, size_t size);
struct BnetBuffer_14268fb20 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_14268fb20& Assign(const BnetBuffer_14268fb20& o);
};
BnetBuffer_14268fb20& BnetBuffer_14268fb20::Assign(const BnetBuffer_14268fb20& o) { Clear(); size_t n = o.size; detail_FixedString_Append_3(this, o.Data(), n); return *this; }
}   // namespace f4m_14268fb20

// @f4 0x14268fb60
// ??4?$FixedVector@VAssociatedMedia@VCCS@bnet@@$00$00V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_14268fb70 {
// impl_FixedVector_op_assign: copy-assignment of a vector of 0x4f8-byte records with an inline buffer for the first few;
// the heap part goes through the vector's own assignment, the inline records are copy-constructed in place.
// Name unknown (no symbol or string for it): kept as impl_FixedVector_op_assign.

struct InlineRecord;

void VCCS_AssociatedMedia_ctor(InlineRecord* apThis, const InlineRecord* apOther);

// One record of the container (0x4f8 bytes; only its copy constructor is used here).
struct InlineRecord
{
    InlineRecord(const InlineRecord& arOther) { VCCS_AssociatedMedia_ctor(this, &arOther); }

    char cData[0x4f8];
};

struct InlineRecordVector;

void impl_FixedVector_ClearStaticBuffer(InlineRecordVector* apThis);
void std_vector_Destroy(InlineRecordVector* apThis, InlineRecord* apFirst, InlineRecord* apLast);
InlineRecordVector& std_vector_op_assign(InlineRecordVector* apThis, const InlineRecordVector& arOther);

struct InlineRecordVector
{
    InlineRecord* pFirst;          // 00
    InlineRecord* pLast;           // 08
    InlineRecord* pEnd;            // 10
    size_t uiInlineCount;          // 18
    InlineRecord InlineRecords[4]; // 20 (inline capacity not visible in this function)

    InlineRecordVector& impl_FixedVector_op_assign(const InlineRecordVector& arOther);
};

InlineRecordVector& InlineRecordVector::impl_FixedVector_op_assign(const InlineRecordVector& arOther)
{
    if (pFirst == pLast) {
        impl_FixedVector_ClearStaticBuffer(this);
    } else {
        std_vector_Destroy(this, pFirst, pLast);
        pLast = pFirst;
    }
    uiInlineCount = 0;
    std_vector_op_assign(this, arOther);
    if (arOther.pFirst == arOther.pLast) {
        for (size_t i = 0; i < arOther.uiInlineCount; ++i) {
            InlineRecord* pDest = &InlineRecords[i];
            new (pDest) InlineRecord(arOther.InlineRecords[i]);
        }
    }
    uiInlineCount = arOther.uiInlineCount;
    return *this;
}
}   // namespace f4m_14268fb70

// @f4 0x14268fc20
// ??4?$FixedVector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@$04$00V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_14268fc30 {
// bnet::FixedVector<T,N>::operator= (src: RTTI names FixedVector<UgcContent,25> in the same library): clears both the
// inline elements and the overflow vector, copies the overflow vector, then copy-constructs the source's inline
// elements in place when it has no overflow, and takes its inline count.

// The 0x198-byte element (two heap strings among its members).
struct _Elem_14268cd80;

// Destroys [apFirst, apLast) of the overflow vector (the allocator comes first).
void DestroyRange_14268cd80(void* apAllocator, _Elem_14268cd80* apFirst, _Elem_14268cd80* apLast);

// The element's copy constructor.
void LocalizationData_FieldData_ctor(_Elem_14268cd80* apThis, const _Elem_14268cd80* apSource);

struct _Elem_14268cd80
{
    _Elem_14268cd80(const _Elem_14268cd80& akSource) { LocalizationData_FieldData_ctor(this, &akSource); }

    char acData[0x198];
};

namespace bnet
{
    // The overflow storage: a std::vector-shaped heap array.
    template <class T>
    struct OverflowVector
    {
        bool empty() const { return m_pFirst == m_pLast; }
        void clear()
        {
            DestroyRange_14268cd80(this, m_pFirst, m_pLast);
            m_pLast = m_pFirst;
        }

        T* m_pFirst;   // 00
        T* m_pLast;    // 08
        T* m_pEnd;     // 10
    };

    template <class T, unsigned int N>
    class FixedVector;

    // FixedVector::DestroyInline (destroys the inline elements)
    void impl_FixedVector_ClearStaticBuffer_2(FixedVector<_Elem_14268cd80, 1>* apThis);
    // the overflow vector's copy assignment
    void std_vector_op_assign_2(OverflowVector<_Elem_14268cd80>* apThis, const OverflowVector<_Elem_14268cd80>* apSource);

    template <class T, unsigned int N>
    class FixedVector
    {
    public:
        FixedVector& operator=(const FixedVector& akOther);

        OverflowVector<T> m_kOverflow;   // 00
        unsigned __int64  m_uiCount;     // 18
        T*                GetInline() { return (T*)m_acInline; }
        const T*          GetInline() const { return (const T*)m_acInline; }
        char              m_acInline[N * sizeof(T)];   // 20
    };

    template <class T, unsigned int N>
    FixedVector<T, N>& FixedVector<T, N>::operator=(const FixedVector& akOther)
    {
        if (m_kOverflow.empty())
            impl_FixedVector_ClearStaticBuffer_2(this);
        else
            m_kOverflow.clear();
        m_uiCount = 0;

        std_vector_op_assign_2(&m_kOverflow, &akOther.m_kOverflow);
        if (akOther.m_kOverflow.empty())
        {
            for (unsigned __int64 i = 0; i < akOther.m_uiCount; ++i)
                new (&GetInline()[i]) T(akOther.GetInline()[i]);
        }
        m_uiCount = akOther.m_uiCount;
        return *this;
    }

    template class FixedVector<_Elem_14268cd80, 1>;
}
}   // namespace f4m_14268fc30

// @f4 0x14268fce0
// ??4?$FixedVector@VItem@Fulfillment@VCCS@bnet@@$00$00V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_14268fcf0 {
// element of 0x298 bytes; copy ctor Fulfillment_Item_ctor
class Element_FUN_14268f020
{
public:
    Element_FUN_14268f020(const Element_FUN_14268f020& other);
    char data[0x298];
};

// std::vector<Element> storage (VS2012 layout); _Destroy and operator= are out of line
struct Vec_14268fcf0
{
    void std_vector_Destroy_2(Element_FUN_14268f020* first, Element_FUN_14268f020* last);   // _Destroy
    Vec_14268fcf0& std_vector_op_assign_3(const Vec_14268fcf0& right);                       // operator=

    bool empty() const { return _Myfirst == _Mylast; }
    void clear()
    {
        std_vector_Destroy_2(_Myfirst, _Mylast);
        _Mylast = _Myfirst;
    }

    Element_FUN_14268f020* _Myfirst;
    Element_FUN_14268f020* _Mylast;
    Element_FUN_14268f020* _Myend;
};

// bnet-style fixed array: vector storage + count + inline buffer
class FixedArray_14268fcf0
{
public:
    FixedArray_14268fcf0& impl_FixedVector_op_assign_3(const FixedArray_14268fcf0& that);   // operator=

private:
    void impl_FixedVector_ClearStaticBuffer_3();   // destroys the inline buffer elements

    static void construct(Element_FUN_14268f020* p, const Element_FUN_14268f020& v)
    {
        ::new ((void*)p) Element_FUN_14268f020(v);
    }

    void clear()
    {
        if (m_data.empty())
            impl_FixedVector_ClearStaticBuffer_3();
        else
            m_data.clear();
        m_size = 0;
    }

    Vec_14268fcf0 m_data;               // 0x00
    size_t m_size;                      // 0x18
    Element_FUN_14268f020 m_buffer[1];  // 0x20
};

FixedArray_14268fcf0& FixedArray_14268fcf0::impl_FixedVector_op_assign_3(const FixedArray_14268fcf0& that)
{
    clear();
    m_data.std_vector_op_assign_3(that.m_data);
    if (that.m_data.empty())
    {
        for (size_t i = 0; i < that.m_size; ++i)
            construct(&m_buffer[i], that.m_buffer[i]);
    }
    m_size = that.m_size;
    return *this;
}
}   // namespace f4m_14268fcf0

// @f4 0x14268fda0
// ??4?$FixedVector@VPrice@VCCS@bnet@@$07$00V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_14268fdb0 {
class RequestRecord
{
public:
    RequestRecord(const RequestRecord& akOther);   // src: symbol map 0x14268f600
    unsigned char ucData[0x710];                   // layout unknown; size from the element stride
};

struct Vec_1426905c0
{
    RequestRecord* pBegin;
    RequestRecord* pEnd;
    RequestRecord* pCapacity;
    size_t uiCount;
    RequestRecord kStorage[1];   // inline storage, used while no heap block is held; real count unknown

    Vec_1426905c0& Assign_1426905c0(const Vec_1426905c0& akOther);   // 0x1426905c0
};

struct RecordAllocator {};
struct NonscalarTag {};
void std_Destroy_range(RequestRecord* pFirst, RequestRecord* pLast, RecordAllocator* pAlloc, NonscalarTag kTag);
void impl_FixedVector_ClearStaticBuffer_4(Vec_1426905c0* pThis);

// Placement copy construction, as the standard allocator does it.
static inline void Construct(RequestRecord* pPtr, const RequestRecord& akVal)
{
    ::new ((void*)pPtr) RequestRecord(akVal);
}

// Copy assignment of a vector with inline storage: clear, copy the heap part, then copy the inline items.
Vec_1426905c0* impl_FixedVector_op_assign_4(Vec_1426905c0* pThis, const Vec_1426905c0* pOther)
{
    if (pThis->pBegin == pThis->pEnd)
    {
        impl_FixedVector_ClearStaticBuffer_4(pThis);
    }
    else
    {
        RecordAllocator kAlloc;
        NonscalarTag kTag;
        std_Destroy_range(pThis->pBegin, pThis->pEnd, &kAlloc, kTag);
        pThis->pEnd = pThis->pBegin;
    }
    pThis->uiCount = 0;
    pThis->Assign_1426905c0(*pOther);
    if (pOther->pBegin == pOther->pEnd)
    {
        for (size_t i = 0; i < pOther->uiCount; ++i)
            Construct(&pThis->kStorage[i], pOther->kStorage[i]);
    }
    pThis->uiCount = pOther->uiCount;
    return pThis;
}
}   // namespace f4m_14268fdb0

// @f4 0x14268fe70
// ??4?$Optional@VInfo@Currency@VCCS@bnet@@$00@bnet@@QEAAAEAV01@AEBV01@@Z
namespace f4m_14268fe80 {
struct StringRecord_142611f30 {
    StringRecord_142611f30(const StringRecord_142611f30& other);
    uint64_t data[27];
};

extern void Currency_Info_op_assign(void* dst, const void* src);
extern void Currency_Info_dtor(void* obj);

struct AlignedStorage {
    char data[0xd8];
    void* address() { return data; }
    const void* address() const { return data; }
};

struct OptionalBase {
    AlignedStorage m_storage;
    bool m_initialized;

    void assign_value(const StringRecord_142611f30& val) {
        Currency_Info_op_assign(m_storage.address(), &val);
    }
    void destroy_impl() {
        Currency_Info_dtor(m_storage.address());
        m_initialized = false;
    }
    void construct(const StringRecord_142611f30& val) {
        ::new (m_storage.address()) StringRecord_142611f30(val);
        m_initialized = true;
    }
    void assign(const OptionalBase& rhs) {
        if (m_initialized) {
            if (rhs.m_initialized)
                assign_value(*static_cast<const StringRecord_142611f30*>(rhs.m_storage.address()));
            else
                destroy_impl();
        } else {
            if (rhs.m_initialized)
                construct(*static_cast<const StringRecord_142611f30*>(rhs.m_storage.address()));
        }
    }
};

struct OptionalRecord : OptionalBase {
    OptionalRecord& bnet_Optional_op_assign(const OptionalRecord& rhs);
};

OptionalRecord& OptionalRecord::bnet_Optional_op_assign(const OptionalRecord& rhs) {
    this->assign(rhs);
    return *this;
}
}   // namespace f4m_14268fe80

// @f4 0x14268fee0
// ??4?$Optional@VInfo@Currency@VCCS@bnet@@@detail@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_14268fef0 {
struct StringRecord_142611f30 {
    StringRecord_142611f30(const StringRecord_142611f30& other);
    uint64_t data[27];
};

extern void Currency_Info_op_assign(void* dst, const void* src);
extern void Currency_Info_dtor(void* obj);

struct AlignedStorage {
    char data[0xd8];
    void* address() { return data; }
    const void* address() const { return data; }
};

struct OptionalBase {
    AlignedStorage m_storage;
    bool m_initialized;

    void assign_value(const StringRecord_142611f30& val) {
        Currency_Info_op_assign(m_storage.address(), &val);
    }
    void destroy_impl() {
        Currency_Info_dtor(m_storage.address());
        m_initialized = false;
    }
    void construct(const StringRecord_142611f30& val) {
        ::new (m_storage.address()) StringRecord_142611f30(val);
        m_initialized = true;
    }
    void assign(const OptionalBase& rhs) {
        if (m_initialized) {
            if (rhs.m_initialized)
                assign_value(*static_cast<const StringRecord_142611f30*>(rhs.m_storage.address()));
            else
                destroy_impl();
        } else {
            if (rhs.m_initialized)
                construct(*static_cast<const StringRecord_142611f30*>(rhs.m_storage.address()));
        }
    }
};

struct OptionalRecord : OptionalBase {
    OptionalRecord& detail_Optional_op_assign(const OptionalRecord& rhs);
};

OptionalRecord& OptionalRecord::detail_Optional_op_assign(const OptionalRecord& rhs) {
    this->assign(rhs);
    return *this;
}
}   // namespace f4m_14268fef0

// @f4 0x14268ffd0
// ??4?$UniquePtr@V?$Vector@VItem@Catalog@VCCS@bnet@@@_impl@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_14268ffe0 {
struct CallbackOwnedPointer14268ffe0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer14268ffe0* MoveCallbackOwnedPointer_14268ffe0(CallbackOwnedPointer14268ffe0* destination, CallbackOwnedPointer14268ffe0* source)
{
    const CallbackOwnedPointer14268ffe0::Release sourceRelease = source->release;
    const CallbackOwnedPointer14268ffe0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer14268ffe0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_14268ffe0

// @f4 0x142690040
// ??4?$vector@VAssociatedMedia@VCCS@bnet@@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@std@@QEAAAEAV01@AEBV01@@Z
namespace f4m_142690050 {
// src: PDB 1.10.155
namespace bnet {
namespace VCCS {
    class AssociatedMedia {
        // Only the size of the media record is known here.
        uint8_t data[1272];
    };
}

namespace _impl {
template <class T> class StdAllocator {};
}
}

typedef bnet::VCCS::AssociatedMedia Media;
typedef bnet::_impl::StdAllocator<Media> MediaAllocator;

namespace std {
template <class T, class Allocator> class vector;

template <> class vector<Media, MediaAllocator> {
public:
    vector& operator=(const vector& rhs);

private:
    Media* first;
    Media* last;
    Media* end;
};
}

typedef std::vector<Media, MediaAllocator> MediaVector;

extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
void std_vector_Destroy(MediaVector* self, Media* first, Media* last);
void std_vector_Tidy(MediaVector* self);
Media* std_Copy_impl_2(Media* first, Media* last, Media* dst, MediaAllocator tag) throw(...);
Media* std_Uninit_copy(Media* first, Media* last, Media* dst, MediaAllocator* alloc, MediaAllocator tag) throw(...);
bool std_vector_Buy(MediaVector* self, size_t count) throw(...);
}

// src: PDB 1.10.155
MediaVector& MediaVector::operator=(const MediaVector& rhs) {
    if (this != &rhs) {
        if (rhs.first == rhs.last) {
            std_vector_Destroy(this, first, last);
            last = first;
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(last - first)) {
            MediaAllocator tag;
            Media* copyEnd = std_Copy_impl_2(rhs.first, rhs.last, first, tag);
            std_vector_Destroy(this, copyEnd, last);
            last = first + (rhs.last - rhs.first);
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(end - first)) {
            MediaAllocator tag;
            Media* mid = rhs.first + (last - first);
            std_Copy_impl_2(rhs.first, mid, first, tag);
            last = std_Uninit_copy(mid, rhs.last, last, &tag, tag);
        } else {
            if (first) {
                std_vector_Destroy(this, first, last);
                DAT_1465a34c0(first);
            }
            if (std_vector_Buy(this, static_cast<size_t>(rhs.last - rhs.first))) {
                try {
                    MediaAllocator tag;
                    MediaAllocator alloc;
                    last = std_Uninit_copy(rhs.first, rhs.last, first, &alloc, tag);
                } catch (...) {
                    std_vector_Tidy(this);
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace f4m_142690050

// @f4 0x142690210
// ??4?$vector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@std@@QEAAAEAV01@AEBV01@@Z
namespace f4m_142690220 {
// std::vector<char,bnet::_impl::StdAllocator<char> >, the dynamic tail of a FixedString.  // src: PDB 1.10.155
struct LocalizationCharVector
{
    char* _Myfirst;     // start of the text
    char* _Mylast;      // end of the text
    char* _Myend;       // end of the allocated storage
};

// bnet::_impl::_detail::FixedString<char,40,1,1,bnet::_impl::StdAllocator<char> >  // src: PDB 1.10.155
struct LocalizationKeyString
{
    LocalizationCharVector m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[40];
};

// bnet::_impl::_detail::FixedString<char,300,1,1,bnet::_impl::StdAllocator<char> >  // src: PDB 1.10.155
struct LocalizationValueString
{
    LocalizationCharVector m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[300];
};

// bnet::VCCS::Catalog::LocalizationData::FieldData: the key and the value of one table row.
// src: PDB 1.10.155
struct LocalizationFieldData
{
    LocalizationKeyString m_key;
    LocalizationValueString m_value;
};

// bnet::_impl::StdAllocator<FieldData>: no state, so it takes no room in the vector.
struct LocalizationFieldDataAllocator
{
    LocalizationFieldDataAllocator() {}
};

// The tag whose type selects the element-by-element copy over a plain block copy.
struct LocalizationNonScalarTag
{
    LocalizationNonScalarTag() {}
};

class LocalizationFieldDataVector;

// std::vector<FieldData>::_Destroy, the destructor of a range of elements.
void std_vector_Destroy_3(LocalizationFieldDataVector* apVector, LocalizationFieldData* apFirst,
                   LocalizationFieldData* apLast);
// std::_Copy_impl<FieldData*, FieldData*>: assignment copy over elements that already exist.
LocalizationFieldData* std_Copy_impl_3(LocalizationFieldData* apFirst, LocalizationFieldData* apLast,
                                     LocalizationFieldData* apDest, LocalizationNonScalarTag aTag);
// std::_Uninit_copy<FieldData*, FieldData*, StdAllocator>: copy construction of new elements.
LocalizationFieldData* std_Uninit_copy_2(LocalizationFieldData* apFirst, LocalizationFieldData* apLast,
                                     LocalizationFieldData* apDest, LocalizationFieldDataAllocator& arAllocator,
                                     LocalizationNonScalarTag aTag);
// std::vector<FieldData>::_Buy: takes storage for the given number of elements.
bool std_vector_Buy_2(LocalizationFieldDataVector* apVector, unsigned __int64 auiCapacity);
// std::vector<FieldData>::_Tidy: releases the elements and their storage.
void std_vector_Tidy_2(LocalizationFieldDataVector* apVector);

// bnet's own deallocator, called with the block to release.
extern void (*DAT_1465a34c0)(void* apBlock);

// std::vector<bnet::VCCS::Catalog::LocalizationData::FieldData,
//            bnet::_impl::StdAllocator<bnet::VCCS::Catalog::LocalizationData::FieldData> >  // src: PDB 1.10.155
class LocalizationFieldDataVector
{
public:
    typedef LocalizationFieldData* pointer;
    typedef unsigned __int64 size_type;

    size_type size() const { return _Mylast - _Myfirst; }
    size_type capacity() const { return _Myend - _Myfirst; }

    LocalizationFieldDataVector& operator=(const LocalizationFieldDataVector& arRight);

    pointer _Myfirst;   // start of the used elements
    pointer _Mylast;    // end of the used elements
    pointer _Myend;     // end of the allocated storage
};

// Copy assignment: assign over the elements that fit the storage the vector already has, and only take new
// storage when the source is longer than the capacity.  // src: PDB 1.10.155
LocalizationFieldDataVector& LocalizationFieldDataVector::operator=(const LocalizationFieldDataVector& arRight)
{
    if (this == &arRight)
        return *this;

    pointer pSourceBegin = arRight._Myfirst;
    pointer pSourceEnd = arRight._Mylast;
    if (pSourceBegin == pSourceEnd)
    {   // nothing to copy: drop the elements, keep the storage
        std_vector_Destroy_3(this, _Myfirst, _Mylast);
        _Mylast = _Myfirst;
    }
    else if (arRight.size() <= size())
    {   // enough elements in place: assign over them, then destroy the tail
        pointer pCopied = std_Copy_impl_3(arRight._Myfirst, arRight._Mylast, _Myfirst, LocalizationNonScalarTag());
        std_vector_Destroy_3(this, pCopied, _Mylast);
        _Mylast = _Myfirst + arRight.size();
    }
    else if (arRight.size() <= capacity())
    {   // the storage is long enough: assign over the elements in place, build the rest at the end
        pointer pMiddle = arRight._Myfirst + size();
        std_Copy_impl_3(arRight._Myfirst, pMiddle, _Myfirst, LocalizationNonScalarTag());
        _Mylast = std_Uninit_copy_2(pMiddle, arRight._Mylast, _Mylast, LocalizationFieldDataAllocator(),
                                LocalizationNonScalarTag());
    }
    else
    {   // too long for the storage: give the old block back, take a new one and build every element in it
        if (_Myfirst != 0)
        {
            std_vector_Destroy_3(this, _Myfirst, _Mylast);
            DAT_1465a34c0(_Myfirst);
        }

        if (std_vector_Buy_2(this, arRight.size()))
        {
            try
            {
                _Mylast = std_Uninit_copy_2(arRight._Myfirst, arRight._Mylast, _Myfirst,
                                        LocalizationFieldDataAllocator(), LocalizationNonScalarTag());
            }
            catch (...)
            {   // an element could not be built: give the new storage back
                std_vector_Tidy_2(this);
                throw;
            }
        }
    }

    return *this;
}
}   // namespace f4m_142690220

// @f4 0x1426903e0
// ??4?$vector@VItem@Fulfillment@VCCS@bnet@@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@std@@QEAAAEAV01@AEBV01@@Z
namespace f4m_1426903f0 {
// src: PDB 1.10.155
namespace bnet {
    namespace VCCS {
        class Fulfillment {
        public:
            class Item {
                // Only the item stride is known. Copies and destruction use the range helpers.
                std::aligned_storage<664, 8>::type storage;
            };
        };
    }

    namespace _impl {
        template <class T> class StdAllocator {};
    }
}

typedef bnet::VCCS::Fulfillment::Item Item;
typedef bnet::_impl::StdAllocator<Item> ItemAllocator;

// src: PDB 1.10.155
namespace std {
    template <class T, class Allocator> class vector;

    template <> class vector<Item, ItemAllocator> {
        Item* first;
        Item* last;
        Item* end;

    public:
        vector& operator=(const vector& rhs);
    };
}

typedef std::vector<Item, ItemAllocator> ItemVector;

extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr);
    void std_vector_Destroy_2(ItemVector* self, Item* first, Item* last);
    void std_vector_Tidy_3(ItemVector* self);
    Item* std_Copy_impl_4(Item* first, Item* last, Item* dst, ItemAllocator tag);
    Item* std_Uninit_copy_3(Item* first, Item* last, Item* dst, ItemAllocator* alloc, ItemAllocator tag);
    bool std_vector_Buy_3(ItemVector* self, size_t count);
}

// src: PDB 1.10.155
ItemVector& ItemVector::operator=(const ItemVector& rhs) {
    if (this != &rhs) {
        if (rhs.first == rhs.last) {
            std_vector_Destroy_2(this, first, last);
            last = first;
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(last - first)) {
            ItemAllocator tag;
            Item* copyEnd = std_Copy_impl_4(rhs.first, rhs.last, first, tag);
            std_vector_Destroy_2(this, copyEnd, last);
            last = first + (rhs.last - rhs.first);
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(end - first)) {
            ItemAllocator tag;
            Item* mid = rhs.first + (last - first);
            std_Copy_impl_4(rhs.first, mid, first, tag);
            last = std_Uninit_copy_3(mid, rhs.last, last, &tag, tag);
        } else {
            if (first) {
                std_vector_Destroy_2(this, first, last);
                DAT_1465a34c0(first);
            }
            if (std_vector_Buy_3(this, static_cast<size_t>(rhs.last - rhs.first))) {
                try {
                    ItemAllocator tag;
                    ItemAllocator allocator;
                    last = std_Uninit_copy_3(rhs.first, rhs.last, first, &allocator, tag);
                } catch (...) {
                    std_vector_Tidy_3(this);
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace f4m_1426903f0

// @f4 0x1426905b0
// ??4?$vector@VPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@QEAAAEAV01@AEBV01@@Z
namespace f4m_1426905c0 {
// src: PDB 1.10.155
namespace bnet {
    class VCCS {
    public:
        class Price {
            uint8_t data[1808];
        };
    };

    namespace _impl {
        template <class T> class StdAllocator {};
    }
}

typedef bnet::VCCS::Price Price;
typedef bnet::_impl::StdAllocator<Price> PriceAllocator;

namespace std {
    template <class T, class Alloc> class vector;
    template <> class vector<Price, PriceAllocator> {
    public:
        Price* first;
        Price* last;
        Price* end;

        vector& operator=(const vector& rhs);
    };
}

typedef std::vector<Price, PriceAllocator> PriceVector;

extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
void std_Destroy_range(Price* first, Price* last, PriceAllocator* alloc, PriceAllocator tag);
Price* std_Copy_impl(Price* first, Price* last, Price* dst, PriceAllocator tag);
Price* std_Uninit_copy_4(Price* first, Price* last, Price* dst, PriceAllocator* alloc, PriceAllocator tag);
void std_vector_Tidy_4(PriceVector* self);
bool std_vector_Buy_4(PriceVector* self, size_t count);
}

// src: PDB 1.10.155
PriceVector& PriceVector::operator=(const PriceVector& rhs) {
    if (this != &rhs) {
        if (rhs.first == rhs.last) {
            PriceAllocator alloc;
            std_Destroy_range(first, last, &alloc, alloc);
            last = first;
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(last - first)) {
            PriceAllocator alloc;
            Price* ptr = std_Copy_impl(rhs.first, rhs.last, first, alloc);
            std_Destroy_range(ptr, last, &alloc, alloc);
            last = first + (rhs.last - rhs.first);
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(end - first)) {
            PriceAllocator alloc;
            Price* mid = rhs.first + (last - first);
            std_Copy_impl(rhs.first, mid, first, alloc);
            last = std_Uninit_copy_4(mid, rhs.last, last, &alloc, alloc);
        } else {
            if (first) {
                PriceAllocator alloc;
                PriceAllocator rangeAlloc;
                std_Destroy_range(first, last, &rangeAlloc, alloc);
                DAT_1465a34c0(first);
            }
            if (std_vector_Buy_4(this, static_cast<size_t>(rhs.last - rhs.first))) {
                try {
                    PriceAllocator alloc;
                    PriceAllocator rangeAlloc;
                    last = std_Uninit_copy_4(rhs.first, rhs.last, first, &rangeAlloc, alloc);
                } catch (...) {
                    std_vector_Tidy_4(this);
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace f4m_1426905c0

// @f4 0x142690790
// ??4AssociatedMedia@VCCS@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_1426907a0 {
// bnet::VCCS::AssociatedMedia::operator=  // src: PDB 1.10.155

struct CharVector
{
    char* m_begin;
    char* m_end;
    char* m_capacity;
};

template <int N>
struct FixedString
{
    CharVector m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[N];
};

struct AssociatedMedia
{
    int m_id;
    FixedString<200> m_tag;
    FixedString<1000> m_url;
};

extern "C" void detail_FixedString_Append(FixedString<200>* aString, const char* aData, unsigned __int64 aLength);
extern "C" void detail_FixedString_Append_3(FixedString<1000>* aString, const char* aData, unsigned __int64 aLength);

template <int N, void (*Append)(FixedString<N>*, const char*, unsigned __int64)>
__forceinline void AssignString(FixedString<N>& aDst, const FixedString<N>& aSrc)
{
    aDst.m_length = 0;
    aDst.m_buffer[0] = 0;
    aDst.m_dynamicBuffer.m_end = aDst.m_dynamicBuffer.m_begin;
    const char* text = aSrc.m_dynamicBuffer.m_begin;
    if (aSrc.m_dynamicBuffer.m_capacity == text)
        text = aSrc.m_buffer;
    Append(&aDst, text, aSrc.m_length);
}

template <int N, void (*Append)(FixedString<N>*, const char*, unsigned __int64)>
__forceinline void AssignStringWithLength(FixedString<N>& aDst, const FixedString<N>& aSrc)
{
    aDst.m_length = 0;
    aDst.m_buffer[0] = 0;
    aDst.m_dynamicBuffer.m_end = aDst.m_dynamicBuffer.m_begin;
    if (aSrc.m_dynamicBuffer.m_capacity == aSrc.m_dynamicBuffer.m_begin)
        Append(&aDst, aSrc.m_buffer, aSrc.m_length);
    else
        Append(&aDst, aSrc.m_dynamicBuffer.m_begin, aSrc.m_length);
}

AssociatedMedia* VCCS_AssociatedMedia_op_assign(AssociatedMedia* aThis, const AssociatedMedia* aOther)
{
    aThis->m_id = aOther->m_id;
    AssignString<200, detail_FixedString_Append>(aThis->m_tag, aOther->m_tag);
    AssignStringWithLength<1000, detail_FixedString_Append_3>(aThis->m_url, aOther->m_url);
    return aThis;
}
}   // namespace f4m_1426907a0

// @f4 0x142690820
// ??4FieldData@LocalizationData@Catalog@VCCS@bnet@@QEAAAEAV01234@AEBV01234@@Z
namespace f4m_142690830 {
// src: reasoned from the inline character storage and copy operations.
struct InlineString {
    char* bufferStart;
    char* writeCursor;
    const char* inlineMarker;
    size_t length;
    char inlineBuffer[40];

    void detail_FixedString_Append_2(const char* characters, size_t length);

    // src: reasoned from the cursor reset and character copy.
    void CopyCharactersFrom(const InlineString& source)
    {
        writeCursor = bufferStart;
        const char* characters = source.bufferStart;
        // Q14: Keep the copy call in each branch so the length is loaded before selecting storage.
        if (source.inlineMarker != characters)
            detail_FixedString_Append_2(characters, source.length);
        else
            detail_FixedString_Append_2(source.inlineBuffer, source.length);
    }
};

// src: reasoned from the two string members copied by the constructor.
struct StringPair {
    InlineString first;
    InlineString second;
};

void detail_FixedString_Append_4(InlineString* destination, const char* characters, size_t length);

// src: reasoned copy initialization of the two strings.
StringPair* LocalizationData_FieldData_op_assign(StringPair* destination, const StringPair* source)
{
    InlineString* first = &destination->first;
    first->length = 0;
    first->inlineBuffer[0] = '\0';
    first->writeCursor = first->bufferStart;
    const char* firstCharacters = source->first.bufferStart;
    if (source->first.inlineMarker == firstCharacters)
        firstCharacters = source->first.inlineBuffer;
    detail_FixedString_Append_4(first, firstCharacters, source->first.length);

    destination->second.length = 0;
    destination->second.inlineBuffer[0] = '\0';
    destination->second.CopyCharactersFrom(source->second);
    return destination;
}
}   // namespace f4m_142690830

// @f4 0x1426908a0
// ??4Info@Currency@VCCS@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_1426908b0 {
// src: shared symbol map (DynFixedString_1426123e0: a fixed 16-byte buffer that moves to a heap vector when it
// grows past it)
class DynFixedString_1426123e0
{
public:
    DynFixedString_1426123e0& operator=(const DynFixedString_1426123e0& rhs)
    {
        uiLength = 0;
        cBuffer[0] = 0;
        kHeap.clear();
        Append(rhs.GetString(), rhs.uiLength);
        return *this;
    }

    void Append(const char* str, size_t len);
    const char* GetString() const { return kHeap.capacity() != 0 ? &kHeap[0] : cBuffer; }

    std::vector<char> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;          // +18
    char cBuffer[16];         // +20
};

class DynFixedString_142612520;
void detail_FixedString_Append_5(DynFixedString_142612520* str, const char* text, size_t len);   // Append

// src: reasoned name, after its Append (detail_FixedString_Append_5): the same string with an 80-byte buffer
class DynFixedString_142612520
{
public:
    DynFixedString_142612520& operator=(const DynFixedString_142612520& rhs)
    {
        uiLength = 0;
        cBuffer[0] = 0;
        kHeap.clear();
        size_t len = rhs.uiLength;
        detail_FixedString_Append_5(this, rhs.GetString(), len);
        return *this;
    }

    const char* GetString() const { return kHeap.capacity() != 0 ? &kHeap[0] : cBuffer; }

    std::vector<char> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;          // +18
    char cBuffer[80];         // +20
};

// src: reasoned name: a record of two short strings, a number and a longer string (its copy constructor is
// 0x142611f30)
struct StringRecord_142611f30
{
    StringRecord_142611f30& operator=(const StringRecord_142611f30& rhs);

    DynFixedString_1426123e0 kFirst;    // +00
    DynFixedString_1426123e0 kSecond;   // +30
    int iValue;                         // +60
    DynFixedString_142612520 kThird;    // +68
};

// src: reasoned (member-wise copy assignment)
StringRecord_142611f30& StringRecord_142611f30::operator=(const StringRecord_142611f30& rhs)
{
    kFirst = rhs.kFirst;
    kSecond = rhs.kSecond;
    iValue = rhs.iValue;
    kThird = rhs.kThird;
    return *this;
}
}   // namespace f4m_1426908b0

// @f4 0x142690950
// ??4Item@Fulfillment@VCCS@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_142690960 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned char m28; // +0x28
    uint8_t pad29[0xf];
    unsigned char m38; // +0x38
    uint8_t pad39[0x23f];
    void* m278; // +0x278
    unsigned char m280; // +0x280
    uint8_t pad281[0x7];
    void* m288; // +0x288
    unsigned char m290; // +0x290
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x2f];
    unsigned char m38; // +0x38
    uint8_t pad39[0x23f];
    void* m278; // +0x278
    unsigned char m280; // +0x280
    uint8_t pad281[0x7];
    void* m288; // +0x288
    unsigned char m290; // +0x290
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

void Fulfillment_Details_op_assign(void*, void*);
void detail_FixedString_Append_7(Object3*, void*, void*);

void* Fulfillment_Item_op_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    Object3* sub = (Object3*)&apArg1->m8;
    sub->m18 = 0;
    (&sub->m20)[0] = 0;
    sub->m8 = sub->m0;
    void* value3 = apArg2->m8;
    if ((void*)apArg2->m18 == (void*)apArg2->m8)
    {
        value3 = &apArg2->m28;
    }
    detail_FixedString_Append_7(sub, value3, apArg2->m20);
    Fulfillment_Details_op_assign(&apArg1->m38, &apArg2->m38);
    apArg1->m278 = apArg2->m278;
    (&apArg1->m280)[0] = apArg2->m280;
    if (apArg1->m290 != 0)
    {
        if (apArg2->m290 != 0)
        {
            apArg1->m288 = apArg2->m288;
            return apArg1;
        }
        apArg1->m290 = 0;
        return apArg1;
    }
    if (apArg2->m290 != 0)
    {
        (&apArg1->m288)[0] = apArg2->m288;
        apArg1->m290 = 1;
    }
    return apArg1;
}
}   // namespace f4m_142690960

// @f4 0x142690a30
// ??4ListItemsResult@Catalog@VCCS@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_142690a40 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};

struct Object2
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};

Object2* Catalog_ListItemsResult_op_assign(Object2* apArg1, Object* apArg2)
{
    void* value = apArg1->m8;
    apArg1->m8 = apArg2->m8;
    void* value2 = apArg2->m0;
    apArg2->m8 = value;
    void* value3 = apArg1->m0;
    apArg1->m0 = value2;
    void* value4 = apArg2->m8;
    apArg2->m0 = value3;
    if (value4 != 0)
    {
        ((void (*)(void*, Object*, void*))value4)(value3, apArg2, value);
    }
    (&apArg2->m0)[0] = 0;
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
}   // namespace f4m_142690a40

// @f4 0x142690a90
// ??4Price@VCCS@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_142690aa0 {
struct BNetString;
struct SubPayload;
struct StringRecord_142611f30;

void detail_FixedString_Append(BNetString* self, const char* str, size_t len);
void impl_FixedVector_op_assign(SubPayload* self, const SubPayload* rhs);
void Currency_Info_op_assign(StringRecord_142611f30* self, const StringRecord_142611f30* rhs);
void Currency_Info_dtor(StringRecord_142611f30* self);

struct BNetString {
    char* pHeapBegin;
    char* pHeapEnd;
    char* pHeapCap;
    size_t uiLength;
    char szInline[0xc8];

    const char* Data() const {
        return (pHeapCap == pHeapBegin) ? szInline : pHeapBegin;
    }

    void Assign(const BNetString& rhs) {
        uiLength = 0;
        szInline[0] = '\0';
        pHeapEnd = pHeapBegin;
        detail_FixedString_Append(this, rhs.Data(), rhs.uiLength);
    }
};

struct SubPayload {
    uint8_t storage[0x518];

    void Assign(const SubPayload& rhs) {
        impl_FixedVector_op_assign(this, &rhs);
    }
};

struct StringRecord_142611f30 {
    uint8_t storage[0xd8];

    StringRecord_142611f30(const StringRecord_142611f30& rhs);
};

struct OptionalRecord {
    uint8_t storage[0xd8];
    bool hasValue;

    void* GetStorage() { return storage; }
    OptionalRecord& operator=(const OptionalRecord& rhs) {
        if (hasValue) {
            if (rhs.hasValue) {
                Currency_Info_op_assign(
                    reinterpret_cast<StringRecord_142611f30*>(storage),
                    reinterpret_cast<const StringRecord_142611f30*>(rhs.storage));
            } else {
                Currency_Info_dtor(reinterpret_cast<StringRecord_142611f30*>(storage));
                hasValue = false;
            }
        } else if (rhs.hasValue) {
            new (GetStorage()) StringRecord_142611f30(*reinterpret_cast<const StringRecord_142611f30*>(rhs.storage));
            hasValue = true;
        }
        return *this;
    }
};

struct UgcRecord {
    uint32_t field00;
    uint32_t pad04;
    uint64_t field08;
    uint64_t field10;
    uint8_t field18;
    uint8_t pad19[7];
    BNetString name;
    uint64_t field108;
    uint64_t field110;
    SubPayload payload;
    OptionalRecord optionalRecord;

    UgcRecord& VCCS_Price_op_assign(const UgcRecord& rhs);
};

UgcRecord& UgcRecord::VCCS_Price_op_assign(const UgcRecord& rhs) {
    field00 = rhs.field00;
    field08 = rhs.field08;
    field10 = rhs.field10;
    field18 = rhs.field18;
    name.Assign(rhs.name);
    field108 = rhs.field108;
    field110 = rhs.field110;
    payload.Assign(rhs.payload);
    optionalRecord = rhs.optionalRecord;
    return *this;
}
}   // namespace f4m_142690aa0

// @f4 0x142690cd0
// ??_G?$HttpRequest@V?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_142690ce0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142690ce0 {
    ~Member_142690ce0();   // 0x14260c2a0
};

struct Base_142690ce0 {
    virtual ~Base_142690ce0();   // 0x14260c030
};

struct HttpRequest_142690ce0 : public Base_142690ce0 {
    char unk08[0x215d0];
    Member_142690ce0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142690ce0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142690ce0(HttpRequest_142690ce0* p, unsigned int flags) {
    p->HttpRequest_142690ce0::~HttpRequest_142690ce0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142690ce0

// @f4 0x142690d50
// ??_G?$Vector@VItem@Catalog@VCCS@bnet@@@_impl@bnet@@QEAAPEAXI@Z
namespace f4m_142690d60 {
extern void (*DAT_1465a34c0)(void* memory);   // free routine
void FreeDefaultAlignedAllocation(void* p);

struct Elem_142690d60 { char data[0x4bd8]; };

void Catalog_Item_dtor(Elem_142690d60* e) throw();

struct Vec_142690d60
{
    ~Vec_142690d60() throw()
    {
        if (first)
        {
            Elem_142690d60* last = this->last;
            for (Elem_142690d60* p = first; p != last; ++p)
            {
                if (p)
                    Catalog_Item_dtor(p);
            }
            DAT_1465a34c0(first);
            first = 0;
            this->last = 0;
            end = 0;
        }
    }
    static void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }

    void* FUN_142690d50(uint32_t flags);

    Elem_142690d60* first;
    Elem_142690d60* last;
    Elem_142690d60* end;
};

void* Vec_142690d60::FUN_142690d50(uint32_t flags)
{
    this->~Vec_142690d60();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142690d60

// @f4 0x142690de0
// ??_GListItemsRequest@Catalog@VCCS@bnet@@UEAAPEAXI@Z
namespace f4m_142690df0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142690df0 {
    ~Member_142690df0();   // 0x14260c2a0
};

struct Base_142690df0 {
    virtual ~Base_142690df0();   // 0x14260c030
};

struct HttpRequest_142690df0 : public Base_142690df0 {
    char unk08[0x215d0];
    Member_142690df0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142690df0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142690df0(HttpRequest_142690df0* p, unsigned int flags) {
    p->HttpRequest_142690df0::~HttpRequest_142690df0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142690df0

// @f4 0x142691a00
// ?_Buy@?$vector@VAssociatedMedia@VCCS@bnet@@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@std@@IEAA_N_K@Z
namespace f4m_142691a10 {
// Reports a vector length over the allocator's maximum; lives in msvcp110.dll.
namespace std {
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(char const *);
}

// bnet::VCCS::AssociatedMedia  // src: PDB 1.10.155
struct AssociatedMedia {
	char pad[1272];
};

// Storage of std::vector<bnet::VCCS::AssociatedMedia, bnet::_impl::StdAllocator<bnet::VCCS::AssociatedMedia> >.
struct AssociatedMediaVector {
	typedef AssociatedMedia* pointer;

	pointer _Myfirst;	// beginning of used elements
	pointer _Mylast;	// end of used elements
	pointer _Myend;		// end of allocated storage

	// std::vector<bnet::VCCS::AssociatedMedia, bnet::_impl::StdAllocator<bnet::VCCS::AssociatedMedia> >::_Buy  // src: PDB 1.10.155
	bool std_vector_Buy(unsigned __int64 _Capacity);
};

extern const char DAT_142c67f50[];	// "vector<T> too long"
extern unsigned __int64 impl_Memory_s_allocator;	// bnet allocator hook, called with the byte count

typedef void* (*AllocateFn)(unsigned __int64);

bool AssociatedMediaVector::std_vector_Buy(unsigned __int64 _Capacity)
{	// allocate array with _Capacity elements
	this->_Myfirst = pointer();
	this->_Mylast = pointer();
	this->_Myend = pointer();

	if (_Capacity == 0)
		return (false);
	else if (((unsigned __int64)-1) / sizeof(AssociatedMedia) < _Capacity)
		std::_Xlength_error(DAT_142c67f50);
	else
	{	// nonempty array, allocate storage
		this->_Myfirst = (pointer)((AllocateFn)impl_Memory_s_allocator)(_Capacity * sizeof(AssociatedMedia));
		this->_Mylast = this->_Myfirst;
		this->_Myend = this->_Myfirst + _Capacity;
	}
	return (true);
}
}   // namespace f4m_142691a10

// @f4 0x142691a70
// ?_Buy@?$vector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@std@@IEAA_N_K@Z
namespace f4m_142691a80 {
extern uint64_t (*impl_Memory_s_allocator)(uint64_t);

extern unsigned char DAT_142c67f50[];

bool std_vector_Buy_2(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    if (!(arg2 == 0)) {
        if (!(arg2 <= 0xa0a0a0a0a0a0a0ULL)) {
            std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(DAT_142c67f50)));
        }
        const uint64_t callResult1 = impl_Memory_s_allocator((arg2 * 0x198));
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = (callResult1 + (arg2 * 0x198));
        return static_cast<bool>(1);
    }
    return static_cast<bool>(0);
}
}   // namespace f4m_142691a80

// @f4 0x142691ae0
// ?_Buy@?$vector@VItem@Fulfillment@VCCS@bnet@@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@std@@IEAA_N_K@Z
namespace f4m_142691af0 {
struct VectorElement
{
    unsigned char storage[0x298];
};

extern void* (*impl_Memory_s_allocator)(size_t bytes);

struct ElementVector
{
    VectorElement* first;
    VectorElement* last;
    VectorElement* limit;

    bool std_vector_Buy_3(size_t count);
};

bool ElementVector::std_vector_Buy_3(size_t count)
{
    first = 0;
    last = 0;
    limit = 0;

    if (count == 0)
        return false;

    if (count > SIZE_MAX / sizeof(VectorElement))
        std::_Xlength_error("vector<T> too long");

    const size_t bytes = count * sizeof(VectorElement);
    unsigned char* storage = static_cast<unsigned char*>(impl_Memory_s_allocator(bytes));
    first = reinterpret_cast<VectorElement*>(storage);
    last = first;
    limit = reinterpret_cast<VectorElement*>(storage + bytes);
    return true;
}
}   // namespace f4m_142691af0

// @f4 0x142691b50
// ?_Buy@?$vector@VPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@IEAA_N_K@Z
namespace f4m_142691b60 {
extern "C" void* DAT_142c17850;
extern "C" void* impl_Memory_s_allocator;
extern "C" char DAT_142c67f50[];

struct Vec_142691b60 {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" bool std_vector_Buy_4(Vec_142691b60* self, uint64_t count)
{
    self->begin = nullptr;
    self->end = nullptr;
    self->capacity = nullptr;
    if (count == 0) {
        return false;
    }
    if (count > 0x243f6f0243f6f0ULL) {
        reinterpret_cast<void(*)(const char*)>(DAT_142c17850)(DAT_142c67f50);
        __debugbreak();
    }
    uint64_t bytes = count * 0x710;
    void* mem = reinterpret_cast<void*(*)(uint64_t)>(impl_Memory_s_allocator)(bytes);
    self->begin = mem;
    self->end = mem;
    self->capacity = reinterpret_cast<uint8_t*>(mem) + bytes;
    return true;
}
}   // namespace f4m_142691b60

// @f4 0x142691c10
// ?_Destroy@?$vector@VItem@Catalog@VCCS@bnet@@V?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@4@@std@@IEAAXPEAVItem@Catalog@VCCS@bnet@@0@Z
namespace f4m_142691c20 {
struct Element_142691c20 {
    char data[0x4bd8];
};
void Catalog_Item_dtor(Element_142691c20* element);

// Destroys the element (when there is one).
inline void Destroy_142691c20(Element_142691c20* element)
{
    if (element) {
        Catalog_Item_dtor(element);
    }
}

// Destroys the elements of [first, last).
void std_vector_Destroy_4(void* allocator, Element_142691c20* first, Element_142691c20* last)
{
    for (; first != last; ++first) {
        Destroy_142691c20(first);
    }
}
}   // namespace f4m_142691c20

// @f4 0x142691cf0
// ?_Reallocate@?$vector@VItem@Catalog@VCCS@bnet@@V?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@4@@std@@IEAAX_K@Z
namespace f4m_142691d00 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);


struct Elem_14268e2a0 {
    unsigned long long storage[2427];
    void Catalog_Item_dtor();
    ~Elem_14268e2a0() { Catalog_Item_dtor(); }
};
typedef Elem_14268e2a0 Element;
static_assert(sizeof(Element) == 0x4bd8, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* std_Uninit_move(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return std_Uninit_move(begin, end, out, alloc, nullptr, tag);
}
struct Vector_142691d00 {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_142691d00::std_vector_Reallocate(size_t count) {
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
}   // namespace f4m_142691d00

// @f4 0x142691de0
// ?_Reserve@?$vector@VItem@Catalog@VCCS@bnet@@V?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@4@@std@@IEAAX_K@Z
namespace f4m_142691df0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_142692600 {
    char data[0x4bd8];
};
struct Vector_142692600 {
    Element_142692600* first;
    Element_142692600* last;
    Element_142692600* end;
};
size_t std_vector_Grow_to(Vector_142692600* vector, size_t count);
void std_vector_Reallocate(Vector_142692600* vector, size_t capacity);

// Makes room for count more 0x4bd8-byte elements (growth from std_vector_Grow_to, reallocation by std_vector_Reallocate).
void std_vector_Reserve(Vector_142692600* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x36017A0A56485 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, std_vector_Grow_to(vector, size + count));
    }
}
}   // namespace f4m_142691df0

// @f4 0x142691f20
// ?_Xlen@?$vector@VAssociatedMedia@VCCS@bnet@@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@std@@IEBAXXZ
namespace f4m_142691f30 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142691f30

// @f4 0x142691f40
// ?_Xlen@?$vector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@std@@IEBAXXZ
namespace f4m_142691f50 {
// std_vector_Xlen_2: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_2()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142691f50

// @f4 0x142691f60
// ?_Xlen@?$vector@VItem@Catalog@VCCS@bnet@@V?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@4@@std@@IEBAXXZ
namespace f4m_142691f70 {
// std_vector_Xlen_3: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_3()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142691f70

// @f4 0x142691f80
// ?_Xlen@?$vector@VItem@Fulfillment@VCCS@bnet@@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@std@@IEBAXXZ
namespace f4m_142691f90 {
// std_vector_Xlen_4: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_4()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142691f90

// @f4 0x142691fa0
// ?_Xlen@?$vector@VPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@IEBAXXZ
namespace f4m_142691fb0 {
// std_vector_Xlen_5: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_5()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142691fb0

// @f4 0x142692260
// ?construct@?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@bnet@@QEAAXPEAVAssociatedMedia@VCCS@3@AEBV453@@Z
namespace f4m_142692270 {
// addr: 0x1426d1710
// src: reasoned

struct S_FUN_14268ec60_1426d1710
{
    S_FUN_14268ec60_1426d1710(const S_FUN_14268ec60_1426d1710& other);
};

void impl_StdAllocator_construct(void* unused, S_FUN_14268ec60_1426d1710* ptr, const S_FUN_14268ec60_1426d1710& val)
{
    ::new (ptr) S_FUN_14268ec60_1426d1710(val);
}
}   // namespace f4m_142692270

// @f4 0x142692290
// ?construct@?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@bnet@@QEAAXPEAVFieldData@LocalizationData@Catalog@VCCS@3@AEBV45673@@Z
namespace f4m_1426922a0 {
// src: PC_PDB_2019 0x1426922a0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void LocalizationData_FieldData_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { LocalizationData_FieldData_ctor(this, &other); }
};

void impl_StdAllocator_construct_2(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_1426922a0

// @f4 0x1426922c0
// ?construct@?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@bnet@@QEAAXPEAVItem@Catalog@VCCS@3@$$QEAV4563@@Z
namespace f4m_1426922d0 {
// src: PC_PDB_2019 0x1426922d0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void Catalog_Item_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { Catalog_Item_ctor(this, &other); }
};

void impl_StdAllocator_construct_3(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_1426922d0

// @f4 0x1426922f0
// ?construct@?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@QEAAXPEAVItem@Fulfillment@VCCS@3@AEBV4563@@Z
namespace f4m_142692300 {
// src: placeholder name impl_StdAllocator_construct_4 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void Fulfillment_Item_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { Fulfillment_Item_ctor(this, &other); }
};

void impl_StdAllocator_construct_4(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_142692300

// @f4 0x142692320
// ?construct@?$StdAllocator@VPrice@VCCS@bnet@@@_impl@bnet@@QEAAXPEAVPrice@VCCS@3@AEBV453@@Z
namespace f4m_142692330 {
// src: placeholder name impl_StdAllocator_construct_5 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void VCCS_Price_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { VCCS_Price_ctor(this, &other); }
};

void impl_StdAllocator_construct_5(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_142692330

// @f4 0x142692510
// ?push_back@?$vector@VItem@Catalog@VCCS@bnet@@V?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@4@@std@@QEAAX$$QEAVItem@Catalog@VCCS@bnet@@@Z
namespace f4m_142692520 {
// src: PDB 1.10.155

struct Item_142692520;
void Catalog_Item_ctor(Item_142692520* dst, const Item_142692520* src);
void std_vector_Reserve(void* self, size_t count);

struct Item_142692520 {
    uint8_t unk00[0x4bd8];
    Item_142692520(const Item_142692520& o) { Catalog_Item_ctor(this, &o); }
};

struct Vec_142692520 {
    Item_142692520* _Myfirst;
    Item_142692520* _Mylast;
    Item_142692520* _Myend;

    void construct(Item_142692520* _Ptr, const Item_142692520& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_142692520(_Val);
    }
    void push_back(const Item_142692520& _Val);
};

void Vec_142692520::push_back(const Item_142692520& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            std_vector_Reserve(this, 1);
        }
        const Item_142692520& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            std_vector_Reserve(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_142692520

// @f4 0x1426925f0
// ?reserve@?$vector@VItem@Catalog@VCCS@bnet@@V?$StdAllocator@VItem@Catalog@VCCS@bnet@@@_impl@4@@std@@QEAAX_K@Z
namespace f4m_142692600 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_142692600 {
    char data[0x4bd8];
};
struct Vector_142692600 {
    Element_142692600* first;
    Element_142692600* last;
    Element_142692600* end;
};
void std_vector_Reallocate(Vector_142692600* vector, size_t count);

// Reserves room for count 0x4bd8-byte elements.
void std_vector_reserve(Vector_142692600* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x36017A0A56485) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, count);
    }
}
}   // namespace f4m_142692600

// @f4 0x142692650
// ?reset@?$UniquePtr@V?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142692660 {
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
}   // namespace f4m_142692660

// @f4 0x142692690
// ?reset@?$UniquePtr@V?$Vector@VItem@Catalog@VCCS@bnet@@@_impl@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426926a0 {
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
}   // namespace f4m_1426926a0
