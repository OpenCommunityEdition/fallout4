#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <new>
#include "NiRefObject.h"
#include <algorithm>
#include <type_traits>
#include "NiPoint3A.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <float.h>
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include "Setting.h"
#include <math.h>
#include <emmintrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include <cstdint>
#include <string.h>
#include <atomic>
#include <stddef.h>
#include "BSFixedString.h"
#include <stdlib.h>
#include <cstring>

// @f4 0x140856040
// CombatUtilities::CheckDistance<Actor *,NiPoint3>   combatutilities.h:209
namespace f4m_140856050 {
extern "C" {
    float CombatUtilities_CalculateDistanceSquared(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_4;
};

void* CombatUtilities_CheckDistance(TargetObject* self, void* param_rdx, void* param_r8) {
    void* param_rax = *(void**)param_rdx;
    float result_xmm0 = CombatUtilities_CalculateDistanceSquared(param_rax, param_r8);
    self->unk_field_4 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}
}   // namespace f4m_140856050

// @f4 0x140856070
// CombatUtilities::CheckDistance<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >,CombatHandlePtr<Actor> >   combatutilities.h:209
namespace f4m_140856080 {
// src: reasoned name. An object whose pointer at +8 is passed on.
struct DataHolder_140856080 {
    void* unk00;  // 00
    void* data;   // 08
};

// src: reasoned name. A float result with a cleared word after it.
struct FloatResult_140856080 {
    float value;     // 00
    uint32_t extra;  // 04
};

float CombatUtilities_CalculateDistanceSquared_2(void* first, void* second);  // computes the value

// src: reasoned name (one instance of a template). Stores the computed float and clears the extra word; returns
// the result.
FloatResult_140856080* CombatUtilities_CheckDistance_2(FloatResult_140856080* result, void* const* first, const DataHolder_140856080* second)
{
    float value = CombatUtilities_CalculateDistanceSquared_2(*first, second->data);
    result->extra = 0;
    result->value = value;
    return result;
}
}   // namespace f4m_140856080

// @f4 0x1408560a0
// CombatUtilities::CheckDistance<CombatHandlePtr<Actor>,CombatHandlePtr<Actor> >   combatutilities.h:209
namespace f4m_1408560b0 {
// src: reasoned name. An object whose pointer at +8 is passed on.
struct DataHolder_1408560b0 {
    void* unk00;  // 00
    void* data;   // 08
};

// src: reasoned name. A float result with a cleared word after it.
struct FloatResult_1408560b0 {
    float value;     // 00
    uint32_t extra;  // 04
};

float CombatUtilities_CalculateDistanceSquared_2(void* first, void* second);  // computes the value

// src: reasoned name (one instance of a template). Stores the computed float and clears the extra word; returns
// the result.
FloatResult_1408560b0* CombatUtilities_CheckDistance_3(FloatResult_1408560b0* result, const DataHolder_1408560b0* first, const DataHolder_1408560b0* second)
{
    float value = CombatUtilities_CalculateDistanceSquared_2(first->data, second->data);
    result->extra = 0;
    result->value = value;
    return result;
}
}   // namespace f4m_1408560b0

// @f4 0x1408560d0
// CombatUtilities::CheckDistance<CombatHandlePtr<Actor>,NiPoint3>   combatutilities.h:209
namespace f4m_1408560e0 {
// src: reasoned name. An object whose pointer at +8 is passed on.
struct DataHolder_1408560e0 {
    void* unk00;  // 00
    void* data;   // 08
};

// src: reasoned name. A float result with a cleared word after it.
struct FloatResult_1408560e0 {
    float value;     // 00
    uint32_t extra;  // 04
};

float CombatUtilities_CalculateDistanceSquared(void* first, void* second);  // computes the value

// src: reasoned name (one instance of a template). Stores the computed float and clears the extra word; returns
// the result.
FloatResult_1408560e0* CombatUtilities_CheckDistance_4(FloatResult_1408560e0* result, const DataHolder_1408560e0* first, void* second)
{
    float value = CombatUtilities_CalculateDistanceSquared(first->data, second);
    result->extra = 0;
    result->value = value;
    return result;
}
}   // namespace f4m_1408560e0

// @f4 0x140856980
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::ConstructItems<BSTTuple<float,BSTTuple<unsigned int,bool> > const &>   bstarray.inl:1352
namespace f4m_140856990 {
template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;

    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
};

typedef BSTTuple<float, BSTTuple<unsigned, bool>> MovementEntry;

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    unsigned capacity;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x140856990
void BSTArray<MovementEntry, BSScrapArrayAllocator>::ConstructItems<const MovementEntry&>(unsigned aiStartIndex, unsigned aiCount, const MovementEntry& aP0)
{
    MovementEntry* next = static_cast<MovementEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) MovementEntry(aP0);
}
}   // namespace f4m_140856990

// @f4 0x140858f80
// FindFirstGreaterEqualSorted<BSTTuple<float,BSTTuple<unsigned int,bool> >,TupleUtils::FirstObjectSortingFunctor<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator,BSTTuple<float,BSTTuple<unsigne   bstarrayalg.inl:262
namespace f4m_140858f90 {
// A pair of values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class ScrapHeap;

template <class T, class Allocator>
class BSTArray;

// BSTArray<BSTTuple<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator>
template <>
class BSTArray<BSTTuple<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
};

namespace TupleUtils {
// Orders two pairs by their first values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct FirstObjectSortingFunctor {
    int32_t operator()(const BSTTuple<T1, T2>& a, const BSTTuple<T1, T2>& b) const
    {
        if (a.first > b.first) {
            return 1;
        }
        if (b.first > a.first) {
            return -1;
        }
        return 0;
    }
};
}

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<BSTTuple<float, BSTTuple<uint32_t, bool>>, TupleUtils::FirstObjectSortingFunctor<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator, BSTTuple<float, BSTTuple<uint32_t, bool>>>(BSTArray<BSTTuple<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator>& array, BSTTuple<float, BSTTuple<uint32_t, bool>>& key, TupleUtils::FirstObjectSortingFunctor<float, BSTTuple<uint32_t, bool>>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            BSTTuple<float, BSTTuple<uint32_t, bool>>& item = static_cast<BSTTuple<float, BSTTuple<uint32_t, bool>>*>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace f4m_140858f90

// @f4 0x140859000
// FindFirstGreaterEqualSorted<BSTTuple<float,BSTTuple<unsigned int,bool> >,TupleUtils::FirstObjectSortingFunctor<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator,BSTTuple<float,BSTTuple<unsigne   bstarrayalg.inl:210
namespace f4m_140859010 {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;

// The block of a BSTArray that lives on a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->m_pData)[auiIndex]; }
};

namespace TupleUtils {
// Orders tuples by their first member.
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x140859010
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

typedef BSTTuple<unsigned int, bool> SearchValue;
typedef BSTTuple<float, SearchValue> FloatTuple;

template unsigned int FindFirstGreaterEqualSorted<FloatTuple, TupleUtils::FirstObjectSortingFunctor<float, SearchValue>, BSScrapArrayAllocator, FloatTuple>(
    const BSTArray<FloatTuple, BSScrapArrayAllocator>&, const FloatTuple&, const TupleUtils::FirstObjectSortingFunctor<float, SearchValue>&, bool&);


}   // namespace f4m_140859010

// @f4 0x14085ab50
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load<CombatTargetSelectorPreferred>   combatobject.h:47
namespace f4m_14085ab60 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* CombatObjectT_Load(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_10(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = CombatObjectT_Load(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_14085ab60

// @f4 0x14085ab90
// CombatObjectT<CombatSharedObject,CombatObjectSharedSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::LoadPointer<CombatMovementRequest>   combatobject.h:52
namespace f4m_14085aba0 {
// An intrusive reference-counted object whose disposal is chosen by the vtable.
struct RefCounted
{
    virtual void retain() = 0;
    virtual void dispose() = 0;

    volatile long refCount;
};

RefCounted* CombatObjectT_LoadPointer(void* arg, RefCounted** slot);

extern "C" long _InterlockedIncrement(volatile long* Addend);
extern "C" long _InterlockedDecrement(volatile long* Addend);

// Replaces the reference-counted pointer held in *slot, disposing the old value when its last reference goes away.
void CombatObjectT_LoadPointer_2(void* arg, RefCounted** slot)
{
    RefCounted* newPtr = CombatObjectT_LoadPointer(arg, slot);
    RefCounted* oldPtr = *slot;
    if (oldPtr != newPtr)
    {
        if (newPtr)
            _InterlockedIncrement(&newPtr->refCount);
        *slot = newPtr;
        if (oldPtr)
        {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0)
                oldPtr->dispose();
        }
    }
}
}   // namespace f4m_14085aba0

// @f4 0x14085b5e0
// SortedInsert<BSTTuple<float,BSTTuple<unsigned int,bool> >,TupleUtils::FirstObjectSortingFunctor<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>   bstarrayalg.inl:336
namespace f4m_14085b5f0 {
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_f(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_f(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_14085b5f0

// @f4 0x14085ca30
// BSScrapArray<BSTTuple<float,BSTTuple<unsigned int,bool> > >::BSScrapArray<BSTTuple<float,BSTTuple<unsigned int,bool> > >   bsscraparray.inl:35
namespace f4m_14085ca40 {
// A BSTArray of 0xc-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArrayC : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0xc-byte items.
ScrapArrayC* BSScrapArray_ctor(ScrapArrayC* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 0xc);
    return array;
}
}   // namespace f4m_14085ca40

// @f4 0x14085cb30
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_14085cb40 {
// A BSTArray of 0xc-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArrayC : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0xc-byte items.
ScrapArrayC* BSTArray_ctor_2(ScrapArrayC* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 0xc);
    return array;
}
}   // namespace f4m_14085cb40

// @f4 0x14085e8c0
// CombatDelegate<void __cdecl(CombatActorHitEvent const &)>::CombatDelegate<void __cdecl(CombatActorHitEvent const &)>   combatdelegate.h:87
namespace f4m_14085e8d0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void CombatPtr_ctor(Object* object, uint64_t context, uint64_t source);

Object* CombatDelegate_ctor(Object* object, uint64_t context, uint64_t source, uint64_t value)
{
    CombatPtr_ctor(object, context, source);
    object->unknown010 = value;
    return object;
}
}   // namespace f4m_14085e8d0

// @f4 0x14085e8f0
// CombatDelegate<void __cdecl(CombatMeleeAttackEvent const &)>::CombatDelegate<void __cdecl(CombatMeleeAttackEvent const &)>   combatdelegate.h:87
namespace f4m_14085e900 {
extern "C" {
    void CombatPtr_ctor(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
};

TargetObject* CombatDelegate_ctor_2(TargetObject* self, void* unk_arg1, void* unk_arg2, void* unk_arg3) {
    void* arg_r9 = unk_arg3;
    
    CombatPtr_ctor(self);
    
    self->unk_field_2 = arg_r9;
    
    return self;
}
}   // namespace f4m_14085e900

// @f4 0x14085e970
// CombatHandlePtr<Actor>::CombatHandlePtr<Actor>   combatdefs.h:162
namespace f4m_14085e980 {
struct Source_14085e980
{
    void* first;        // 0x00
    uint32_t count;     // 0x08
};

struct Result_14085e980
{
    void* a;            // 0x00
    void* b;            // 0x08
};

void BSPointerHandleManagerInterface_GetSmartPointer_2(uint32_t* count, Result_14085e980* result) throw();

Result_14085e980* CombatHandlePtr_ctor(Result_14085e980* result, Source_14085e980* source)
{
    result->a = 0;
    if (source->count != 0) {
        BSPointerHandleManagerInterface_GetSmartPointer_2(&source->count, result);
        result->b = result->a;
    } else {
        result->b = source->first;
    }
    return result;
}
}   // namespace f4m_14085e980

// @f4 0x140863d80
// CombatHandlePtr<Actor>::operator=   combatdefs.h:163
namespace f4m_140863d90 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class HandleRefObject {
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct HandleTargetReference {
    uint8_t unk00[0x20];
    HandleRefObject handleRef;  // 20
};

// src: reasoned name. A held reference: the counted pointer and the plain copy of it.
struct HeldReferencePair {
    HandleTargetReference* counted;  // 00
    HandleTargetReference* plain;    // 08
};

// src: reasoned name (one instance of a setter template). Stores the reference both plainly and as a counted pointer
// (taking a reference to the new one and dropping the old one's); returns it.
HandleTargetReference* CombatHandlePtr_op_assign(HeldReferencePair* pair, HandleTargetReference* object)
{
    pair->plain = object;
    HandleTargetReference* old = pair->counted;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->handleRef.handleRefCount);
        }
        pair->counted = object;
        if (old) {
            HandleRefObject* ref = &old->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
        return pair->plain;
    }
    return object;
}
}   // namespace f4m_140863d90

// @f4 0x1408640e0
// NiPointer<CombatTargetSelectorPreferred>::operator=   nismartpointer.h:155
namespace f4m_1408640f0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_op_assign_13(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_1408640f0

// @f4 0x140868c10
// NiPointer<CombatTargetSelectorPreferred>::Acquire   nismartpointer.h:72
namespace f4m_140868c20 {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* NiPointer_Acquire_10(void* unused, NiRefObject* object)
{
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    return object;
}
}   // namespace f4m_140868c20

// @f4 0x14086c4b0
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14086c4c0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14086c4c0

// @f4 0x14086eb80
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14086eb90 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_14086eb90

// @f4 0x1408706f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1133
namespace f4m_140870700 {
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct SmallHashEntry_140870700 {
    uint32_t key;       
    uint8_t flagA;      
    uint8_t flagB;      
    uint8_t pad06[2];   
    uint64_t unk08;     
};

struct SmallHashTable_140870700 {
    uint32_t unk00;     
    uint32_t mask;      
    uint64_t unk08;     
    SmallHashEntry_140870700* end;   
    uint64_t unk18;     
    SmallHashEntry_140870700* buckets; 
};

bool BSTScatterTableBase_GetAtImpl_2(SmallHashTable_140870700* table, const uint32_t* key, uint8_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    SmallHashEntry_140870700* found = 0;
    SmallHashEntry_140870700* buckets = table->buckets;
    if (buckets) {
        uint64_t index = (uint64_t)(table->mask - 1) & (uint64_t)hash;
        SmallHashEntry_140870700* entry = &buckets[index];
        if (entry && entry->unk08) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = (SmallHashEntry_140870700*)entry->unk08;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        uint8_t* src = (uint8_t*)found + 4;
        if (src != out) {
            out[0] = src[0];
            out[1] = src[1];
        }
    }

    return result;
}
}   // namespace f4m_140870700

// @f4 0x140872600
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::GetFirst   bstarray.inl:510
namespace f4m_140872610 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* BSTArray_GetFirst(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_140872610

// @f4 0x140872910
// CombatFlagsT<int>::GetMasked   combatdefs.h:41
namespace f4m_140872920 {
// Returns the bits of *value that are also set in mask.
unsigned int CombatFlagsT_GetMasked(const unsigned int* value, unsigned int mask)
{
    return *value & mask;
}
}   // namespace f4m_140872920

// @f4 0x140876790
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1408767a0 {
// A BSTArray on a scrap heap, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::reserve, one instance of the template). Makes room for count items of
// 0xc bytes through a temporary scrap-allocator functor.
void BSTArray_InitialReserve(ScrapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&array->allocator), count, 0xc);
}
}   // namespace f4m_1408767a0

// @f4 0x140876870
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_140876880 {
// addr: 0x140876880
// src: PC_PDB_2019 0x140876880
// src: reasoned layouts from the disassembly
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::Insert

extern unsigned char DAT_142c49db8[];

struct AllocatorFunctor_140876880 {
    void* vtbl;
    void* allocator;
};

bool BSTArrayBase_InsertUninitialized(void* base, AllocatorFunctor_140876880& allocator, void* items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

struct InnerTuple_140876880 {
    InnerTuple_140876880(const InnerTuple_140876880& rhs) : first(rhs.first), second(rhs.second)  // memberwise
    {
    }
    uint32_t first;
    bool second;
};

struct OuterTuple_140876880 {
    OuterTuple_140876880(const OuterTuple_140876880& rhs) : first(rhs.first), second(rhs.second)  // memberwise
    {
    }
    float first;
    InnerTuple_140876880 second;
};

struct ScrapTupleArray_140876880 {
    void* heap;
    OuterTuple_140876880* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

bool BSTArray_Insert(ScrapTupleArray_140876880* self, uint32_t aiIndex, const OuterTuple_140876880& aValue) {
    AllocatorFunctor_140876880 functor;
    functor.vtbl = DAT_142c49db8;
    functor.allocator = self;
    OuterTuple_140876880* p = self->data;
    bool result = BSTArrayBase_InsertUninitialized(&self->size, functor, p, self->capacity, aiIndex, sizeof(OuterTuple_140876880));
    if (result) {
        p = &self->data[aiIndex];
        new (p) OuterTuple_140876880(aValue);
    }
    return result;
}
}   // namespace f4m_140876880

// @f4 0x140876a50
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140876a60 {
// A BSTArray on the scrap heap (allocator first, then the count).
struct ScrapArrayForResize : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSScrapArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0xc-byte items, passing the current block and capacity with a scrap-allocator functor.
void BSTArray_InsertUninitialized(ScrapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0xc);
}
}   // namespace f4m_140876a60

// @f4 0x140876e60
// BSSpinLock::IsLockedByUs   bsspinlock.h:156
namespace f4m_140876e70 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: reasoned name. Whether the recorded thread id is the calling thread's.
bool BSSpinLock_IsLockedByUs(const uint32_t* threadId)
{
    return *threadId == GetCurrentThreadId();
}
}   // namespace f4m_140876e70

// @f4 0x140878c60
// CombatAutoSwapSpinlocks::Lock   combatevent.h:117
namespace f4m_140878c70 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void BSSpinLock_Lock(void* obj, int flag);

struct Holder140878c70 {
    BSSpinLock* lock;
    void* obj;

    void CombatAutoSwapSpinlocks_Lock(BSSpinLock* a_lock, void* a_obj);
};

// Records the lock and object, releases one level of the lock held by the current thread, then hands the object on.
// src: reasoned name unknown; kept as the placeholder.
void Holder140878c70::CombatAutoSwapSpinlocks_Lock(BSSpinLock* a_lock, void* a_obj)
{
    if (a_lock->owningThread == GetCurrentThreadId()) {
        lock = a_lock;
        obj = a_obj;
        uint32_t count = a_lock->lockCount;
        uint32_t newCount = count - 1;
        if (newCount == 0) {
            a_lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&a_lock->lockCount, newCount, count);
        } else {
            _InterlockedDecrement((long*)&a_lock->lockCount);
        }
        BSSpinLock_Lock(obj, 0);
    }
}
}   // namespace f4m_140878c70

// @f4 0x140878f40
// CombatActorHitEvent::QAttacker   combatevents.h:37
namespace f4m_140878f50 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatActorHitEvent_QAttacker(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_140878f50

// @f4 0x140878f50
// CombatMeleeAttackEvent::QAttacker   combatevents.h:61
namespace f4m_140878f60 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatMeleeAttackEvent_QAttacker(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_140878f60

// @f4 0x140879030
// IMovementQueryStaticAvoider::QClassType   imovementstaticavoider.h:74
namespace f4m_140879040 {
struct StaticObject;

extern StaticObject IMovementQueryStaticAvoider_TypeString;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* IMovementQueryStaticAvoider_QClassType()
{
    return &IMovementQueryStaticAvoider_TypeString;
}
}   // namespace f4m_140879040

// @f4 0x140879040
// CombatController::QCombatBlackboard   combatcontroller.h:121
namespace f4m_140879050 {
// src: reasoned name. An object with a void* field at +0x58.
struct FieldHolder_ptr_58 {
    char unk00[0x58];
    void* field;  // 58
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatController_QCombatBlackboard(const FieldHolder_ptr_58* holder)
{
    return holder->field;
}
}   // namespace f4m_140879050

// @f4 0x140879060
// CombatController::QCombatInventory   combatcontroller.h:120
namespace f4m_140879070 {
// src: reasoned name. An object with a void* field at +0x50.
struct FieldHolder_ptr_50 {
    char unk00[0x50];
    void* field;  // 50
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatController_QCombatInventory(const FieldHolder_ptr_50* holder)
{
    return holder->field;
}
}   // namespace f4m_140879070

// @f4 0x1408790a0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTDefaultScatterTable<unsigned int,BSTTuple<unsigned char,bool> > > >::QContainsKey   bsthashmap.h:216
namespace f4m_1408790b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl(void*);

void BSTHashMapBase_QContainsKey(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl(&apArg1->m8);
}
}   // namespace f4m_1408790b0

// @f4 0x1408790b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:360
namespace f4m_1408790c0 {
struct BSTTuple8790c0 {
    uint8_t first;
    bool second;
};

struct BSTScatterTableEntry8790c0 {
    uint32_t key;
    BSTTuple8790c0 value;
    BSTScatterTableEntry8790c0* next;
};

struct BSTScatterTableKernel8790c0 {
    int32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry8790c0* pTerminator;

    bool QContainsKey(BSTScatterTableEntry8790c0 const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const;
};

// src: PC_PDB_2019 0x1408790c0
bool BSTScatterTableKernel8790c0::QContainsKey(BSTScatterTableEntry8790c0 const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const
{
    BSTScatterTableEntry8790c0 const* result = 0;
    if (apTable) {
        BSTScatterTableEntry8790c0 const* entry = &apTable[(uiSize - 1) & auiHashValue];
        if (entry && entry->next) {
            unsigned int wanted;
            wanted = aKey;
            do {
                if (entry->key == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return result ? true : false;
}
}   // namespace f4m_1408790c0

// @f4 0x140879100
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1138
namespace f4m_140879110 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140879110 { uint32_t key; Entry_140879110* next; };

struct Table_140879110 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140879110* sentinel;
    uint8_t pad18[0x8];
    Entry_140879110* entries;

    __forceinline Entry_140879110* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_140879110* result = 0;
        if (entries) {
            Entry_140879110* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_140879110(Table_140879110* table, const uint32_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_140879110

// @f4 0x14087ad90
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::RemoveFirst   bstarray.h:588
namespace f4m_14087ada0 {
// Removes the first element of an array of 32-bit values (clearing it when that was the only one).

struct UInt32Array
{
	void BSTArray_RemoveFirst();

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

void UInt32Array::BSTArray_RemoveFirst()
{
	if (base.size == 1) {
		if (allocator.data)
			base.size = 0;
	} else {
		base.MoveItems(allocator.data, 0, 1, base.size - 1, sizeof(uint32_t));
		--base.size;
	}
}
}   // namespace f4m_14087ada0

// @f4 0x14087ec60
// CombatAutoSwapSpinlocks::Unlock   combatevent.h:118
namespace f4m_14087ec70 {
// A pair of spin locks to swap.  src: PC_PDB_2019
class CombatAutoSwapSpinlocks
{
public:
    BSSpinLock* pSpinLock1;   // 0x00
    BSSpinLock* pSpinLock2;   // 0x08

    void Unlock();
};

// src: PC_PDB_2019 0x14087ec70
void CombatAutoSwapSpinlocks::Unlock()
{
    if (pSpinLock1 != NULL && pSpinLock2 != NULL)
    {
        pSpinLock2->Unlock();
        pSpinLock1->Lock();
        pSpinLock1 = NULL;
        pSpinLock2 = NULL;
    }
}
}   // namespace f4m_14087ec70

// @f4 0x142a70f70
// `dynamic initializer for 'CombatEventT<CombatActorHitEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142a70f80 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern int DAT_145a594e0;
extern int CombatEventT_uiEventID_2;

void init_uiEventID()
{
    CombatEventT_uiEventID_2 = DAT_145a594e0++;
}
}   // namespace f4m_142a70f80

// @f4 0x142a70f90
// `dynamic initializer for 'CombatEventT<CombatMeleeAttackEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142a70fa0 {
extern uint32_t DAT_145a594e0;
extern uint32_t CombatEventT_uiEventID_3;

void init_uiEventID_2()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID_3 = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a70fa0
