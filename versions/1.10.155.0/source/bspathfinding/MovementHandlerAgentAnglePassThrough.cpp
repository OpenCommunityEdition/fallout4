#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include <DirectXMath.h>
#include <intrin.h>

// @f4 0x142547f20
// MovementHandlerAgentAnglePassThrough::MovementHandlerAgentAnglePassThrough   movementhandleragentanglepassthrough.cpp:23
namespace f4m_142547f30 {
extern void* DAT_143034888[];
extern void* DAT_143034900[];
void MovementHandlerAgent_ctor(void* apThis);

void** MovementHandlerAgentAnglePassThrough_ctor(void** apThis)
{
	MovementHandlerAgent_ctor(apThis);
	apThis[0] = DAT_143034888;
	apThis[3] = DAT_143034900;
	return apThis;
}
}   // namespace f4m_142547f30

// @f4 0x142547f60
// MovementHandlerAgentAnglePassThrough::GetAgentType   movementhandleragentanglepassthrough.cpp:30
namespace f4m_142547f70 {
extern int DAT_146594df0;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentAnglePassThrough_GetAgentType()
{
    if ((DAT_146594df0 & 1) == 0)
    {
        DAT_146594df0 = DAT_146594df0 | 1;
        BSFixedString_ctor(typeString_f, "Angle Pass Through");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_142547f70

// @f4 0x142547fc0
// MovementHandlerAgentAnglePassThrough::QClassAgentType   movementhandleragentanglepassthrough.cpp:38
namespace f4m_142547fd0 {
extern int DAT_146594df0;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentAnglePassThrough_QClassAgentType()
{
    if ((DAT_146594df0 & 1) == 0)
    {
        DAT_146594df0 = DAT_146594df0 | 1;
        BSFixedString_ctor(typeString_f, "Angle Pass Through");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_142547fd0

// @f4 0x142548020
// MovementHandlerAgentAnglePassThrough::GetAgentSaveType   movementhandleragentanglepassthrough.cpp:47
namespace f4m_142548030 {
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentAnglePassThrough_GetAgentSaveType() { return 4; }
}   // namespace f4m_142548030

// @f4 0x142548030
// MovementHandlerAgentAnglePassThrough::QClassAgentSaveType   movementhandleragentanglepassthrough.cpp:55
namespace f4m_142548040 {
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentAnglePassThrough_QClassAgentSaveType() { return 4; }
}   // namespace f4m_142548040

// @f4 0x142548040
// MovementHandlerAgentAnglePassThrough::UpdateSmallDelta   movementhandleragentanglepassthrough.cpp:63
namespace f4m_142548050 {
// src: modding community (NiPoint3)
struct AnglePassPoint3 {
    float x;
    float y;
    float z;
};

// src: reasoned layout: the agent's owner (slot 4 fills a point: its current angles)
class AnglePassOwner {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void GetAngles(AnglePassPoint3& angles);  // slot 4
};

// src: reasoned layout from this function: the movement parameters (limits at +0xA0, +0xA8, +0xC4)
struct AnglePassParameters {
    uint8_t unk00[0xa0];
    float limitX;    // A0
    float unkA4;
    float limitZ;    // A8
    uint8_t unkAC[0xc4 - 0xac];
    float unkC4;     // C4
};

// src: reasoned layout from this function: the output angles (+0x10 and +0x18)
struct AnglePassOutput {
    uint8_t unk00[0x10];
    float x;        // 10
    float unk14;
    float z;        // 18
};

// src: reasoned layout: what the handler is given (the parameters, then the output)
struct AnglePassContext {
    AnglePassParameters* parameters;  // 00
    AnglePassOutput* output;          // 08
};

float MovementUtils_ComputeRotationFromDelta(float value, float limit, float rate);  // limits one angle

// src: RTTI (.?AVMovementHandlerAgentAnglePassThrough@@; the owner pointer sits just before this part)
struct AnglePassThroughView {
    AnglePassOwner* owner;  // -08
    void* vtable;           // 00 (this)
};

// src: RTTI (slot 2 of MovementHandlerAgentAnglePassThrough's vtable); the function's name is not known. Passes the
// owner's current angles through, each limited by the parameters, into the output.
void MovementHandlerAgentAnglePassThrough_UpdateSmallDelta(void* handler, AnglePassContext* context)
{
    AnglePassThroughView* view = reinterpret_cast<AnglePassThroughView*>(static_cast<char*>(handler) - 8);
    AnglePassPoint3 angles;
    view->owner->GetAngles(angles);
    context->output->z = MovementUtils_ComputeRotationFromDelta(angles.z, context->parameters->limitZ, context->parameters->unkC4);
    context->output->x = MovementUtils_ComputeRotationFromDelta(angles.x, context->parameters->limitX, context->parameters->unkC4);
}
}   // namespace f4m_142548050

// @f4 0x1425480c0
// MovementHandlerAgentAnglePassThrough::UpdateLargeDelta   movementhandleragentanglepassthrough.cpp:75
namespace f4m_1425480d0 {
class MovementHandlerAgentAnglePassThrough;

void MovementHandlerAgentAnglePassThrough_UpdateLargeDelta(MovementHandlerAgentAnglePassThrough*)
{
}
}   // namespace f4m_1425480d0

// @f4 0x1425480d0
// AutoRegisterCreator<MovementHandlerAgentAnglePassThrough,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementHandlerAgentAnglePassThrough,BSTCreateFactoryManager<BSF   bstcreatefactory.h:124
namespace f4m_1425480e0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentAnglePassThrough;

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

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementHandlerAgentAnglePassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentAnglePassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_1425480e0

// @f4 0x142548120
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnglePassThrough,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementHandl   bstfactory.h:205
namespace f4m_142548130 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentAnglePassThrough;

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
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_142548130

// @f4 0x142548170
// AutoRegisterMovementAgentCreator<MovementHandlerAgentAnglePassThrough>::AutoRegisterMovementAgentCreator<MovementHandlerAgentAnglePassThrough>   movementagent.h:166
namespace f4m_142548180 {
struct BSFixedString;   // src: PDB 1.10.155

// BSTFactoryManager<BSFixedString,IBSTCreator<MovementAgent>,64,BSTSingletonImplicit> // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterMovementAgentCreator<MovementHandlerAgentAnglePassThrough> // src: PDB 1.10.155
struct AutoRegisterMovementAgentCreator
{
    AutoRegisterMovementAgentCreator* AutoRegisterMovementAgentCreator_ctor(const BSFixedString* arIdentifier, unsigned char aucSaveType);

    void* vftable;           // +0
};

// vftables of the base and derived AutoRegisterFactory/AutoRegisterMovementAgentCreator specializations.
extern char DAT_143034948[];    // src: PDB 1.10.155 — AutoRegisterFactory vftable
extern char DAT_143034988[];    // src: PDB 1.10.155 — AutoRegisterMovementAgentCreator vftable

extern "C" FactoryManager* BSTSingletonImplicit_QInstance();                                   // src: PDB 1.10.155 — QInstance
extern "C" void BSTScatterTableBase_SetAtImpl(void* table, const BSFixedString* id, AutoRegisterMovementAgentCreator** outCreator); // src: PDB 1.10.155 — SetAtImpl
extern "C" void MovementAgent_RegisterSaveType(unsigned char saveType, const BSFixedString* id); // src: PDB 1.10.155 — RegisterSaveType

// AutoRegisterMovementAgentCreator<MovementHandlerAgentAnglePassThrough>::AutoRegisterMovementAgentCreator // src: PDB 1.10.155
AutoRegisterMovementAgentCreator* AutoRegisterMovementAgentCreator::AutoRegisterMovementAgentCreator_ctor(const BSFixedString* arIdentifier, unsigned char aucSaveType)
{
    AutoRegisterMovementAgentCreator* registeredCreator = this;
    this->vftable = &DAT_143034948;

    FactoryManager* instance = BSTSingletonImplicit_QInstance();
    BSTScatterTableBase_SetAtImpl(&instance->factories, arIdentifier, &registeredCreator);

    this->vftable = &DAT_143034988;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return this;
}
}   // namespace f4m_142548180

// @f4 0x142548250
// AutoRegisterCreator<MovementHandlerAgentAnglePassThrough,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_142548260 {
class MovementAgent;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

template <class Agent>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterCreator_scalar_deleting_destructor(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<MovementAgent>;
}   // namespace f4m_142548260

// @f4 0x1425482a0
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnglePassThrough,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_1425482b0 {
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
}   // namespace f4m_1425482b0

// @f4 0x1425482f0
// AutoRegisterMovementAgentCreator<MovementHandlerAgentAnglePassThrough>::`scalar deleting destructor'
namespace f4m_142548300 {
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
}   // namespace f4m_142548300

// @f4 0x142548340
// BSTDerivedCreator<MovementHandlerAgentAnglePassThrough,MovementAgent>::`scalar deleting destructor'
namespace f4m_142548350 {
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
//   BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentAnglePassThrough_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_142548350

// @f4 0x142548390
// MovementHandlerAgentAnglePassThrough::`scalar deleting destructor'
namespace f4m_1425483a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementHandlerAgent_dtor(void*, int);

void* MovementHandlerAgentAnglePassThrough_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1425483a0

// @f4 0x1425483f0
// BSTDerivedCreator<MovementHandlerAgentAnglePassThrough,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_142548400 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentAnglePassThrough@@6B@
extern const void* const DAT_143034888[];
// src: RTTI vtable ??_7MovementHandlerAgentAnglePassThrough@@6BIMovementHandlerAgent@@@
extern const void* const DAT_143034900[];

// MovementHandlerAgentAnglePassThrough (src: RTTI), 0x20 bytes
struct MovementHandlerAgentAnglePassThrough {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// base class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentAnglePassThrough* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentAnglePassThrough)
MovementHandlerAgentAnglePassThrough* CreateMovementHandlerAgentAnglePassThrough()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MovementHandlerAgentAnglePassThrough* object = static_cast<MovementHandlerAgentAnglePassThrough*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(MovementHandlerAgentAnglePassThrough), 0, false));
    if (object) {
        MovementHandlerAgent_ctor(object);
        object->vtable = DAT_143034888;
        object->vtableIMovementHandlerAgent = DAT_143034900;
        return object;
    }
    return 0;
}
}   // namespace f4m_142548400

// @f4 0x142548460
// BSTDerivedCreator<MovementHandlerAgentAnglePassThrough,MovementAgent>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142548470 {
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
}   // namespace f4m_142548470
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142b3e370
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3e380 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3e380

// @f4 0x142b3e390
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3e3a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3e3a0

// @f4 0x142b3e4d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3e4e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3e4e0

// @f4 0x142b3e4f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3e500 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3e500

// @f4 0x142b3e510
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3e520 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3e520

// @f4 0x142c039f0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentAnglePassThrough''
namespace f4m_142c03a00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594de0;

void destroy_autoRegisterMovementHandlerAgentAnglePassThrough()
{
    DAT_146594de0 = &DAT_142c69048;
}
}   // namespace f4m_142c03a00

// @f4 0x142c03a00
// `MovementHandlerAgentAnglePassThrough::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c03a10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c03a10
