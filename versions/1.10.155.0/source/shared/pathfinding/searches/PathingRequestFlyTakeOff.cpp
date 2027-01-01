#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140796090
// PathingRequestFlyTakeOff::PathingRequestFlyTakeOff   pathingrequestflytakeoff.cpp:23
namespace f4m_1407960a0 {
extern char DAT_142d00db8;

struct VtableObject {
    void* vtable;
};

void PathingRequestFly_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PathingRequestFlyTakeOff_ctor(VtableObject* object)
{
    PathingRequestFly_ctor(object);
    object->vtable = &DAT_142d00db8;
    return object;
}
}   // namespace f4m_1407960a0

// @f4 0x1407960c0
// PathingRequestFlyTakeOff::PathingRequestFlyTakeOff   pathingrequestflytakeoff.cpp:29
namespace f4m_1407960d0 {
extern char DAT_142d00db8;

struct VtableObject {
    void* vtable;
};

void PathingRequestFly_ctor_2(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PathingRequestFlyTakeOff_ctor_2(VtableObject* object)
{
    PathingRequestFly_ctor_2(object);
    object->vtable = &DAT_142d00db8;
    return object;
}
}   // namespace f4m_1407960d0

// @f4 0x1407960f0
// PathingRequestFlyTakeOff::operator=   pathingrequestflytakeoff.cpp:34
namespace f4m_140796100 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestFlyTakeOff_op_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_140796100

// @f4 0x140796120
// PathingRequestFlyTakeOff::CopyTo   pathingrequestflytakeoff.cpp:42
namespace f4m_140796130 {
void PathingRequestFly_CopyTo();

void PathingRequestFlyTakeOff_CopyTo(void)
{
    PathingRequestFly_CopyTo();
    return;
}
}   // namespace f4m_140796130

// @f4 0x140796130
// PathingRequestFlyTakeOff::GetType   pathingrequestflytakeoff.cpp:49
namespace f4m_140796140 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestFlyTakeOff_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyTakeOff", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140796140

// @f4 0x140796170
// PathingRequestFlyTakeOff::GetClassType   pathingrequestflytakeoff.cpp:55
namespace f4m_140796180 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestFlyTakeOff_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyTakeOff", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140796180

// @f4 0x1407961b0
// PathingRequestFlyTakeOff::Write   pathingrequestflytakeoff.cpp:65
namespace f4m_1407961c0 {
void PathingRequestFly_Write();

void PathingRequestFlyTakeOff_Write(void)
{
    PathingRequestFly_Write();
    return;
}
}   // namespace f4m_1407961c0

// @f4 0x1407961c0
// PathingRequestFlyTakeOff::Read   pathingrequestflytakeoff.cpp:72
namespace f4m_1407961d0 {
void PathingRequestFly_Read();

void PathingRequestFlyTakeOff_Read(void)
{
    PathingRequestFly_Read();
    return;
}
}   // namespace f4m_1407961d0

// @f4 0x1407961d0
// AutoRegisterCreator<PathingRequestFlyTakeOff,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<PathingRequestFlyTakeOff,BSTSmartPointerPathingFactoryManager<BSPathingReq   bstcreatefactory.h:124
namespace f4m_1407961e0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlyTakeOff;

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

template <>
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<PathingRequestFlyTakeOff, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestFlyTakeOff, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_1407961e0

// @f4 0x140796220
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTak   bstfactory.h:205
namespace f4m_140796230 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlyTakeOff;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140796230

// @f4 0x140796270
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyTakeOff,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyTakeOff,BSPathingRequest,64>   bstpathingfactory.h:127
namespace f4m_140796280 {
struct PathRequestCreator
{
    const void* const* dispatch;
};

struct FactoryEntry
{
    uint32_t typeId;
    PathRequestCreator* creator;
    FactoryEntry* next;
};

struct FactoryTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    FactoryEntry* endOfChain;
    FactoryEntry inlineEntries[64];
    FactoryEntry* entries;
};

struct FactoryManager
{
    uint64_t field00;
    FactoryTable table;
};

struct InsertionPolicy {};

extern const void* const DAT_142d00e20[];
extern const void* const DAT_142d00e60[];

FactoryManager* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t typeId, uint32_t seed);
bool BSTScatterTableKernel_SetAt(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
                   const uint32_t* typeId, PathRequestCreator* const* creator,
                   const InsertionPolicy* policy);
void BSTScatterTableBase_Rehash(FactoryTable* table);

PathRequestCreator* AutoRegisterSmartPtrDerivedPathingType_ctor(PathRequestCreator* factory, uint32_t typeId)
{
    factory->dispatch = DAT_142d00e20;
    PathRequestCreator* creator = factory;
    const uint32_t requestedType = typeId;
    FactoryTable& table = BSTSingletonImplicit_QInstance()->table;

    uint32_t computedHash;
    BSCRC32_GenerateCRC_2(&computedHash, requestedType, 0);
    const uint32_t hash = computedHash;
    InsertionPolicy policy;
    while (!BSTScatterTableKernel_SetAt(&table, table.entries, hash, &typeId, &creator, &policy))
        BSTScatterTableBase_Rehash(&table);

    factory->dispatch = DAT_142d00e60;
    return factory;
}
}   // namespace f4m_140796280

// @f4 0x140796390
// AutoRegisterCreator<PathingRequestFlyTakeOff,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_1407963a0 {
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
}   // namespace f4m_1407963a0

// @f4 0x1407963e0
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_1407963f0 {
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
}   // namespace f4m_1407963f0

// @f4 0x140796430
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyTakeOff,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_140796440 {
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
}   // namespace f4m_140796440

// @f4 0x140796480
// BSTDerivedCreator<PathingRequestFlyTakeOff,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_140796490 {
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
//   BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestFlyTakeOff_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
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
}   // namespace f4m_140796490

// @f4 0x1407964d0
// PathingRequestFlyTakeOff::`scalar deleting destructor'
namespace f4m_1407964e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestFlyTakeOff_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PathingRequest_dtor(apArg1, apArg2);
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
}   // namespace f4m_1407964e0

// @f4 0x140796530
// BSTDerivedCreator<PathingRequestFlyTakeOff,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_140796540 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d00db8[];
void MemoryManager_UpdateInitState(void*, void*);
void PathingRequestFly_ctor(Result1*);

Result1* BSTDerivedCreator_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x160, 0, false));
	if (r1)
	{
	PathingRequestFly_ctor(r1);
	r1->pVtable = DAT_142d00db8;
	return r1;
	}
	return r1;
}
}   // namespace f4m_140796540

// @f4 0x1407965a0
// BSTDerivedCreator<PathingRequestFlyTakeOff,BSPathingRequest>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_1407965b0 {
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
}   // namespace f4m_1407965b0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x142a66400
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestFlyTakeOff''   pathingrequestflytakeoff.cpp:18
namespace f4m_142a66410 {
extern int icrc;
extern unsigned char DAT_145a075c0[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestFlyTakeOff();

void init_autoRegisterPathingRequestFlyTakeOff()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyTakeOff", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a075c0, icrc);
    atexit_f(destroy_autoRegisterPathingRequestFlyTakeOff);
}
}   // namespace f4m_142a66410

// @f4 0x142bbe570
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestFlyTakeOff''
namespace f4m_142bbe580 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a075c0;

void destroy_autoRegisterPathingRequestFlyTakeOff()
{
    DAT_145a075c0 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe580
