#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <float.h>
#include "BSScrapArray.h"
#include <cstdint>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x1406fbb50
// BSTArray<int,BSScrapArrayAllocator>::Add<unsigned int>   bstarray.inl:629
namespace f4m_1406fbb60 {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned int u0;
};



unsigned int BSTArray_Add_3(Object* apThis, unsigned int auiArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 4);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)auiArg1;
	}
	}
	return r0;
}
}   // namespace f4m_1406fbb60

// @f4 0x1406fbbb0
// AddUnique<SandBoxTarget,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_1406fbbc0 {
class TESObjectREFR;

template <int IndexBits, int FlagBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

namespace BGSSandbox
{
enum PROCEDURE
{
    kNone = 0
};
}

class SandBoxTarget
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BGSSandbox::PROCEDURE eProcedure;
    int iBaseScore;
    unsigned int iFurnitureIndex;
    int iCachedScore;

    bool operator==(const SandBoxTarget& arOther) const
    {
        return hTarget.uiHandle == arOther.hTarget.uiHandle && eProcedure == arOther.eProcedure;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arValue);
    const T& operator[](unsigned int auiIndex) const
    {
        return static_cast<const T*>(this->data)[auiIndex];
    }
    unsigned int Find(const T& arValue) const
    {
        unsigned int uiIndex = ~0u;
        for (unsigned int i = 0; i < this->size && uiIndex == ~0u; ++i)
        {
            if ((*this)[i] == arValue)
            {
                uiIndex = i;
            }
        }
        return uiIndex;
    }
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

// src: PC_PDB_2019 0x1406fbbc0
template <>
unsigned int AddUnique<SandBoxTarget, BSTArrayHeapAllocator>(
    BSTArray<SandBoxTarget, BSTArrayHeapAllocator>& arArray,
    const SandBoxTarget& arValue)
{
    unsigned int uiIndex = arArray.Find(arValue);
    if (uiIndex == ~0u)
    {
        uiIndex = arArray.Add(arValue);
    }
    return uiIndex;
}
}   // namespace f4m_1406fbbc0

// @f4 0x1406fbc20
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::ConstructItems<BSTTuple<unsigned int,float> const &>   bstarray.inl:1352
namespace f4m_1406fbc30 {
template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
    BSTTuple(const BSTTuple& rhs) : first(rhs.first), second(rhs.second) {}
};

typedef BSTTuple<unsigned int, float> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x1406fbc30
void BSTArray<Entry, BSTArrayHeapAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace f4m_1406fbc30

// @f4 0x1406fbd60
// Find<SandBoxTarget,ArrayEqualFunctor<SandBoxTarget,SandBoxTarget>,BSTArrayHeapAllocator,SandBoxTarget>   bstarrayalg.h:197
namespace f4m_1406fbd70 {
class SandBoxTarget {
public:
    bool operator==(const SandBoxTarget& other) const {
        return targetKey == other.targetKey && targetIndex == other.targetIndex;
    }
private:
    unsigned targetKey;
    unsigned targetIndex;
    unsigned char remainingData[12];
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class T, class U>
struct ArrayEqualFunctor {
    bool operator()(const T& left, const U& right) const { return left == right; }
};

template<class T, class F, class A, class V>
// src: PC_PDB_2019 0x1406fbd70
unsigned Find(const BSTArray<T, A>& arArray, const V& arValue, unsigned aiStartIndex, const F& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}

typedef BSTArray<SandBoxTarget, BSTArrayHeapAllocator> Targets;
typedef ArrayEqualFunctor<SandBoxTarget, SandBoxTarget> Equal;
template unsigned Find<SandBoxTarget, Equal, BSTArrayHeapAllocator, SandBoxTarget>(
    const Targets&, const SandBoxTarget&, unsigned, const Equal&);
}   // namespace f4m_1406fbd70

// @f4 0x1406fbdc0
// Find<SandBoxTarget,BSTArrayHeapAllocator,SandBoxTarget>   bstarrayalg.h:220
namespace f4m_1406fbdd0 {
struct Entry
{
    uint32_t first;
    uint32_t second;
    uint8_t unknown008[0xc];
};

struct Object
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_f(Object* object, const uint32_t* target)
{
    int found = -1;
    uint32_t index = 0;
    uint32_t count = object->count;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            Entry* entries = object->entries;
            if (entries[index].first == target[0] && entries[index].second == target[1])
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found;
}
}   // namespace f4m_1406fbdd0

// @f4 0x1406fbea0
// AutoRegisterCreator<BGSProcedureSandbox,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureSandbox,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1406fbeb0 {
class BGSProcedureSandbox;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IProcedure;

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
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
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
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureSandbox, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureSandbox, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureSandbox, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406fbeb0

// @f4 0x1406fbef0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox,IProcedure>,BST   bstfactory.h:205
namespace f4m_1406fbf00 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf8558;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf8558;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406fbf00

// @f4 0x1406fbfa0
// BSScrapArray<int>::BSScrapArray<int>   bsscraparray.inl:35
namespace f4m_1406fbfb0 {
// The same machine code as BSTArray<uint,BSScrapArrayAllocator>::BSTArray<uint,BSScrapArrayAllocator>(uint) (0x14004da30); the declarations below are named after that copy's types.

class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<uint, BSScrapArrayAllocator>
class UintScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    UintScrapBSTArray* BSScrapArray_ctor(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
UintScrapBSTArray* UintScrapBSTArray::BSScrapArray_ctor(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(uint32_t));
    return this;
}
}   // namespace f4m_1406fbfb0

// @f4 0x1406fc010
// BSTArray<int,BSScrapArrayAllocator>::BSTArray<int,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1406fc020 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<int, BSScrapArrayAllocator>
class IntScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    IntScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IntScrapBSTArray* IntScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(int32_t));
    return this;
}
}   // namespace f4m_1406fc020

// @f4 0x1406fc0e0
// BSTArray<SandBoxTarget,BSTArrayHeapAllocator>::BSTArray<SandBoxTarget,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1406fc0f0 {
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
}   // namespace f4m_1406fc0f0

// @f4 0x1406fc100
// BSTArray<SandboxFurnitureInfo,BSTArrayHeapAllocator>::BSTArray<SandboxFurnitureInfo,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1406fc110 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1406fc110

// @f4 0x1406fc2b0
// BGSProcedureSandbox::BGSProcedureSandbox   bgsproceduresandbox.h:206
namespace f4m_1406fc2c0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureSandbox)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureSandbox : public BGSProcedureBase
{
public:
    BGSProcedureSandbox();
};

BGSProcedureSandbox::BGSProcedureSandbox()
{
}
}   // namespace f4m_1406fc2c0

// @f4 0x1406fc3d0
// AutoRegisterCreator<BGSProcedureSandbox,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::~AutoRegisterCreator<BGSProcedureSandbox,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >
namespace f4m_1406fc3e0 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const DAT_142c49d38[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure_1406fc3e0(IBSTCreator_IProcedure* object)
{
    object->vtable = DAT_142c49d38;
}
}   // namespace f4m_1406fc3e0

// @f4 0x1406fc3e0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::~AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox,IProcedure>,BS
namespace f4m_1406fc3f0 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const DAT_142c49d38[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure_1406fc3f0(IBSTCreator_IProcedure* object)
{
    object->vtable = DAT_142c49d38;
}
}   // namespace f4m_1406fc3f0

// @f4 0x1406fc400
// BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::~BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>
namespace f4m_1406fc410 {
// src: RTTI
class IProcedureTreeExecState
{
public:
    IProcedureTreeExecState() {}
    virtual ~IProcedureTreeExecState();

    void BGSTypedItem_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IProcedureTreeExecState::BGSTypedItem_dtor()
{
    this->IProcedureTreeExecState::IProcedureTreeExecState();
}
}   // namespace f4m_1406fc410

// @f4 0x1406fc440
// BSTArray<int,BSScrapArrayAllocator>::~BSTArray<int,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1406fc450 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1406fc450

// @f4 0x1406fc470
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1406fc480 {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleUintFloatArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1406fc480

// @f4 0x1406fc4b0
// BSTArray<SandBoxTarget,BSTArrayHeapAllocator>::~BSTArray<SandBoxTarget,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1406fc4c0 {
struct SandBoxTarget;  // SandBoxTarget
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void SandBoxTargetArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1406fc4c0

// @f4 0x1406fc4f0
// BSTArray<SandboxFurnitureInfo,BSTArrayHeapAllocator>::~BSTArray<SandboxFurnitureInfo,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1406fc500 {
struct Object_1406fc500;
struct Object2_1406fc500;
struct Object3_1406fc500;
struct Object4_1406fc500;

struct Object_1406fc500
{
    Object2_1406fc500* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2_1406fc500
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3_1406fc500
{
    Object4_1406fc500* m0; // +0x0
};

struct Object4_1406fc500
{
    virtual void unk0(int);
    int m8; // +0x8
};


void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(Object_1406fc500*);
void BSTArrayHeapAllocator_dtor(Object_1406fc500*);

void BSTArray_dtor_4(Object_1406fc500* apArg1)
{
    Object3_1406fc500* value7 = (Object3_1406fc500*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3_1406fc500* value6 = (Object3_1406fc500*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m8;
            int value2 = apArg1->m10;
            Object3_1406fc500* cur = (Object3_1406fc500*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object4_1406fc500* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                    {
                        value5->unk0(1);
                    }
                }
                cur = (Object3_1406fc500*)((uint8_t*)cur + 0x50);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->m10 = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&apArg1->m10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_1406fc500

// @f4 0x1406fc570
// BSTBinaryHeap<BSTTuple<unsigned int,float>,TupleUtils::SecondObjectGreaterThanOperator<unsigned int,float>,BSTArrayHeapAllocator>::~BSTBinaryHeap<BSTTuple<unsigned int,float>,TupleUtils::SecondObjectG   bstbinaryheap.inl:48
namespace f4m_1406fc580 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTBinaryHeap_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1406fc580

// @f4 0x1406fc5b0
// BSTDefaultBinaryHeap<BSTTuple<unsigned int,float>,TupleUtils::SecondObjectGreaterThanOperator<unsigned int,float> >::~BSTDefaultBinaryHeap<BSTTuple<unsigned int,float>,TupleUtils::SecondObjectGreaterT
namespace f4m_1406fc5c0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTDefaultBinaryHeap_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1406fc5c0

// @f4 0x1406fca70
// BSTArray<int,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1406fca80 {
class ScrapHeap;

// BSTArray<int, BSScrapArrayAllocator>
struct IntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(int&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t IntArrayScrap::Add(int&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(int));
    new (&static_cast<int*>(data)[index]) int(static_cast<int&&>(item));
    return index;
}
}   // namespace f4m_1406fca80

// @f4 0x1406fcad0
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1406fcae0 {
// BSTTuple<uint,float>
struct BSTTupleUintFloat {
    BSTTupleUintFloat(const BSTTupleUintFloat& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleUintFloat& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUintFloatArray::Add(const BSTTupleUintFloat& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintFloat));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleUintFloat*>(data)[index]) BSTTupleUintFloat(item);
    }
    return index;
}
}   // namespace f4m_1406fcae0

// @f4 0x1406fcb40
// BSTArray<SandBoxTarget,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1406fcb50 {
// SandBoxTarget
struct SandBoxTarget {
    SandBoxTarget(const SandBoxTarget& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
        value4 = other.value4;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t value4;
};

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const SandBoxTarget& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t SandBoxTargetArray::Add(const SandBoxTarget& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(SandBoxTarget));
    if (index != (uint32_t)-1) {
        new (&static_cast<SandBoxTarget*>(data)[index]) SandBoxTarget(item);
    }
    return index;
}
}   // namespace f4m_1406fcb50

// @f4 0x1406fcbc0
// BSTArray<SandboxFurnitureInfo,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1406fcbd0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t BSTArrayBase_AddUninitialized(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void SandboxFurnitureInfo_ctor_2(void* a_elem, const void* a_src);

struct Functor_1406fcbd0 {
    void* vftable;
    void* m_allocator;
};

struct Array_1406fcbd0 {
    uint8_t* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[8];
};

uint32_t BSTArray_Add_4(Array_1406fcbd0* a_this, const void* a_src) {
    Functor_1406fcbd0 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_allocator = a_this;
    uint32_t idx = BSTArrayBase_AddUninitialized(a_this->m_o10, &functor, a_this->m_o08, 0x50);
    functor.vftable = &DAT_142c496c8;
    uint8_t* elem = a_this->m_o00 + (static_cast<uint64_t>(idx) * 0x50);
    if (elem) {
        SandboxFurnitureInfo_ctor_2(elem, a_src);
    }
    return idx;
}
}   // namespace f4m_1406fcbd0

// @f4 0x1406fcc40
// BSTArray<int,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1406fcc50 {
class ScrapHeap;

// BSTArray<int, BSScrapArrayAllocator>
struct IntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IntArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(int) */);
}
}   // namespace f4m_1406fcc50

// @f4 0x1406fcc80
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1406fcc90 {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintFloatArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<uint,float>) */);
}
}   // namespace f4m_1406fcc90

// @f4 0x1406fccc0
// BSTArray<SandBoxTarget,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1406fccd0 {
struct SandBoxTarget;  // SandBoxTarget

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SandBoxTargetArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(SandBoxTarget) */);
}
}   // namespace f4m_1406fccd0

// @f4 0x1406fcd00
// BSTArray<SandboxFurnitureInfo,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1406fcd10 {
struct SandboxFurnitureInfo;  // SandboxFurnitureInfo

// BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>
struct SandboxFurnitureInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SandboxFurnitureInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 80  /* sizeof(SandboxFurnitureInfo) */);
}
}   // namespace f4m_1406fcd10

// @f4 0x1406fcd40
// BSTArray<int,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1406fcd50 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1406fcd50

// @f4 0x1406fcd70
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1406fcd80 {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleUintFloatArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1406fcd80

// @f4 0x1406fcda0
// BSTArray<SandBoxTarget,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1406fcdb0 {
struct SandBoxTarget;  // SandBoxTarget

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void SandBoxTargetArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1406fcdb0

// @f4 0x1406fcf90
// BSTDerivedCreator<BGSProcedureSandbox,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406fcfa0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void BSTDerivedCreator_Destroy(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406fcfa0
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406fcfb0
// BSTArray<int,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1406fcfc0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1406fcfc0

// @f4 0x1406fcfc0
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1406fcfd0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_1406fcfd0

// @f4 0x1406fcfd0
// BSTArray<SandBoxTarget,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1406fcfe0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_1406fcfe0

// @f4 0x1406fcfe0
// BSTArray<SandboxFurnitureInfo,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1406fcff0 {
struct RefObject_1406fcff0
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

struct Ptr_1406fcff0
{
    RefObject_1406fcff0* object;
    ~Ptr_1406fcff0() throw()
    {
        RefObject_1406fcff0* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }
};
struct Element_1406fcff0
{
    uint64_t pad00;
    Ptr_1406fcff0 object;    // 0x08
    char pad10[0x50 - 0x10];
};

struct Array_1406fcff0
{
    Element_1406fcff0* data;        // 0x00
};

void BSTArray_DestructItems_4(Array_1406fcff0* array, uint32_t first, uint32_t count)
{
    Element_1406fcff0* element = &array->data[first];
    for (uint32_t i = 0; i < count; ++i)
        element[i].~Element_1406fcff0();
}
}   // namespace f4m_1406fcff0

// @f4 0x1406fd140
// SandboxFurnitureInfo::GetPathToData   bgsproceduresandbox.h:173
namespace f4m_1406fd150 {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	char pad3c[0x4];
	unsigned int u40;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

struct Arg2
{
	unsigned int u0;
};



void SandboxFurnitureInfo_GetPathToData(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apArg1->u0 = apThis->u10;
	apArg1->u4 = apThis->u14;
	apArg1->u8 = apThis->u18;
	apArg1->u10 = apThis->u20;
	apArg1->u18 = apThis->u28;
	apArg1->u20 = apThis->u30;
	apArg1->u24 = apThis->u34;
	apArg1->u28 = apThis->u38;
	unsigned int v0 = apThis->u40;
	apArg2->u0 = v0;
}
}   // namespace f4m_1406fd150

// @f4 0x1406fd1b0
// BGSProcedureSandbox::GetSandbox   bgsproceduresandbox.h:215
namespace f4m_1406fd1c0 {
class BGSProcedureSandbox;

bool BGSProcedureSandbox_GetSandbox(const BGSProcedureSandbox*)
{
    return true;
}
}   // namespace f4m_1406fd1c0

// @f4 0x1406fd1c0
// BGSProcedureSandboxExecState::GetSandboxProcedure   bgsproceduresandbox.h:294
namespace f4m_1406fd1d0 {
struct Object_1406fd1d0
{
    uint8_t unk00[0x68];
    uint32_t value; // 0x68
};

// Returns the 32-bit field at offset 0x68.
uint32_t BGSProcedureSandboxExecState_GetSandboxProcedure(const Object_1406fd1d0* object)
{
    return object->value;
}
}   // namespace f4m_1406fd1d0

// @f4 0x1406fd1d0
// SandBoxTarget::GetSandboxProcedure   bgsproceduresandbox.h:126
namespace f4m_1406fd1e0 {
// Returns the 32-bit value stored at offset 4 of the object.
// src: reasoned name from the field read
int SandBoxTarget_GetSandboxProcedure(int* object)
{
    return object[1];
}
}   // namespace f4m_1406fd1e0

// @f4 0x1406fd1f0
// SandboxFurnitureInfo::HasWalkingEnter   bgsproceduresandbox.h:174
namespace f4m_1406fd200 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

unsigned int SandboxFurnitureInfo_HasWalkingEnter(UnkObject* self) {
    return self->unk48;
}
}   // namespace f4m_1406fd200

// @f4 0x1406fd200
// BSTArray<int,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1406fd210 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 4);
}
}   // namespace f4m_1406fd210

// @f4 0x1406fd240
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1406fd250 {
struct DispatchView1406fd250 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView1406fd250* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_2(void* self, uint32_t index)
{
    DispatchView1406fd250 view = { DAT_142c4a948, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace f4m_1406fd250

// @f4 0x1406fd3c0
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1406fd3d0 {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleUintFloatArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTTuple<uint,float>) */);
}
}   // namespace f4m_1406fd3d0

// @f4 0x1406fd5e0
// BSTBinaryHeap<BSTTuple<unsigned int,float>,TupleUtils::SecondObjectGreaterThanOperator<unsigned int,float>,BSTArrayHeapAllocator>::PushImpl   bstbinaryheap.inl:144
namespace f4m_1406fd5f0 {
// bstarray-template.h: BSTArray<T, Allocator>, the engine's dynamic array template, written over the shared base
// types of kit include/BSTArray.h (standards Q5: BSTArrayBase, BSTArrayHeapAllocator and BSTArrayAllocatorFunctor
// come from there and are never redefined here).
//
// Layout (PC_PDB_2019 class records: 24 bytes for the heap form, 32 for the scrap form, header bscore/bstarray.h):
//   class BSTArray<T, A> : public A, public BSTArrayBase    A at +0, BSTArrayBase (size) after it
//   BSTArrayHeapAllocator  { void* data; uint32_t capacity; }                     BSTArrayBase at +0x10
//   BSScrapArrayAllocator  { ScrapHeap* heap; void* data; uint32_t capacity; }    BSTArrayBase at +0x18
//
// Member and parameter names are the game's (PC_PDB_2019): Add(aValue) in a const& and an && form, AddUninitialized()
// and DestructItems(aiStartIndex, aiCount) (both private), Clear(abFreeMemory), the copy constructor (out of line).
// Every member is inline, so a function that uses them gets the code the game's compiler inlined. An out-of-line copy
// of a member is matched by explicit instantiation under its real name, e.g.
//   class bhkPhysicsSystem;
//   // src: PC_PDB_2019 0x141d93e40
//   template uint32_t BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>::Add(bhkPhysicsSystem* const&);
// (forward declarations are enough for pointer elements), or by a FUN_ wrapper that calls the member.
//
// The base constructors and destructors are out of line in the game, but kit BSTArray.h does not declare them yet, so
// they are called by placeholder (as the kit header says). That is exact for functions WITHOUT an exception frame.
// Functions WITH a frame, and the append sites of rule R1450, need the kit change in the notes at the end.
//
// Needs, before this text: #include "f4_common.h", #include <new>, #include "BSTArray.h".

// ---------------------------------------------------------------------------------------------------------------
// Out-of-line base constructors and destructors (bound in the shared symbol map under their real names).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator()
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator() (protected)
void BSTArrayBase_ctor(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase()
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase::~BSTArrayBase() (protected)

// ---------------------------------------------------------------------------------------------------------------
// The thread scrap-heap allocator. Its constructor is inline in the game (three zero stores); Deallocate is out of
// line (0x141b114b0, bound by name). No destructor runs for it.  src: RTTI (class key), PC_PDB_2019 (Deallocate)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// Allocator-specific halves of the BSTArray constructor and destructor (overloads, so no traits types are needed).
inline void BSTArrayConstructAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_ctor(allocator); }
inline void BSTArrayConstructAllocator(BSScrapArrayAllocator*) {}
inline void BSTArrayDestroyAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_dtor(allocator); }
inline void BSTArrayDestroyAllocator(BSScrapArrayAllocator*) {}

// ---------------------------------------------------------------------------------------------------------------
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // In a constructor body the compiler null-tests `this` before converting it to a base pointer (measured: 53 bytes
    // instead of 32). The base subobject starts at its only member, so its address is taken there instead. This goes
    // away with the kit change (base constructors declared): then the body is empty.
    BSTArray()
    {
        BSTArrayConstructAllocator(this);
        BSTArrayBase_ctor(reinterpret_cast<BSTArrayBase*>(&size));
    }

    ~BSTArray()
    {
        Clear(true);
        BSTArrayBase_dtor(this);
        BSTArrayDestroyAllocator(this);
    }

    // Out of line in the game (one per element type, bound by its real name where the symbol map has it, e.g.
    // BSTArray<NVFlex::DebrisTemplate*>::BSTArray(const BSTArray&) at 0x140260820).
    BSTArray(const BSTArray& aRhs);

    T& operator[](uint32_t aIndex) const { return static_cast<T*>(this->data)[aIndex]; }

    // push_back: grow by one through the allocator's functor, then copy-construct in place unless the grow failed.
    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[index]) T(aValue);
        }
        return index;
    }

    // The rvalue overload. It has no -1 test in the game (0x141ce8f70, 0x1402617d0, 0x141d7a2e0); with no move
    // constructor in T it copy-constructs.
    uint32_t Add(T&& aValue)
    {
        uint32_t index = AddUninitialized();
        new (&static_cast<T*>(this->data)[index]) T(aValue);
        return index;
    }

    // Destroys the items, frees the block only when asked; the size drops to 0 either way (if there is a block).
    void Clear(bool abFreeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (abFreeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    // BSTArrayBase::MoveItems over this array's block and element size.
    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(this->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

private:
    // The capacity is read before the functor is built: the other order moves `this` to rax (measured, 0x14005f340).
    // (The EH-framed copies, e.g. 0x141d2f7c0, have the other order; they need the kit change anyway.)
    uint32_t AddUninitialized()
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }

    // Exactly this loop: a count-down, an end pointer or a do/while each give a different size (measured, 0x14005f400).
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            item[i].~T();
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------
// Notes
// - Kit change that unlocks the rest (measured with a local copy of the kit header carrying it): declare in
//   kit BSTArray.h
//     BSTArrayHeapAllocator();            protected: ~BSTArrayHeapAllocator();     (0x141b10fd0, 0x141b11250)
//     BSTArrayBase();                     protected: ~BSTArrayBase();              (0x141b10d00, 0x141b10fc0)
//     IAllocatorFunctor: virtual ~IAllocatorFunctor() {}    (the vtables' fourth entry, the scalar deleting dtor)
//   and drop the placeholders here (empty constructor body, destructor body Clear(true) only). Measured: the EH-framed
//   constructor 0x141d23650, destructor 0x141d236d0, scrap destructor 0x142935d80 and Add 0x141d344e0 match; the
//   R1450 append site 0x1402617d0 matches (the functor's base destructor gives the IAllocatorFunctor vtable store);
//   and the non-EH copies 0x140e0d490, 0x141722190, 0x141d93e40, 0x140010660, 0x1406fd5f0 still match (checked
//   without /EHsc, as the verifier does). That covers rule R1450 (1,074 open functions) and the EH-framed users (112).
// - NiPointer<T> elements: the copy constructor that matches the game stores the pointer, re-reads the source,
//   counts, and stores again (0x141da2df0).
// - Near miss: Clear of NiPointer elements (0x14005f380, 0x141da3020): only the register-save slots differ (the game
//   leaves `this`'s home slot unused); not solved by six spellings of Clear and four of DestructItems.

template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const BSTTuple& aRhs) : first(aRhs.first), second(aRhs.second) {}

    T1 first;
    T2 second;
};

namespace TupleUtils {
    template <class T1, class T2> class SecondObjectGreaterThanOperator;
}

template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public BSTArray<T, Allocator> {
protected:
    bool PushImpl(const T& aValue);
    uint32_t MoveUp(uint32_t aiIndex);
};

// src: PC_PDB_2019 0x1406fd5f0
template <class T, class Compare, class Allocator>
bool BSTBinaryHeap<T, Compare, Allocator>::PushImpl(const T& aValue)
{
    uint32_t index = this->Add(aValue);
    bool added = index != 0xFFFFFFFF;
    if (added) {
        MoveUp(index);
    }
    return added;
}

template bool BSTBinaryHeap<BSTTuple<uint32_t, float>, TupleUtils::SecondObjectGreaterThanOperator<uint32_t, float>, BSTArrayHeapAllocator>::PushImpl(const BSTTuple<uint32_t, float>&);
}   // namespace f4m_1406fd5f0

// @f4 0x1406fd730
// BSTSingletonSDM<BGSSceneFillerSingleton,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_1406fd740 {
extern "C" uint64_t DAT_145a057e0;

uint64_t BSTSingletonSDM_QInstance()
{
    return DAT_145a057e0;
}
}   // namespace f4m_1406fd740

// @f4 0x1406fd740
// BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton,BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton> > >::QInstance   bstsingleton.h:138
namespace f4m_1406fd750 {
extern "C" uint64_t DAT_145a057e0;

uint64_t BSTSingletonSDMBase_QInstance()
{
    return DAT_145a057e0;
}
}   // namespace f4m_1406fd750

// @f4 0x1406fd750
// BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton,BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_1406fd760 {
// Returns the address of the static data object bound at this address.
extern "C" const char DAT_145a057e0;

const char* BSTSingletonSDMBase_QInstancePtr()
{
    return &DAT_145a057e0;
}
}   // namespace f4m_1406fd760

// @f4 0x1406fd760
// BGSProcessContext::QNodeFailed   bgsprocesscontext.h:252
namespace f4m_1406fd770 {
// Reasoned: whether the first flag (0x10) is set and the second (0x11) clear.
struct FUN_1406fd770_Object
{
    bool BGSProcessContext_QNodeFailed() const;

    uint8_t unk00[0x10];
    bool    first;  // 0x10
    bool    second; // 0x11
};

bool FUN_1406fd770_Object::BGSProcessContext_QNodeFailed() const
{
    if (first && !second)
        return true;
    return false;
}
}   // namespace f4m_1406fd770

// @f4 0x1406fd780
// BSTPriorityQueue<BSTTuple<unsigned int,float>,TupleUtils::SecondObjectGreaterThanOperator<unsigned int,float>,BSTDefaultBinaryHeap>::QSize   bstpriorityqueue.h:169
namespace f4m_1406fd790 {
// Stand-in for the object whose field at 0x10 is read.
struct UnkObject_1406fd790 {
    uint64_t unk00;
    uint64_t unk08;
    int32_t unk10;
};

int32_t BSTPriorityQueue_QSize(UnkObject_1406fd790* self) {
    return self->unk10;
}
}   // namespace f4m_1406fd790

// @f4 0x1406fd790
// BSTBinaryHeap<BSTTuple<unsigned int,float>,TupleUtils::SecondObjectGreaterThanOperator<unsigned int,float>,BSTArrayHeapAllocator>::QSizeImpl   bstbinaryheap.inl:296
namespace f4m_1406fd7a0 {
// Reads the word at offset 0x10 of the object.
// src: reasoned name from the field offset it reads
int BSTBinaryHeap_QSizeImpl(int* object)
{
    return object[4];
}
}   // namespace f4m_1406fd7a0

// @f4 0x1406fd7a0
// BSPathingStart::QTangent   bspathingstart.h:87
namespace f4m_1406fd7b0 {
// Returns the float at offset 0x30 of the object, the twelfth float slot.
float BSPathingStart_QTangent(float* fields)
{
    return fields[12];
}
}   // namespace f4m_1406fd7b0

// @f4 0x1406fd7d0
// BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406fd7e0 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_5;

class BGSProcedureSandboxExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureSandboxExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureSandboxExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return BGSTypedItem_TypeName_5;
}
}   // namespace f4m_1406fd7e0

// @f4 0x1406fd7f0
// BGSProcedureSandboxExecState::QUseOwnedOnly   bgsproceduresandbox.h:298
namespace f4m_1406fd800 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0xEA.
uint8_t BGSProcedureSandboxExecState_QUseOwnedOnly(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0xEA);
}
}   // namespace f4m_1406fd800

// @f4 0x1406fd800
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1406fd810 {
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
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1406fd810

// @f4 0x1406fd860
// BSTArray<SandBoxTarget,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1406fd870 {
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
                              moved, 20);
    array->elements.size -= count;
}
}   // namespace f4m_1406fd870

// @f4 0x1406fda00
// BSTArray<SandBoxTarget,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1406fda10 {
struct SandBoxTarget;  // SandBoxTarget
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool SandBoxTargetArray::SetSize(uint32_t newSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 20  /* sizeof(SandBoxTarget) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 20  /* sizeof(SandBoxTarget) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1406fda10

// @f4 0x1406fdaa0
// BSTArray<SandboxFurnitureInfo,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1406fdab0 {
// addr: 0x1406fdab0
// src: public symbol name, PC_PDB_2019 0x1406fdab0

struct SandboxRefObject_1406fdab0 {
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount;
};

class SandboxFurnitureInfo_1406fdab0 {
public:
    char pad[8];
    SandboxRefObject_1406fdab0* ref;
    char pad2[0x50 - 0x10];

    ~SandboxFurnitureInfo_1406fdab0() {
        SandboxRefObject_1406fdab0* r = ref;
        if (r && _InterlockedDecrement(&r->refCount) == 0)
            r->DeleteThis(1);
    }
};

class SandboxFurnitureInfoArray_1406fdab0 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void BSTArray_ConstructDefaultItems_2(SandboxFurnitureInfoArray_1406fdab0* arr, uint32_t index, uint32_t count);
void BSTArray_DestructItems_4(SandboxFurnitureInfoArray_1406fdab0* arr, uint32_t index, uint32_t count);

bool BSTArray_SetSize_2(SandboxFurnitureInfoArray_1406fdab0* arr, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (arr->data) {
            SandboxFurnitureInfo_1406fdab0* items = (SandboxFurnitureInfo_1406fdab0*)arr->data;
            uint32_t n = arr->size;
            for (uint32_t i = 0; i < n; ++i)
                items[i].~SandboxFurnitureInfo_1406fdab0();
            arr->size = 0;
        }
    } else if (aiNewSize == arr->size) {
        ok = true;
    } else {
        if (aiNewSize > arr->capacity) {
            if (arr->capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(arr, aiNewSize, sizeof(SandboxFurnitureInfo_1406fdab0));
            else
                ok = BSTArrayHeapAllocator_Reallocate(arr, aiNewSize, arr->size, 0, 0, sizeof(SandboxFurnitureInfo_1406fdab0));
            if (ok)
                BSTArray_ConstructDefaultItems_2(arr, arr->size, aiNewSize - arr->size);
        } else if (aiNewSize < arr->size) {
            BSTArray_DestructItems_4(arr, aiNewSize, arr->size - aiNewSize);
        } else {
            BSTArray_ConstructDefaultItems_2(arr, arr->size, aiNewSize - arr->size);
        }
    }
    if (ok)
        arr->size = aiNewSize;
    return ok;
}
}   // namespace f4m_1406fdab0

// @f4 0x142a5ed60
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a5ed70 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor_2(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor_2(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a5ed70
