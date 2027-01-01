#include "f4_common.h"
#include <intrin.h>

// @f4 0x142547a20
// MovementHandlerAgentSpeedPassThrough::MovementHandlerAgentSpeedPassThrough   movementhandleragentspeedpassthrough.cpp:24
namespace f4m_142547a30 {
extern void* DAT_143034738[];
extern void* DAT_1430347b0[];
void MovementHandlerAgent_ctor(void* apThis);

void** MovementHandlerAgentSpeedPassThrough_ctor(void** apThis)
{
	MovementHandlerAgent_ctor(apThis);
	apThis[0] = DAT_143034738;
	apThis[3] = DAT_1430347b0;
	return apThis;
}
}   // namespace f4m_142547a30

// @f4 0x142547a60
// MovementHandlerAgentSpeedPassThrough::GetAgentType   movementhandleragentspeedpassthrough.cpp:31
namespace f4m_142547a70 {
extern int DAT_146594dc0;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentSpeedPassThrough_GetAgentType()
{
    if ((DAT_146594dc0 & 1) == 0)
    {
        DAT_146594dc0 = DAT_146594dc0 | 1;
        BSFixedString_ctor(typeString_f, "Speed Pass Through");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_142547a70

// @f4 0x142547ac0
// MovementHandlerAgentSpeedPassThrough::QClassAgentType   movementhandleragentspeedpassthrough.cpp:39
namespace f4m_142547ad0 {
extern int DAT_146594dc0;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentSpeedPassThrough_QClassAgentType()
{
    if ((DAT_146594dc0 & 1) == 0)
    {
        DAT_146594dc0 = DAT_146594dc0 | 1;
        BSFixedString_ctor(typeString_f, "Speed Pass Through");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_142547ad0

// @f4 0x142547b20
// MovementHandlerAgentSpeedPassThrough::GetAgentSaveType   movementhandleragentspeedpassthrough.cpp:48
namespace f4m_142547b30 {
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentSpeedPassThrough_GetAgentSaveType() { return 7; }
}   // namespace f4m_142547b30

// @f4 0x142547b30
// MovementHandlerAgentSpeedPassThrough::QClassAgentSaveType   movementhandleragentspeedpassthrough.cpp:56
namespace f4m_142547b40 {
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentSpeedPassThrough_QClassAgentSaveType() { return 7; }
}   // namespace f4m_142547b40

// @f4 0x142547b40
// MovementHandlerAgentSpeedPassThrough::UpdateSmallDelta   movementhandleragentspeedpassthrough.cpp:65
namespace f4m_142547b50 {
class MovementHandlerAgentSpeedPassThrough;

// src: RTTI (slot 2 of MovementHandlerAgentSpeedPassThrough's vtable); the function's name is not known. Copies the
// 32-bit value at +0x90 of the context's first record into +0x20 of its second record.
void MovementHandlerAgentSpeedPassThrough_UpdateSmallDelta(MovementHandlerAgentSpeedPassThrough* object, char** context)
{
    *reinterpret_cast<unsigned int*>(context[1] + 0x20) = *reinterpret_cast<unsigned int*>(context[0] + 0x90);
}
}   // namespace f4m_142547b50

// @f4 0x142547b60
// MovementHandlerAgentSpeedPassThrough::UpdateLargeDelta   movementhandleragentspeedpassthrough.cpp:73
namespace f4m_142547b70 {
class MovementHandlerAgentSpeedPassThrough;

void MovementHandlerAgentSpeedPassThrough_UpdateLargeDelta(MovementHandlerAgentSpeedPassThrough*)
{
}
}   // namespace f4m_142547b70

// @f4 0x142547b70
// AutoRegisterCreator<MovementHandlerAgentSpeedPassThrough,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementHandlerAgentSpeedPassThrough,BSTCreateFactoryManager<BSF   bstcreatefactory.h:124
namespace f4m_142547b80 {
class BSFixedString;

// Name-to-creator map of the movement agent factory manager.
struct MovementAgentCreatorMap
{
    void BSTScatterTableBase_SetAtImpl(const BSFixedString& name, const void* const& creator);
};

// BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>.
struct MovementAgentFactoryManager
{
    const void* const* vtable;         // 00
    MovementAgentCreatorMap creators;  // 08
};

MovementAgentFactoryManager* BSTSingletonImplicit_QInstance();

// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough, MovementAgent>, ...> vtable.
extern const void* DAT_1430347f8[];
// AutoRegisterCreator<MovementHandlerAgentSpeedPassThrough, ...> vtable.
extern const void* DAT_143034818[];

// Registers the MovementHandlerAgentSpeedPassThrough creator under its name.
const void** AutoRegisterCreator_MovementHandlerAgentSpeedPassThrough(const void** self, const BSFixedString& name)  // src: RTTI
{
    *self = DAT_1430347f8;
    const void* creator = self;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(name, creator);
    *self = DAT_143034818;
    return self;
}
}   // namespace f4m_142547b80

// @f4 0x142547bc0
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementHandl   bstfactory.h:205
namespace f4m_142547bd0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentSpeedPassThrough;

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
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_142547bd0

// @f4 0x142547c10
// AutoRegisterMovementAgentCreator<MovementHandlerAgentSpeedPassThrough>::AutoRegisterMovementAgentCreator<MovementHandlerAgentSpeedPassThrough>   movementagent.h:166
namespace f4m_142547c20 {
// Vtables stored into the object during construction.
extern void* DAT_1430347f8;
extern void* DAT_143034838;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_1430347f8;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_143034838;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_142547c20

// @f4 0x142547cf0
// AutoRegisterCreator<MovementHandlerAgentSpeedPassThrough,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_142547d00 {
class MovementAgent;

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
//   AutoRegisterCreator<MovementHandlerAgentSpeedPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentSpeedPassThrough_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142547d00

// @f4 0x142547d40
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_142547d50 {
class MovementAgent;

template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

IBSTCreator<MovementAgent>* AutoRegisterFactory_scalar_deleting_destructor(IBSTCreator<MovementAgent>* creator, unsigned int flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_142547d50

// @f4 0x142547d90
// AutoRegisterMovementAgentCreator<MovementHandlerAgentSpeedPassThrough>::`scalar deleting destructor'
namespace f4m_142547da0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142547da0

// @f4 0x142547de0
// BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough,MovementAgent>::`scalar deleting destructor'
namespace f4m_142547df0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* BSTDerivedCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::BSTDerivedCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142547df0

// @f4 0x142547e30
// MovementHandlerAgentSpeedPassThrough::`scalar deleting destructor'
namespace f4m_142547e40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementHandlerAgent_dtor(void*, int);

void* MovementHandlerAgentSpeedPassThrough_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementHandlerAgent_dtor(apArg1, apArg2);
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
}   // namespace f4m_142547e40

// @f4 0x142547e90
// BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_142547ea0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentSpeedPassThrough@@6B@
extern const void* const DAT_143034738[];
// src: RTTI vtable ??_7MovementHandlerAgentSpeedPassThrough@@6BIMovementHandlerAgent@@@
extern const void* const DAT_1430347b0[];

// MovementHandlerAgentSpeedPassThrough (src: RTTI), 0x20 bytes
struct MovementHandlerAgentSpeedPassThrough {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// base class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentSpeedPassThrough* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentSpeedPassThrough)
MovementHandlerAgentSpeedPassThrough* CreateMovementHandlerAgentSpeedPassThrough()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MovementHandlerAgentSpeedPassThrough* object = static_cast<MovementHandlerAgentSpeedPassThrough*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(MovementHandlerAgentSpeedPassThrough), 0, false));
    if (object) {
        MovementHandlerAgent_ctor(object);
        object->vtable = DAT_143034738;
        object->vtableIMovementHandlerAgent = DAT_1430347b0;
        return object;
    }
    return 0;
}
}   // namespace f4m_142547ea0

// @f4 0x142547f00
// BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough,MovementAgent>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142547f10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_Destroy(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_142547f10
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142b3e1b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3e1c0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3e1c0

// @f4 0x142b3e1d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3e1e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3e1e0

// @f4 0x142b3e310
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3e320 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3e320

// @f4 0x142b3e330
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3e340 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3e340

// @f4 0x142b3e350
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3e360 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3e360

// @f4 0x142c039d0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentSpeedPassThrough''
namespace f4m_142c039e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594db0;

void destroy_autoRegisterMovementHandlerAgentSpeedPassThrough()
{
    DAT_146594db0 = &DAT_142c69048;
}
}   // namespace f4m_142c039e0

// @f4 0x142c039e0
// `MovementHandlerAgentSpeedPassThrough::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c039f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c039f0
