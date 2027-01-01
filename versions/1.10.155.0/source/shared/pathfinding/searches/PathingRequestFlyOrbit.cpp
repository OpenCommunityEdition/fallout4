#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include <type_traits>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x140795a50
// PathingRequestFlyOrbit::PathingRequestFlyOrbit   pathingrequestflyorbit.cpp:25
namespace f4m_140795a60 {
// src: PC_PDB_2019 0x140795a60

class PathingRequestFly {
public:
    PathingRequestFly();
    virtual ~PathingRequestFly();

    char m_pad[0x158];
};

class PathingRequestFlyOrbit : public PathingRequestFly {
public:
    enum DIRECTION : int {
        kDirection_Default = 0,
    };

    PathingRequestFlyOrbit();

    float fRadius;
    DIRECTION eDirection;
};

PathingRequestFlyOrbit::PathingRequestFlyOrbit()
    : PathingRequestFly()
    , fRadius(0.0f)
    , eDirection(kDirection_Default) {}
}   // namespace f4m_140795a60

// @f4 0x140795a80
// PathingRequestFlyOrbit::PathingRequestFlyOrbit   pathingrequestflyorbit.cpp:34
namespace f4m_140795a90 {
struct PathingRequestFly
{
    const void* dispatch;
    std::aligned_storage<0x158, 8>::type flightState;
};

struct PathingRequestFlyOrbit : PathingRequestFly
{
    float radius;
    uint32_t orbitDirection;

    PathingRequestFlyOrbit* PathingRequestFlyOrbit_ctor(float orbitRadius, uint32_t direction);
};

extern const void* const DAT_142d00cd8[];
void PathingRequestFly_ctor(PathingRequestFly* request);

PathingRequestFlyOrbit* PathingRequestFlyOrbit::PathingRequestFlyOrbit_ctor(float orbitRadius, uint32_t direction)
{
    PathingRequestFly_ctor(this);
    dispatch = DAT_142d00cd8;
    radius = orbitRadius;
    orbitDirection = direction;
    return this;
}
}   // namespace f4m_140795a90

// @f4 0x140795ad0
// PathingRequestFlyOrbit::PathingRequestFlyOrbit   pathingrequestflyorbit.cpp:42
namespace f4m_140795ae0 {
// PathingRequestFlyOrbit_ctor_2: PathingRequestFlyOrbit copy constructor: copies the base request, then the
// orbit parameters.

class PathingRequestFlyOrbit
{
public:
    virtual ~PathingRequestFlyOrbit() {}

    PathingRequestFlyOrbit* PathingRequestFlyOrbit_ctor_2(const PathingRequestFlyOrbit& a_other);
    void PathingRequestFly_ctor_2(const PathingRequestFlyOrbit& a_other);

    unsigned char pad008[0x158];
    unsigned int orbitA;
    unsigned int orbitB;
};

PathingRequestFlyOrbit* PathingRequestFlyOrbit::PathingRequestFlyOrbit_ctor_2(const PathingRequestFlyOrbit& a_other)
{
    PathingRequestFly_ctor_2(a_other);
    this->PathingRequestFlyOrbit::~PathingRequestFlyOrbit();
    orbitA = a_other.orbitA;
    orbitB = a_other.orbitB;
    return this;
}
}   // namespace f4m_140795ae0

// @f4 0x140795b20
// PathingRequestFlyOrbit::operator=   pathingrequestflyorbit.cpp:47
namespace f4m_140795b30 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestFlyOrbit_op_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_140795b30

// @f4 0x140795b50
// PathingRequestFlyOrbit::CopyTo   pathingrequestflyorbit.cpp:56
namespace f4m_140795b60 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x160];
	unsigned int u160;
	unsigned int u164;
};

struct Arg1
{
	char pad00[0x160];
	unsigned int u160;
	unsigned int u164;
};

void PathingRequestFly_CopyTo();

void PathingRequestFlyOrbit_CopyTo(Object* apThis, Arg1* apArg1)
{
	apArg1->u160 = apThis->u160;
	apArg1->u164 = apThis->u164;
	PathingRequestFly_CopyTo();
}
}   // namespace f4m_140795b60

// @f4 0x140795b80
// PathingRequestFlyOrbit::GetType   pathingrequestflyorbit.cpp:65
namespace f4m_140795b90 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestFlyOrbit_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyOrbit", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140795b90

// @f4 0x140795bc0
// PathingRequestFlyOrbit::GetClassType   pathingrequestflyorbit.cpp:71
namespace f4m_140795bd0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestFlyOrbit_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyOrbit", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140795bd0

// @f4 0x140795c00
// PathingRequestFlyOrbit::Write   pathingrequestflyorbit.cpp:81
namespace f4m_140795c10 {
// The stream a pathing request writes itself to.
class BSPathingStreamWrite {
public:
    virtual ~BSPathingStreamWrite();
    virtual void WriteFloat(float value);
    virtual void WriteSlot2();
    virtual void WriteSlot3();
    virtual void WriteUInt32(uint32_t value);
};

void PathingRequestFly_Write(void* request, BSPathingStreamWrite* stream);

class PathingRequestFlyOrbit {
public:
    void SaveToStream(BSPathingStreamWrite* stream);

    uint8_t unknown000[0x160];
    float orbitRadius;
    uint32_t orbitDirection;
};

// src: RTTI (PathingRequestFlyOrbit, virtual function slot 3); reasoned name
void PathingRequestFlyOrbit::SaveToStream(BSPathingStreamWrite* stream)
{
    PathingRequestFly_Write(this, stream);
    stream->WriteFloat(orbitRadius);
    stream->WriteUInt32(orbitDirection);
}
}   // namespace f4m_140795c10

// @f4 0x140795c50
// PathingRequestFlyOrbit::Read   pathingrequestflyorbit.cpp:94
namespace f4m_140795c60 {
uint64_t PathingRequestFly_Read();
class DispatchInterface140795c60_22 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface140795c60_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint32_t PathingRequestFlyOrbit_Read(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    PathingRequestFly_Read();
    reinterpret_cast<DispatchInterface140795c60_22*>(arg2)->Invoke(arg1 + 0x160);
    outputValue1 = 0;
    reinterpret_cast<DispatchInterface140795c60_38*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value7 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x164) = value7;
    return value7;
}
}   // namespace f4m_140795c60

// @f4 0x140795ca0
// AutoRegisterCreator<PathingRequestFlyOrbit,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<PathingRequestFlyOrbit,BSTSmartPointerPathingFactoryManager<BSPathingRequest   bstcreatefactory.h:124
namespace f4m_140795cb0 {
struct PathingFactoryDispatch;
struct PathingFactoryTable;
struct FlyOrbitFactory;

struct PathingFactoryManager {
    void* dispatch;

    PathingFactoryTable& GetTable() {
        return *reinterpret_cast<PathingFactoryTable*>(this + 1);
    }
};

extern const PathingFactoryDispatch DAT_142d00d40;
extern const PathingFactoryDispatch DAT_142d00d60;
extern PathingFactoryManager* BSTSingletonImplicit_QInstance();
extern void BSTScatterTableBase_SetAtImpl(PathingFactoryTable* table, const uint32_t& key,
                        FlyOrbitFactory* const& factory);

struct FlyOrbitFactory {
    const PathingFactoryDispatch* dispatch;

    FlyOrbitFactory* AutoRegisterCreator_ctor(const uint32_t& key);
};

FlyOrbitFactory* FlyOrbitFactory::AutoRegisterCreator_ctor(const uint32_t& key) {
    dispatch = &DAT_142d00d40;
    FlyOrbitFactory* registeredFactory = this;
    BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance()->GetTable(), key, registeredFactory);
    dispatch = &DAT_142d00d60;
    return this;
}
}   // namespace f4m_140795cb0

// @f4 0x140795cf0
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyOrbit,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyOrbit   bstfactory.h:205
namespace f4m_140795d00 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlyOrbit;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyOrbit, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140795d00

// @f4 0x140795d40
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyOrbit,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyOrbit,BSPathingRequest,64>   bstpathingfactory.h:127
namespace f4m_140795d50 {
extern const uint8_t DAT_142d00d40;
extern const uint8_t DAT_142d00d80;

struct PathingFactory {
    const void* vtable;
};

struct PathingFactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct PathingFactoryInstance {
    uint64_t field_0;
    PathingFactoryManager manager;
};

PathingFactoryInstance* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt(PathingFactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   PathingFactory** owner, bool* inserted);
void BSTScatterTableBase_Rehash(PathingFactoryManager* manager);

// Registers the factory with the pathing factory manager, retrying until the registration is accepted.
PathingFactory* AutoRegisterSmartPtrDerivedPathingType_ctor(PathingFactory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    PathingFactory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d00d40;
    PathingFactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_142d00d80;
    return factory;
}
}   // namespace f4m_140795d50

// @f4 0x140795e60
// AutoRegisterCreator<PathingRequestFlyOrbit,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_140795e70 {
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
}   // namespace f4m_140795e70

// @f4 0x140795eb0
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyOrbit,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_140795ec0 {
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
}   // namespace f4m_140795ec0

// @f4 0x140795f00
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyOrbit,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_140795f10 {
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
}   // namespace f4m_140795f10

// @f4 0x140795f50
// BSTDerivedCreator<PathingRequestFlyOrbit,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_140795f60 {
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
//   BSTDerivedCreator<PathingRequestFlyOrbit, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestFlyOrbit_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace f4m_140795f60

// @f4 0x140795fa0
// PathingRequestFlyOrbit::`scalar deleting destructor'
namespace f4m_140795fb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestFlyOrbit_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_140795fb0

// @f4 0x140796000
// BSTDerivedCreator<PathingRequestFlyOrbit,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_140796010 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x158];
	unsigned __int64 u160;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d00cd8[];
void MemoryManager_UpdateInitState(void*, void*);
void PathingRequestFly_ctor(Result1*);

Result1* BSTDerivedCreator_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x168, 0, false));
	if (r1)
	{
	PathingRequestFly_ctor(r1);
	r1->u160 = 0;
	r1->pVtable = DAT_142d00cd8;
	return r1;
	}
	return r1;
}
}   // namespace f4m_140796010

// @f4 0x140796070
// BSTDerivedCreator<PathingRequestFlyOrbit,BSPathingRequest>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140796080 {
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
}   // namespace f4m_140796080
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x142a663b0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestFlyOrbit''   pathingrequestflyorbit.cpp:18
namespace f4m_142a663c0 {
extern int icrc;
extern unsigned char DAT_145a075b0[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestFlyOrbit();

void init_autoRegisterPathingRequestFlyOrbit()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyOrbit", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a075b0, icrc);
    atexit_f(destroy_autoRegisterPathingRequestFlyOrbit);
}
}   // namespace f4m_142a663c0

// @f4 0x142bbe560
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestFlyOrbit''
namespace f4m_142bbe570 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a075b0;

void destroy_autoRegisterPathingRequestFlyOrbit()
{
    DAT_145a075b0 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe570
