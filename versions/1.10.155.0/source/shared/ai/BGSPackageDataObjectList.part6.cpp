#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <stddef.h>

// @f4 0x1406afbe0
// CompareArrays<ObjectListItem,ArrayEqualFunctor<ObjectListItem,ObjectListItem>,BSTArrayHeapAllocator,BSTArrayHeapAllocator>   bstarrayalg.inl:495
namespace f4m_1406afbf0 {
// ObjectListItem: 48 bytes // src: reasoned (from index calculation: ebx*48)
struct ObjectListItem {
    char _pad[0x30];
};

// BSTArray layout: pBuffer(0x00), capacity(0x08), pad(0x0C), iSize(0x10) // src: reasoned
struct BSTArray_ObjectListItem {
    ObjectListItem* pBuffer;
    uint32_t capacity;
    char _pad[4];
    uint32_t iSize;
};

// ObjectListItem::operator== // src: PDB 1.10.155
bool ObjectListItem_op_equals(const ObjectListItem* a, const ObjectListItem* b);

// CompareArrays<ObjectListItem,ArrayEqualFunctor<...>,BSTArrayHeapAllocator,BSTArrayHeapAllocator> // src: PDB 1.10.155
bool CompareArrays_f(const BSTArray_ObjectListItem* arArray, const BSTArray_ObjectListItem* arOtherArray) {
    uint32_t iSize = arArray->iSize;
    bool result = false;
    if (arOtherArray->iSize == iSize) {
        result = true;
        for (uint32_t i = 0; i < iSize; i++) {
            if (!result) break;
            result = ObjectListItem_op_equals(
                arArray->pBuffer + i,
                arOtherArray->pBuffer + i);
        }
    }
    return result;
}
}   // namespace f4m_1406afbf0

// @f4 0x1406afc60
// CompareArrays<ObjectListItem,BSTArrayHeapAllocator,BSTArrayHeapAllocator>   bstarrayalg.inl:511
namespace f4m_1406afc70 {
// Compares two arrays of package object-list items: equal when they have the same count and each pair of items at the
// same index compares equal (the comparison stops at the first difference).
// Names from the PDB (src: PDB 1.10.155): CompareArrays, ObjectListItem and its equality operator (in a comment),
// QBuffer. The array and the item are private stand-ins over include/ BSTArray.h until include/ has them.

// src: PDB 1.10.155 (size)
class ObjectListItem
{
public:
    bool ObjectListItem_op_equals(const ObjectListItem& other) const;   // operator== (src: PDB 1.10.155)

    uint8_t unknown000[0x30];
};

template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    const T* QBuffer() const { return static_cast<const T*>(this->data); }
    const T& operator[](uint32_t index) const { return QBuffer()[index]; }
    uint32_t QSize() const { return size; }
};

// src: PDB 1.10.155 (function template name)
template <class T, class Allocator, class OtherAllocator>
bool CompareArrays(const BSTArray<T, Allocator>& array, const BSTArray<T, OtherAllocator>& otherArray);

template <>
bool CompareArrays<ObjectListItem, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const BSTArray<ObjectListItem, BSTArrayHeapAllocator>& array,
    const BSTArray<ObjectListItem, BSTArrayHeapAllocator>& otherArray)
{
    uint32_t count = array.QSize();
    if (otherArray.QSize() == count)
    {
        bool same = true;
        for (uint32_t i = 0; i < count && same; ++i)
            same = array[i].ObjectListItem_op_equals(otherArray[i]);
        return same;
    }
    return false;
}
}   // namespace f4m_1406afc70

// @f4 0x1406afce0
// BSTArray<ObjectListItem,BSTArrayHeapAllocator>::ConstructItems<ObjectListItem const &>   bstarray.inl:1352
namespace f4m_1406afcf0 {
// src: PC_PDB_2019 0x1406afcf0
// BSTArray<ObjectListItem,BSTArrayHeapAllocator>::ConstructItems<ObjectListItem const&>
// (Shared/AI/BGSPackageDataObjectList.cpp)

class TESBoundObject;

struct RefHandle {
    unsigned int iBits;
};

class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};

class IPackageData {
public:
    virtual ~IPackageData();
};

class IAITarget : public IAIWorldLocationHandle, public IPackageData {
};

class ObjectListItem : public IAITarget {
public:
    RefHandle hRef;
    TESBoundObject* pObject;
    int iAmount;
    unsigned int uiAcquireType;
    float fSortDist;
    float fRadius;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<ObjectListItem, BSTArrayHeapAllocator>::ConstructItems<const ObjectListItem&>(unsigned int, unsigned int, const ObjectListItem&);
}   // namespace f4m_1406afcf0

// @f4 0x1406b0360
// AutoRegisterCreator<BGSPackageDataObjectList,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterCreator<BGSPackageDataObjectList,BSTCreateFactoryManager<BSFixedString,IPackageData,   bstcreatefactory.h:124
namespace f4m_1406b0370 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef188;
// vtable of AutoRegisterCreator<BGSPackageDataObjectList, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef1a8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataObjectList, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataObjectList(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cef188;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142cef1a8;
    return creator;
}
}   // namespace f4m_1406b0370

// @f4 0x1406b03b0
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataObjectList,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataObjectList,I   bstfactory.h:205
namespace f4m_1406b03c0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef188;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataObjectList(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cef188;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b03c0

// @f4 0x1406b0400
// BSTArray<ObjectListItem,BSTArrayHeapAllocator>::BSTArray<ObjectListItem,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1406b0410 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1406b0410

// @f4 0x1406b05a0
// BSTArray<ObjectListItem,BSTArrayHeapAllocator>::~BSTArray<ObjectListItem,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1406b05b0 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor(int64_t *argument1)

{
  uint64_t *value1;
  uint64_t value2;
  
  value1 = (uint64_t *)*argument1;
  if (value1 != (uint64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        (*reinterpret_cast<const StoredCallback1*>(*value1))((uint64_t)(value1), (uint64_t)(0));
        value1 = value1 + 6;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_1406b05b0

// @f4 0x1406b0620
// BGSPackageDataObjectList::~BGSPackageDataObjectList   bgspackagedataobjectlist.h:168
namespace f4m_1406b0630 {
uint64_t BSTArray_dtor(uint64_t);
uint64_t BSFixedString_dtor(uint64_t);

extern unsigned char DAT_142cef078[];
extern unsigned char DAT_142cef0e8[];
extern unsigned char DAT_142cee638[];
extern unsigned char DAT_142cee6a8[];
extern unsigned char DAT_142cee048[];
extern unsigned char DAT_142cee0b8[];

uint64_t BGSPackageDataObjectList_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x20) - 0x20) = reinterpret_cast<uintptr_t>(DAT_142cef078);
    *reinterpret_cast<uint64_t*>((arg1 + 0x20) - 0x18) = reinterpret_cast<uintptr_t>(DAT_142cef0e8);
    BSTArray_dtor((arg1 + 0x20));
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x10) & 0xfffffffffffffffcULL);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee638);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee6a8);
    BSFixedString_dtor(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee048);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee0b8);
    return reinterpret_cast<uintptr_t>(DAT_142cee0b8);
}
}   // namespace f4m_1406b0630

// @f4 0x1406b07b0
// AutoRegisterCreator<BGSPackageDataObjectList,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406b07c0 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataObjectList, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataObjectList_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b07c0

// @f4 0x1406b0800
// AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataObjectList,IPackageData>,BSTCreateFactoryManager<BSFixedString,IPackageData,256> >::`scalar deleting destructor'
namespace f4m_1406b0810 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataObjectList_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b0810

// @f4 0x1406b0850
// BSTDerivedCreator<BGSPackageDataObjectList,IPackageData>::`scalar deleting destructor'
namespace f4m_1406b0860 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSPackageDataObjectList, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataObjectList_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b0860

// @f4 0x1406b08a0
// BGSPackageDataObjectList::`scalar deleting destructor'
namespace f4m_1406b08b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSPackageDataObjectList_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSPackageDataObjectList_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSPackageDataObjectList_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406b08b0

// @f4 0x1406b09a0
// BSTArray<ObjectListItem,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1406b09b0 {
class TESObjectREFR;
class TESBoundObject;

// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (name)
template <class T, class Handle>
class BSPointerHandle {
public:
    Handle hHandle;
};

// The AI world-location interface.  src: RTTI (vtable ??_7IAIWorldLocationHandle@@6B@)
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};

// The package-data interface.  src: RTTI (vtable ??_7IAITarget@@6BIPackageData@@@)
class IPackageData {
public:
    virtual ~IPackageData();
};

// A package target: both interfaces.  src: RTTI (vtables ??_7IAITarget@@6BIAIWorldLocationHandle@@@ / 6BIPackageData@@@)
class IAITarget : public IAIWorldLocationHandle, public IPackageData {
};

// One entry of a package's object list, kept sorted by acquire type, then by distance.  src: PC_PDB_2019 (layout)
class ObjectListItem : public IAITarget {
public:
    // Orders by acquire type, then by sort distance.
    bool operator>(const ObjectListItem& arRHS) const {
        return uiAcquireType == arRHS.uiAcquireType ? fSortDist > arRHS.fSortDist : uiAcquireType > arRHS.uiAcquireType;
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 10
    TESBoundObject* pObject;                                                // 18
    int iAmount;                                                            // 20
    unsigned int uiAcquireType;                                             // 24
    float fSortDist;                                                        // 28
    float fRadius;                                                          // 2C
};

// The engine's dynamic array: the allocator holds the buffer, BSTArrayBase the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    unsigned int Add(const T& aValue);

private:
    // Copy-constructs uiCount items from aP0, starting at uiStart (the out-of-line ObjectListItem copy at 0x1406afcf0
    // compiles byte-exact from this loop).  src: PC_PDB_2019 (BSTArray::ConstructItems<P0>)
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

// Appends a copy of aValue, growing the buffer through the allocator functor; returns the new element's index, or -1
// when the buffer could not grow. The capacity is read before the functor is built (as an inline accessor evaluated
// first would); that read's temporary is what gives the game's register choice for the new element's address.
// src: PC_PDB_2019 0x1406b09b0
template <>
unsigned int BSTArray<ObjectListItem, BSTArrayHeapAllocator>::Add(const ObjectListItem& aValue)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(ObjectListItem));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<const ObjectListItem&>(uiIndex, 1, aValue);
    }
    return uiIndex;
}
}   // namespace f4m_1406b09b0

// @f4 0x1406b0a40
// BSTArray<ObjectListItem,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1406b0a50 {
struct ObjectListItem;  // ObjectListItem

// BSTArray<ObjectListItem, BSTArrayHeapAllocator>
struct ObjectListItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ObjectListItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(ObjectListItem) */);
}
}   // namespace f4m_1406b0a50

// @f4 0x1406b0a80
// BSTArray<ObjectListItem,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1406b0a90 {
extern "C" void BSTArrayHeapAllocator_Deallocate(void* self);

struct Element_1406b0a90 {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Array_1406b0a90 {
    Element_1406b0a90* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" void BSTArray_Clear(Array_1406b0a90* self, uint8_t deallocate)
{
    Element_1406b0a90* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element_1406b0a90* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                void** vtable = p->vtable;
                typedef void (*Dtor)(void*, void*);
                Dtor dtor = reinterpret_cast<Dtor>(vtable[0]);
                dtor(p, nullptr);
                p = reinterpret_cast<Element_1406b0a90*>(reinterpret_cast<uint8_t*>(p) + 0x30);
            }
        }
        if (deallocate != 0) {
            BSTArrayHeapAllocator_Deallocate(self);
        }
        self->size = 0;
    }
}
}   // namespace f4m_1406b0a90

// @f4 0x1406b0af0
// ObjectListItem::Compare   bgspackagedataobjectlist.h:83
namespace f4m_1406b0b00 {
// Always true (a trivial override).
bool ObjectListItem_Compare()
{
    return true;
}
}   // namespace f4m_1406b0b00

// @f4 0x1406b0b70
// ObjectListItem::Copy   bgspackagedataobjectlist.h:82
namespace f4m_1406b0b80 {
// Does nothing (an empty override or callback).
void ObjectListItem_Copy()
{
}
}   // namespace f4m_1406b0b80

// @f4 0x1406b0b80
// BSTDerivedCreator<BGSPackageDataObjectList,IPackageData>::Create   bstcreatefactory.h:110
namespace f4m_1406b0b90 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t type, uint32_t a, uint32_t b);
extern "C" void* BGSPackageDataObjectList_ctor(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void* BSTDerivedCreator_Create()
{
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* p = MemoryManager_Allocate(&DAT_1438cc980, 0x40, 0, 0);
    if (p != nullptr) {
        void* q = BGSPackageDataObjectList_ctor(p);
        if (q != nullptr) {
            return static_cast<uint8_t*>(q) + 8;
        }
    }
    return nullptr;
}
}   // namespace f4m_1406b0b90

// @f4 0x1406b0be0
// BSTDerivedCreator<BGSPackageDataObjectList,IPackageData>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406b0bf0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void BSTDerivedCreator_Destroy(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406b0bf0
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406b0c00
// BSTArray<ObjectListItem,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1406b0c10 {
struct Element48_1406b0c10
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct ElementOwner_1406b0c10
{
    Element48_1406b0c10* elements;
};

void BSTArray_DestructItems(ElementOwner_1406b0c10* owner, uint32_t index, uint32_t count)
{
    Element48_1406b0c10* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        element->unk00(0);
        ++element;
    }
}
}   // namespace f4m_1406b0c10

// @f4 0x1406b0c40
// ObjectListItem::GetDescription   bgspackagedataobjectlist.h:100
namespace f4m_1406b0c50 {
// Does nothing (an empty override or callback).
void ObjectListItem_GetDescription()
{
}
}   // namespace f4m_1406b0c50

// @f4 0x1406b0c50
// BSTArray<ObjectListItem,BSTArrayHeapAllocator>::GetFirst   bstarray.inl:510
namespace f4m_1406b0c60 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1406b0c60 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArray_GetFirst(Owner_1406b0c60* p) { return p->value; }
}   // namespace f4m_1406b0c60

// @f4 0x1406b0c60
// BGSPackageDataObjectList::GetIterInterface   bgspackagedataobjectlist.h:204
namespace f4m_1406b0c70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* BGSPackageDataObjectList_GetIterInterface(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1406b0c70

// @f4 0x1406b0c70
// ObjectListItem::InitItem   bgspackagedataobjectlist.h:78
namespace f4m_1406b0c80 {
// Does nothing (an empty override or callback).
void ObjectListItem_InitItem()
{
}
}   // namespace f4m_1406b0c80

// @f4 0x1406b0c80
// BSTArray<ObjectListItem,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_1406b0c90 {
struct IAIWorldLocationHandle
{
    virtual void v0();
};

struct IPackageData
{
    virtual void p0();
};

struct ObjectListItem : public IAIWorldLocationHandle, public IPackageData
{
    ObjectListItem(const ObjectListItem& other)
        : f10(other.f10), f18(other.f18), f20(other.f20), f24(other.f24), f28(other.f28), f2c(other.f2c) {}

    uint32_t f10;
    uint64_t f18;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
};

struct ObjectList_1406b0c90 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(ObjectList_1406b0c90* array, uint32_t index, const ObjectListItem* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    void* data = array->data;
    uint32_t cap = array->capacity;
    bool ok = BSTArrayBase_InsertUninitialized(&array->base, &functor, data, cap, index, sizeof(ObjectListItem));
    if (ok) {
        ObjectListItem* slot = (ObjectListItem*)array->data + index;
        if (slot)
            new (slot) ObjectListItem(*item);
    }
    return ok;
}
}   // namespace f4m_1406b0c90

// @f4 0x1406b0d30
// BSTArray<ObjectListItem,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1406b0d40 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 48);
}
}   // namespace f4m_1406b0d40

// @f4 0x1406b0d70
// ObjectListItem::Load   bgspackagedataobjectlist.h:80
namespace f4m_1406b0d80 {
// Does nothing (an empty override or callback).
void ObjectListItem_Load()
{
}
}   // namespace f4m_1406b0d80

// @f4 0x1406b0d80
// BSTArray<ObjectListItem,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1406b0d90 {
struct ObjectListItem;  // ObjectListItem

// BSTArray<ObjectListItem, BSTArrayHeapAllocator>
struct ObjectListItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ObjectListItemArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 48  /* sizeof(ObjectListItem) */);
}
}   // namespace f4m_1406b0d90

// @f4 0x1406b0dc0
// BGSPackageDataObjectList::QType   bgspackagedataobjectlist.h:178
namespace f4m_1406b0dd0 {
class BSFixedString;
extern const BSFixedString kPackageDataObjectListTypeName_f;

class BGSPackageDataObjectList {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the class. The static fixed string names the package data type.
const BSFixedString& BGSPackageDataObjectList::GetTypeName() const
{
    return kPackageDataObjectListTypeName_f;
}
}   // namespace f4m_1406b0dd0

// @f4 0x1406b0de0
// BSTArray<ObjectListItem,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1406b0df0 {
struct Item_1406b0df0 {
    virtual void Destroy(bool free);
    uint8_t unk08[0x28];
};

struct Arr_1406b0df0 {
    Item_1406b0df0* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

void BSTArray_Remove(Arr_1406b0df0* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        Item_1406b0df0* it = arr->data;
        if (it) {
            if (size) {
                size_t i = size;
                do {
                    it->Destroy(false);
                    ++it;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Item_1406b0df0* it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            it->Destroy(false);
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - index - count;
    arr->base.MoveItems(arr->data, index, index + count, moveCount, sizeof(Item_1406b0df0));
    arr->base.size -= count;
}
}   // namespace f4m_1406b0df0

// @f4 0x1406b0eb0
// ObjectListItem::Save   bgspackagedataobjectlist.h:79
namespace f4m_1406b0ec0 {
// Does nothing (an empty override or callback).
void ObjectListItem_Save()
{
}
}   // namespace f4m_1406b0ec0

// @f4 0x1406b0ec0
// BSTArray<ObjectListItem,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1406b0ed0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 48);
}
}   // namespace f4m_1406b0ed0

// @f4 0x1406b0f00
// BSTArray<ObjectListItem,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1406b0f10 {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_ConstructDefaultItems(void*, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems(void*, uint32_t, uint32_t);
}

typedef void (*ElemDtorFn)(void*, uint32_t);
struct ArrElem {
    void** vtbl;
    uint8_t rest[0x28];
    __forceinline ~ArrElem() {
        ((ElemDtorFn)vtbl[0])(this, 0);
    }
};

struct ArrAlloc {
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x1406b0f10
    bool BSTArray_SetSize(uint32_t newSize);
};

bool DynArray::BSTArray_SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(ArrElem));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems(this, size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems(this, newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_1406b0f10

// @f4 0x142a56a00
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a56a10 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a56a10

// @f4 0x142a56a20
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a56a30 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a56a30
