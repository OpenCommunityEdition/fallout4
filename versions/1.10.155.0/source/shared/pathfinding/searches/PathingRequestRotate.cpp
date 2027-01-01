#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140798080
// PathingRequestRotate::PathingRequestRotate   pathingrequestrotate.cpp:24
namespace f4m_140798090 {
// Constructs the base request.  src: reasoned name
extern "C" void* PathingRequest_ctor(void* aSelf);

// The PathingRequestRotate virtual table.  src: symbol map
extern "C" char DAT_142d01158[];

// The object being constructed.  src: reasoned name
struct Self
{
    void* m_pVtbl;              // 0x00
    char pad008[0xd0];
    unsigned int m_uFlagsD8;    // 0xD8
};

// Constructs the rotate pathing request.  src: reasoned name
Self* PathingRequestRotate_ctor(Self* self)
{
    PathingRequest_ctor(self);
    void** pVtbl = &self->m_pVtbl;
    *pVtbl = DAT_142d01158;
    self->m_uFlagsD8 |= 0x200;
    return self;
}
}   // namespace f4m_140798090

// @f4 0x1407980c0
// PathingRequestRotate::PathingRequestRotate   pathingrequestrotate.cpp:39
namespace f4m_1407980d0 {
extern "C" void PathingRequest_ctor(void* self, void* arg);
extern "C" void BSPathingGoal_SetFaceTarget(void* self, void* arg);
extern "C" void* DAT_142d01158;

extern "C" void* PathingRequestRotate_ctor_2(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    PathingRequest_ctor(self, arg);
    *reinterpret_cast<void**>(p) = &DAT_142d01158;
    BSPathingGoal_SetFaceTarget(p + 0x48, arg);
    return self;
}
}   // namespace f4m_1407980d0

// @f4 0x140798100
// PathingRequestRotate::PathingRequestRotate   pathingrequestrotate.cpp:31
namespace f4m_140798110 {
extern char DAT_142d01158;

struct VtableObject {
    void* vtable;
};

void PathingRequest_ctor_2(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PathingRequestRotate_ctor_3(VtableObject* object)
{
    PathingRequest_ctor_2(object);
    object->vtable = &DAT_142d01158;
    return object;
}
}   // namespace f4m_140798110

// @f4 0x140798130
// PathingRequestRotate::GetType   pathingrequestrotate.cpp:46
namespace f4m_140798140 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestRotate_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestRotate", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140798140

// @f4 0x140798170
// PathingRequestRotate::GetClassType   pathingrequestrotate.cpp:53
namespace f4m_140798180 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestRotate_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestRotate", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140798180

// @f4 0x1407981b0
// AutoRegisterCreator<PathingRequestRotate,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<PathingRequestRotate,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64>   bstcreatefactory.h:124
namespace f4m_1407981c0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestRotate;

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
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestRotate, BSPathingRequest > {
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
class AutoRegisterCreator<PathingRequestRotate, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestRotate, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_1407981c0

// @f4 0x140798200
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate,BSP   bstfactory.h:205
namespace f4m_140798210 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestRotate;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140798210

// @f4 0x140798250
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestRotate,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType<PathingRequestRotate,BSPathingRequest,64>   bstpathingfactory.h:127
namespace f4m_140798260 {
extern const uint8_t DAT_142d011c0;
extern const uint8_t DAT_142d01200;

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
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d011c0;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_142d01200;
    return factory;
}
}   // namespace f4m_140798260

// @f4 0x140798370
// AutoRegisterCreator<PathingRequestRotate,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_140798380 {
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
}   // namespace f4m_140798380

// @f4 0x1407983c0
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_1407983d0 {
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
}   // namespace f4m_1407983d0

// @f4 0x140798410
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestRotate,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_140798420 {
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
}   // namespace f4m_140798420

// @f4 0x140798460
// BSTDerivedCreator<PathingRequestRotate,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_140798470 {
class BSPathingRequest;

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
//   BSTDerivedCreator<PathingRequestRotate, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestRotate_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140798470

// @f4 0x1407984b0
// PathingRequestRotate::`scalar deleting destructor'
namespace f4m_1407984c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestRotate_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1407984c0

// @f4 0x140798510
// BSTDerivedCreator<PathingRequestRotate,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_140798520 {
// src: PC_PDB_2019 0x140798520 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d01158[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void PathingRequest_ctor(uint8_t*);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

uint8_t* BSTDerivedCreator_Create(uint8_t* self)
{
    uint8_t* r0;
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
    }
    r0 = MemoryManager_Allocate(DAT_1438cc980, (uint64_t)0x140, 0, false);
    if (((uint64_t)r0 != (uint64_t)0)) {
        PathingRequest_ctor(r0);
        *(uint64_t*)(r0) = (uint64_t)DAT_142d01158;
        *(uint32_t*)(r0 + 0xd8) = (((uint32_t*)(r0 + 0xd8))[0] | 0x200);
        return r0;
    } else {
        return 0;
    }
}
}   // namespace f4m_140798520

// @f4 0x140798580
// BSTDerivedCreator<PathingRequestRotate,BSPathingRequest>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140798590 {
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
}   // namespace f4m_140798590
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1407985a0
// BSPathingActorAttributes::SetSkipRepathRestrictions   bspathingactorattributes.h:186
namespace f4m_1407985b0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt18Mask200(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[6] |= 0x200;
    } else {
        fields[6] &= ~0x200;
    }
}
}   // namespace f4m_1407985b0

// @f4 0x1407985c0
// BSPathingRequest::SetSkipRepathRestrictions   bspathingrequest.h:319
namespace f4m_1407985d0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAtD8Mask200(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[54] |= 0x200;
    } else {
        fields[54] &= ~0x200;
    }
}
}   // namespace f4m_1407985d0

// @f4 0x142a66540
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestRotate''   pathingrequestrotate.cpp:18
namespace f4m_142a66550 {
extern int icrc;
extern unsigned char DAT_145a07600[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestRotate();

void init_autoRegisterPathingRequestRotate()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestRotate", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a07600, icrc);
    atexit_f(destroy_autoRegisterPathingRequestRotate);
}
}   // namespace f4m_142a66550

// @f4 0x142bbe5b0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestRotate''
namespace f4m_142bbe5c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07600;

void destroy_autoRegisterPathingRequestRotate()
{
    DAT_145a07600 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe5c0
