#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>

// @f4 0x14078e7f0
// PathingRequestClosePoint::GetType   pathingrequestclosepoint.cpp:83
namespace f4m_14078e800 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestClosePoint_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestClosePoint", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_14078e800

// @f4 0x14078e870
// PathingRequestClosePoint::Write   pathingrequestclosepoint.cpp:101
namespace f4m_14078e880 {
uint64_t PathingRequest_Write();
class DispatchInterface14078e880_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface14078e880_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface14078e880_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface14078e880_54 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t BSPathingLocation_Write(uint64_t, uint64_t);
class DispatchInterface14078e880_73 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface14078e880_8d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t PathingRequestClosePoint_Write(uint64_t arg1, uint64_t arg2)
{
    PathingRequest_Write();
    const float value3 = *reinterpret_cast<const float*>(arg1 + 0x178);
    reinterpret_cast<DispatchInterface14078e880_23*>(arg2)->Invoke(value3);
    const float value6 = *reinterpret_cast<const float*>(arg1 + 0x17c);
    reinterpret_cast<DispatchInterface14078e880_34*>(arg2)->Invoke(value6);
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>(arg1 + 0x180);
    reinterpret_cast<DispatchInterface14078e880_44*>(arg2)->Invoke(static_cast<uint32_t>(value9));
    const uint8_t value12 = *reinterpret_cast<const uint8_t*>(arg1 + 0x181);
    reinterpret_cast<DispatchInterface14078e880_54*>(arg2)->Invoke(static_cast<uint32_t>(value12));
    BSPathingLocation_Write(arg1 + 0x148, arg2);
    const uint8_t value16 = *reinterpret_cast<const uint8_t*>(arg1 + 0x182);
    reinterpret_cast<DispatchInterface14078e880_73*>(arg2)->Invoke(static_cast<uint32_t>(value16));
    const uint8_t value19 = *reinterpret_cast<const uint8_t*>(arg1 + 0x183);
    return reinterpret_cast<DispatchInterface14078e880_8d*>(arg2)->Invoke(static_cast<uint32_t>(value19));
}
}   // namespace f4m_14078e880

// @f4 0x14078e910
// PathingRequestClosePoint::Read   pathingrequestclosepoint.cpp:119
namespace f4m_14078e920 {
class Arg1;
struct Object;
class Type2_140;

class Arg1
{

public:
	virtual void V0();
	virtual void V1(void*);
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10(void*);
};

struct Member148_Object
{
	char data[0x30];
};

struct Member178_Object
{
	char data[0x4];
};

struct Member17c_Object
{
	char data[0x4];
};

struct Member180_Object
{
	char data[0x1];
};

struct Member181_Object
{
	char data[0x1];
};

struct Member182_Object
{
	char data[0x1];
};

struct Member183_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x140];
	Type2_140* p140;
	Member148_Object k148;
	Member178_Object k178;
	Member17c_Object k17c;
	Member180_Object k180;
	Member181_Object k181;
	Member182_Object k182;
	Member183_Object k183;
};

class Type2_140
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

void PathingRequest_Read();
void BSPathingLocation_Read(void*, Arg1*);

void PathingRequestClosePoint_Read(Object* apThis, Arg1* apArg1)
{
	PathingRequest_Read();
	Type2_140* v0 = apThis->p140;
	if (v0)
	{
	apThis->p140 = 0;
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	apArg1->V1(&apThis->k178);
	apArg1->V1(&apThis->k17c);
	apArg1->V10(&apThis->k180);
	apArg1->V10(&apThis->k181);
	BSPathingLocation_Read(&apThis->k148, apArg1);
	apArg1->V10(&apThis->k182);
	apArg1->V10(&apThis->k183);
}
}   // namespace f4m_14078e920

// @f4 0x14078e9d0
// AutoRegisterCreator<PathingRequestClosePoint,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<PathingRequestClosePoint,BSTSmartPointerPathingFactoryManager<BSPathingReq   bstcreatefactory.h:124
namespace f4m_14078e9e0 {
class PathingRequestClosePoint;
class BSPathingRequest;

template<class Goal, class Search> class CombatPathingRequestGeneric;
template<class Derived, class Base> struct BSTDerivedCreator;

struct CreatorTable {};
struct PathingFactoryManager
{
    void* dispatch;
    CreatorTable creators;
};

template<class Request, unsigned Capacity> class BSTSmartPointerPathingFactoryManager;

PathingFactoryManager* BSTSingletonImplicit_QInstance();

template<class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual BSPathingRequest* Create();

    explicit AutoRegisterFactory(const uint32_t& type)
    {
        AutoRegisterFactory* factory = this;
        BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance()->creators, &type, &factory);
    }

private:
    friend void BSTScatterTableBase_SetAtImpl(CreatorTable*, const uint32_t*, AutoRegisterFactory**);
};

template<class Request, class Manager>
struct AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Request, BSPathingRequest>, Manager>
{
    typedef AutoRegisterFactory<BSTDerivedCreator<Request, BSPathingRequest>, Manager> Base;
public:
    virtual BSPathingRequest* Create();
    explicit AutoRegisterCreator(const uint32_t& type) : Base(type) {}
};

typedef BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64> PathingManager;
typedef AutoRegisterCreator<PathingRequestClosePoint, PathingManager> ClosePointCreator;

ClosePointCreator* AutoRegisterCreator_ctor(ClosePointCreator* creator, const uint32_t& type)
{
    creator->ClosePointCreator::AutoRegisterCreator(type);
    return creator;
}
}   // namespace f4m_14078e9e0

// @f4 0x14078ea20
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestClosePoint,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterFactory<BSTDerivedCreator<PathingRequestCloseP   bstfactory.h:205
namespace f4m_14078ea30 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestClosePoint;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestClosePoint, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_14078ea30

// @f4 0x14078ea70
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestClosePoint,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType<PathingRequestClosePoint,BSPathingRequest,64>   bstpathingfactory.h:127
namespace f4m_14078ea80 {
extern const uint8_t DAT_142d004a0;
extern const uint8_t DAT_142d004e0;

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
    factory->vtable = &DAT_142d004a0;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_142d004e0;
    return factory;
}
}   // namespace f4m_14078ea80

// @f4 0x14078ec80
// AutoRegisterCreator<PathingRequestClosePoint,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_14078ec90 {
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
}   // namespace f4m_14078ec90

// @f4 0x14078ecd0
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestClosePoint,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_14078ece0 {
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
}   // namespace f4m_14078ece0

// @f4 0x14078ed20
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestClosePoint,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_14078ed30 {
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
}   // namespace f4m_14078ed30

// @f4 0x14078ed70
// BSTDerivedCreator<PathingRequestClosePoint,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_14078ed80 {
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
//   BSTDerivedCreator<PathingRequestClosePoint, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestClosePoint_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace f4m_14078ed80

// @f4 0x142a65e40
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestClosePoint''   pathingrequestclosepoint.cpp:19
namespace f4m_142a65e50 {
extern int icrc;
extern unsigned char DAT_145a074b8[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestClosePoint();

void init_autoRegisterPathingRequestClosePoint()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestClosePoint", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a074b8, icrc);
    atexit_f(destroy_autoRegisterPathingRequestClosePoint);
}
}   // namespace f4m_142a65e50

// @f4 0x142bbe330
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestClosePoint''
namespace f4m_142bbe340 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a074b8;

void destroy_autoRegisterPathingRequestClosePoint()
{
    DAT_145a074b8 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe340
