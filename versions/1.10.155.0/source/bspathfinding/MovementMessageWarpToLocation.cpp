#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>

// @f4 0x142535710
// MovementMessageWarpToLocation::MovementMessageWarpToLocation   movementmessagewarptolocation.cpp:32
namespace f4m_142535720 {
// src: PC_PDB_2019 0x142535720

// Stand-in for the base class (not in include/).
class MovementMessage {
public:
    MovementMessage() { m_field08 = 0; }

    int m_field08;
    int m_pad0C;
};

// Location is a BSPathingLocation member at +0x10 (its constructor is BSPathingLocation_ctor).
void BSPathingLocation_ctor(void *self);

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class MovementMessageWarpToLocation : public MovementMessage {
public:
    MovementMessageWarpToLocation();
    virtual void Unk0() {}

    unsigned char Location[0x30];
    float EulerAngles[3];
};

MovementMessageWarpToLocation::MovementMessageWarpToLocation()
{
    BSPathingLocation_ctor(Location);
    EulerAngles[0] = NiPoint3_ZERO;
    EulerAngles[1] = DAT_145c08da4;
    EulerAngles[2] = DAT_145c08da8;
}
}   // namespace f4m_142535720

// @f4 0x142535770
// MovementMessageWarpToLocation::MovementMessageWarpToLocation   movementmessagewarptolocation.cpp:43
namespace f4m_142535780 {
struct Header_142535780
{
    Header_142535780() throw() : unk08(0) {}
    uint32_t unk08;
    uint32_t pad0c;
};

class Member_FUN_142488de0
{
public:
    Member_FUN_142488de0() throw();
    char pad[0x30];
};

struct Vec3_142535780 { float x, y, z; };

// src: RTTI (class name)
class MovementMessageWarpToLocation : public Header_142535780
{
public:
    MovementMessageWarpToLocation(void* unused, const Vec3_142535780* pos) throw();
    virtual void v0();

    Member_FUN_142488de0 member;    // 0x10
    float x;                        // 0x40
    float y;
    float z;
};

MovementMessageWarpToLocation::MovementMessageWarpToLocation(void* unused, const Vec3_142535780* pos) throw()
{
    x = pos->x;
    y = pos->y;
    z = pos->z;
}
}   // namespace f4m_142535780

// @f4 0x1425357c0
// MovementMessageWarpToLocation::~MovementMessageWarpToLocation   movementmessagewarptolocation.cpp:49
namespace f4m_1425357d0 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* DAT_143032d58[];
void BSPathingLocation_dtor(void* apThis);
void MovementMessage_dtor(Object* apThis);

void MovementMessageWarpToLocation_dtor(Object* apThis)
{
	apThis->pVtable = DAT_143032d58;
	BSPathingLocation_dtor(&apThis->k10);
	MovementMessage_dtor(apThis);
}
}   // namespace f4m_1425357d0

// @f4 0x1425357f0
// MovementMessageWarpToLocation::GetType   movementmessagewarptolocation.cpp:56
namespace f4m_142535800 {
extern uint32_t icrc;
void BSCRC32_GenerateCRC(uint32_t* typeId, const char* name, uint32_t flags, uint32_t version);

uint32_t MovementMessageWarpToLocation_GetType()
{
    uint32_t typeId = icrc;
    if (typeId == 0) {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageWarpToLocation", 0, 0);
        typeId = icrc;
    }
    return typeId;
}
}   // namespace f4m_142535800

// @f4 0x142535830
// MovementMessageWarpToLocation::GetClassType   movementmessagewarptolocation.cpp:64
namespace f4m_142535840 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageWarpToLocation_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageWarpToLocation", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_142535840

// @f4 0x142535870
// MovementMessageWarpToLocation::Write   movementmessagewarptolocation.cpp:75
namespace f4m_142535880 {
uint64_t BSPathingLocation_Write(uint64_t);
class DispatchInterface142535880_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142535880_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142535880_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t MovementMessageWarpToLocation_Write(uint64_t arg1, uint64_t arg2)
{
    BSPathingLocation_Write((arg1 + 16));
    const float value3 = *reinterpret_cast<const float*>(arg1 + 0x40);
    reinterpret_cast<DispatchInterface142535880_24*>(arg2)->Invoke(value3);
    const float value6 = *reinterpret_cast<const float*>(arg1 + 0x44);
    reinterpret_cast<DispatchInterface142535880_32*>(arg2)->Invoke(value6);
    const float value9 = *reinterpret_cast<const float*>(arg1 + 0x48);
    return reinterpret_cast<DispatchInterface142535880_4a*>(arg2)->Invoke(value9);
}
}   // namespace f4m_142535880

// @f4 0x1425358d0
// MovementMessageWarpToLocation::Read   movementmessagewarptolocation.cpp:84
namespace f4m_1425358e0 {
uint64_t BSPathingLocation_Read(uint64_t);
class DispatchInterface1425358e0_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425358e0_30 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425358e0_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t MovementMessageWarpToLocation_Read(uint64_t arg1, uint64_t arg2)
{
    BSPathingLocation_Read((arg1 + 16));
    reinterpret_cast<DispatchInterface1425358e0_23*>(arg2)->Invoke(arg1 + 0x40);
    reinterpret_cast<DispatchInterface1425358e0_30*>(arg2)->Invoke(arg1 + 0x44);
    return reinterpret_cast<DispatchInterface1425358e0_47*>(arg2)->Invoke(arg1 + 0x48);
}
}   // namespace f4m_1425358e0

// @f4 0x142535930
// MovementMessageWarpToLocation::FixupNumericID   movementmessagewarptolocation.cpp:93
namespace f4m_142535940 {
class MovementMessageWarpToLocation;

void MovementMessageWarpToLocation_FixupNumericID(MovementMessageWarpToLocation*)
{
}
}   // namespace f4m_142535940

// @f4 0x142535940
// AutoRegisterCreator<MovementMessageWarpToLocation,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterCreator<MovementMessageWarpToLocation,BSTSmartPointerPathingFactoryManager<Mov   bstcreatefactory.h:124
namespace f4m_142535950 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageWarpToLocation;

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
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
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
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<MovementMessage>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementMessageWarpToLocation, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementMessageWarpToLocation, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >(key)
{
}
}   // namespace f4m_142535950

// @f4 0x142535990
// AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToLocation,MovementMessage>,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementMessageWa   bstfactory.h:205
namespace f4m_1425359a0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageWarpToLocation;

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
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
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
AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1425359a0

// @f4 0x1425359e0
// AutoRegisterPathing<MovementMessageWarpToLocation,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterPathing<MovementMessageWarpToLocation,BSTSmartPointerPathingFactoryManager<Mov   bstpathingfactory.h:116
namespace f4m_1425359f0 {
extern const uint8_t DAT_143032db8;
extern const uint8_t DAT_143032df8;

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
Factory* AutoRegisterPathing_ctor(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_143032db8;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_143032df8;
    return factory;
}
}   // namespace f4m_1425359f0

// @f4 0x142535af0
// AutoRegisterCreator<MovementMessageWarpToLocation,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_142535b00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142535b00

// @f4 0x142535b40
// AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToLocation,MovementMessage>,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_142535b50 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142535b50

// @f4 0x142535b90
// AutoRegisterPathing<MovementMessageWarpToLocation,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_142535ba0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterPathing_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterPathing_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142535ba0

// @f4 0x142535be0
// BSTDerivedCreator<MovementMessageWarpToLocation,MovementMessage>::`scalar deleting destructor'
namespace f4m_142535bf0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* BSTDerivedCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::BSTDerivedCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142535bf0

// @f4 0x142535c30
// MovementMessageWarpToLocation::`scalar deleting destructor'
namespace f4m_142535c40 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143032d58[];
void BSPathingLocation_dtor(void* ptr);
void MovementMessage_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MovementMessageWarpToLocation_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_143032d58;
    BSPathingLocation_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    MovementMessage_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142535c40

// @f4 0x142535ca0
// BSTDerivedCreator<MovementMessageWarpToLocation,MovementMessage>::Create   bstcreatefactory.h:110
namespace f4m_142535cb0 {
struct MsgWarp {
    void* vtable;
    uint32_t a;
    uint8_t pad_c[4];
    uint8_t sub[0x30];
    float x;
    float y;
    float z;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_143032d58[];
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void BSPathingLocation_ctor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, size_t, int, bool);

void* BSTDerivedCreator_Create()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MsgWarp* obj = (MsgWarp*)MemoryManager_Allocate(DAT_1438cc980, 0x50, 0, false);
    if (obj)
    {
        obj->a = 0;
        ((void**)obj)[0] = (void*)DAT_143032d58;
        BSPathingLocation_ctor(obj->sub);
        obj->x = NiPoint3_ZERO;
        obj->y = DAT_145c08da4;
        obj->z = DAT_145c08da8;
        return obj;
    }
    return obj;
}
}   // namespace f4m_142535cb0

// @f4 0x142535d30
// BSTDerivedCreator<MovementMessageWarpToLocation,MovementMessage>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_142535d40 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
class MovementMessage {
public:
    virtual ~MovementMessage();
};
#endif

void BSTDerivedCreator_Destroy(void*, MovementMessage* product)
{
    delete product;
}
}   // namespace f4m_142535d40
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142b3c4a0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessageWarpToLocation''   movementmessagewarptolocation.cpp:24
namespace f4m_142b3c4b0 {
extern int icrc;
extern unsigned char DAT_146594a70[];
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void AutoRegisterPathing_ctor(void*, int);
void atexit_f(void (*)());
void destroy_autoRegisterMovementMessageWarpToLocation();

void init_autoRegisterMovementMessageWarpToLocation()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageWarpToLocation", 0, 0);
    }
    AutoRegisterPathing_ctor(DAT_146594a70, icrc);
    atexit_f(destroy_autoRegisterMovementMessageWarpToLocation);
}
}   // namespace f4m_142b3c4b0

// @f4 0x142c03160
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessageWarpToLocation''
namespace f4m_142c03170 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594a70;

void destroy_autoRegisterMovementMessageWarpToLocation()
{
    DAT_146594a70 = &DAT_142d484d8;
}
}   // namespace f4m_142c03170
