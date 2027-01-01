#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x142518540
// MovementManager::MovementManager   movementmanager.cpp:51
namespace f4m_142518550 {
struct EngineHeap;
extern EngineHeap DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(EngineHeap*,unsigned*);
extern void* MemoryManager_Allocate(EngineHeap*,size_t,unsigned,bool);
inline void* movementStorage(size_t size) {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980,size,0,false);
}

struct MovementArbitrator {
    virtual ~MovementArbitrator();
    long references;
    MovementArbitrator() : references(0) {}
};
struct MovementArbitrationAverageFloat : MovementArbitrator { virtual ~MovementArbitrationAverageFloat(); };
struct MovementArbitrationMaxWeightPoint : MovementArbitrator { virtual ~MovementArbitrationMaxWeightPoint(); };
struct MovementArbitrationMaxWeightParameters : MovementArbitrator { virtual ~MovementArbitrationMaxWeightParameters(); };
struct IdleResult {
    virtual ~IdleResult();
    virtual void release() = 0;
    virtual void retain() = 0;
};
struct NullMovementSelectIdleResult : IdleResult {
    virtual ~NullMovementSelectIdleResult();
    virtual void release();
    virtual void retain();
};
struct MovementState { long references; };
struct MovementDefaults {
    MovementArbitrator* primary;
    MovementArbitrator* average;
    MovementArbitrator* point;
    MovementArbitrator* parameters;
    MovementArbitrator* secondary;
    IdleResult* idle;
    MovementState* state;
};
extern MovementDefaults* DAT_146593dc0;
extern MovementArbitrator* MovementArbitrationVectorAdd_ctor(void*);
extern MovementArbitrator* MovementMessageBlocked_ctor(void*);
extern MovementState* BSPathingSolution_ctor(void*);
inline void retainArbitrator(MovementArbitrator*& slot,MovementArbitrator* value) {
    slot=value;
    if(value) _InterlockedIncrement(&value->references);
}

MovementDefaults* MovementManager_ctor(MovementDefaults* defaults) {
    DAT_146593dc0=defaults;
    void* block=movementStorage(16);
    retainArbitrator(defaults->primary,block ? MovementArbitrationVectorAdd_ctor(block) : 0);
    retainArbitrator(defaults->average,new(movementStorage(sizeof(MovementArbitrationAverageFloat))) MovementArbitrationAverageFloat);
    retainArbitrator(defaults->point,new(movementStorage(sizeof(MovementArbitrationMaxWeightPoint))) MovementArbitrationMaxWeightPoint);
    retainArbitrator(defaults->parameters,new(movementStorage(sizeof(MovementArbitrationMaxWeightParameters))) MovementArbitrationMaxWeightParameters);
    block=movementStorage(16);
    retainArbitrator(defaults->secondary,block ? MovementMessageBlocked_ctor(block) : 0);
    IdleResult* result=new(movementStorage(sizeof(NullMovementSelectIdleResult))) NullMovementSelectIdleResult;
    defaults->idle=result;
    if(result) result->retain();
    block=movementStorage(176);
    MovementState* state=block ? BSPathingSolution_ctor(block) : 0;
    defaults->state=state;
    if(state) _InterlockedIncrement(&state->references);
    return defaults;
}
}   // namespace f4m_142518550

// @f4 0x1425187c0
// MovementManager::~MovementManager   movementmanager.cpp:65
namespace f4m_1425187d0 {
struct Object;
struct Type1_30;
class Type2_28;
class Type3_20;
class Type4_18;
class Type5_10;
class Type6_8;
class Type7_0;

struct Object
{
	Type7_0* p0;
	Type6_8* p8;
	Type5_10* p10;
	Type4_18* p18;
	Type3_20* p20;
	Type2_28* p28;
	Type1_30* p30;
};

struct Type1_30
{
	volatile long u0;
};

class Type2_28
{

public:
	virtual void V0(unsigned int);
	virtual void V1();
	virtual void V2();
	virtual unsigned int V3();
};

class Type3_20
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type4_18
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type5_10
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type6_8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type7_0
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_146593dc0;
void BSPathingSolution_dtor(Type1_30*);
void MemoryManager_UpdateInitState(void*, void*);

void MovementManager_dtor(Object* apThis)
{
	Type1_30* v0 = apThis->p30;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	BSPathingSolution_dtor(v0);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v0, false);
	}
	}
	Type2_28* v1 = apThis->p28;
	if (v1)
	{
	unsigned int r3 = v1->V3();
	if (!(unsigned int)r3)
	{
	v1->V0(1);
	}
	}
	Type3_20* v2 = apThis->p20;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
	Type4_18* v3 = apThis->p18;
	if (v3)
	{
	if (!_InterlockedDecrement(&v3->u8))
	{
	v3->V0(1);
	}
	}
	Type5_10* v4 = apThis->p10;
	if (v4)
	{
	if (!_InterlockedDecrement(&v4->u8))
	{
	v4->V0(1);
	}
	}
	Type6_8* v5 = apThis->p8;
	if (v5)
	{
	if (!_InterlockedDecrement(&v5->u8))
	{
	v5->V0(1);
	}
	}
	Type7_0* v6 = apThis->p0;
	if (v6)
	{
	if (!_InterlockedDecrement(&v6->u8))
	{
	v6->V0(1);
	}
	}
	DAT_146593dc0 = 0;
}
}   // namespace f4m_1425187d0

// @f4 0x1425188d0
// BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount><NullMovementSelectIdleResult>   bstsmartpointer.h:141
namespace f4m_1425188e0 {
extern "C" {
    void FUN_14250b390_Callee(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* BSTSmartPointer_ctor(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {
        
        
        
        
        
        void** vtable = *(void***)value;
        void (*func)(void*) = (void (*)(void*))vtable[2]; 
        func(value);
    }
    return self;
}
}   // namespace f4m_1425188e0

// @f4 0x142518c60
// MovementArbitrationAverage<float>::`scalar deleting destructor'
namespace f4m_142518c70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030e38[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MovementArbitrationAverage_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143030e38;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142518c70

// @f4 0x142518cb0
// MovementArbitrationMaxWeight<BSTSmartPointer<IMovementParameters,BSTSmartPointerIntrusiveRefCount> >::`scalar deleting destructor'
namespace f4m_142518cc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030e80[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MovementArbitrationMaxWeight_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143030e80;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142518cc0

// @f4 0x142518d00
// MovementArbitrationMaxWeight<NiPoint3>::`scalar deleting destructor'
namespace f4m_142518d10 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class NiPoint3;

// src: RTTI (MovementArbitrationScheme<NiPoint3>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class MovementArbitrationScheme
{
public:
	virtual ~MovementArbitrationScheme() {}

	void* MovementArbitrationMaxWeight_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* MovementArbitrationScheme<NiPoint3>::MovementArbitrationMaxWeight_scalar_deleting_destructor_2(unsigned int flags)
{
	this->MovementArbitrationScheme::~MovementArbitrationScheme();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142518d10

// @f4 0x142518d50
// MovementArbitrationScheme<float>::`scalar deleting destructor'
namespace f4m_142518d60 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_143030e38[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink142518d60 {
    const void* const* vftable;

    EventSink142518d60* MovementArbitrationScheme_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink142518d60* EventSink142518d60::MovementArbitrationScheme_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_143030e38;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142518d60

// @f4 0x142518da0
// MovementArbitrationScheme<BSTSmartPointer<IMovementParameters,BSTSmartPointerIntrusiveRefCount> >::`scalar deleting destructor'
namespace f4m_142518db0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030e80[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MovementArbitrationScheme_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_143030e80;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142518db0

// @f4 0x142518df0
// MovementArbitrationScheme<NiPoint3>::`scalar deleting destructor'
namespace f4m_142518e00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class NiPoint3;

// src: RTTI (MovementArbitrationScheme<NiPoint3>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class MovementArbitrationScheme
{
public:
	virtual ~MovementArbitrationScheme() {}

	void* MovementArbitrationScheme_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* MovementArbitrationScheme<NiPoint3>::MovementArbitrationScheme_scalar_deleting_destructor_3(unsigned int flags)
{
	this->MovementArbitrationScheme::~MovementArbitrationScheme();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142518e00

// @f4 0x142518e40
// MovementArbitrationAverageFloat::`scalar deleting destructor'
namespace f4m_142518e50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030e38[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MovementArbitrationAverageFloat_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143030e38;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142518e50

// @f4 0x142518e90
// MovementArbitrationMaxWeightParameters::`scalar deleting destructor'
namespace f4m_142518ea0 {
struct FUN_142518ea0_Object {
    void** vtable;
};

void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern void* DAT_143030e80[];
extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Scalar deleting destructor: resets the vtable to the base scheme and releases the object on request.
FUN_142518ea0_Object* MovementArbitrationMaxWeightParameters_scalar_deleting_destructor(FUN_142518ea0_Object* object, uint32_t flags)
{
    object->vtable = DAT_143030e80;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142518ea0

// @f4 0x142518ee0
// MovementArbitrationMaxWeightPoint::`scalar deleting destructor'
namespace f4m_142518ef0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class NiPoint3;

// src: RTTI (MovementArbitrationScheme<NiPoint3>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class MovementArbitrationScheme
{
public:
	virtual ~MovementArbitrationScheme() {}

	void* MovementArbitrationMaxWeightPoint_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* MovementArbitrationScheme<NiPoint3>::MovementArbitrationMaxWeightPoint_scalar_deleting_destructor(unsigned int flags)
{
	this->MovementArbitrationScheme::~MovementArbitrationScheme();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142518ef0

// @f4 0x142518f30
// NullMovementSelectIdleResult::`scalar deleting destructor'
namespace f4m_142518f40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IMovementPlayIdleResult_dtor(void*, int);

void* NullMovementSelectIdleResult_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    IMovementPlayIdleResult_dtor(apArg1, apArg2);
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
}   // namespace f4m_142518f40

// @f4 0x142518fe0
// BSTSmartPointerIntrusiveRefCount<NullMovementSelectIdleResult>::Acquire   bstsmartpointer.h:416
namespace f4m_142518ff0 {
struct Self_142518ff0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Notify();
};

// Calls the object's third virtual function when the object is not null; returns the object.
Self_142518ff0* BSTSmartPointerIntrusiveRefCount_Acquire(Self_142518ff0* object)
{
    if (object) {
        object->Notify();
    }
    return object;
}
}   // namespace f4m_142518ff0

// @f4 0x142519100
// MovementArbitrationMaxWeight<BSTSmartPointer<IMovementParameters,BSTSmartPointerIntrusiveRefCount> >::Arbitrate   movementarbitrationmaxweight.h:62
namespace f4m_142519110 {
void MovementArbitrationMaxWeight_DoArbitrate(void*, void*, void*);

void MovementArbitrationMaxWeight_Arbitrate(void* apArg1, void* apArg2, void* apArg3)
{
    MovementArbitrationMaxWeight_DoArbitrate(apArg2, apArg3, apArg3);
}
}   // namespace f4m_142519110

// @f4 0x142519110
// MovementArbitrationMaxWeight<NiPoint3>::Arbitrate   movementarbitrationmaxweight.h:62
namespace f4m_142519120 {
void MovementArbitrationMaxWeight_DoArbitrate_2(void *first, void *second);

void MovementArbitrationMaxWeight_Arbitrate_2(void *, void *first, void *second) {
  MovementArbitrationMaxWeight_DoArbitrate_2(first, second);
}
}   // namespace f4m_142519120

// @f4 0x142519250
// MovementArbitrationMaxWeight<NiPoint3>::DoArbitrate   movementarbitrationmaxweight.h:73
namespace f4m_142519260 {
struct Sample_142519260
{
    float weight;
    float x;
    float y;
    float z;
};

struct Vec3_142519260
{
    float x;
    float y;
    float z;
};

class Iter_142519260
{
public:
    virtual void Dummy00();
    virtual bool First(Sample_142519260* out);
    virtual bool Next(Sample_142519260* out);

    bool MovementArbitrationMaxWeight_DoArbitrate_2(Vec3_142519260* best);
};

// Finds the sample with the largest weight; returns whether that weight is positive.
bool Iter_142519260::MovementArbitrationMaxWeight_DoArbitrate_2(Vec3_142519260* best)
{
    Sample_142519260 s;
    s.weight = 0.0f;
    bool result = false;
    if (First(&s)) {
        float bestWeight = s.weight;
        best->x = s.x;
        best->y = s.y;
        best->z = s.z;
        while (Next(&s)) {
            if (s.weight > bestWeight) {
                bestWeight = s.weight;
                best->x = s.x;
                best->y = s.y;
                best->z = s.z;
            }
        }
        result = bestWeight > 0.0f;
    }
    return result;
}
}   // namespace f4m_142519260

// @f4 0x142519330
// NullMovementSelectIdleResult::OnPlayIdleResult   movementmanager.cpp:38
namespace f4m_142519340 {
class NullMovementSelectIdleResult;

void NullMovementSelectIdleResult_OnPlayIdleResult(NullMovementSelectIdleResult*)
{
}
}   // namespace f4m_142519340

// @f4 0x142519340
// BSTSmartPointerIntrusiveRefCount<MovementArbitrationAverageFloat>::Release   bstsmartpointer.h:428
namespace f4m_142519350 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_Release(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_142519350

// @f4 0x142519360
// BSTSmartPointerIntrusiveRefCount<MovementArbitrationMaxWeightParameters>::Release   bstsmartpointer.h:428
namespace f4m_142519370 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_Release_2(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_142519370

// @f4 0x142519380
// BSTSmartPointerIntrusiveRefCount<MovementArbitrationMaxWeightPoint>::Release   bstsmartpointer.h:428
namespace f4m_142519390 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_Release_3(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_142519390

// @f4 0x1425193a0
// BSTSmartPointerIntrusiveRefCount<MovementArbitrationVectorAdd>::Release   bstsmartpointer.h:428
namespace f4m_1425193b0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_Release_4(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_1425193b0

// @f4 0x1425193c0
// BSTSmartPointerIntrusiveRefCount<MovementMessageBlocked>::Release   bstsmartpointer.h:428
namespace f4m_1425193d0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_Release_5(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_1425193d0

// @f4 0x142b3b370
// `dynamic initializer for 'MovementManager::CurrentMovementStateInterfaceName''   movementmanager.cpp:31
namespace f4m_142b3b380 {
class BSFixedString;

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_CurrentMovementStateInterfaceName();

// src: The initializer's string literal supplies the name.
void InitializeCurrentMovementStateFixedString()
{
    BSFixedString_ctor(&MovementManager_CurrentMovementStateInterfaceName, "CurrentMovementState");
    atexit_f(destroy_CurrentMovementStateInterfaceName);
}
}   // namespace f4m_142b3b380

// @f4 0x142b3b3a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3b3b0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3b3b0

// @f4 0x142b3b3c0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3b3d0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3b3d0

// @f4 0x142b3b3e0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3b3f0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3b3f0

// @f4 0x142b3b400
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3b410 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3b410

// @f4 0x142b3b420
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3b430 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3b430

// @f4 0x142c02a90
// `dynamic atexit destructor for 'MovementManager::CurrentMovementStateInterfaceName''
namespace f4m_142c02aa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MovementManager_CurrentMovementStateInterfaceName;
void BSFixedString_dtor(void *object);

void destroy_CurrentMovementStateInterfaceName() { BSFixedString_dtor(&MovementManager_CurrentMovementStateInterfaceName); }
}   // namespace f4m_142c02aa0
