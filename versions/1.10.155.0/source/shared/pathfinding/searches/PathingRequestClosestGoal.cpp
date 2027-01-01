#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <cstdint>
#include <atomic>

// @f4 0x14078ef10
// PathingRequestClosestGoal::PathingRequestClosestGoal   pathingrequestclosestgoal.cpp:41
namespace f4m_14078ef20 {
class BSPathingLocation;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSPathingDebugInterface;

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* request) const;
    virtual void Write(BSPathingStreamWrite& stream) const;
    virtual void Read(BSPathingStreamRead& stream);
    virtual void DebugDraw(BSPathingDebugInterface& debug) const;
    virtual void DebugInfo(BSPathingDebugInterface& debug) const;
    virtual bool UpdateRequest();

private:
    unsigned char requestState[0x138];
};

class PathingRequest : public BSPathingRequest {
public:
    PathingRequest();
    virtual ~PathingRequest();
    virtual unsigned int GetType() const;
    virtual void Write(BSPathingStreamWrite& stream) const;
    virtual void Read(BSPathingStreamRead& stream);
};

// The shared array declarations do not yet expose these constructors.
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator> class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&arrayBase);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase arrayBase;
};

class PathingRequestClosestGoal : public PathingRequest {
public:
    PathingRequestClosestGoal();
    virtual ~PathingRequestClosestGoal();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* request) const;
    virtual void Write(BSPathingStreamWrite& stream) const;
    virtual void Read(BSPathingStreamRead& stream);

private:
    BSTArray<BSPathingLocation, BSTArrayHeapAllocator> goals;
    unsigned int closestGoalIndex;
};

// src: PC_PDB_2019 0x14078ef20
PathingRequestClosestGoal::PathingRequestClosestGoal() : closestGoalIndex(-1) {}
}   // namespace f4m_14078ef20

// @f4 0x14078ef90
// PathingRequestClosestGoal::CopyTo   pathingrequestclosestgoal.cpp:48
namespace f4m_14078efa0 {
extern "C" void BSPathingRequest_CopyTo(void* self, void* other);
extern "C" void BSTArray_CopyTo(void* self, void* other);

extern "C" void PathingRequestClosestGoal_CopyTo(void* self, void* other)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self);
    uint8_t* rdi = reinterpret_cast<uint8_t*>(other);
    BSPathingRequest_CopyTo(rbx, rdi);
    BSTArray_CopyTo(rbx + 0x140, rdi + 0x140);
    *reinterpret_cast<uint32_t*>(rdi + 0x158) = *reinterpret_cast<uint32_t*>(rbx + 0x158);
}
}   // namespace f4m_14078efa0

// @f4 0x14078efe0
// PathingRequestClosestGoal::GetType   pathingrequestclosestgoal.cpp:67
namespace f4m_14078eff0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestClosestGoal_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestClosestGoal", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_14078eff0

// @f4 0x14078f020
// PathingRequestClosestGoal::GetClassType   pathingrequestclosestgoal.cpp:74
namespace f4m_14078f030 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestClosestGoal_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestClosestGoal", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_14078f030

// @f4 0x14078f060
// PathingRequestClosestGoal::Write   pathingrequestclosestgoal.cpp:85
namespace f4m_14078f070 {
struct Object_14078f070;
struct Object2_14078f070;

struct Object_14078f070
{
    uint8_t pad0[0x140];
    void* m140; // +0x140
    uint8_t pad148[0x8];
    int m150; // +0x150
    uint8_t pad154[0x4];
    int m158; // +0x158
};

struct Object2_14078f070
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20(int);
};

void* PathingRequest_Write(void*, void*);
void* BSPathingLocation_Write(void*, void*);

void PathingRequestClosestGoal_Write(Object_14078f070* apArg1, Object2_14078f070* apArg2)
{
    PathingRequest_Write(apArg1, apArg2);
    int value2 = apArg1->m150;
    apArg2->unk20(apArg1->m150);
    unsigned __int64 value7 = value2;
    if (value2 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)value2;
        do
        {
            BSPathingLocation_Write((uint8_t*)apArg1->m140 + cur, apArg2);
            cur = cur + 0x30;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        value7 = cur2;
    }
    apArg2->unk20(apArg1->m158);
}
}   // namespace f4m_14078f070

// @f4 0x14078f0f0
// PathingRequestClosestGoal::Read   pathingrequestclosestgoal.cpp:98
namespace f4m_14078f100 {
struct Object;
class Arg1;

struct Member140_Object
{
	char data[0x18];
};

struct Member158_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
	Member158_Object k158;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4(void*);
};

void PathingRequest_Read();
void BSPathingStream_Trait_Read(Arg1*, void*);

void PathingRequestClosestGoal_Read(Object* apThis, Arg1* apArg1)
{
	PathingRequest_Read();
	BSPathingStream_Trait_Read(apArg1, &apThis->k140);
	apArg1->V4(&apThis->k158);
}
}   // namespace f4m_14078f100

// @f4 0x14078f790
// BSTArray<BSPathingLocation,BSTArrayHeapAllocator>::ConstructItems<BSPathingLocation const &>   bstarray.inl:1352
namespace f4m_14078f7a0 {
void BSPathingLocation_ctor(void* entry, void* context);

struct Slot
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

struct SlotTable
{
    Slot* slots;
};

void BSTArray_ConstructItems(SlotTable* table, uint32_t startIndex, uint32_t count, void* context)
{
    Slot* slot = &table->slots[startIndex];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot)
            BSPathingLocation_ctor(slot, context);
        ++slot;
    }
}
}   // namespace f4m_14078f7a0

// @f4 0x14078f7f0
// BSTArray<BSPathingLocation,BSScrapArrayAllocator>::CopyTo<BSPathingLocation,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_14078f800 {
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    uint8_t reserved[0x30];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x14078f800
template <>
template <>
bool BSTArray<BSPathingLocation, BSScrapArrayAllocator>::CopyTo<BSPathingLocation, BSTArrayHeapAllocator>(BSTArray<BSPathingLocation, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray[uiIndex++] = *it;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPathingLocation))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = *it;
                else
                    arDestArray.Add(*it);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_14078f800

// @f4 0x14078f930
// BSTArray<BSPathingLocation,BSTArrayHeapAllocator>::CopyTo<BSPathingLocation,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_14078f940 {
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    uint8_t reserved[0x30];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x14078f940
template <>
template <>
bool BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::CopyTo<BSPathingLocation, BSTArrayHeapAllocator>(BSTArray<BSPathingLocation, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray[uiIndex++] = *it;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPathingLocation))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = *it;
                else
                    arDestArray.Add(*it);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_14078f940

// @f4 0x14078fa70
// BSPathingStreamWrite::Write<BSTArray<BSPathingLocation,BSTArrayHeapAllocator> >   bspathingstream.h:215
namespace f4m_14078fa80 {
extern "C" void BSPathingLocation_Write(void* elem, void* dst);

uint8_t BSPathingStreamWrite_Write(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 0x10);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[0x20 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSPathingLocation_Write(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 0x30;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_14078fa80

// @f4 0x14078fad0
// AutoRegisterCreator<PathingRequestClosestGoal,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<PathingRequestClosestGoal,BSTSmartPointerPathingFactoryManager<BSPathingR   bstcreatefactory.h:124
namespace f4m_14078fae0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d005d0[];
extern const void* const DAT_142d005f0[];

struct FixedString14078fae0 {
    const char* data;
};

struct FactoryManager14078fae0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager14078fae0* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl(void* factories, const FixedString14078fae0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator14078fae0 {
    const void* const* vftable;

    AutoRegisterCreator14078fae0* AutoRegisterCreator_ctor(const FixedString14078fae0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator14078fae0* AutoRegisterCreator14078fae0::AutoRegisterCreator_ctor(const FixedString14078fae0& name)
{
    vftable = DAT_142d005d0;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142d005f0;
    return this;
}
}   // namespace f4m_14078fae0

// @f4 0x14078fb20
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestClosestGoal,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterFactory<BSTDerivedCreator<PathingRequestClose   bstfactory.h:205
namespace f4m_14078fb30 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestClosestGoal;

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
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestClosestGoal, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_14078fb30

// @f4 0x14078fb70
// AutoRegisterPathBuilderFactory<PathingRequestClosestGoal,PathingRequestClosestGoal::PathBuilder>::AutoRegisterPathBuilderFactory<PathingRequestClosestGoal,PathingRequestClosestGoal::PathBuilder>   bspathfind.h:553
namespace f4m_14078fb80 {
class PathingRequestClosestGoal
{
public:
    struct PathBuilder;
};

char* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestClosestGoal, PathingRequestClosestGoal::PathBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_2() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestClosestGoal, PathingRequestClosestGoal::PathBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_14078fb80

// @f4 0x14078fc30
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestClosestGoal,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType<PathingRequestClosestGoal,BSPathingRequest,64>   bstpathingfactory.h:127
namespace f4m_14078fc40 {
extern const uint8_t DAT_142d005d0;
extern const uint8_t DAT_142d00610;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_2(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_2(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d005d0;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_2(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_2(manager);
    }
    factory->vtable = &DAT_142d00610;
    return factory;
}
}   // namespace f4m_14078fc40

// @f4 0x14078fcf0
// BSScrapArray<BSFastNavmeshEdgeHandle>::BSScrapArray<BSFastNavmeshEdgeHandle>   bsscraparray.inl:35
namespace f4m_14078fd00 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSFastNavmeshEdgeHandle>: a BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>.
class BSFastNavmeshEdgeHandleScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFastNavmeshEdgeHandleScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFastNavmeshEdgeHandleScrapArray* BSFastNavmeshEdgeHandleScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 24  /* sizeof(BSFastNavmeshEdgeHandle) */);
    return this;
}
}   // namespace f4m_14078fd00

// @f4 0x14078fd60
// BSScrapArray<BSFastNavmeshTriLocation>::BSScrapArray<BSFastNavmeshTriLocation>   bsscraparray.inl:35
namespace f4m_14078fd70 {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows BSScrapArray<BSFastNavmeshTriLocation> here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// Scrap allocator state: a spin lock, the current block and its capacity.  src: RTTI vtable name
class BSScrapArrayAllocator {
public:
    PairOfUInt32 lock;
    void* block;
    uint32_t capacity;
};

void BSTArrayBase_ctor(void* array);
void BSTArrayBase_InitialReserve(void* array, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// A BSTArray whose storage comes from the process-wide scrap allocator.  src: RTTI vtable name
class BSScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase array;
    BSScrapArray(uint32_t capacity);
};

BSScrapArray::BSScrapArray(uint32_t capacity) {
    lock.first = 0;
    lock.second = 0;
    block = 0;
    this->capacity = 0;
    BSTArrayBase_ctor(&array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(&array, &functor, capacity, 0x20);
}
}   // namespace f4m_14078fd70

// @f4 0x14078fdd0
// BSScrapArray<BSPathingSolution>::BSScrapArray<BSPathingSolution>   bsscraparray.inl:48
namespace f4m_14078fde0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSScrapArray_ctor(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_InitialSetup(object, count, flags);
    return object;
}
}   // namespace f4m_14078fde0

// @f4 0x14078fe20
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_14078fe30 {
struct FUN_14078fe30_Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// Constructor: clears the scrap allocator, initialises the array base and reserves room for the requested count of 24-byte items.
FUN_14078fe30_Array* BSTArray_ctor(FUN_14078fe30_Array* array, uint32_t reserve)
{
    array->allocator.heap = 0;
    array->allocator.data = 0;
    array->allocator.capacity = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, reserve, 0x18);
    return array;
}
}   // namespace f4m_14078fe30

// @f4 0x14078fe90
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_14078fea0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>
class BSFastNavmeshTriLocationScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFastNavmeshTriLocationScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFastNavmeshTriLocationScrapBSTArray* BSFastNavmeshTriLocationScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 32  /* sizeof(BSFastNavmeshTriLocation) */);
    return this;
}
}   // namespace f4m_14078fea0

// @f4 0x14078ff00
// BSTArray<BSPathingLocation,BSTArrayHeapAllocator>::BSTArray<BSPathingLocation,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14078ff10 {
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
}   // namespace f4m_14078ff10

// @f4 0x14078ff20
// BSTArray<BSPathingSolution,BSScrapArrayAllocator>::BSTArray<BSPathingSolution,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_14078ff30 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSTArray_ctor_3(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_InitialSetup(object, count, flags);
    return object;
}
}   // namespace f4m_14078ff30

// @f4 0x14078fff0
// BSScrapArray<BSPathingSolution>::~BSScrapArray<BSPathingSolution>
namespace f4m_140790000 {
extern void BSPathingSolution_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSScrapArray_dtor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingSolution_dtor(data);
                data += 0xb0;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace f4m_140790000

// @f4 0x140790050
// BSTArray<BSPathingLocation,BSTArrayHeapAllocator>::~BSTArray<BSPathingLocation,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140790060 {
extern void BSPathingLocation_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingLocation_dtor(data);
                data += 0x30;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140790060

// @f4 0x1407900c0
// BSTArray<BSPathingSolution,BSScrapArrayAllocator>::~BSTArray<BSPathingSolution,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1407900d0 {
extern void BSPathingSolution_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSTArray_dtor_2(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingSolution_dtor(data);
                data += 0xb0;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace f4m_1407900d0

// @f4 0x140790160
// PathingRequestClosestGoal::~PathingRequestClosestGoal
namespace f4m_140790170 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct Element {
    void BSPathingLocation_dtor();
    uint8_t unk00[0x30];
};

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Destroy() {
        T* items = static_cast<T*>(data);
        if (items) {
            uint32_t count = size;
            if (count) {
                T* cur = items;
                size_t remaining = count;
                do {
                    cur->BSPathingLocation_dtor();
                    ++cur;
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct Owner;
void PathingRequest_dtor(Owner* owner);

struct Owner {
    void PathingRequestClosestGoal_dtor();

    uint8_t unk000[0x140];
    Array<Element> elements;
};

// Destroys the element array, then the base part.
void Owner::PathingRequestClosestGoal_dtor() {
    elements.Destroy();
    PathingRequest_dtor(this);
}
}   // namespace f4m_140790170

// @f4 0x140790250
// AutoRegisterCreator<PathingRequestClosestGoal,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_140790260 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140790260

// @f4 0x1407902a0
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestClosestGoal,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_1407902b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1407902b0

// @f4 0x1407902f0
// AutoRegisterPathBuilderFactory<PathingRequestClosestGoal,PathingRequestClosestGoal::PathBuilder>::`scalar deleting destructor'
namespace f4m_140790300 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PathBuilderFactory {
    void* vtable;
};

// Stores the factory base vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_destructor(PathBuilderFactory* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140790300

// @f4 0x140790340
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestClosestGoal,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_140790350 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140790350

// @f4 0x140790390
// BSTDerivedCreator<PathingRequestClosestGoal,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_1407903a0 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   BSTDerivedCreator<PathingRequestClosestGoal, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestClosestGoal_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407903a0

// @f4 0x1407903e0
// PathingRequestClosestGoal::`scalar deleting destructor'
namespace f4m_1407903f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PathingRequestClosestGoal_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestClosestGoal_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PathingRequestClosestGoal_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407903f0

// @f4 0x1407904d0
// BSTArray<BSPathingLocation,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407904e0 {
struct BSPathingLocation;  // BSPathingLocation

// BSTArray<BSPathingLocation, BSTArrayHeapAllocator>
struct BSPathingLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingLocationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(BSPathingLocation) */);
}
}   // namespace f4m_1407904e0

// @f4 0x140790510
// AutoRegisterPathBuilderFactory<PathingRequestClosestGoal,PathingRequestClosestGoal::PathBuilder>::BuildPath   bspathfind.h:563
namespace f4m_140790520 {
typedef uint64_t vfunc_t(...);

class MemoryManager;
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
bool AutoRegisterPathBuilderFactory_BuildPath(uint8_t *self,int64_t *a1, uint8_t *a3);
class MemoryManager {
    friend bool AutoRegisterPathBuilderFactory_BuildPath(uint8_t *self,int64_t *a1, uint8_t *a3);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint32_t icrc;
bool PathingRequestClosestGoal_PathBuilder_BuildPath(uint8_t *, uint8_t *, uint8_t *);

void BSPathingSolution_dtor(uint8_t *);

bool AutoRegisterPathBuilderFactory_BuildPath(uint8_t *self,int64_t *a1, uint8_t *a3)
{
    int *v1;
    int64_t *v2;
    uint64_t *v3;
    uint8_t *this_00;
    int v4;
    bool v5;
    int v6;
    uint64_t *home_10;

    v2 = (int64_t *)*a1;
    if (v2 != (int64_t *)0x0) {
        if (icrc == 0) {
            BSCRC32::GenerateCRC(*(unsigned int *)((uint32_t *)&icrc), (char const *__restrict)("PathingRequestClosestGoal"), (BSCRC32::ForceCaseMode)(0), 0);
        }
        v4 = icrc;
        v6 = (int)((*(vfunc_t *)(*(vfunc_t **)(*v2 + 8)))(v2));
        if (v6 == v4) {
            v3 = (uint64_t *)*a1;
            home_10 = v3;
            if (v3 != (uint64_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 1));
            }
            v5 = PathingRequestClosestGoal_PathBuilder_BuildPath((uint8_t *)(self + 8), (uint8_t *)&home_10,a3);
            if (v3 != (uint64_t *)0x0) {
                v1 = (int *)(v3 + 1);
                if (_InterlockedDecrement((long *)&*v1) == 0) {
                    (*(vfunc_t *)(*(vfunc_t **)*v3))(v3,1);
                }
            }
            goto LAB_1407905c2;
        }
    }
    v5 = false;
LAB_1407905c2:
    this_00 = *(uint8_t **)a3;
    if (this_00 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)this_00) == 0) {
            BSPathingSolution_dtor(this_00);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_00), false);
        }
    }
    return v5;
}
}   // namespace f4m_140790520

// @f4 0x140790620
// BSTArray<BSPathingLocation,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140790630 {
extern "C" void BSPathingLocation_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSPathingLocation_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140790630

// @f4 0x140790690
// BSTArray<BSPathingSolution,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407906a0 {
extern "C" void BSPathingSolution_dtor(void* self);
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);

struct Container_1407906a0 {
    uint64_t unk00;
    void* data;
    uint64_t unk10;
    uint32_t size;
};

extern "C" void BSTArray_Clear_2(Container_1407906a0* self, uint8_t flag)
{
    void* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            uint8_t* p = static_cast<uint8_t*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                BSPathingSolution_dtor(p);
                p += 0xb0;
            }
        }
        if (flag != 0) {
            BSScrapArrayAllocator_Deallocate(self);
        }
        self->size = 0;
    }
}
}   // namespace f4m_1407906a0

// @f4 0x140790700
// BSTArray<BSPathingLocation,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140790710 {
// BSPathingLocation (48 bytes)
struct BSPathingLocation {
    // BSPathingLocation::BSPathingLocation  // src: modding community (Buffout 4 PDB)
    void BSPathingLocation_ctor_2();

    uint8_t bytes[48];
};

// BSTArray<BSPathingLocation, BSTArrayHeapAllocator>
struct BSPathingLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSPathingLocationArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    BSPathingLocation* item = &static_cast<BSPathingLocation*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->BSPathingLocation_ctor_2();
        }
        ++item;
    }
}
}   // namespace f4m_140790710

// @f4 0x140790750
// BSTArray<BSPathingSolution,BSScrapArrayAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140790760 {
// One element of the array (0xB0 bytes). Its constructor clears a word at the start, stores
// 0x80000000 at +0x08, builds two empty sub-arrays and ends with a -1 float and a zero word.
struct ArrayElement {
    uint32_t unk00;    // +0x00
    uint32_t unk04;    // +0x04
    uint32_t unk08;    // +0x08
    uint32_t unk0C;    // +0x0C
    uint32_t unk10;    // +0x10
    uint32_t unk14;    // +0x14
    uint32_t unk18;    // +0x18
    uint32_t unk1C;    // +0x1C
    uint32_t unk20;    // +0x20
    uint32_t unk24;    // +0x24
    uint32_t unk28;    // +0x28
    uint32_t unk2C;    // +0x2C
    uint32_t unk30;    // +0x30
    uint32_t unk34;    // +0x34
    uint32_t unk38;    // +0x38
    uint32_t unk3C;    // +0x3C
    uint32_t unk40;    // +0x40
    uint32_t unk44;    // +0x44
    uint32_t unk48;    // +0x48
    uint32_t unk4C;    // +0x4C
    uint32_t unk50;    // +0x50
    uint32_t unk54;    // +0x54
    uint32_t unk58;    // +0x58
    uint32_t unk5C;    // +0x5C
    uint32_t unk60;    // +0x60
    uint32_t unk64;    // +0x64
    uint32_t unk68;    // +0x68
    uint32_t unk6C;    // +0x6C
    uint32_t unk70;    // +0x70
    uint32_t unk74;    // +0x74
    uint32_t unk78;    // +0x78
    uint32_t unk7C;    // +0x7C
    uint32_t unk80;    // +0x80
    uint32_t unk84;    // +0x84
    uint32_t unk88;    // +0x88
    uint32_t unk8C;    // +0x8C
    uint32_t unk90;    // +0x90
    uint32_t unk94;    // +0x94
    uint32_t unk98;    // +0x98
    uint32_t unk9C;    // +0x9C
    uint32_t unkA0;    // +0xA0
    uint32_t unkA4;    // +0xA4
    uint32_t unkA8;    // +0xA8
    uint32_t unkAC;    // +0xAC
};

// The dynamic array of elements: the heap allocator owns the block, the base holds the count.
// src: reasoned name (shared BSTArray heap allocator followed by the shared element count)
class ElementArray : public BSTArrayBase, public BSTArrayHeapAllocator
{
public:
    void BSTArray_ConstructDefaultItems(uint32_t start, uint32_t count);
};

void BSPathingSolution_ctor(ArrayElement* element);

// Default-constructs count elements of the block, starting at the given index.
void ElementArray::BSTArray_ConstructDefaultItems(uint32_t start, uint32_t count)
{
    ArrayElement* element = static_cast<ArrayElement*>(data) + start;
    if (count == 0)
        return;
    uint64_t remaining = count;
    do {
        if (element)
            BSPathingSolution_ctor(element);
        ++element;
    } while (--remaining);
}
}   // namespace f4m_140790760

// @f4 0x140790830
// BSTDerivedCreator<PathingRequestClosestGoal,BSPathingRequest>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140790840 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_140790840
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140790850
// BSTArray<BSPathingLocation,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140790860 {
// BSPathingLocation (48 bytes)
struct BSPathingLocation {
    // BSPathingLocation::~BSPathingLocation  // src: modding community (Buffout 4 PDB)
    void BSPathingLocation_dtor();

    uint8_t bytes[48];
};

// BSTArray<BSPathingLocation, BSTArrayHeapAllocator>
struct BSPathingLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingLocationArray::DestructItems(uint32_t start, uint32_t count)
{
    BSPathingLocation* item = &static_cast<BSPathingLocation*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->BSPathingLocation_dtor();
        ++item;
    }
}
}   // namespace f4m_140790860

// @f4 0x140790890
// BSTArray<BSPathingSolution,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1407908a0 {
void BSPathingSolution_dtor(void* element);

struct Element176_1407908a0
{
    uint8_t unk00[0xb0];
};

struct ElementOwner_1407908a0
{
    uint64_t unk00;
    Element176_1407908a0* elements;
};

void BSTArray_DestructItems(ElementOwner_1407908a0* owner, uint32_t index, uint32_t count)
{
    Element176_1407908a0* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSPathingSolution_dtor(element);
        ++element;
    }
}
}   // namespace f4m_1407908a0

// @f4 0x1407908e0
// BSTArray<BSPathingSolution,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1407908f0 {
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
    BSTArrayBase_InitialReserve(&base, functor, count, 176);
}
}   // namespace f4m_1407908f0

// @f4 0x1407909f0
// BSPathingStream::Trait<BSTArray<BSPathingLocation,BSTArrayHeapAllocator> >::Read   bspathingstreamhelper.h:239
namespace f4m_140790a00 {
// The object that reports the entry count.  src: reasoned name
struct CountSource {
    virtual void slot0();                     // +0x00
    virtual void slot1();                     // +0x08
    virtual void slot2();                     // +0x10
    virtual void slot3();                     // +0x18
    virtual void GetCount(uint32_t* pCount);  // +0x20
};

// One 0x30-byte entry.  src: reasoned name
struct Entry {
    uint8_t m_auData[0x30];
};

// The entry array: the data block at +0x00.  src: reasoned name
struct EntryArray {
    Entry* m_pData;   // +0x00
};

// Prepares the array for the requested entry count.  src: traced callee
extern "C" void BSTArray_SetSize(EntryArray* pArray, uint32_t uiCount);
// Builds one entry.  src: traced callee
extern "C" void BSPathingLocation_Read(Entry* pEntry, CountSource* pSource);

// Rebuilds every entry from the source.  src: reasoned name
bool BSPathingStream_Trait_Read(CountSource* pSource, EntryArray* pArray)
{
    uint32_t uiCount;
    pSource->GetCount(&uiCount);

    BSTArray_SetSize(pArray, uiCount);

    for (uint32_t i = 0; i < uiCount; ++i)
        BSPathingLocation_Read(&pArray->m_pData[i], pSource);

    return true;
}
}   // namespace f4m_140790a00

// @f4 0x140790ac0
// BSTArray<BSPathingLocation,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140790ad0 {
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
}   // namespace f4m_140790ad0

// @f4 0x140790b00
// BSTArray<BSPathingLocation,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140790b10 {
struct PathingLocation_140790b10
{
    char bytes[0x30];
};

void BSPathingLocation_dtor(PathingLocation_140790b10* item);
bool BSTArrayHeapAllocator_Allocate(void* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

class BSPathingLocationArray
{
public:
    bool BSTArray_SetSize(uint32_t newSize);
    void ConstructDefaultItems(uint32_t start, uint32_t count);
    void DestructItems(uint32_t start, uint32_t count);

    PathingLocation_140790b10* data;    // 0x00
    uint32_t capacity;                  // 0x08
    uint32_t pad0c;
    uint32_t size;                      // 0x10
};

bool BSPathingLocationArray::BSTArray_SetSize(uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0)
    {
        PathingLocation_140790b10* item = data;
        if (item)
        {
            if (size)
            {
                uint64_t n = size;
                do
                {
                    BSPathingLocation_dtor(item);
                    ++item;
                } while (--n);
            }
            size = 0;
        }
    }
    else if (newSize == size)
    {
        ok = true;
    }
    else
    {
        if (newSize > capacity)
        {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, newSize, 0x30);
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 0x30);
            if (ok)
                ConstructDefaultItems(size, newSize - size);
        }
        else if (newSize < size)
        {
            DestructItems(newSize, size - newSize);
        }
        else
        {
            ConstructDefaultItems(size, newSize - size);
        }
    }
    if (ok)
        size = newSize;
    return ok;
}
}   // namespace f4m_140790b10

// @f4 0x140790bf0
// BSPathingStream::Trait<BSTArray<BSPathingLocation,BSTArrayHeapAllocator> >::Write   bspathingstreamhelper.h:226
namespace f4m_140790c00 {
extern "C" void BSPathingLocation_Write(void* elem, void* dst);

uint8_t BSPathingStream_Trait_Write(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSPathingLocation_Write(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 48;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_140790c00

// @f4 0x142a65e90
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a65ea0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a65ea0

// @f4 0x142a65eb0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a65ec0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a65ec0

// @f4 0x142a65ed0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathBuilderClosestGoal''   pathingrequestclosestgoal.cpp:33
namespace f4m_142a65ee0 {
extern int icrc;
extern unsigned char DAT_145a074e8[];
void AutoRegisterPathBuilderFactory_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathBuilderClosestGoal();

void init_autoRegisterPathBuilderClosestGoal()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestClosestGoal", 0, 0);
    }
    AutoRegisterPathBuilderFactory_ctor(DAT_145a074e8, icrc);
    atexit_f(destroy_autoRegisterPathBuilderClosestGoal);
}
}   // namespace f4m_142a65ee0

// @f4 0x142a65f20
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestClosestGoal''   pathingrequestclosestgoal.cpp:30
namespace f4m_142a65f30 {
extern int icrc;
extern unsigned char DAT_145a074e0[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestClosestGoal();

void init_autoRegisterPathingRequestClosestGoal()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestClosestGoal", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a074e0, icrc);
    atexit_f(destroy_autoRegisterPathingRequestClosestGoal);
}
}   // namespace f4m_142a65f30

// @f4 0x142a65f70
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a65f80 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a65f80

// @f4 0x142a65f90
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a65fa0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a65fa0

// @f4 0x142a65fb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a65fc0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a65fc0

// @f4 0x142bbe340
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathBuilderClosestGoal''
namespace f4m_142bbe350 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a074e8;

void destroy_autoRegisterPathBuilderClosestGoal()
{
    DAT_145a074e8 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe350

// @f4 0x142bbe350
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestClosestGoal''
namespace f4m_142bbe360 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a074e0;

void destroy_autoRegisterPathingRequestClosestGoal()
{
    DAT_145a074e0 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe360
