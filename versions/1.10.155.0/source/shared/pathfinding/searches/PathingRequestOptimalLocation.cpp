#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x140797960
// PathingRequestOptimalLocation::PathingRequestOptimalLocation   pathingrequestoptimallocation.cpp:25
namespace f4m_140797970 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	unsigned int u14c;
};
extern void* DAT_142d01068[];
void PathingRequest_ctor(Object* apThis);

Object* PathingRequestOptimalLocation_ctor(Object* apThis)
{
	PathingRequest_ctor(apThis);
	apThis->pVtable = DAT_142d01068;
	apThis->u140 = 0x43000000;
	apThis->u144 = 0x45000000;
	apThis->u148 = 0x43000000;
	apThis->u14c = 0x45000000;
	return apThis;
}
}   // namespace f4m_140797970

// @f4 0x1407979b0
// PathingRequestOptimalLocation::PathingRequestOptimalLocation   pathingrequestoptimallocation.cpp:36
namespace f4m_1407979c0 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	unsigned int u14c;
};

struct Source
{
	char pad00[0x140];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	unsigned int u14c;
};

void PathingRequest_ctor_2(Object* apThis, Source* apOther);
extern void* DAT_142d01068[];

Object* PathingRequestOptimalLocation_ctor_2(Object* apThis, Source* apOther)
{
	PathingRequest_ctor_2(apThis, apOther);
	apThis->pVtable = DAT_142d01068;
	apThis->u140 = apOther->u140;
	apThis->u144 = apOther->u144;
	apThis->u148 = apOther->u148;
	apThis->u14c = apOther->u14c;
	return apThis;
}
}   // namespace f4m_1407979c0

// @f4 0x140797a20
// PathingRequestOptimalLocation::operator=   pathingrequestoptimallocation.cpp:46
namespace f4m_140797a30 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestOptimalLocation_op_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_140797a30

// @f4 0x140797a50
// PathingRequestOptimalLocation::CopyTo   pathingrequestoptimallocation.cpp:56
namespace f4m_140797a60 {
// The base of every pathing request (0x140 bytes; its fields are not known here).
struct PathingRequest
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void* unkB8;
	void* unkC0;
	void* unkC8;
	void* unkD0;
	void* unkD8;
	void* unkE0;
	void* unkE8;
	void* unkF0;
	void* unkF8;
	void* unk100;
	void* unk108;
	void* unk110;
	void* unk118;
	void* unk120;
	void* unk128;
	void* unk130;
	void* unk138;

	void BSPathingRequest_CopyTo(PathingRequest* a_target);
};

// A request for the best location near a target.
struct PathingRequestOptimalLocation : PathingRequest
{
	uint32_t unk140;  // 140
	uint32_t unk144;  // 144
	uint32_t unk148;  // 148
	uint32_t unk14C;  // 14C

	void PathingRequestOptimalLocation_CopyTo(PathingRequestOptimalLocation* a_target);
};

// Copies the request into a_target (virtual slot 2): the base part through the base's copy, then this class's fields.
void PathingRequestOptimalLocation::PathingRequestOptimalLocation_CopyTo(PathingRequestOptimalLocation* a_target)
{
	PathingRequest::BSPathingRequest_CopyTo(a_target);
	a_target->unk140 = unk140;
	a_target->unk144 = unk144;
	a_target->unk148 = unk148;
	a_target->unk14C = unk14C;
}
}   // namespace f4m_140797a60

// @f4 0x140797ab0
// PathingRequestOptimalLocation::GetType   pathingrequestoptimallocation.cpp:69
namespace f4m_140797ac0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestOptimalLocation_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestOptimalLocation", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140797ac0

// @f4 0x140797af0
// PathingRequestOptimalLocation::GetClassType   pathingrequestoptimallocation.cpp:76
namespace f4m_140797b00 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestOptimalLocation_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestOptimalLocation", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140797b00

// @f4 0x140797b30
// PathingRequestOptimalLocation::Write   pathingrequestoptimallocation.cpp:87
namespace f4m_140797b40 {
uint64_t PathingRequest_Write();
class DispatchInterface140797b40_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140797b40_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140797b40_45 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140797b40_60 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t PathingRequestOptimalLocation_Write(uint64_t arg1, uint64_t arg2)
{
    PathingRequest_Write();
    const float value3 = *reinterpret_cast<const float*>(arg1 + 0x140);
    reinterpret_cast<DispatchInterface140797b40_23*>(arg2)->Invoke(value3);
    const float value6 = *reinterpret_cast<const float*>(arg1 + 0x144);
    reinterpret_cast<DispatchInterface140797b40_34*>(arg2)->Invoke(value6);
    const float value9 = *reinterpret_cast<const float*>(arg1 + 0x148);
    reinterpret_cast<DispatchInterface140797b40_45*>(arg2)->Invoke(value9);
    const float value12 = *reinterpret_cast<const float*>(arg1 + 0x14c);
    return reinterpret_cast<DispatchInterface140797b40_60*>(arg2)->Invoke(value12);
}
}   // namespace f4m_140797b40

// @f4 0x140797ba0
// PathingRequestOptimalLocation::Read   pathingrequestoptimallocation.cpp:102
namespace f4m_140797bb0 {
uint64_t PathingRequest_Read();
class DispatchInterface140797bb0_22 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface140797bb0_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface140797bb0_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface140797bb0_5c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t PathingRequestOptimalLocation_Read(uint64_t arg1, uint64_t arg2)
{
    PathingRequest_Read();
    reinterpret_cast<DispatchInterface140797bb0_22*>(arg2)->Invoke(arg1 + 0x140);
    reinterpret_cast<DispatchInterface140797bb0_32*>(arg2)->Invoke(arg1 + 0x144);
    reinterpret_cast<DispatchInterface140797bb0_42*>(arg2)->Invoke(arg1 + 0x148);
    return reinterpret_cast<DispatchInterface140797bb0_5c*>(arg2)->Invoke(arg1 + 0x14c);
}
}   // namespace f4m_140797bb0

// @f4 0x140797c00
// AutoRegisterCreator<PathingRequestOptimalLocation,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<PathingRequestOptimalLocation,BSTSmartPointerPathingFactoryManager<BS   bstcreatefactory.h:124
namespace f4m_140797c10 {
struct PathingFactoryDispatch;
struct PathingFactoryTable;
struct OptimalLocationFactory;

struct PathingFactoryManager {
    void* dispatch;

    PathingFactoryTable& GetTable() {
        return *reinterpret_cast<PathingFactoryTable*>(this + 1);
    }
};

extern const PathingFactoryDispatch DAT_142d010d0;
extern const PathingFactoryDispatch DAT_142d010f0;
extern PathingFactoryManager* BSTSingletonImplicit_QInstance();
extern void BSTScatterTableBase_SetAtImpl(PathingFactoryTable* table, const uint32_t& key,
                        OptimalLocationFactory* const& factory);

struct OptimalLocationFactory {
    const PathingFactoryDispatch* dispatch;

    OptimalLocationFactory* AutoRegisterCreator_ctor(const uint32_t& key);
};

OptimalLocationFactory* OptimalLocationFactory::AutoRegisterCreator_ctor(const uint32_t& key) {
    dispatch = &DAT_142d010d0;
    OptimalLocationFactory* registeredFactory = this;
    BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance()->GetTable(), key, registeredFactory);
    dispatch = &DAT_142d010f0;
    return this;
}
}   // namespace f4m_140797c10

// @f4 0x140797c50
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestOptimalLocation,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterFactory<BSTDerivedCreator<PathingRequestO   bstfactory.h:205
namespace f4m_140797c60 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestOptimalLocation;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestOptimalLocation, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140797c60

// @f4 0x140797ca0
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestOptimalLocation,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType<PathingRequestOptimalLocation,BSPathingRequest,64>   bstpathingfactory.h:127
namespace f4m_140797cb0 {
extern const uint8_t DAT_142d010d0;
extern const uint8_t DAT_142d01110;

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
    factory->vtable = &DAT_142d010d0;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_142d01110;
    return factory;
}
}   // namespace f4m_140797cb0

// @f4 0x140797db0
// AutoRegisterCreator<PathingRequestOptimalLocation,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_140797dc0 {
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
}   // namespace f4m_140797dc0

// @f4 0x140797e00
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestOptimalLocation,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_140797e10 {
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
}   // namespace f4m_140797e10

// @f4 0x140797e50
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestOptimalLocation,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_140797e60 {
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
}   // namespace f4m_140797e60

// @f4 0x140797ea0
// BSTDerivedCreator<PathingRequestOptimalLocation,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_140797eb0 {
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
//   BSTDerivedCreator<PathingRequestOptimalLocation, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestOptimalLocation_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace f4m_140797eb0

// @f4 0x140797ef0
// PathingRequestOptimalLocation::`scalar deleting destructor'
namespace f4m_140797f00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestOptimalLocation_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_140797f00

// @f4 0x140797f50
// BSTDerivedCreator<PathingRequestOptimalLocation,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_140797f60 {
extern uint8_t DAT_142d01068[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void PathingRequest_ctor(uint64_t);

uint64_t * BSTDerivedCreator_Create(void)

{
  uint64_t *destination1;
  
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(0x150),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    PathingRequest_ctor((uint64_t)(destination1));
    *(uint32_t *)(destination1 + 0x28) = 0x43000000;
    *destination1 = (uint64_t)DAT_142d01068;
    *(uint32_t *)((int64_t)destination1 + 0x144) = 0x45000000;
    *(uint32_t *)(destination1 + 0x29) = 0x43000000;
    *(uint32_t *)((int64_t)destination1 + 0x14c) = 0x45000000;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_140797f60

// @f4 0x140797fe0
// BSTDerivedCreator<PathingRequestOptimalLocation,BSPathingRequest>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140797ff0 {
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
}   // namespace f4m_140797ff0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140798000
// PathingRequestOptimalLocation::GetAbsoluteMaxDistance   pathingrequestoptimallocation.h:40
namespace f4m_140798010 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x14C.
float PathingRequestOptimalLocation_GetAbsoluteMaxDistance(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x14C);
}
}   // namespace f4m_140798010

// @f4 0x140798010
// PathingRequestOptimalLocation::GetAbsoluteMinDistance   pathingrequestoptimallocation.h:39
namespace f4m_140798020 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x148.
float PathingRequestOptimalLocation_GetAbsoluteMinDistance(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x148);
}
}   // namespace f4m_140798020

// @f4 0x140798020
// PathingRequestOptimalLocation::GetMaxDistance   pathingrequestoptimallocation.h:38
namespace f4m_140798030 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x144.
float PathingRequestOptimalLocation_GetMaxDistance(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x144);
}
}   // namespace f4m_140798030

// @f4 0x140798030
// PathingRequestOptimalLocation::GetMinDistance   pathingrequestoptimallocation.h:37
namespace f4m_140798040 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x140.
float PathingRequestOptimalLocation_GetMinDistance(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x140);
}
}   // namespace f4m_140798040

// @f4 0x140798040
// PathingRequestOptimalLocation::SetAbsoluteMaxDistance   pathingrequestoptimallocation.h:34
namespace f4m_140798050 {
void PathingRequestOptimalLocation_SetAbsoluteMaxDistance(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x14c) = value;
}
}   // namespace f4m_140798050

// @f4 0x140798050
// PathingRequestOptimalLocation::SetAbsoluteMinDistance   pathingrequestoptimallocation.h:33
namespace f4m_140798060 {
void PathingRequestOptimalLocation_SetAbsoluteMinDistance(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x148) = value;
}
}   // namespace f4m_140798060

// @f4 0x140798060
// PathingRequestOptimalLocation::SetMaxDistance   pathingrequestoptimallocation.h:32
namespace f4m_140798070 {
void PathingRequestOptimalLocation_SetMaxDistance(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x144) = value;
}
}   // namespace f4m_140798070

// @f4 0x140798070
// PathingRequestOptimalLocation::SetMinDistance   pathingrequestoptimallocation.h:31
namespace f4m_140798080 {
void PathingRequestOptimalLocation_SetMinDistance(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x140) = value;
}
}   // namespace f4m_140798080

// @f4 0x142a664f0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestOptimalLocation''   pathingrequestoptimallocation.cpp:19
namespace f4m_142a66500 {
extern int icrc;
extern unsigned char DAT_145a075f0[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestOptimalLocation();

void init_autoRegisterPathingRequestOptimalLocation()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestOptimalLocation", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a075f0, icrc);
    atexit_f(destroy_autoRegisterPathingRequestOptimalLocation);
}
}   // namespace f4m_142a66500

// @f4 0x142bbe5a0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestOptimalLocation''
namespace f4m_142bbe5b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a075f0;

void destroy_autoRegisterPathingRequestOptimalLocation()
{
    DAT_145a075f0 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe5b0
