#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <atomic>
#include "BSScrapArray.h"
#include <new>
#include <float.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x142546f60
// MovementHandlerAgentAngleGain::MovementHandlerAgentAngleGain   movementhandleragentanglegain.cpp:74
namespace f4m_142546f70 {
extern void* DAT_143034598[];
extern void* DAT_143034610[];
void MovementHandlerAgent_ctor(void* apThis);

void** MovementHandlerAgentAngleGain_ctor(void** apThis)
{
	MovementHandlerAgent_ctor(apThis);
	apThis[0] = DAT_143034598;
	apThis[3] = DAT_143034610;
	return apThis;
}
}   // namespace f4m_142546f70

// @f4 0x142546fa0
// MovementHandlerAgentAngleGain::GetAgentType   movementhandleragentanglegain.cpp:81
namespace f4m_142546fb0 {
// MovementHandlerAgentAngleGain: returns the lazily created "Angle Gain" handler name.
// src: RTTI, virtual function slot 1.
inline void* operator new(size_t, void* aPlace) { return aPlace; }
inline void operator delete(void*, void*) {}

struct BSFixedString {
    __declspec(nothrow) BSFixedString(const char* aText);
};

extern "C" {
extern BSFixedString typeString_f;
extern int DAT_146594d90;
extern char QClassAgentType_2_destroy_typeString;
void atexit_f(char* aRegistry);
}

BSFixedString& MovementHandlerAgentAngleGain()
{
    const int guard = DAT_146594d90;
    if ((guard & 1) == 0) {
        DAT_146594d90 = guard | 1;
        new (&typeString_f) BSFixedString("Angle Gain");
        atexit_f(&QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_142546fb0

// @f4 0x142547000
// MovementHandlerAgentAngleGain::QClassAgentType   movementhandleragentanglegain.cpp:89
namespace f4m_142547010 {
extern int DAT_146594d90;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString_2();

void* MovementHandlerAgentAngleGain_QClassAgentType()
{
    if ((DAT_146594d90 & 1) == 0)
    {
        DAT_146594d90 = DAT_146594d90 | 1;
        BSFixedString_ctor(typeString_f, "Angle Gain");
        atexit_f(QClassAgentType_2_destroy_typeString_2);
    }
    return typeString_f;
}
}   // namespace f4m_142547010

// @f4 0x142547060
// MovementHandlerAgentAngleGain::GetAgentSaveType   movementhandleragentanglegain.cpp:98
namespace f4m_142547070 {
unsigned char MovementHandlerAgentAngleGain_GetAgentSaveType()
{
    return 3;
}
}   // namespace f4m_142547070

// @f4 0x142547070
// MovementHandlerAgentAngleGain::QClassAgentSaveType   movementhandleragentanglegain.cpp:106
namespace f4m_142547080 {
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentAngleGain_QClassAgentSaveType() { return 3; }
}   // namespace f4m_142547080

// @f4 0x1425473a0
// MovementHandlerAgentAngleGain::UpdateLargeDelta   movementhandleragentanglegain.cpp:204
namespace f4m_1425473b0 {
class MovementHandlerAgentAngleGain;

void MovementHandlerAgentAngleGain_UpdateLargeDelta(MovementHandlerAgentAngleGain*)
{
}
}   // namespace f4m_1425473b0

// @f4 0x142547670
// AutoRegisterCreator<MovementHandlerAgentAngleGain,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementHandlerAgentAngleGain,BSTCreateFactoryManager<BSFixedString,Mov   bstcreatefactory.h:124
namespace f4m_142547680 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentAngleGain;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent > {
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
class AutoRegisterCreator<MovementHandlerAgentAngleGain, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentAngleGain, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_142547680

// @f4 0x1425476c0
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleGain,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgent   bstfactory.h:205
namespace f4m_1425476d0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentAngleGain;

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
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1425476d0

// @f4 0x142547710
// AutoRegisterMovementAgentCreator<MovementHandlerAgentAngleGain>::AutoRegisterMovementAgentCreator<MovementHandlerAgentAngleGain>   movementagent.h:166
namespace f4m_142547720 {
// Vtables stored into the object during construction.
extern void* DAT_1430346b0;
extern void* DAT_1430346f0;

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
    object->vtable = &DAT_1430346b0;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_1430346f0;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_142547720

// @f4 0x1425477f0
// AutoRegisterCreator<MovementHandlerAgentAngleGain,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_142547800 {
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
}   // namespace f4m_142547800

// @f4 0x142547840
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleGain,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_142547850 {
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
}   // namespace f4m_142547850

// @f4 0x142547890
// AutoRegisterMovementAgentCreator<MovementHandlerAgentAngleGain>::`scalar deleting destructor'
namespace f4m_1425478a0 {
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
}   // namespace f4m_1425478a0

// @f4 0x1425478e0
// BSTDerivedCreator<MovementHandlerAgentAngleGain,MovementAgent>::`scalar deleting destructor'
namespace f4m_1425478f0 {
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
}   // namespace f4m_1425478f0

// @f4 0x142547930
// MovementHandlerAgentAngleGain::`scalar deleting destructor'
namespace f4m_142547940 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementHandlerAgent_dtor(void*, int);

void* MovementHandlerAgentAngleGain_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_142547940

// @f4 0x142547990
// BSTDerivedCreator<MovementHandlerAgentAngleGain,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_1425479a0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentAngleGain@@6B@
extern const void* const DAT_143034598[];
// src: RTTI vtable ??_7MovementHandlerAgentAngleGain@@6BIMovementHandlerAgent@@@
extern const void* const DAT_143034610[];

// MovementHandlerAgentAngleGain (src: RTTI), 0x20 bytes
struct MovementHandlerAgentAngleGain {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// base class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentAngleGain* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentAngleGain)
MovementHandlerAgentAngleGain* CreateMovementHandlerAgentAngleGain()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MovementHandlerAgentAngleGain* object = static_cast<MovementHandlerAgentAngleGain*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(MovementHandlerAgentAngleGain), 0, false));
    if (object) {
        MovementHandlerAgent_ctor(object);
        object->vtable = DAT_143034598;
        object->vtableIMovementHandlerAgent = DAT_143034610;
        return object;
    }
    return 0;
}
}   // namespace f4m_1425479a0

// @f4 0x142547a00
// BSTDerivedCreator<MovementHandlerAgentAngleGain,MovementAgent>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142547a10 {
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
}   // namespace f4m_142547a10
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142b3deb0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3dec0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3dec0

// @f4 0x142b3ded0
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b3dee0 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142b3dee0

// @f4 0x142b3def0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3df00 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3df00

// @f4 0x142b3df10
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b3df20 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142b3df20

// @f4 0x142b3df30
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b3df40 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142b3df40

// @f4 0x142b3df50
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementHandlerAgentAngleGain''   movementhandleragentanglegain.cpp:21
namespace f4m_142b3df60 {
extern "C" char typeString_f;
extern "C" unsigned int DAT_146594d90;
extern "C" void* DAT_146594d78;
extern "C" char DAT_1430346b0;
extern "C" char DAT_1430346f0;
extern "C" char DAT_143034708;
extern "C" char QClassAgentType_2_destroy_typeString;
extern "C" char destroy_autoRegisterMovementHandlerAgentAngleGain;
extern "C" void BSFixedString_ctor(void* str, const char* text);
extern "C" void atexit_f(void (*fn)());
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void BSCRC32_GenerateCRC(unsigned int* crc, unsigned __int64 value, int mode);
extern "C" bool BSTScatterTableKernel_SetAt(void* table, void* entries, unsigned int crc, const void* key, void** value, void* functor);
extern "C" void BSTScatterTableBase_Rehash(void* table);
extern "C" void MovementAgent_RegisterSaveType(unsigned char flags, const void* name);

void init_autoRegisterMovementHandlerAgentAngleGain()
{
	unsigned int guard = DAT_146594d90;
	if ((guard & 1) == 0)
	{
		DAT_146594d90 = guard | 1;
		BSFixedString_ctor(&typeString_f, &DAT_143034708);
		atexit_f((void (*)())&QClassAgentType_2_destroy_typeString);
	}

	void* factory = &DAT_1430346b0;
	DAT_146594d78 = factory;
	{
		void* factoryObj = &DAT_146594d78;
		void* table;
		{
			void* mgr = BSTSingletonImplicit_QInstance();
			table = (char*)mgr + 8;
		}
		unsigned int crc;
		BSCRC32_GenerateCRC(&crc, *(unsigned __int64*)&typeString_f, 0);
		unsigned int crcVal = crc;
		char functor;
		void** valueSlot = &factoryObj;
		while (!BSTScatterTableKernel_SetAt(table, *(void**)((char*)table + 0x618), crcVal, &typeString_f, valueSlot, &functor))
			BSTScatterTableBase_Rehash(table);
	}

	void* vt2 = &DAT_1430346f0;
	DAT_146594d78 = vt2;
	MovementAgent_RegisterSaveType(3, &typeString_f);
	atexit_f((void (*)())&destroy_autoRegisterMovementHandlerAgentAngleGain);
}
}   // namespace f4m_142b3df60

// @f4 0x142b3e150
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3e160 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3e160

// @f4 0x142b3e170
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3e180 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3e180

// @f4 0x142b3e190
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3e1a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3e1a0

// @f4 0x142c03930
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentAngleGain''
namespace f4m_142c03940 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594d78;

void destroy_autoRegisterMovementHandlerAgentAngleGain_2()
{
    DAT_146594d78 = &DAT_142c69048;
}
}   // namespace f4m_142c03940

// @f4 0x142c039c0
// `MovementHandlerAgentAngleGain::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c039d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString_2() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c039d0
