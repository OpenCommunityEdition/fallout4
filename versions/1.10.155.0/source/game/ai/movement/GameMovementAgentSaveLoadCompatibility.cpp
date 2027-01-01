#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x1409c3100
// AutoRegisterCreator<`anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<`anonymous namespace'::MovementP   bstcreatefactory.h:124
namespace f4m_1409c3110 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d108c8[];
extern const void* const DAT_142d108e8[];

struct FixedString1409c3110 {
    const char* data;
};

struct FactoryManager1409c3110 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1409c3110* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl(void* factories, const FixedString1409c3110& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1409c3110 {
    const void* const* vftable;

    AutoRegisterCreator1409c3110* AutoRegisterCreator_ctor(const FixedString1409c3110& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1409c3110* AutoRegisterCreator1409c3110::AutoRegisterCreator_ctor(const FixedString1409c3110& name)
{
    vftable = DAT_142d108c8;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142d108e8;
    return this;
}
}   // namespace f4m_1409c3110

// @f4 0x1409c3150
// AutoRegisterCreator<`anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<`anonymous namespace'::MovementPlan   bstcreatefactory.h:124
namespace f4m_1409c3160 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d10948[];
extern const void* const DAT_142d10968[];

struct FixedString1409c3160 {
    const char* data;
};

struct FactoryManager1409c3160 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1409c3160* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl(void* factories, const FixedString1409c3160& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1409c3160 {
    const void* const* vftable;

    AutoRegisterCreator1409c3160* AutoRegisterCreator_ctor_2(const FixedString1409c3160& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1409c3160* AutoRegisterCreator1409c3160::AutoRegisterCreator_ctor_2(const FixedString1409c3160& name)
{
    vftable = DAT_142d10948;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142d10968;
    return this;
}
}   // namespace f4m_1409c3160

// @f4 0x1409c31a0
// AutoRegisterFactory<BSTDerivedCreator<`anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory   bstfactory.h:205
namespace f4m_1409c31b0 {
// The factory vtable this constructor installs; src: RTTI vtable symbol
// ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@6B@
extern void *DAT_142d108c8;

// The object being registered.
struct RegisterObject {
    void **vtable;   // +0x00
};

// The registration manager the object registers itself with.
struct RegisterManager {
    uint64_t unk000;
    uint64_t unk008;
};

RegisterManager *BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void *manager, void *creator, RegisterObject **registered);

void *AutoRegisterFactory_ctor(RegisterObject *self, void *creator)
{
    self->vtable = &DAT_142d108c8;

    RegisterObject *registered = self;
    BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance()->unk008, creator, &registered);

    return self;
}
}   // namespace f4m_1409c31b0

// @f4 0x1409c31f0
// AutoRegisterFactory<BSTDerivedCreator<`anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BS   bstfactory.h:205
namespace f4m_1409c3200 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_142d10948[];

struct Key1409c3200 {
    const void* data;
};

struct FactoryManager1409c3200 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager1409c3200* BSTSingletonImplicit_QInstance();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl(void* factories, const Key1409c3200& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory1409c3200 {
    const void* const* vftable;

    AutoRegisterFactory1409c3200* AutoRegisterFactory_ctor_2(const Key1409c3200& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory1409c3200* AutoRegisterFactory1409c3200::AutoRegisterFactory_ctor_2(const Key1409c3200& key)
{
    vftable = DAT_142d10948;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, key, self);
    return this;
}
}   // namespace f4m_1409c3200

// @f4 0x1409c3240
// AutoRegisterMovementAgentCreator<`anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper>::AutoRegisterMovementAgentCreator<`anonymous namespace'::MovementPlannerAgentHorseControlsLoadScr   movementagent.h:166
namespace f4m_1409c3250 {
// Vtables stored into the object during construction.
extern void* DAT_142d108c8;
extern void* DAT_142d10908;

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
    object->vtable = &DAT_142d108c8;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_142d10908;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_1409c3250

// @f4 0x1409c32b0
// AutoRegisterMovementAgentCreator<`anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper>::AutoRegisterMovementAgentCreator<`anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper>   movementagent.h:166
namespace f4m_1409c32c0 {
// Vtables stored into the object during construction.
extern void* DAT_142d10948;
extern void* DAT_142d10988;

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
CreatorObject* AutoRegisterMovementAgentCreator_ctor_2(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_142d10948;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_142d10988;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_1409c32c0

// @f4 0x1409c3350
// `anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper::MovementPlannerAgentHorseControlsLoadScrapper   gamemovementagentsaveloadcompatibility.cpp:23
namespace f4m_1409c3360 {
extern char DAT_142d10788;

struct VtableObject {
    void* vtable;
};

void MovementAgent_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* MovementPlannerAgentHorseControlsLoadScrapper_ctor(VtableObject* object)
{
    MovementAgent_ctor(object);
    object->vtable = &DAT_142d10788;
    return object;
}
}   // namespace f4m_1409c3360

// @f4 0x1409c3380
// `anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper::MovementPlannerAgentKeepOffsetLoadScrapper   gamemovementagentsaveloadcompatibility.cpp:68
namespace f4m_1409c3390 {
extern char DAT_142d10818;

struct VtableObject {
    void* vtable;
};

void MovementAgent_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* MovementPlannerAgentKeepOffsetLoadScrapper_ctor(VtableObject* object)
{
    MovementAgent_ctor(object);
    object->vtable = &DAT_142d10818;
    return object;
}
}   // namespace f4m_1409c3390

// @f4 0x1409c3450
// AutoRegisterCreator<`anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_1409c3460 {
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

	void* AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409c3460

// @f4 0x1409c34a0
// AutoRegisterCreator<`anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_1409c34b0 {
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
//   AutoRegisterCreator<MovementPlannerAgentKeepOffsetLoadScrapper, BSTCreateFactoryManager, BSFixedString, MovementAgent, 0EA> (RTTI type descriptor; a template argument is in an anonymous namespace)
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementPlannerAgentKeepOffsetLoadScrapper_BSTCreateFactoryManager_BSFixedString_MovementAgent_0EA_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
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
}   // namespace f4m_1409c34b0

// @f4 0x1409c34f0
// AutoRegisterFactory<BSTDerivedCreator<`anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting de
namespace f4m_1409c3500 {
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

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409c3500

// @f4 0x1409c3540
// AutoRegisterFactory<BSTDerivedCreator<`anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destr
namespace f4m_1409c3550 {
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

	void* AutoRegisterFactory_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_destructor_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409c3550

// @f4 0x1409c3590
// AutoRegisterMovementAgentCreator<`anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper>::`scalar deleting destructor'
namespace f4m_1409c35a0 {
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
}   // namespace f4m_1409c35a0

// @f4 0x1409c35e0
// AutoRegisterMovementAgentCreator<`anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper>::`scalar deleting destructor'
namespace f4m_1409c35f0 {
struct HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const void* DAT_142c69048[];  // IBSTCreator<MovementAgent> vtable (src: RTTI)

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

// Creator interface for movement agents (src: RTTI IBSTCreator<MovementAgent>).
struct MovementAgentCreator {
    const void* const* vtable;

    MovementAgentCreator* AutoRegisterMovementAgentCreator_scalar_deleting_destructor_2(uint32_t flags);
};

// Deleting destructor: restores the interface vtable and frees the object when bit 0 is set.
MovementAgentCreator* MovementAgentCreator::AutoRegisterMovementAgentCreator_scalar_deleting_destructor_2(uint32_t flags)
{
    vtable = DAT_142c69048;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1409c35f0

// @f4 0x1409c3630
// BSTDerivedCreator<`anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper,MovementAgent>::`scalar deleting destructor'
namespace f4m_1409c3640 {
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
}   // namespace f4m_1409c3640

// @f4 0x1409c3680
// BSTDerivedCreator<`anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper,MovementAgent>::`scalar deleting destructor'
namespace f4m_1409c3690 {
class MovementAgent;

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
//   BSTDerivedCreator<MovementPlannerAgentKeepOffsetLoadScrapper, MovementAgent> (first argument in an anonymous namespace)
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementPlannerAgentKeepOffsetLoadScrapper_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1409c3690

// @f4 0x1409c36d0
// `anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper::`scalar deleting destructor'
namespace f4m_1409c36e0 {
extern const void* const DAT_142d10788[];
void MovementAgent_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI MovementPlannerAgentHorseControlsLoadScrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteMovementPlannerAgentHorseControlsLoadScrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d10788;
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1409c36e0

// @f4 0x1409c3730
// `anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper::`scalar deleting destructor'
namespace f4m_1409c3740 {
extern const void* const DAT_142d10818[];
void MovementAgent_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI MovementPlannerAgentKeepOffsetLoadScrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteMovementPlannerAgentKeepOffsetLoadScrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d10818;
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1409c3740

// @f4 0x1409c3790
// BSTDerivedCreator<`anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_1409c37a0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct MovementPlannerAgentScrapper
{
    const void* vtable;
    void* owner;
    unsigned int flags;
};

// Base scrapper constructor.
void MovementAgent_ctor(MovementPlannerAgentScrapper* scrapper) throw();

// MovementPlannerAgentHorseControlsLoadScrapper vtable.
extern const void* DAT_142d10788[];

MovementPlannerAgentScrapper* BSTDerivedCreator_Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MovementPlannerAgentScrapper* scrapper = static_cast<MovementPlannerAgentScrapper*>(
        DAT_1438cc980.Allocate(sizeof(MovementPlannerAgentScrapper), 0, false));
    if (scrapper)
    {
        MovementAgent_ctor(scrapper);
        scrapper->vtable = DAT_142d10788;
        return scrapper;
    }
    return 0;
}
}   // namespace f4m_1409c37a0

// @f4 0x1409c3800
// BSTDerivedCreator<`anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_1409c3810 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void MovementAgent_ctor(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_142d10818;

struct MovementPlannerAgentKeepOffsetLoadScrapper_1409c3810 {
    void* vtable;
};

extern "C" MovementPlannerAgentKeepOffsetLoadScrapper_1409c3810* BSTDerivedCreator_Create_2()
{
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MovementPlannerAgentKeepOffsetLoadScrapper_1409c3810* obj =
        static_cast<MovementPlannerAgentKeepOffsetLoadScrapper_1409c3810*>(
            MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, 0));
    if (obj != nullptr) {
        MovementAgent_ctor(obj);
        obj->vtable = &DAT_142d10818;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_1409c3810

// @f4 0x1409c3870
// BSTDerivedCreator<`anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper,MovementAgent>::Destroy   bstcreatefactory.h:111
namespace f4m_1409c3880 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1409c3880

// @f4 0x1409c3890
// BSTDerivedCreator<`anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper,MovementAgent>::Destroy   bstcreatefactory.h:111
namespace f4m_1409c38a0 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_2(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_2(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1409c38a0

// @f4 0x1409c38b0
// `anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper::GetAgentSaveType   gamemovementagentsaveloadcompatibility.cpp:49
namespace f4m_1409c38c0 {
// Returns the constant byte value.
uint8_t MovementPlannerAgentHorseControlsLoadScrapper_GetAgentSaveType()
{
    return 0x89;
}
}   // namespace f4m_1409c38c0

// @f4 0x1409c38c0
// `anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper::GetAgentSaveType   gamemovementagentsaveloadcompatibility.cpp:94
namespace f4m_1409c38d0 {
namespace {

// src: RTTI
class MovementPlannerAgentKeepOffsetLoadScrapper
{
public:
    virtual unsigned char MovementPlannerAgentKeepOffsetLoadScrapper_GetAgentSaveType();
};

unsigned char MovementPlannerAgentKeepOffsetLoadScrapper::MovementPlannerAgentKeepOffsetLoadScrapper_GetAgentSaveType()
{
    return 0x8A;
}

}
}   // namespace f4m_1409c38d0

// @f4 0x1409c38d0
// `anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper::GetAgentType   gamemovementagentsaveloadcompatibility.cpp:37
namespace f4m_1409c38e0 {
extern int DAT_145a5e388;
extern unsigned char DAT_145a5e380[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementPlannerAgentHorseControlsLoadScrapper_GetAgentType()
{
    if ((DAT_145a5e388 & 1) == 0)
    {
        DAT_145a5e388 = DAT_145a5e388 | 1;
        BSFixedString_ctor(DAT_145a5e380, "Planner Horse Controls");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return DAT_145a5e380;
}
}   // namespace f4m_1409c38e0

// @f4 0x1409c3930
// `anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper::GetAgentType   gamemovementagentsaveloadcompatibility.cpp:82
namespace f4m_1409c3940 {
extern int DAT_145a5e398;
extern unsigned char DAT_145a5e390[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString_2();

void* MovementPlannerAgentKeepOffsetLoadScrapper_GetAgentType()
{
    if ((DAT_145a5e398 & 1) == 0)
    {
        DAT_145a5e398 = DAT_145a5e398 | 1;
        BSFixedString_ctor(DAT_145a5e390, "Planner Keep Offset");
        atexit_f(QClassAgentType_2_destroy_typeString_2);
    }
    return DAT_145a5e390;
}
}   // namespace f4m_1409c3940

// @f4 0x1409c3990
// `anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper::GetPipelineStageInterface   gamemovementagentsaveloadcompatibility.cpp:56
namespace f4m_1409c39a0 {
// Returns the null value.
int32_t MovementPlannerAgentHorseControlsLoadScrapper_GetPipelineStageInterface()
{
    return 0;
}
}   // namespace f4m_1409c39a0

// @f4 0x1409c39a0
// `anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper::GetPipelineStageInterface   gamemovementagentsaveloadcompatibility.cpp:101
namespace f4m_1409c39b0 {
// Returns the null value.
int32_t MovementPlannerAgentKeepOffsetLoadScrapper_GetPipelineStageInterface()
{
    return 0;
}
}   // namespace f4m_1409c39b0

// @f4 0x1409c39b0
// `anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper::LoadGame   gamemovementagentsaveloadcompatibility.cpp:60
namespace f4m_1409c39c0 {
// Does nothing (an empty override or callback).
void MovementPlannerAgentHorseControlsLoadScrapper_LoadGame()
{
}
}   // namespace f4m_1409c39c0

// @f4 0x1409c39c0
// `anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper::LoadGame   gamemovementagentsaveloadcompatibility.cpp:105
namespace f4m_1409c39d0 {
struct BSPathingStreamRead
{
    virtual void vf0();
    virtual void Read(void* value);
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void* value);
};

namespace
{

struct MovementPlannerAgentKeepOffsetLoadScrapper
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void LoadGame(BSPathingStreamRead& arStream);
};

// src: PC_PDB_2019 0x1409c39d0
void MovementPlannerAgentKeepOffsetLoadScrapper::LoadGame(BSPathingStreamRead& arStream)
{
    uint32_t scrapActorFormID;
    uint32_t scrapOffsetParams[8];

    arStream.vf12(&scrapActorFormID);
    arStream.Read(&scrapOffsetParams[0]);
    arStream.Read(&scrapOffsetParams[1]);
    arStream.Read(&scrapOffsetParams[2]);
    arStream.Read(&scrapOffsetParams[3]);
    arStream.Read(&scrapOffsetParams[4]);
    arStream.Read(&scrapOffsetParams[5]);
    arStream.Read(&scrapOffsetParams[6]);
    arStream.Read(&scrapOffsetParams[7]);
}

}
}   // namespace f4m_1409c39d0

// @f4 0x1409c3a70
// `anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper::QClassAgentType   gamemovementagentsaveloadcompatibility.cpp:30
namespace f4m_1409c3a80 {
extern int DAT_145a5e388;
extern unsigned char DAT_145a5e380[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType()
{
    if ((DAT_145a5e388 & 1) == 0)
    {
        DAT_145a5e388 = DAT_145a5e388 | 1;
        BSFixedString_ctor(DAT_145a5e380, "Planner Horse Controls");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return DAT_145a5e380;
}
}   // namespace f4m_1409c3a80

// @f4 0x1409c3ad0
// `anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper::QClassAgentType   gamemovementagentsaveloadcompatibility.cpp:75
namespace f4m_1409c3ae0 {
struct NodeName
{
    uint64_t storage;
};

extern NodeName DAT_145a5e390;
extern uint32_t DAT_145a5e398; // initialisation flags of the function-local name object

void BSFixedString_ctor(NodeName* name, const char* text);
int atexit_f(void (*function)());
void QClassAgentType_2_destroy_typeString_3();

NodeName* MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType()
{
    if (!(DAT_145a5e398 & 1))
    {
        DAT_145a5e398 |= 1;
        BSFixedString_ctor(&DAT_145a5e390, "Planner Keep Offset");
        atexit_f(QClassAgentType_2_destroy_typeString_3);
    }
    return &DAT_145a5e390;
}
}   // namespace f4m_1409c3ae0

// @f4 0x142bc6170
// `GameMovementAgentSaveLoadCompatibility::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegisterMovementPlannerAgentHorseControlsLoadScrapper''
namespace f4m_142bc6180 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* autoRegisterMovementPlannerAgentHorseControlsLoadScrapper_f;

void InitSDM_2_destroy_autoRegisterMovementPlannerAgentHorseControlsLoadScrapper()
{
    autoRegisterMovementPlannerAgentHorseControlsLoadScrapper_f = &DAT_142c69048;
}
}   // namespace f4m_142bc6180

// @f4 0x142bc6180
// `GameMovementAgentSaveLoadCompatibility::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper''
namespace f4m_142bc6190 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper_f;

void InitSDM_2_destroy_autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper()
{
    autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper_f = &DAT_142c69048;
}
}   // namespace f4m_142bc6190

// @f4 0x142bc6190
// ``anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142bc61a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5e380;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&DAT_145a5e380); }
}   // namespace f4m_142bc61a0

// @f4 0x142bc61a0
// ``anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142bc61b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5e390;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString_2() { BSFixedString_dtor(&DAT_145a5e390); }
}   // namespace f4m_142bc61b0
