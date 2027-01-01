#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonImplicit.h"
#include "BSTSingletonSDM.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"
#include <float.h>
#include <stdint.h>
#include <atomic>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x141032e70
// BSTArray<NiPointer<CombatCluster>,BSTArrayHeapAllocator>::Add<CombatCluster *>   bstarray.inl:629
namespace f4m_141032e80 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_6(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_141032e80

// @f4 0x141033820
// BSTArray<CombatSearchLocation,BSTArrayHeapAllocator>::ConstructItems<CombatSearchLocation const &>   bstarray.inl:1352
namespace f4m_141033830 {
// src: PC_PDB_2019 0x141033830
// BSTArray<CombatSearchLocation,BSTArrayHeapAllocator>::ConstructItems<CombatSearchLocation const&>
// (Game/AI/Combat/CombatGroup.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class TESForm;

struct BGSWorldLocation {
    NiPoint3 Point;
    TESForm* pSpace;
};

struct AITimeStamp {
    float fTime;
};

template <class T>
struct CombatFlagsT {
    T value;
};

class CombatSearchLocation {
public:
    BGSWorldLocation WorldLoc;
    unsigned int hActor;
    int eType;
    AITimeStamp fTimeStamp;
    float fRadius;
    CombatFlagsT<int> Flags;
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

template void BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::ConstructItems<const CombatSearchLocation&>(unsigned int, unsigned int, const CombatSearchLocation&);
}   // namespace f4m_141033830

// @f4 0x1410339f0
// BSTArray<CombatTarget,BSTArrayHeapAllocator>::ConstructItems<CombatTarget const &>   bstarray.inl:1352
namespace f4m_141033a00 {
// src: PC_PDB_2019 0x141033a00
// BSTArray<CombatTarget,BSTArrayHeapAllocator>::ConstructItems<CombatTarget const&>
// (Game/AI/Combat/CombatGroup.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class TESForm;

struct BGSWorldLocation {
    NiPoint3 Point;
    TESForm* pSpace;
};

struct AITimeStamp {
    float fTime;
};

struct ActorHandle {
    unsigned int iBits;
    ActorHandle() {}
    ActorHandle(const ActorHandle& o) : iBits(o.iBits) {}
};

template <class T>
struct CombatFlagsT {
    T value;
};

class CombatActor {
public:
    ActorHandle hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlagsT<int> Flags;
};

class CombatTarget : public CombatActor {
public:
    int DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastDetectedEventTimeStamp;
    AITimeStamp fSuspectedTimeStamp;
    AITimeStamp fLostTimeStamp;
    ActorHandle hDetectingMember;
    unsigned short usAttackerCount;

    CombatTarget(const CombatTarget& o)
        : CombatActor(o), DetectionLevel(o.DetectionLevel), fStealthPoints(o.fStealthPoints),
          LastKnownLocation(o.LastKnownLocation), LastDetectedLocation(o.LastDetectedLocation),
          LastSeenLocation(o.LastSeenLocation), LastVisibleLocation(o.LastVisibleLocation),
          LastAttackLocation(o.LastAttackLocation), LastDetectedEventLocation(o.LastDetectedEventLocation),
          fLastSeenTimeStamp(o.fLastSeenTimeStamp), fLastDetectedTimeStamp(o.fLastDetectedTimeStamp),
          fLastKnownTimeStamp(o.fLastKnownTimeStamp), fLastAttackTimeStamp(o.fLastAttackTimeStamp),
          fLastDetectedEventTimeStamp(o.fLastDetectedEventTimeStamp), fSuspectedTimeStamp(o.fSuspectedTimeStamp),
          fLostTimeStamp(o.fLostTimeStamp), hDetectingMember(o.hDetectingMember),
          usAttackerCount(o.usAttackerCount)
    {
    }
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

template void BSTArray<CombatTarget, BSTArrayHeapAllocator>::ConstructItems<const CombatTarget&>(unsigned int, unsigned int, const CombatTarget&);
}   // namespace f4m_141033a00

// @f4 0x141033cc0
// BSTArray<NiPointer<CombatCluster>,BSTArrayHeapAllocator>::ConstructItems<CombatCluster *>   bstarray.inl:1352
namespace f4m_141033cd0 {
// src: reasoned name
struct RefObject
{
    uint8_t m_auGap00[8];
    long    m_nRefCount;  // 0x08
};

// src: reasoned name
struct Self
{
    RefObject** m_pArray;  // 0x00
};

// src: reasoned name — fills a range with a referenced value.
void BSTArray_ConstructItems(Self* self, uint32_t index, uint32_t count, RefObject* value)
{
    RefObject** p = self->m_pArray + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (p)
        {
            *p = value;
            if (value)
                _InterlockedIncrement(&value->m_nRefCount);
        }
        ++p;
    }
}
}   // namespace f4m_141033cd0

// @f4 0x141034500
// BSTArray<CombatSearchLocation,BSTArrayHeapAllocator>::CopyTo<CombatSearchLocation,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_141034510 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141034510Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown141034510Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A point.  src: PC_PDB_2019 (NiPoint3)
struct Unknown141034510Point {
    Unknown141034510Point& operator=(const Unknown141034510Point& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// A position in a worldspace or cell.  src: PC_PDB_2019 (BGSWorldLocation layout)
struct Unknown141034510WorldLocation {
    Unknown141034510Point Location;
    void* pSpace;
};

// A place a combat group searches.  src: PC_PDB_2019 (CombatSearchLocation layout)
struct CombatSearchLocation {
    Unknown141034510WorldLocation WorldLoc;
    uint32_t hActor;
    int32_t eType;
    float fTimeStamp;
    float fRadius;
    int32_t Flags;
};

// A position in the array.
class Unknown141034510Iterator {
public:
    explicit Unknown141034510Iterator(const CombatSearchLocation* item) : item(item) {}
    const CombatSearchLocation& operator*() const { return *item; }
    Unknown141034510Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown141034510Iterator& other) const { return item != other.item; }

    const CombatSearchLocation* item;
};

class Unknown141034510Array;

// CombatSearchLocationArray::SetSize and BSTArray<CombatSearchLocation>::ConstructItems.  src: f4decomp_symbols.json
bool BSTArray_SetSize_2(Unknown141034510Array* array, uint32_t size);
void BSTArray_ConstructItems_2(Unknown141034510Array* array, uint32_t index, uint32_t count, const CombatSearchLocation& item);

// A BSTArray<CombatSearchLocation> on the heap allocator.
class Unknown141034510Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown141034510Iterator begin() const
    {
        const CombatSearchLocation* first = nullptr;
        if (size) {
            first = static_cast<const CombatSearchLocation*>(data);
        }
        return Unknown141034510Iterator(first);
    }
    Unknown141034510Iterator end() const
    {
        const CombatSearchLocation* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const CombatSearchLocation*>(data) + size;
        }
        return Unknown141034510Iterator(last);
    }

    CombatSearchLocation& operator[](uint32_t index) { return static_cast<CombatSearchLocation*>(data)[index]; }

    // Copies every location of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo_3(Unknown141034510Array& arDestArray) const;
};

// src: PC_PDB_2019 0x141034510
bool Unknown141034510Array::BSTArray_CopyTo_3(Unknown141034510Array& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        BSTArray_SetSize_2(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown141034510Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(CombatSearchLocation))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown141034510Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(CombatSearchLocation));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    BSTArray_ConstructItems_2(&arDestArray, added, 1, item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_141034510

// @f4 0x1410370c0
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load<CombatCluster>   combatobject.h:47
namespace f4m_1410370d0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* CombatObjectT_Load(void* apThis);

void CombatObjectT_Load_2(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = CombatObjectT_Load(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace f4m_1410370d0

// @f4 0x141037c50
// AutoRegisterCombatObject<CombatCluster>::AutoRegisterCombatObject<CombatCluster>   combatobject.h:106
namespace f4m_141037c60 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d5bcd8;
extern char DAT_142d5bd18;
extern unsigned int DAT_145ad7720;
extern unsigned int DAT_145ad7724;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor(Registrant* object)
{
    if ((DAT_145ad7724 & 1) == 0) {
        DAT_145ad7724 |= 1;
        DAT_145ad7720 = CombatObjectBase_GenerateClassType("CombatCluster");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7720;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5bcd8;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_2(manager);
    }
    object->vtable = &DAT_142d5bd18;
    return object;
}
}   // namespace f4m_141037c60

// @f4 0x141037d40
// AutoRegisterCreator<CombatCluster,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatCluster,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >   bstcreatefactory.h:124
namespace f4m_141037d50 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCluster;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_3(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatCluster, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_3(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141037d50

// @f4 0x141037d90
// AutoRegisterFactory<BSTDerivedCreator<CombatCluster,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatCluster,CombatObjectBase   bstfactory.h:205
namespace f4m_141037da0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCluster;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_3(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_3(key, creator);
}
}   // namespace f4m_141037da0

// @f4 0x1410380d0
// BSTArray<CombatSearchDoor,BSTArrayHeapAllocator>::BSTArray<CombatSearchDoor,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1410380e0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_6(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_1410380e0

// @f4 0x141038160
// BSTArray<NiPointer<CombatCluster>,BSTArrayHeapAllocator>::BSTArray<NiPointer<CombatCluster>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141038170 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_7: construct the array allocator and base, then return it.
void* BSTArray_ctor_7(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141038170

// @f4 0x141038180
// BSTArray<CombatMember,BSTArrayHeapAllocator>::BSTArray<CombatMember,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141038190 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_8: construct the array allocator and base, then return it.
void* BSTArray_ctor_8(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141038190

// @f4 0x1410381a0
// BSTArray<CombatSearchLocation,BSTArrayHeapAllocator>::BSTArray<CombatSearchLocation,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1410381b0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_9: construct the array allocator and base, then return it.
void* BSTArray_ctor_9(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1410381b0

// @f4 0x1410381c0
// BSTArray<CombatTarget,BSTArrayHeapAllocator>::BSTArray<CombatTarget,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1410381d0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_10: construct the array allocator and base, then return it.
void* BSTArray_ctor_10(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1410381d0

// @f4 0x141038ab0
// CombatTarget::CombatTarget
namespace f4m_141038ac0 {
uint32_t * CombatTarget_ctor_2(uint32_t *argument1,uint32_t *argument2)



{

  *argument1 = *argument2;

  argument1[1] = argument2[1];

  argument1[2] = argument2[2];

  argument1[3] = argument2[3];

  argument1[4] = argument2[4];

  argument1[5] = argument2[5];

  argument1[6] = argument2[6];

  argument1[7] = argument2[7];

  argument1[8] = argument2[8];

  *(uint64_t *)(argument1 + 10) = *(uint64_t *)(argument2 + 10);

  argument1[0xc] = argument2[0xc];

  argument1[0xd] = argument2[0xd];

  argument1[0xe] = argument2[0xe];

  *(uint64_t *)(argument1 + 0x10) = *(uint64_t *)(argument2 + 0x10);

  argument1[0x12] = argument2[0x12];

  argument1[0x13] = argument2[0x13];

  argument1[0x14] = argument2[0x14];

  *(uint64_t *)(argument1 + 0x16) = *(uint64_t *)(argument2 + 0x16);

  argument1[0x18] = argument2[0x18];

  argument1[0x19] = argument2[0x19];

  argument1[0x1a] = argument2[0x1a];

  *(uint64_t *)(argument1 + 0x1c) = *(uint64_t *)(argument2 + 0x1c);

  argument1[0x1e] = argument2[0x1e];

  argument1[0x1f] = argument2[0x1f];

  argument1[0x20] = argument2[0x20];

  *(uint64_t *)(argument1 + 0x22) = *(uint64_t *)(argument2 + 0x22);

  argument1[0x24] = argument2[0x24];

  argument1[0x25] = argument2[0x25];

  argument1[0x26] = argument2[0x26];

  *(uint64_t *)(argument1 + 0x28) = *(uint64_t *)(argument2 + 0x28);

  argument1[0x2a] = argument2[0x2a];

  argument1[0x2b] = argument2[0x2b];

  argument1[0x2c] = argument2[0x2c];

  argument1[0x2d] = argument2[0x2d];

  argument1[0x2e] = argument2[0x2e];

  argument1[0x2f] = argument2[0x2f];

  argument1[0x30] = argument2[0x30];

  argument1[0x31] = argument2[0x31];

  *(uint16_t *)(argument1 + 0x32) = *(uint16_t *)(argument2 + 0x32);

  return argument1;

}
}   // namespace f4m_141038ac0

// @f4 0x141038e40
// AutoRegisterCombatObject<CombatCluster>::~AutoRegisterCombatObject<CombatCluster>
namespace f4m_141038e50 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<CombatObjectBase>).
struct IBSTCreator_CombatObjectBase {
    const void* const* vtable;
};

// vtable of IBSTCreator<CombatObjectBase> (src: RTTI .?AU?$IBSTCreator@VCombatObjectBase@@@@)
extern const void* const DAT_142d096b8[];

// src: RTTI (constructor of IBSTCreator<CombatObjectBase> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_CombatObjectBase_141038e50(IBSTCreator_CombatObjectBase* object)
{
    object->vtable = DAT_142d096b8;
}
}   // namespace f4m_141038e50

// @f4 0x141038e50
// AutoRegisterCreator<CombatCluster,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::~AutoRegisterCreator<CombatCluster,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >
namespace f4m_141038e60 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<CombatObjectBase>).
struct IBSTCreator_CombatObjectBase {
    const void* const* vtable;
};

// vtable of IBSTCreator<CombatObjectBase> (src: RTTI .?AU?$IBSTCreator@VCombatObjectBase@@@@)
extern const void* const DAT_142d096b8[];

// src: RTTI (constructor of IBSTCreator<CombatObjectBase> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_CombatObjectBase_141038e60(IBSTCreator_CombatObjectBase* object)
{
    object->vtable = DAT_142d096b8;
}
}   // namespace f4m_141038e60

// @f4 0x141038e60
// AutoRegisterFactory<BSTDerivedCreator<CombatCluster,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::~AutoRegisterFactory<BSTDerivedCreator<CombatCluster,CombatObjectBas
namespace f4m_141038e70 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<CombatObjectBase>).
struct IBSTCreator_CombatObjectBase {
    const void* const* vtable;
};

// vtable of IBSTCreator<CombatObjectBase> (src: RTTI .?AU?$IBSTCreator@VCombatObjectBase@@@@)
extern const void* const DAT_142d096b8[];

// src: RTTI (constructor of IBSTCreator<CombatObjectBase> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_CombatObjectBase_141038e70(IBSTCreator_CombatObjectBase* object)
{
    object->vtable = DAT_142d096b8;
}
}   // namespace f4m_141038e70

// @f4 0x141038f60
// BSTArray<CombatSearchDoor,BSTArrayHeapAllocator>::~BSTArray<CombatSearchDoor,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141038f70 {
struct CombatSearchDoor;  // CombatSearchDoor
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>
struct CombatSearchDoorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatSearchDoorArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141038f70

// @f4 0x141038fd0
// BSTArray<NiPointer<CombatCluster>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<CombatCluster>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141038fe0 {
struct RefBase_141038fe0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_141038fe0 { RefBase_141038fe0* obj; };

struct ScrapArr_141038fe0 {
    Elem_141038fe0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_5();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_141038fe0::BSTArray_dtor_5() {
    Elem_141038fe0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_141038fe0

// @f4 0x141039040
// BSTArray<CombatMember,BSTArrayHeapAllocator>::~BSTArray<CombatMember,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141039050 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// An element of the array; its fields are not identified yet.
class CombatMember
{
    uint64_t unk00;
    uint64_t unk08;
    NiPointer<NiRefObject> unk10;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x141039050
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<CombatMember, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_141039050

// @f4 0x1410390c0
// BSTArray<CombatSearchLocation,BSTArrayHeapAllocator>::~BSTArray<CombatSearchLocation,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1410390d0 {
struct CombatSearchLocation;  // CombatSearchLocation
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>
struct CombatSearchLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_6();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatSearchLocationArray::BSTArray_dtor_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1410390d0

// @f4 0x141039100
// BSTArray<CombatTarget,BSTArrayHeapAllocator>::~BSTArray<CombatTarget,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141039110 {
struct CombatTarget;  // CombatTarget
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatTarget, BSTArrayHeapAllocator>
struct CombatTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_7();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatTargetArray::BSTArray_dtor_7()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141039110

// @f4 0x1410395c0
// CombatCluster::~CombatCluster
namespace f4m_1410395d0 {
extern void CombatObjectBase_dtor(uint64_t);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);

void CombatCluster_dtor(uint64_t argument1)
{
  uint64_t allocPtr = argument1 + 0x10;
  if (*(int64_t *)allocPtr != 0) {
    BSTArrayHeapAllocator_Deallocate(allocPtr);
    *(uint32_t *)(allocPtr + 0x10) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(allocPtr + 0x10));
  BSTArrayHeapAllocator_dtor(allocPtr);
  CombatObjectBase_dtor(argument1);
  return;
}
}   // namespace f4m_1410395d0

// @f4 0x1410396b0
// NiPointer<CombatCluster>::operator=   nismartpointer.h:143
namespace f4m_1410396c0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1410396c0

// @f4 0x1410396f0
// NiPointer<CombatCluster>::operator=   nismartpointer.h:155
namespace f4m_141039700 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141039700

// @f4 0x141039730
// NiPointer<CombatGroupDetectionListener>::operator=   nismartpointer.h:155
namespace f4m_141039740 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_3(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141039740

// @f4 0x141039800
// CombatTarget::operator=
namespace f4m_141039810 {
uint32_t * CombatTarget_op_assign(uint32_t *argument1,uint32_t *argument2)



{

  *argument1 = *argument2;

  argument1[1] = argument2[1];

  argument1[2] = argument2[2];

  argument1[3] = argument2[3];

  argument1[4] = argument2[4];

  argument1[5] = argument2[5];

  argument1[6] = argument2[6];

  argument1[7] = argument2[7];

  argument1[8] = argument2[8];

  *(uint64_t *)(argument1 + 10) = *(uint64_t *)(argument2 + 10);

  argument1[0xc] = argument2[0xc];

  argument1[0xd] = argument2[0xd];

  argument1[0xe] = argument2[0xe];

  *(uint64_t *)(argument1 + 0x10) = *(uint64_t *)(argument2 + 0x10);

  argument1[0x12] = argument2[0x12];

  argument1[0x13] = argument2[0x13];

  argument1[0x14] = argument2[0x14];

  *(uint64_t *)(argument1 + 0x16) = *(uint64_t *)(argument2 + 0x16);

  argument1[0x18] = argument2[0x18];

  argument1[0x19] = argument2[0x19];

  argument1[0x1a] = argument2[0x1a];

  *(uint64_t *)(argument1 + 0x1c) = *(uint64_t *)(argument2 + 0x1c);

  argument1[0x1e] = argument2[0x1e];

  argument1[0x1f] = argument2[0x1f];

  argument1[0x20] = argument2[0x20];

  *(uint64_t *)(argument1 + 0x22) = *(uint64_t *)(argument2 + 0x22);

  argument1[0x24] = argument2[0x24];

  argument1[0x25] = argument2[0x25];

  argument1[0x26] = argument2[0x26];

  *(uint64_t *)(argument1 + 0x28) = *(uint64_t *)(argument2 + 0x28);

  argument1[0x2a] = argument2[0x2a];

  argument1[0x2b] = argument2[0x2b];

  argument1[0x2c] = argument2[0x2c];

  argument1[0x2d] = argument2[0x2d];

  argument1[0x2e] = argument2[0x2e];

  argument1[0x2f] = argument2[0x2f];

  argument1[0x30] = argument2[0x30];

  argument1[0x31] = argument2[0x31];

  *(uint16_t *)(argument1 + 0x32) = *(uint16_t *)(argument2 + 0x32);

  return argument1;

}
}   // namespace f4m_141039810

// @f4 0x141039990
// BSTArrayConstIterator<CombatSearchDoor>::operator!=   bstarray.inl:1595
namespace f4m_1410399a0 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1410399a0

// @f4 0x1410399b0
// BSTArrayConstIterator<NiPointer<CombatCluster> >::operator!=   bstarray.inl:1595
namespace f4m_1410399c0 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs_3(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs_3(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1410399c0

// @f4 0x1410399c0
// BSTArrayConstIterator<CombatMember>::operator!=   bstarray.inl:1595
namespace f4m_1410399d0 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs_4(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs_4(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1410399d0

// @f4 0x1410399d0
// BSTArrayConstIterator<CombatSearchLocation>::operator!=   bstarray.inl:1595
namespace f4m_1410399e0 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs_5(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs_5(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1410399e0

// @f4 0x1410399e0
// BSTArrayConstIterator<CombatTarget>::operator!=   bstarray.inl:1595
namespace f4m_1410399f0 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs_6(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs_6(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1410399f0

// @f4 0x1410399f0
// NiPointer<CombatCluster>::operator!=   nismartpointer.h:173
namespace f4m_141039a00 {
bool NiPointer_op_differs(const unsigned __int64* value, unsigned __int64 expected)
{
    return *value != expected;
}
}   // namespace f4m_141039a00

// @f4 0x141039a70
// BSTArray<CombatSearchDoor,BSTArrayHeapAllocator>::operator[]   bstarray.inl:462
namespace f4m_141039a80 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint32_t* GetDwordArrayEntryAt0StrideC(const uint32_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 3;
}
}   // namespace f4m_141039a80

// @f4 0x141039a80
// BSTArray<CombatSearchDoor,BSTArrayHeapAllocator>::operator[]   bstarray.inl:471
namespace f4m_141039a90 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint32_t* GetDwordArrayEntryAt0StrideC_141039a90(const uint32_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 3;
}
}   // namespace f4m_141039a90

// @f4 0x141039aa0
// BSTArray<NiPointer<CombatCluster>,BSTArrayHeapAllocator>::operator[]   bstarray.inl:462
namespace f4m_141039ab0 {
// BSTArray_op_at_5: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_141039ab0 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_op_at_5(uint32_t a_index);
};

uint64_t* Object_141039ab0::BSTArray_op_at_5(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_141039ab0

// @f4 0x141039ab0
// BSTArray<NiPointer<CombatCluster>,BSTArrayHeapAllocator>::operator[]   bstarray.inl:471
namespace f4m_141039ac0 {
// BSTArray_op_at_6: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_141039ac0 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_op_at_6(uint32_t a_index);
};

uint64_t* Object_141039ac0::BSTArray_op_at_6(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_141039ac0

// @f4 0x141039ac0
// BSTArray<CombatMember,BSTArrayHeapAllocator>::operator[]   bstarray.inl:462
namespace f4m_141039ad0 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt0Stride18_141039ad0(const uint64_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 3;
}
}   // namespace f4m_141039ad0

// @f4 0x141039ad0
// BSTArray<CombatMember,BSTArrayHeapAllocator>::operator[]   bstarray.inl:471
namespace f4m_141039ae0 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt0Stride18_141039ae0(const uint64_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 3;
}
}   // namespace f4m_141039ae0

// @f4 0x141039ae0
// BSTArray<CombatSearchLocation,BSTArrayHeapAllocator>::operator[]   bstarray.inl:462
namespace f4m_141039af0 {
struct Item
{
    uint8_t unknown000[0x30];
};

Item* BSTArray_op_at_7(Item** items, uint32_t index)
{
    return &(*items)[index];
}
}   // namespace f4m_141039af0

// @f4 0x141039af0
// BSTArray<CombatSearchLocation,BSTArrayHeapAllocator>::operator[]   bstarray.inl:471
namespace f4m_141039b00 {
struct Item
{
    uint8_t unknown000[0x30];
};

Item* BSTArray_op_at_8(Item** items, uint32_t index)
{
    return &(*items)[index];
}
}   // namespace f4m_141039b00

// @f4 0x141039b00
// BSTArray<CombatTarget,BSTArrayHeapAllocator>::operator[]   bstarray.inl:462
namespace f4m_141039b10 {
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt0StrideD0(const uint8_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 0xd0;
}
}   // namespace f4m_141039b10

// @f4 0x141039b10
// BSTArray<CombatTarget,BSTArrayHeapAllocator>::operator[]   bstarray.inl:471
namespace f4m_141039b20 {
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt0StrideD0_141039b20(const uint8_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 0xd0;
}
}   // namespace f4m_141039b20

// @f4 0x141039b60
// NiPointer<CombatCluster>::operator->   nismartpointer.h:137
namespace f4m_141039b70 {
__int64 NiPointer_op_arrow(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039b70

// @f4 0x141039b70
// NiPointer<CombatGroupDetectionListener>::operator->   nismartpointer.h:137
namespace f4m_141039b80 {
__int64 NiPointer_op_arrow_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039b80

// @f4 0x141039b80
// BSTArrayConstIterator<CombatSearchDoor>::operator*   bstarray.inl:1602
namespace f4m_141039b90 {
__int64 BSTArrayConstIterator_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039b90

// @f4 0x141039b90
// BSTArrayConstIterator<CombatStrengthActorData>::operator*   bstarray.inl:1602
namespace f4m_141039ba0 {
__int64 BSTArrayConstIterator_op_times_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039ba0

// @f4 0x141039ba0
// BSTArrayConstIterator<NiPointer<CombatCluster> >::operator*   bstarray.inl:1602
namespace f4m_141039bb0 {
__int64 BSTArrayConstIterator_op_times_3(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039bb0

// @f4 0x141039bb0
// BSTArrayConstIterator<CombatSearchLocation>::operator*   bstarray.inl:1602
namespace f4m_141039bc0 {
__int64 BSTArrayConstIterator_op_times_4(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039bc0

// @f4 0x141039bc0
// BSTArrayConstIterator<CombatTarget>::operator*   bstarray.inl:1602
namespace f4m_141039bd0 {
__int64 BSTArrayConstIterator_op_times_5(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039bd0

// @f4 0x141039bd0
// BSTArrayIterator<CombatStrengthActorData>::operator*   bstarray.inl:1707
namespace f4m_141039be0 {
__int64 BSTArrayIterator_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039be0

// @f4 0x141039be0
// BSTArrayIterator<NiPointer<CombatCluster> >::operator*   bstarray.inl:1707
namespace f4m_141039bf0 {
__int64 BSTArrayIterator_op_times_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039bf0

// @f4 0x141039bf0
// BSTArrayIterator<CombatMember>::operator*   bstarray.inl:1707
namespace f4m_141039c00 {
__int64 BSTArrayIterator_op_times_3(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039c00

// @f4 0x141039c00
// BSTArrayIterator<CombatTarget>::operator*   bstarray.inl:1707
namespace f4m_141039c10 {
__int64 BSTArrayIterator_op_times_4(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039c10

// @f4 0x141039c10
// BSTSmartPointer<BSPathingLOSGridMap,BSTSmartPointerIntrusiveRefCount>::operator*   bstsmartpointer.h:253
namespace f4m_141039c20 {
__int64 BSTSmartPointer_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039c20

// @f4 0x141039c20
// NiPointer<CombatCluster>::operator*   nismartpointer.h:131
namespace f4m_141039c30 {
__int64 NiPointer_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039c30

// @f4 0x141039c30
// BSTObjectArena<BSTTuple3<unsigned int,unsigned int,float>,BSTObjectArenaScrapAlloc,128>::Iterator::operator*   bstobjectarena.h:517
namespace f4m_141039c40 {
__int64 BSTObjectArena_Iterator_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039c40

// @f4 0x141039c50
// BSTArrayConstIterator<CombatSearchDoor>::operator++   bstarray.inl:1627
namespace f4m_141039c60 {
// BSTArrayConstIterator_op_increment: add 0xc to the qword field and return self.
// src: reasoned â€” increment-field-return-self shape.
struct Self141039c60 { long long value; };
Self141039c60* BSTArrayConstIterator_op_increment(Self141039c60* self) { self->value += 0xc; return self; }
}   // namespace f4m_141039c60

// @f4 0x141039c60
// BSTArrayConstIterator<CombatStrengthActorData>::operator++   bstarray.inl:1627
namespace f4m_141039c70 {
uint64_t *BSTArrayConstIterator_op_increment_2(uint64_t *value) {
  *value += 0x18;
  return value;
}
}   // namespace f4m_141039c70

// @f4 0x141039c70
// BSTArrayConstIterator<NiPointer<CombatCluster> >::operator++   bstarray.inl:1627
namespace f4m_141039c80 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_op_increment_3(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_141039c80

// @f4 0x141039c80
// BSTArrayConstIterator<CombatSearchLocation>::operator++   bstarray.inl:1627
namespace f4m_141039c90 {
// BSTArrayConstIterator_op_increment_4: add 0x30 to the qword field and return self.
// src: reasoned â€” increment-field-return-self shape.
struct Self141039c90 { long long value; };
Self141039c90* BSTArrayConstIterator_op_increment_4(Self141039c90* self) { self->value += 0x30; return self; }
}   // namespace f4m_141039c90

// @f4 0x141039c90
// BSTArrayConstIterator<CombatTarget>::operator++   bstarray.inl:1627
namespace f4m_141039ca0 {
struct Object_141039ca0
{
    Object_141039ca0& BSTArrayConstIterator_op_increment_5();

    uint64_t value; // 0x00
};

// Advances the value by 0xd0 and returns the object.
Object_141039ca0& Object_141039ca0::BSTArrayConstIterator_op_increment_5()
{
    value += 0xd0;
    return *this;
}
}   // namespace f4m_141039ca0

// @f4 0x141039ca0
// BSTArrayIterator<CombatStrengthActorData>::operator++   bstarray.inl:1729
namespace f4m_141039cb0 {
// BSTArrayIterator_op_increment: add 0x18 to the qword field and return self.
// src: reasoned â€” increment-field-return-self shape.
struct Self141039cb0 { long long value; };
Self141039cb0* BSTArrayIterator_op_increment(Self141039cb0* self) { self->value += 0x18; return self; }
}   // namespace f4m_141039cb0

// @f4 0x141039cb0
// BSTArrayIterator<NiPointer<CombatCluster> >::operator++   bstarray.inl:1729
namespace f4m_141039cc0 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_op_increment_2(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_141039cc0

// @f4 0x141039cc0
// BSTArrayIterator<CombatMember>::operator++   bstarray.inl:1729
namespace f4m_141039cd0 {
// BSTArrayIterator_op_increment_3: add 0x18 to the qword field and return self.
// src: reasoned â€” increment-field-return-self shape.
struct Self141039cd0 { long long value; };
Self141039cd0* BSTArrayIterator_op_increment_3(Self141039cd0* self) { self->value += 0x18; return self; }
}   // namespace f4m_141039cd0

// @f4 0x141039cd0
// BSTArrayIterator<CombatTarget>::operator++   bstarray.inl:1729
namespace f4m_141039ce0 {
struct Object_141039ce0
{
    Object_141039ce0& BSTArrayIterator_op_increment_4();

    uint64_t value; // 0x00
};

// Advances the value by 0xd0 and returns the object.
Object_141039ce0& Object_141039ce0::BSTArrayIterator_op_increment_4()
{
    value += 0xd0;
    return *this;
}
}   // namespace f4m_141039ce0

// @f4 0x141039d00
// BSTObjectArena<BSTTuple3<unsigned int,unsigned int,float>,BSTObjectArenaScrapAlloc,128>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_141039d10 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorByCToBoundary600(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0xc;
    const uintptr_t end = chunk + 0x600;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_141039d10

// @f4 0x141039e50
// AutoRegisterCombatObject<CombatCluster>::`scalar deleting destructor'
namespace f4m_141039e60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCluster;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCluster, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCluster, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatCluster@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatCluster@@@@)
template <>
class AutoRegisterCombatObject<CombatCluster> : public AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatCluster>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatCluster>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatCluster>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141039e60

// @f4 0x141039ea0
// AutoRegisterCreator<CombatCluster,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_141039eb0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCluster;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCluster, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCluster, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatCluster@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141039eb0

// @f4 0x141039ef0
// AutoRegisterFactory<BSTDerivedCreator<CombatCluster,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_141039f00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCluster;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCluster, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCluster, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141039f00

// @f4 0x141039f40
// BSTDerivedCreator<CombatCluster,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_141039f50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCluster;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCluster, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatCluster, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatCluster, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatCluster, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141039f50

// @f4 0x14103a100
// NiPointer<CombatCluster>::`scalar deleting destructor'
namespace f4m_14103a110 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14103a110

// @f4 0x14103a260
// CombatMember::`scalar deleting destructor'
namespace f4m_14103a270 {
// CombatCluster: vtable at 0, refCount at offset 8, DeleteThis at vtable slot 1
struct CombatCluster {
    volatile long m_uiRefCount;

    virtual void __first_virtual_table_function__() {}
    virtual void DeleteThis() {}
};

struct CombatActor {
    char pad[0x10];
};

struct CombatMember : CombatActor {
    CombatCluster* spCluster;
};

// Callees
void __fastcall MemoryManager_UpdateInitState(char* a1, unsigned int* a2);
void __fastcall MemoryManager_Deallocate(void* a1, void* a2, int a3);

// Globals
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// CombatMember scalar deleting destructor // src: PDB 1.10.155
CombatMember* __fastcall CombatMember_scalar_deleting_destructor(CombatMember* a_this, int a_flags) {
    CombatCluster* pObject = a_this->spCluster;
    if (pObject != nullptr) {
        long remaining = _InterlockedDecrement(&pObject->m_uiRefCount);
        if (remaining == 0) {
            pObject->DeleteThis();
        }
    }
    if (a_flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState((char*)DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, a_this, 0);
    }
    return a_this;
}
}   // namespace f4m_14103a270

// @f4 0x14103a2f0
// BSTArray<CombatSearchDoor,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14103a300 {
struct Entry_14103a300
{
    Entry_14103a300(uint32_t a_, uint32_t b_, uint8_t c_, uint8_t d_, uint8_t e_) : a(a_), b(b_), c(c_), d(d_), e(e_) {}
    Entry_14103a300(const Entry_14103a300& o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e) {}

    uint32_t a;                 // 0x00
    uint32_t b;                 // 0x04
    uint8_t c;                  // 0x08
    uint8_t d;                  // 0x09
    uint8_t e;                  // 0x0a
};

class Array_14103a300 : public BSTArrayHeapAllocator
{
public:
    uint32_t BSTArray_Add_8(const Entry_14103a300* value);

    BSTArrayBase base;          // 0x10
};

uint32_t Array_14103a300::BSTArray_Add_8(const Entry_14103a300* value)
{
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(Entry_14103a300));
    if (index != 0xffffffff)
    {
        Entry_14103a300* item = (Entry_14103a300*)data + index;
        new (item) Entry_14103a300(*value);
    }
    return index;
}
}   // namespace f4m_14103a300

// @f4 0x14103a380
// BSTArray<CombatMember,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_14103a390 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_10;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Type3_10* p10;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Type3_10* p10;
};

struct Type3_10
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int BSTArray_Add_9(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	unsigned int v1 = (unsigned int)r0;
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)(v1)];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->u4 = apArg1->u4;
	v2->u8 = apArg1->u8;
	v2->uc = apArg1->uc;
	v2->p10 = apArg1->p10;
	Type3_10* v3 = (Type3_10*)apArg1->p10;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->p10 = v3;
	}
	return v1;
}
}   // namespace f4m_14103a390

// @f4 0x14103a410
// BSTArray<CombatSearchLocation,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_14103a420 {
class TESWorldSpace;
class Actor;

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};

// src: PC_PDB_2019 (BGSWorldLocation)
struct BGSWorldLocation
{
    NiPoint3 kPos;
    TESWorldSpace* pWorldSpace;
};

// src: PC_PDB_2019 (CombatSearchLocation)
// src: PC_PDB_2019 (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >)
class ActorHandle
{
public:
    ActorHandle(const ActorHandle& rhs) : iHandle(rhs.iHandle) {}

    uint32_t iHandle;
};

class CombatSearchLocation
{
public:
    enum TYPE
    {
    };

    BGSWorldLocation WorldLoc;
    ActorHandle hActor;
    TYPE eType;
    float fTimeStamp;
    float fRadius;
    int Flags;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& amValue);
};

// src: PC_PDB_2019 0x14103a420
template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::Add(T&& amValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned int index = AddUninitialized(functor, this->capacity, sizeof(T));
    new (&((T*)this->data)[index]) T(amValue);
    return index;
}

template class BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>;
}   // namespace f4m_14103a420

// @f4 0x14103a4b0
// BSTArray<CombatSearchLocation,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14103a4c0 {
extern void BSTArray_ConstructItems_2(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize30(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x30);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_2(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_14103a4c0

// @f4 0x14103a520
// BSTArray<CombatTarget,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_14103a530 {
extern const unsigned char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vftable  // src: PDB 1.10.155

// CombatTarget copy constructor  // src: PDB 1.10.155
void CombatTarget_ctor_2(void* destination, const void* source);

// BSTArray<CombatTarget,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct CombatTargetArray
{
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const unsigned char* vftable;
    CombatTargetArray* allocator;

    HeapAllocatorFunctor(CombatTargetArray* a)
        : vftable(DAT_142c4a948), allocator(a) {}
};

// BSTArray<CombatTarget,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add(CombatTargetArray* array, const void* amValue)
{
    HeapAllocatorFunctor functor(array);
    uint32_t capacity = array->allocator.capacity;
    uint32_t index = array->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, 0xD0u);
    functor.vftable = DAT_142c496c8;

    char* element = (char*)array->allocator.data + (uint64_t)index * 0xD0u;
    if (element != nullptr)
        CombatTarget_ctor_2(element, amValue);
    return index;
}
}   // namespace f4m_14103a530

// @f4 0x14103a5a0
// BSTArray<CombatTarget,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14103a5b0 {
extern void BSTArray_ConstructItems_3(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSizeD0(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0xd0);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_3(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_14103a5b0

// @f4 0x14103a840
// BSTArray<CombatSearchDoor,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14103a850 {
struct CombatSearchDoor;  // CombatSearchDoor

// BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>
struct CombatSearchDoorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatSearchDoorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(CombatSearchDoor) */);
}
}   // namespace f4m_14103a850

// @f4 0x14103a8c0
// BSTArray<NiPointer<CombatCluster>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14103a8d0 {
struct NiPointerCombatCluster;  // NiPointer<CombatCluster>

// BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>
struct NiPointerCombatClusterArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerCombatClusterArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<CombatCluster>) */);
}
}   // namespace f4m_14103a8d0

// @f4 0x14103a900
// BSTArray<CombatMember,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14103a910 {
struct CombatMember;  // CombatMember

// BSTArray<CombatMember, BSTArrayHeapAllocator>
struct CombatMemberArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatMemberArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CombatMember) */);
}
}   // namespace f4m_14103a910

// @f4 0x14103a940
// BSTArray<CombatSearchLocation,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14103a950 {
struct CombatSearchLocation;  // CombatSearchLocation

// BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>
struct CombatSearchLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatSearchLocationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(CombatSearchLocation) */);
}
}   // namespace f4m_14103a950

// @f4 0x14103a980
// BSTArray<CombatTarget,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14103a990 {
struct CombatTarget;  // CombatTarget

// BSTArray<CombatTarget, BSTArrayHeapAllocator>
struct CombatTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatTargetArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 208  /* sizeof(CombatTarget) */);
}
}   // namespace f4m_14103a990

// @f4 0x14103ab90
// BSTArray<CombatSearchDoor,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14103aba0 {
struct CombatSearchDoor;  // CombatSearchDoor

// BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>
struct CombatSearchDoorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatSearchDoorArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14103aba0

// @f4 0x14103abf0
// BSTArray<NiPointer<CombatCluster>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14103ac00 {
struct RefBase_14103ac00 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_14103ac00 {
    RefBase_14103ac00* obj;
};
struct Elem16_14103ac00 {
    RefBase_14103ac00* obj;
    uint64_t unk08;
};

struct ScrapArr_14103ac00 {
    Elem8_14103ac00* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_4(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_14103ac00::BSTArray_Clear_4(bool freeMem) {
    Elem8_14103ac00* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14103ac00

// @f4 0x14103ac70
// BSTArray<CombatMember,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14103ac80 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// An element of the array; its fields are not identified yet.
class CombatMember
{
    uint64_t unk00;
    uint64_t unk08;
    NiPointer<NiRefObject> unk10;
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x14103ac80
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (freeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<CombatMember, BSTArrayHeapAllocator>::Clear(bool);
}   // namespace f4m_14103ac80

// @f4 0x14103acf0
// BSTArray<CombatSearchLocation,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14103ad00 {
struct CombatSearchLocation;  // CombatSearchLocation

// BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>
struct CombatSearchLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatSearchLocationArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14103ad00

// @f4 0x14103ad20
// BSTArray<CombatTarget,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14103ad30 {
struct CombatTarget;  // CombatTarget

// BSTArray<CombatTarget, BSTArrayHeapAllocator>
struct CombatTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatTargetArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14103ad30

// @f4 0x14103b420
// BSTDerivedCreator<CombatCluster,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_14103b430 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCluster;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatCluster_ctor(void* memory);  // CombatCluster's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatCluster, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatCluster on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatCluster, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xa0, 0, false);
    if (memory) {
        return CombatCluster_ctor(memory);
    }
    return 0;
}
}   // namespace f4m_14103b430

// @f4 0x14103b500
// BSTDerivedCreator<CombatCluster,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14103b510 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14103b510
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14103b560
// BSTArray<CombatSearchDoor,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14103b570 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_14103b570

// @f4 0x14103b580
// BSTArray<NiPointer<CombatCluster>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14103b590 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_5(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_14103b590

// @f4 0x14103b5d0
// BSTArray<CombatMember,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14103b5e0 {
class CombatCluster {
public:
    virtual ~CombatCluster();
    virtual void DeleteThis();
    long refCount;
};

class CombatMember {
public:
    ~CombatMember() {
        CombatCluster* cluster = pCluster;
        if (cluster && _InterlockedDecrement(&cluster->refCount) == 0)
            cluster->DeleteThis();
    }
private:
    unsigned actorHandle;
    int iGroupStrategyAssignment;
    float fDamagePerSecond;
    float fCombatStrength;
    CombatCluster* pCluster;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x14103b5e0
void BSTArray<T, Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~T();
}

template void BSTArray<CombatMember, BSTArrayHeapAllocator>::DestructItems(unsigned, unsigned);
}   // namespace f4m_14103b5e0

// @f4 0x14103b870
// CombatCluster::GetClassType   combatgroup.h:292
namespace f4m_14103b880 {
extern uint32_t DAT_145ad7724;
extern const char DAT_142d5bbc8[];
extern uint32_t DAT_145ad7720;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatCluster_GetClassType()
{
    if ((DAT_145ad7724 & 1) == 0) {
        DAT_145ad7724 |= 1;
        DAT_145ad7720 = CombatObjectBase_GenerateClassType(DAT_142d5bbc8);
    }
    return DAT_145ad7720;
}
}   // namespace f4m_14103b880

// @f4 0x14103bc50
// BSTArray<CombatMember,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14103bc60 {
struct CombatMember;  // CombatMember

// BSTArray<CombatMember, BSTArrayHeapAllocator>
struct CombatMemberArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatMemberArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(CombatMember) */);
}
}   // namespace f4m_14103bc60

// @f4 0x14103bc80
// BSTArray<CombatSearchLocation,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14103bc90 {
struct CombatSearchLocation;  // CombatSearchLocation

// BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>
struct CombatSearchLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatSearchLocationArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 48  /* sizeof(CombatSearchLocation) */);
}
}   // namespace f4m_14103bc90

// @f4 0x14103bcb0
// BSTArray<CombatTarget,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14103bcc0 {
struct CombatTarget;  // CombatTarget

// BSTArray<CombatTarget, BSTArrayHeapAllocator>
struct CombatTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatTargetArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 208  /* sizeof(CombatTarget) */);
}
}   // namespace f4m_14103bcc0

// @f4 0x14103c1e0
// BSTArray<CombatMember,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14103c1f0 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class CombatObject : public NiRefObject {};
class CombatCluster : public CombatObject {};

class CombatActor {
    unsigned hActor;
    float fWeightedDPS, fCombatStrength;
    int Flags;
};
class CombatMember : public CombatActor {
    NiPointer<CombatCluster> spCluster;
};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<CombatMember, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x14103c1f0
void BSTArray<CombatMember, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef CombatMember Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace f4m_14103c1f0

// @f4 0x14103c290
// BSTArray<CombatSearchLocation,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14103c2a0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 48);
    array->elements.size -= count;
}
}   // namespace f4m_14103c2a0

// @f4 0x14103c2f0
// BSTArray<CombatTarget,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14103c300 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 208);
    array->elements.size -= count;
}
}   // namespace f4m_14103c300

// @f4 0x14103c610
// BSTArray<CombatSearchDoor,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14103c620 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 12);
}
}   // namespace f4m_14103c620

// @f4 0x14103c650
// BSTArray<CombatSearchLocation,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14103c660 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_3(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_3(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 48);
}
}   // namespace f4m_14103c660

// @f4 0x14103c690
// BSTArray<CombatTarget,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14103c6a0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_4(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_4(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 208);
}
}   // namespace f4m_14103c6a0

// @f4 0x14103cba0
// BSTArray<CombatSearchDoor,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14103cbb0 {
struct Position
{
    float x;
    float y;
    float z;
};

struct PositionArray
{
    Position* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void Clear()
    {
        if (entries)
            count = 0;
    }

    bool BSTArray_SetSize_3(uint32_t requested);
};

bool BSTArrayHeapAllocator_Allocate(PositionArray* array, uint32_t capacity, uint32_t entrySize);
bool BSTArrayHeapAllocator_Reallocate(PositionArray* array, uint32_t capacity, uint32_t count, uint32_t first, uint32_t skipped, uint32_t entrySize);
void BSTArray_ConstructDefaultItems(PositionArray* array, uint32_t first, uint32_t count);

bool PositionArray::BSTArray_SetSize_3(uint32_t requested)
{
    bool resized = true;
    if (!requested)
    {
        Clear();
    }
    else if (requested == count)
    {
        resized = true;
    }
    else if (requested > capacity)
    {
        resized = capacity == 0
            ? BSTArrayHeapAllocator_Allocate(this, requested, sizeof(Position))
            : BSTArrayHeapAllocator_Reallocate(this, requested, count, 0, 0, sizeof(Position));
        if (resized)
            BSTArray_ConstructDefaultItems(this, count, requested - count);
    }
    else if (requested >= count)
    {
        BSTArray_ConstructDefaultItems(this, count, requested - count);
    }

    if (resized)
        count = requested;
    return resized;
}
}   // namespace f4m_14103cbb0

// @f4 0x14103cc40
// BSTArray<NiPointer<CombatCluster>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14103cc50 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class CombatCluster : public NiRefObject
{
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x14103cc50
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<NiPointer<CombatCluster> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_14103cc50

// @f4 0x14103cd70
// BSTArray<CombatMember,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14103cd80 {
// A refcounted payload held by one combat member.  // src: PDB 1.10.155
struct CombatMemberRef
{
    virtual void OnZeroRefs() = 0;  // src: PDB 1.10.155
    virtual void Release() = 0;     // src: PDB 1.10.155
    long refCount;
};

// CombatMember  // src: PDB 1.10.155
struct CombatMember
{
    unsigned __int64 field0;
    unsigned __int64 field8;
    CombatMemberRef* object;
};

// BSTArray<CombatMember,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct CombatMemberArray : BSTArrayHeapAllocator, BSTArrayBase
{
    // BSTArray<CombatMember,BSTArrayHeapAllocator>::SetSize  // src: PDB 1.10.155
    bool BSTArray_SetSize_4(unsigned int aiNewSize);
};

extern "C" bool BSTArrayHeapAllocator_Allocate(CombatMemberArray* array, unsigned int count, unsigned int itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(CombatMemberArray* array, unsigned int minCount, unsigned int frontCount, unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);
extern "C" void BSTArray_ConstructDefaultItems_2(CombatMemberArray* array, unsigned int index, unsigned int count);
extern "C" void BSTArray_DestructItems_6(CombatMemberArray* array, unsigned int index, unsigned int count);

// BSTArray<CombatMember,BSTArrayHeapAllocator>::SetSize  // src: PDB 1.10.155
bool CombatMemberArray::BSTArray_SetSize_4(unsigned int aiNewSize)
{
    CombatMemberArray* array = this;
    bool result = true;

    if (aiNewSize == 0)
    {
        if (array->data != nullptr)
        {
            unsigned int existingSize = array->size;
            if (existingSize != 0)
            {
                CombatMemberRef** slot = &((CombatMember*)array->data)->object;
                __int64 remaining = existingSize;
                do
                {
                    CombatMemberRef* object = *slot;
                    if (object != nullptr)
                    {
                        long newRefCount = _InterlockedDecrement(&object->refCount);
                        if (newRefCount == 0)
                            object->Release();
                    }
                    slot += 3;
                    --remaining;
                } while (remaining != 0);
            }
            array->size = 0;
        }
    }
    else
    {
        unsigned int current = array->size;
        if (aiNewSize == current)
        {
            result = true;
        }
        else
        {
            unsigned int capacity = array->capacity;
            if (aiNewSize > capacity)
            {
                bool allocated;
                if (capacity == 0)
                    allocated = BSTArrayHeapAllocator_Allocate(array, aiNewSize, capacity + 0x18);
                else
                    allocated = BSTArrayHeapAllocator_Reallocate(array, aiNewSize, current, 0, 0, 0x18);
                result = allocated;
                if (!allocated)
                    goto done;

                current = array->size;
                BSTArray_ConstructDefaultItems_2(array, current, aiNewSize - current);
            }
            else
            {
                if (aiNewSize < current)
                    BSTArray_DestructItems_6(array, aiNewSize, current - aiNewSize);
                else
                    BSTArray_ConstructDefaultItems_2(array, current, aiNewSize - current);
            }
        }
    }

    array->size = aiNewSize;
done:
    return result;
}
}   // namespace f4m_14103cd80

// @f4 0x14103ce60
// BSTArray<CombatSearchLocation,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14103ce70 {
struct CombatSearchLocation;  // CombatSearchLocation
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>
struct CombatSearchLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_3(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool CombatSearchLocationArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 48  /* sizeof(CombatSearchLocation) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 48  /* sizeof(CombatSearchLocation) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems_3(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems_3(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14103ce70

// @f4 0x14103cf00
// BSTArray<CombatTarget,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14103cf10 {
// An array of 0xD0-byte elements: the heap block followed by the element count.
struct UnkD0Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void BSTArray_ConstructDefaultItems_4(UnkD0Array* array, uint32_t index, uint32_t count);

// Sets the element count, growing the block and initializing the new elements when needed.
bool BSTArray_SetSize_5(UnkD0Array* array, uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (newSize == array->base.size) {
        result = true;
    } else if (newSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(&array->allocator, newSize, 0xD0);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(&array->allocator, newSize, array->base.size, 0, 0, 0xD0);
        }
        if (result) {
            BSTArray_ConstructDefaultItems_4(array, array->base.size, newSize - array->base.size);
        }
    } else if (newSize >= array->base.size) {
        BSTArray_ConstructDefaultItems_4(array, array->base.size, newSize - array->base.size);
    }
    if (result) {
        array->base.size = newSize;
    }
    return result;
}
}   // namespace f4m_14103cf10
