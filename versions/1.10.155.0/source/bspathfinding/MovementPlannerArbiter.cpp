#include "f4_common.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <math.h>
#include <float.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "MemoryManager.h"

// @f4 0x14253afd0
// MovementPlannerArbiter::MovementPlannerArbiter   movementplannerarbiter.cpp:115
namespace f4m_14253afe0 {
class MovementArbiter;
class MovementPlannerArbiter;
struct MovementPlannerManager;

extern const void* DAT_143033648[];
extern const void* DAT_1430336e8[];

MovementArbiter* MovementArbiter_ctor(MovementPlannerArbiter* self);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
MovementPlannerManager* BSTSingletonImplicit_QInstance();

struct ArbitrationState
{
    uint32_t count;
    bool enabled;

    void Init()
    {
        count = 0;
        enabled = true;
    }
};

struct PlannerArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// MovementArbiter base at +0x00, IMovementPlannerSetArbitration interface at +0x18.
class MovementPlannerArbiter
{
public:
    const void* const* vtable;
    uint32_t unk08;
    void* unk10;
    const void* const* arbitrationVtable;
    ArbitrationState state;
    uint32_t unk28;
    PlannerArray planners;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    MovementPlannerManager* manager;

    MovementPlannerArbiter* MovementPlannerArbiter_ctor();
};

// Constructor: builds the MovementArbiter base, installs both vtables, clears the
// state and the planner array, and caches the planner manager singleton.
MovementPlannerArbiter* MovementPlannerArbiter::MovementPlannerArbiter_ctor()
{
    MovementArbiter_ctor(this);
    vtable = DAT_143033648;
    arbitrationVtable = DAT_1430336e8;
    state.Init();
    unk28 = 0;
    planners.Construct();
    unk48 = 0;
    unk50 = 0;
    unk58 = 0;
    unk60 = 0;
    manager = BSTSingletonImplicit_QInstance();
    return this;
}
}   // namespace f4m_14253afe0

// @f4 0x14253b050
// MovementPlannerArbiter::~MovementPlannerArbiter   movementplannerarbiter.cpp:121
namespace f4m_14253b060 {
extern const unsigned char DAT_143033608[];
extern const unsigned char DAT_143033648[];
extern const unsigned char DAT_1430336e8[];
extern unsigned char IMovementPlannerSetArbitration_TypeString[];

void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void IMovementInterface_dtor(void*);
void MovementArbiter_dtor(void*);

struct ArbitrationScheme {
    const void* const* vftable;
    volatile long refCount;
};

typedef void (__fastcall *SchemeDtr)(ArbitrationScheme*, int);

struct RegisterInterface {
    const void* const* vftable;
};

typedef void (__fastcall *UnregisterInterfaceFn)(RegisterInterface*, const unsigned char*);

struct AgentsArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct MovementPlannerArbiter {
    const void* vftableArbiter;
    unsigned int refCount;
    const void* pMovementState;
    const void* vftableSetArbitration;
    float timeSinceLastUnblockedTranslation;
    bool arbitrateResults;
    unsigned int myID;
    AgentsArray agents;
    ArbitrationScheme* spTranslation;
    ArbitrationScheme* spAngle;
    ArbitrationScheme* spParameters;
    RegisterInterface* pRegisterInterface;
    void* pDataTracker;
};

// MovementPlannerArbiter::~MovementPlannerArbiter  // src: PDB 1.10.155
void MovementPlannerArbiter_dtor(MovementPlannerArbiter* self)
{
    self->vftableArbiter = DAT_143033648;
    self->vftableSetArbitration = DAT_1430336e8;

    RegisterInterface* registerInterface = self->pRegisterInterface;
    if (registerInterface != nullptr)
    {
        UnregisterInterfaceFn unregister =
            (UnregisterInterfaceFn)registerInterface->vftable[4];
        unregister(registerInterface, IMovementPlannerSetArbitration_TypeString);
        self->pRegisterInterface = nullptr;
    }

    ArbitrationScheme* scheme = self->spParameters;
    if (scheme != nullptr && _InterlockedDecrement(&scheme->refCount) == 0)
        ((SchemeDtr)scheme->vftable[0])(scheme, 1);

    scheme = self->spAngle;
    if (scheme != nullptr && _InterlockedDecrement(&scheme->refCount) == 0)
        ((SchemeDtr)scheme->vftable[0])(scheme, 1);

    scheme = self->spTranslation;
    if (scheme != nullptr && _InterlockedDecrement(&scheme->refCount) == 0)
        ((SchemeDtr)scheme->vftable[0])(scheme, 1);

    if (self->agents.allocator.data != nullptr)
    {
        self->agents.allocator.Deallocate();
        self->agents.base.size = 0;
    }
    BSTArrayBase_dtor(&self->agents.base);
    BSTArrayHeapAllocator_dtor(&self->agents.allocator);

    self->vftableSetArbitration = DAT_143033608;
    IMovementInterface_dtor(&self->vftableSetArbitration);

    return MovementArbiter_dtor(self);
}
}   // namespace f4m_14253b060

// @f4 0x14253b140
// MovementPlannerArbiter::GetPipelineStage   movementplannerarbiter.cpp:130
namespace f4m_14253b150 {
extern char IMovementPlannerAgent_StageString;

class BGSProcedureRangeExecState
{
public:
    const void* MovementPlannerArbiter_GetPipelineStage() const;
};

const void* BGSProcedureRangeExecState::MovementPlannerArbiter_GetPipelineStage() const
{
    return &IMovementPlannerAgent_StageString;
}
}   // namespace f4m_14253b150

// @f4 0x14253b150
// MovementPlannerArbiter::GetArbiterType   movementplannerarbiter.cpp:140
namespace f4m_14253b160 {
extern int DAT_146594c70;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassArbiterType_2_destroy_typeString();

void* MovementPlannerArbiter_GetArbiterType()
{
    if ((DAT_146594c70 & 1) == 0)
    {
        DAT_146594c70 = DAT_146594c70 | 1;
        BSFixedString_ctor(typeString_f, "Planner Arbiter");
        atexit_f(QClassArbiterType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_14253b160

// @f4 0x14253b1b0
// MovementPlannerArbiter::QClassArbiterType   movementplannerarbiter.cpp:150
namespace f4m_14253b1c0 {
extern int DAT_146594c70;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassArbiterType_2_destroy_typeString();

void* MovementPlannerArbiter_QClassArbiterType()
{
    if ((DAT_146594c70 & 1) == 0)
    {
        DAT_146594c70 = DAT_146594c70 | 1;
        BSFixedString_ctor(typeString_f, "Planner Arbiter");
        atexit_f(QClassArbiterType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_14253b1c0

// @f4 0x14253b210
// MovementPlannerArbiter::GetArbiterSaveType   movementplannerarbiter.cpp:159
namespace f4m_14253b220 {
unsigned char MovementPlannerArbiter_GetArbiterSaveType()
{
    return 2;
}
}   // namespace f4m_14253b220

// @f4 0x14253b220
// MovementPlannerArbiter::QClassArbiterSaveType   movementplannerarbiter.cpp:167
namespace f4m_14253b230 {
// Returns a small constant stage index.
unsigned char MovementPlannerArbiter_QClassArbiterSaveType()
{
    return 2;
}
}   // namespace f4m_14253b230

// @f4 0x14253b230
// MovementPlannerArbiter::Activate   movementplannerarbiter.cpp:174
namespace f4m_14253b240 {
struct RefObject_14253b240
{
    virtual void unk00(int flags);
    long refCount;                                
};

struct Interface_14253b240
{
    virtual void unk00();
    virtual uint32_t unk08();
};

struct Embedded_14253b240
{
    virtual void unk00();
    virtual void unk08(RefObject_14253b240** value);
    virtual void unk10(RefObject_14253b240** value);
    virtual void unk18(RefObject_14253b240** value);
    uint64_t field08;                               
};

struct Context_14253b240
{
    void* unk00;                                  
    void* field08;                                  
    Interface_14253b240* iface;                   
    Embedded_14253b240 embedded;                  
    uint32_t result;                              
};

struct Globals_14253b240
{
    RefObject_14253b240* field00;                 
    void* field08;                                  
    RefObject_14253b240* field10;                 
    RefObject_14253b240* field18;                 
};

extern Globals_14253b240* DAT_146593dc0;

static inline void retain_14253b240(RefObject_14253b240** dest, RefObject_14253b240* const* src)
{
    *dest = *src;
    if (*src)
        _InterlockedIncrement(&(*src)->refCount);
}

static inline void releaseRef_14253b240(RefObject_14253b240* ref)
{
    if (ref && _InterlockedDecrement(&ref->refCount) == 0)
        ref->unk00(1);
}

void MovementPlannerArbiter_Activate(Context_14253b240* context)
{
    context->result = context->iface->unk08();

    RefObject_14253b240* ref1;
    retain_14253b240(&ref1, &DAT_146593dc0->field00);
    context->embedded.unk08(&ref1);
    releaseRef_14253b240(ref1);

    RefObject_14253b240* ref2;
    retain_14253b240(&ref2, &DAT_146593dc0->field10);
    context->embedded.unk10(&ref2);
    releaseRef_14253b240(ref2);

    RefObject_14253b240* ref3;
    retain_14253b240(&ref3, &DAT_146593dc0->field18);
    context->embedded.unk18(&ref3);
    releaseRef_14253b240(ref3);
}
}   // namespace f4m_14253b240

// @f4 0x14253b330
// MovementPlannerArbiter::Init   movementplannerarbiter.cpp:187
namespace f4m_14253b340 {
struct Obj {
    char m_pad_0x0[0x20];
    int m_value;
};

void MovementPlannerArbiter_Init(Obj* self) { self->m_value = 0; }
}   // namespace f4m_14253b340

// @f4 0x14253b340
// MovementPlannerArbiter::RegisterWithController   movementplannerarbiter.cpp:197
namespace f4m_14253b350 {
class MovementPlannerArbiter;

extern const void* IMovementPlannerSetArbitration_TypeString;  // an interface id

struct Registry_14253b350 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementPlannerArbiter's vtable); the function's name is not known. Keeps the registry it is given at +0x60 and
// asks it (its second virtual function) for the interface IMovementPlannerSetArbitration_TypeString, stored at +0x18.
void MovementPlannerArbiter_RegisterWithController(MovementPlannerArbiter* object, Registry_14253b350* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_14253b350**>(bytes + 0x60) = registry;
    registry->Find(&IMovementPlannerSetArbitration_TypeString, bytes + 0x18);
}
}   // namespace f4m_14253b350

// @f4 0x14253b370
// MovementPlannerArbiter::UnregisterWithController   movementplannerarbiter.cpp:210
namespace f4m_14253b380 {
class MovementPlannerArbiter;

extern const void* IMovementPlannerSetArbitration_TypeString;

struct Registry_14253b380 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 12 of MovementPlannerArbiter's vtable); the function's name is not known. Withdraws the interface IMovementPlannerSetArbitration_TypeString from the
// registry kept at +0x60 (its fifth virtual function) and forgets the registry.
void MovementPlannerArbiter_UnregisterWithController(MovementPlannerArbiter* object)
{
    Registry_14253b380*& registry = *reinterpret_cast<Registry_14253b380**>(reinterpret_cast<char*>(object) + 0x60);
    if (registry) {
        registry->Remove(&IMovementPlannerSetArbitration_TypeString);
        registry = 0;
    }
}
}   // namespace f4m_14253b380

// @f4 0x14253b3b0
// MovementPlannerArbiter::UpdateSmallDelta   movementplannerarbiter.cpp:337
namespace f4m_14253b3c0 {
class MovementPlannerArbiter;

void MovementPlannerArbiter_UpdateSmallDelta(MovementPlannerArbiter* object, void* first, void* second);

// src: RTTI (slot 8 of MovementPlannerArbiter's vtable); the function's name is not known. Hands the two parts of the
// record it is given (at +0x8 and +0x10) on to MovementPlannerArbiter_UpdateSmallDelta.
void MovementPlannerArbiter_UpdateSmallDelta_2(MovementPlannerArbiter* object, char* record)
{
    MovementPlannerArbiter_UpdateSmallDelta(object, record + 0x8, record + 0x10);
}
}   // namespace f4m_14253b3c0

// @f4 0x14253b3d0
// MovementPlannerArbiter::UpdateLargeDelta   movementplannerarbiter.cpp:347
namespace f4m_14253b3e0 {
struct Input_14253b3e0
{
    char pad00[8];
    char data[1];               // 0x08
};

class Planner_14253b3e0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Plan(void* input);     // 0x18
};

struct PlannerArray_14253b3e0
{
    Planner_14253b3e0** data;       // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0C;
    uint32_t size;                  // 0x10

    bool empty() const { return !(size > 0); }
    Planner_14253b3e0** begin() { return size == 0 ? 0 : data; }
    Planner_14253b3e0** end() { return size == 0 ? 0 : data + size; }
};

class MovementPlannerArbiter_14253b3e0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void MovementPlannerArbiter_UpdateLargeDelta(Input_14253b3e0* input);     // slot 9

    char pad08[0x30 - 0x08];
    PlannerArray_14253b3e0 planners;    // 0x30
};

void MovementPlannerArbiter_14253b3e0::MovementPlannerArbiter_UpdateLargeDelta(Input_14253b3e0* input)
{
    if (!planners.empty())
    {
        Planner_14253b3e0** it = planners.begin();
        Planner_14253b3e0** last = planners.end();
        for (; it != last; ++it)
            (*it)->Plan(input->data);
    }
}
}   // namespace f4m_14253b3e0

// @f4 0x14253b440
// MovementPlannerArbiter::AddAgent   movementplannerarbiter.cpp:617
namespace f4m_14253b450 {
class BSFixedString;
struct IMovementPlannerAgent;

// The engine's dynamic array: the allocator holds the buffer, BSTArrayBase the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    unsigned int Add(const T& aValue) {
        unsigned int uiCapacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(T));
        if (uiIndex != (unsigned int)-1) {
            ConstructItems<const T&>(uiIndex, 1, aValue);
        }
        return uiIndex;
    }

private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual IMovementPlannerAgent* QueryArbiterInterface(const BSFixedString& arArbiterType);   // vtable +0x18
};

class MovementArbiter {
public:
    virtual ~MovementArbiter();
    virtual const BSFixedString& QArbiterType() const;   // vtable +0x08

    uint8_t pad08[0x10];
};

class IMovementPlannerSetArbitration {
public:
    virtual ~IMovementPlannerSetArbitration();
};

class MovementPlannerArbiter : public MovementArbiter, public IMovementPlannerSetArbitration {
public:
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);

    uint64_t State;      // MovementPlannerArbiter::StateData
    unsigned int MyID;
    BSTArray<IMovementPlannerAgent*, BSTArrayHeapAllocator> pAgentsA;
};

// src: PC_PDB_2019 0x14253b450
bool MovementPlannerArbiter::AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent)
{
    bool bAdded = false;
    if (aspAgent) {
        IMovementPlannerAgent* pAgent = aspAgent->QueryArbiterInterface(QArbiterType());
        bAdded = pAgent != 0;
        if (bAdded) {
            pAgentsA.Add(pAgent);
        }
    }
    return bAdded;
}
}   // namespace f4m_14253b450

// @f4 0x14253b500
// MovementPlannerArbiter::RemoveAgent   movementplannerarbiter.cpp:644
namespace f4m_14253b510 {
struct Holder_14253b510 {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void* GetKey(void* id);
};

struct Obj_14253b510 {
    virtual void V0();
    virtual void* GetId();
    uint8_t unk08[0x28];
    void** data;
    uint32_t capacity;
    uint32_t unk3C;
    BSTArrayBase base;
};

bool MovementPlannerArbiter_RemoveAgent(Obj_14253b510* obj, Holder_14253b510** h) {
    bool ok = false;
    Holder_14253b510* p = *h;
    if (p) {
        void* key = p->GetKey(obj->GetId());
        ok = (key != 0);
        if (ok) {
            uint32_t size = obj->base.size;
            int32_t idx = -1;
            for (uint32_t i = 0; i < size && idx == -1; ++i) {
                if (obj->data[i] == key) {
                    idx = (int32_t)i;
                }
            }
            uint32_t moveCount = 1;
            if (size - (uint32_t)idx - 1 < moveCount) {
                moveCount = size - (uint32_t)idx - 1;
            }
            obj->base.MoveItems(obj->data, (uint32_t)idx, size - moveCount, moveCount, sizeof(void*));
            obj->base.size--;
        }
    }
    return ok;
}
}   // namespace f4m_14253b510

// @f4 0x14253b5d0
// MovementPlannerArbiter::RemoveAllAgents   movementplannerarbiter.cpp:669
namespace f4m_14253b5e0 {
struct Obj {
    char m_pad_0x0[0x30];
    void* m_guard;
    char m_pad_0x38[0x8];
    int m_value;
};

void MovementPlannerArbiter_RemoveAllAgents(Obj* self) { if (self->m_guard) self->m_value = 0; }
}   // namespace f4m_14253b5e0

// @f4 0x14253b5f0
// MovementPlannerArbiter::SetTranslationArbitration   movementplannerarbiter.cpp:236
namespace f4m_14253b600 {
// Intrusive-refcounted object: vtable at +0x00, atomic refcount at +0x08.
// src: reasoned name (refcount slot at +0x08 and virtual release at slot 0 in the setter).
struct RefCountedObject14253b600
{
    virtual void Release(int a_destroy) = 0;   // vtable slot 0
    volatile long refCount;                    // +0x08
};

// Owner of the intrusive pointer at +0x30.  src: reasoned name (MovementPlannerArbiter, virtual slot 1).
struct MovementPlannerArbiter14253b600
{
    void* m_standin00;
    void* m_standin08;
    void* m_standin10;
    void* m_standin18;
    void* m_standin20;
    void* m_standin28;
    RefCountedObject14253b600* m_currentPlan;   // +0x30

    // Installs a new intrusive-refcounted plan, releasing the previous one.
    // src: reasoned name (MovementPlannerArbiter virtual function slot 1).
    void SetCurrentPlan(RefCountedObject14253b600*& a_plan);
};

void MovementPlannerArbiter14253b600::SetCurrentPlan(RefCountedObject14253b600*& a_plan)
{
    RefCountedObject14253b600* pNew = a_plan;
    RefCountedObject14253b600* pOld = m_currentPlan;
    if (pNew == pOld)
        return;
    if (pNew)
        _InterlockedIncrement(&pNew->refCount);
    m_currentPlan = pNew;
    if (pOld)
    {
        if (_InterlockedDecrement(&pOld->refCount) == 0)
            pOld->Release(1);
    }
}
}   // namespace f4m_14253b600

// @f4 0x14253b630
// MovementPlannerArbiter::SetAngleArbitration   movementplannerarbiter.cpp:246
namespace f4m_14253b640 {
class RefCounted_14253b640
{
public:
    virtual ~RefCounted_14253b640();

    void IncRef() { _InterlockedIncrement((long*)&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&refCount) == 0)
            delete this;
    }

    uint32_t refCount;              // 0x08
};

class MovementPlannerArbiter
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void MovementPlannerArbiter_SetAngleArbitration(RefCounted_14253b640* const& object);

    char pad08[0x38 - 0x08];
    RefCounted_14253b640* target;   // 0x38
};

void MovementPlannerArbiter::MovementPlannerArbiter_SetAngleArbitration(RefCounted_14253b640* const& object)
{
    RefCounted_14253b640* old = target;
    RefCounted_14253b640* incoming = object;
    if (incoming != old)
    {
        if (incoming)
            incoming->IncRef();
        target = incoming;
        if (old)
            old->DecRef();
    }
}
}   // namespace f4m_14253b640

// @f4 0x14253b670
// MovementPlannerArbiter::SetMovementParametersArbitration   movementplannerarbiter.cpp:255
namespace f4m_14253b680 {
class MovementPlannerArbiter;

struct Counted_14253b680 {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// src: RTTI (slot 3 of MovementPlannerArbiter's vtable); the function's name is not known. Stores the reference-counted
// pointer it is given at +0x40, taking a reference on it and releasing the old one.
void MovementPlannerArbiter_SetMovementParametersArbitration(MovementPlannerArbiter* object, Counted_14253b680* const* source)
{
    Counted_14253b680* incoming = *source;
    Counted_14253b680*& slot = *reinterpret_cast<Counted_14253b680**>(reinterpret_cast<char*>(object) + 0x40);
    Counted_14253b680* old = slot;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        slot = incoming;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeletingDestructor(1);
        }
    }
}
}   // namespace f4m_14253b680

// @f4 0x14253b6b0
// MovementPlannerArbiter::DoNotArbitrateNextFrame   movementplannerarbiter.cpp:265
namespace f4m_14253b6c0 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;
};

void MovementPlannerArbiter_DoNotArbitrateNextFrame(UnkObject* self) {
    self->unk0C = 0;
}
}   // namespace f4m_14253b6c0

// @f4 0x14253b6c0
// MovementPlannerArbiter::GetArbitrateNextFrame   movementplannerarbiter.cpp:272
namespace f4m_14253b6d0 {
struct Getter14253b6d0 {
    void* f00;
    int f08;
    unsigned char value0c;
};

unsigned char MovementPlannerArbiter_GetArbitrateNextFrame(Getter14253b6d0* self) {
    return self->value0c;
}
}   // namespace f4m_14253b6d0

// @f4 0x14253b6d0
// MovementPlannerArbiter::GetTimeSinceLastUnblockedTranslation   movementplannerarbiter.cpp:1073
namespace f4m_14253b6e0 {
// movss xmm0, dword ptr [rcx + 8]. // src: reasoned name

float MovementPlannerArbiter_GetTimeSinceLastUnblockedTranslation(void* self, void* a2)
{
    return *(float*)((char*)self + 8);
}
}   // namespace f4m_14253b6e0

// @f4 0x14253b6e0
// MovementPlannerArbiter::SaveGame   movementplannerarbiter.cpp:746
namespace f4m_14253b6f0 {
class MovementPlannerArbiter;

struct Stream_14253b6f0 {
    virtual void Unused0();
    virtual void WriteFloat(float value);
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void WriteFlag(bool value);
};

// src: RTTI (slot 13 of MovementPlannerArbiter's vtable); the function's name is not known. Writes the flag at +0x24
// and the float at +0x20 to the stream.
void MovementPlannerArbiter_SaveGame(MovementPlannerArbiter* object, Stream_14253b6f0* stream)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    stream->WriteFlag(*reinterpret_cast<const bool*>(bytes + 0x24));
    stream->WriteFloat(*reinterpret_cast<const float*>(bytes + 0x20));
}
}   // namespace f4m_14253b6f0

// @f4 0x14253b720
// MovementPlannerArbiter::LoadGame   movementplannerarbiter.cpp:755
namespace f4m_14253b730 {
extern "C" void MovementPlannerArbiter_LoadGame(void* self, void* obj)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func50)(void*, void*);
    reinterpret_cast<Func50>(vtable[0x50 / 8])(obj, p + 0x24);
    void** vtable2 = *reinterpret_cast<void***>(obj);
    typedef void (*Func8)(void*, void*);
    reinterpret_cast<Func8>(vtable2[1])(obj, p + 0x20);
}
}   // namespace f4m_14253b730

// @f4 0x14253ccc0
// MovementPlannerAgent::MovementPlannerAgent   movementplannerarbiter.cpp:51
namespace f4m_14253ccd0 {
extern void* DAT_143033728[];
extern void* DAT_1430337a0[];
void MovementAgent_ctor(void* apThis);

void** MovementPlannerAgent_ctor(void** apThis)
{
	MovementAgent_ctor(apThis);
	apThis[0] = DAT_143033728;
	apThis[3] = DAT_1430337a0;
	return apThis;
}
}   // namespace f4m_14253ccd0

// @f4 0x14253cd00
// MovementPlannerAgent::~MovementPlannerAgent   movementplannerarbiter.cpp:56
namespace f4m_14253cd10 {
// IMovementPlannerAgent subobject of MovementPlannerAgent: only its vtable is touched here
struct MovementPlannerAgent_IMovementPlannerAgent {
    const void* const* vtable;
};

// MovementPlannerAgent: a MovementAgent (vtable at +0) implementing IMovementPlannerAgent (vtable at +0x18).  src: RTTI
struct MovementPlannerAgent {
    const void* const* vtable;
    uint8_t unk08[0x10];
    MovementPlannerAgent_IMovementPlannerAgent iface;
};

// vtables of MovementPlannerAgent and of its IMovementPlannerAgent subobject (src: RTTI)
extern const void* const DAT_143033728[];
extern const void* const DAT_1430337a0[];
// IMovementPlannerAgent subobject destructor
void IPipelineStageInterface_dtor(MovementPlannerAgent_IMovementPlannerAgent* iface);
// MovementAgent base destructor
void MovementAgent_dtor(MovementPlannerAgent* agent);

// src: RTTI: destructor of MovementPlannerAgent
void DestroyMovementPlannerAgent(MovementPlannerAgent* agent)
{
    agent->vtable = DAT_143033728;
    agent->iface.vtable = DAT_1430337a0;
    IPipelineStageInterface_dtor(&agent->iface);
    MovementAgent_dtor(agent);
}
}   // namespace f4m_14253cd10

// @f4 0x14253cd40
// MovementPlannerAgent::GetPipelineStageInterface   movementplannerarbiter.cpp:63
namespace f4m_14253cd50 {
extern "C" {
    extern const void* IMovementPlannerAgent_StageString;
}

struct TargetObject
{
    uint8_t unk00[0x18];
};

extern "C" void* MovementPlannerAgent_GetPipelineStageInterface(TargetObject* self, void* ptr)
{
    if (*(void**)ptr == IMovementPlannerAgent_StageString)
    {
        if (self != nullptr)
        {
            return (void*)((uint8_t*)self + 0x18);
        }
    }
    return nullptr;
}
}   // namespace f4m_14253cd50

// @f4 0x14253cd60
// MovementPlannerAgent::GetPlannerAgentType   movementplannerarbiter.cpp:69
namespace f4m_14253cd70 {
struct Virtual2
{
	virtual void F0();
	virtual void F1();
};

void MovementPlannerAgent_GetPlannerAgentType(char* apThis)
{
	reinterpret_cast<Virtual2*>(apThis - 0x18)->F1();
}
}   // namespace f4m_14253cd70

// @f4 0x14253cd80
// MovementPlannerAgentReturnDataSmallDelta::MovementPlannerAgentReturnDataSmallDelta   movementplannerarbiter.cpp:94
namespace f4m_14253cd90 {
// Default position (three consecutive floats).
extern const float NiPoint3_ZERO;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

struct Slot_14253cd90
{
    uint32_t count;     // 0x00
    char pad04[0xc];
};

struct Node_14253cd90
{
    Node_14253cd90* MovementPlannerAgentReturnDataSmallDelta_ctor(void* first, void* second);

    uint32_t flags;             // 0x00
    char pad04[0xc];
    NiPoint3 position;          // 0x10
    char pad1c[4];
    Slot_14253cd90 slots[2];    // 0x20
    uint32_t count;             // 0x40
    char pad44[4];
    void* list;                 // 0x48
    void* first;                // 0x50
    void* second;               // 0x58
    void* unk60;                // 0x60
    void* unk68;                // 0x68
    uint16_t unk70;             // 0x70
    uint8_t unk72;              // 0x72
};

// Resets the node: default position, zeroed counts and pointers, then stores the two given pointers.
Node_14253cd90* Node_14253cd90::MovementPlannerAgentReturnDataSmallDelta_ctor(void* firstValue, void* secondValue)
{
    flags = 0;
    position.x = NiPoint3_ZERO;
    position.y = DAT_145c08da4;
    position.z = DAT_145c08da8;
    list = 0;
    for (int i = 0; i < 2; i++)
        slots[i].count = 0;
    count = 0;
    unk60 = 0;
    unk68 = 0;
    unk70 = 0;
    unk72 = 0;
    first = firstValue;
    second = secondValue;
    return this;
}
}   // namespace f4m_14253cd90

// @f4 0x14253cde0
// MovementPlannerAgentReturnDataSmallDelta::~MovementPlannerAgentReturnDataSmallDelta   movementplannerarbiter.cpp:99
namespace f4m_14253cdf0 {
struct Counted_14253cdf0 {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// Drops the reference the object holds at +0x48; the last reference destroys the pointee (deleting destructor).
void MovementPlannerAgentReturnDataSmallDelta_dtor(char* object)
{
    Counted_14253cdf0* released = *reinterpret_cast<Counted_14253cdf0**>(object + 0x48);
    if (released && _InterlockedDecrement(&released->refCount) == 0) {
        released->DeletingDestructor(1);
    }
}
}   // namespace f4m_14253cdf0

// @f4 0x14253ce10
// `anonymous namespace'::ComputeAccelerationDeceleration   movementplannerarbiter.cpp:370
namespace f4m_14253ce20 {
namespace Movement
{
struct MaxSpeeds
{
    float fSpeed[0x1c];
};
}

// The rotation data the state fills in and the rotation-speed helper writes to.
struct RotationData
{
    uint32_t unk00;
    uint32_t unk04;
    float    fMagnitude;
    uint32_t unk0c;
    NiPoint3 eulerAngles;
    uint32_t unk1c;
};

class MovementVector
{
public:
    uint32_t unk00[4];
    float    fSpeed;
    uint32_t unk14[3];
};

struct IMovementInterface
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual float unk28() const = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40(RotationData& arData) const = 0;
    virtual void unk48() = 0;
    virtual void unk50(Movement::MaxSpeeds& arMaxSpeeds) const = 0;
};

struct IMovementState : IMovementInterface
{
    float DenormalizeAcceleration(float afValue) const;
};

class IMovementParameters
{
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual float unk10() const = 0;
    virtual float unk18() const = 0;
    virtual float unk20() const = 0;
};

namespace MovementUtils
{
void GetMaxRotationSpeedFromSpeed(float afSpeed, Movement::MaxSpeeds const& arMaxSpeeds, NiPoint3& arRotation);
}

extern __m128 DAT_142c48f30;

namespace {
// src: PC_PDB_2019 0x14253ce20
void ComputeAccelerationDeceleration(IMovementState const& arState, IMovementParameters const& arParameters, MovementVector const& arDesiredMovementVector, float& arfOutAcceleration, float& arfOutDeceleration, float& arfOutAngleAcceleration)
{
    Movement::MaxSpeeds maxSpeeds;
    for (unsigned int i = 0; i < 0x1c; ++i) ((uint32_t*)&maxSpeeds)[i] = 0;

    RotationData rotationData;

    arState.unk50(maxSpeeds);
    float currentRotationSpeed = arState.unk28();

    float result;
    if (currentRotationSpeed > maxSpeeds.fSpeed[10])
    {
        arfOutAcceleration = arParameters.unk10() * currentRotationSpeed;
        result = arParameters.unk18() * currentRotationSpeed;
    }
    else
    {
        arfOutAcceleration = arState.DenormalizeAcceleration(arParameters.unk10());
        result = arState.DenormalizeAcceleration(arParameters.unk18());
    }
    arfOutDeceleration = result;

    MovementUtils::GetMaxRotationSpeedFromSpeed(arDesiredMovementVector.fSpeed, maxSpeeds, rotationData.eulerAngles);

    float maxRotationSpeed = rotationData.eulerAngles.z;
    arState.unk40(rotationData);

    float magnitude = _mm_cvtss_f32(_mm_and_ps(_mm_load_ss(&rotationData.fMagnitude), DAT_142c48f30));
    float angleScale = arParameters.unk20();
    arfOutAngleAcceleration = (magnitude > maxRotationSpeed) ? angleScale * magnitude : angleScale * maxRotationSpeed;
}
}
}   // namespace f4m_14253ce20

// @f4 0x14253cf50
// `anonymous namespace'::ComputeRotationSpeed   movementplannerarbiter.cpp:417
namespace f4m_14253cf60 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator*(const NiPoint3& rhs) const {
        return NiPoint3(x * rhs.x, y * rhs.y, rhs.z * z);
    }
};

namespace Movement {
    struct MaxSpeeds {
        float data[28];
        MaxSpeeds() {
            for (int i = 0; i < 28; ++i) {
                data[i] = 0.0f;
            }
        }
    };
}

struct IMovementState {
    virtual ~IMovementState();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual bool GetMaxSpeeds(Movement::MaxSpeeds& arOutMaxSpeeds) const;
};

class IMovementParameters {
public:
    virtual ~IMovementParameters();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void GetMaxRotationSpeedMult(NiPoint3& arOutMult) const;
};

class MovementVector {
public:
    float eulerX, eulerY, eulerZ, eulerPad;
    float fSpeed;
    float pad14, pad18, pad1C;
};

namespace MovementUtils {
    void GetMaxRotationSpeedFromSpeed(float afSpeed, const Movement::MaxSpeeds& arMaxSpeeds, NiPoint3& arOutMaxRotationSpeed);
}

void ComputeRotationSpeed_f(const IMovementState& arState, const IMovementParameters& arParameters, const MovementVector& arDesiredMovementVector, NiPoint3& arOutMaxRotationSpeed) {
    Movement::MaxSpeeds maxSpeeds;
    if (arState.GetMaxSpeeds(maxSpeeds)) {
        NiPoint3 maxRotationSpeed;
        NiPoint3 maxRequestedRotationSpeedMult;
        arParameters.GetMaxRotationSpeedMult(maxRequestedRotationSpeedMult);
        MovementUtils::GetMaxRotationSpeedFromSpeed(arDesiredMovementVector.fSpeed, maxSpeeds, maxRotationSpeed);
        arOutMaxRotationSpeed = maxRotationSpeed * maxRequestedRotationSpeedMult;
    }
}
}   // namespace f4m_14253cf60

// @f4 0x14253d1c0
// `anonymous namespace'::CheckVelocityAgainstObstacles   movementplannerarbiter.cpp:835
namespace f4m_14253d1d0 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
};

struct ProbeDirection
{
    float heading;  // 00
    float length;   // 04
    bool checkSecondary;  // 08
};

struct SecondaryProbe
{
    bool CheckVelocityAgainstPolygons(void* target, const NiPoint3& direction, float radius, float* distance);
};

struct DirectionalProbe
{
    uint8_t unk00[0x40];
    SecondaryProbe secondary;  // 40

    bool MovementPlannerArbiter_CheckVelocityAgainstMovingSpheres(void* target, const NiPoint3& direction, bool exact, float* distance);
    bool CheckVelocityAgainstObstacles_f(void* target, const ProbeDirection* probe, float radius, bool exact, float* distance);
};

bool DirectionalProbe::CheckVelocityAgainstObstacles_f(void* target, const ProbeDirection* probe, float radius, bool exact, float* distance)
{
    NiPoint3 direction = NiPoint3(sinf(probe->heading), cosf(probe->heading), 0.0f) * probe->length;
    *distance = FLT_MAX;
    bool result = MovementPlannerArbiter_CheckVelocityAgainstMovingSpheres(target, direction, exact, distance);
    if (probe->checkSecondary)
    {
        if (!secondary.CheckVelocityAgainstPolygons(target, direction, radius, distance))
            result = false;
    }
    return result;
}
}   // namespace f4m_14253d1d0

// @f4 0x14253d320
// BSTArray<MovementPlannerAgentReturnDataSmallDelta,BSTAlignedScrapArrayAllocator<16>::Allocator>::Add<BSTObjectArena<VelocityObstacle::ObstacleMovingSphere,BSTObjectArenaScrapAlloc,32> &,BSTObjectArena   bstarray.inl:641
namespace f4m_14253d330 {
struct Object : BSTArrayBase
{
    void* __restrict m8;
    uint32_t m10;
    uint8_t pad14[0x4];
    uint8_t m18;
};

struct Object2
{
    uint32_t m0;
    uint8_t pad4[0xc];
    float m10;
    float m14;
    float m18;
    uint8_t pad1c[0x4];
    uint32_t m20;
    uint8_t pad24[0xc];
    uint32_t m30;
    uint8_t pad34[12];
    uint32_t m40;
    uint8_t pad44[0x4];
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    uint16_t m70;
    uint8_t m72;
};

struct Functor
{
    void* __restrict m0;
    void* m8;
};

extern "C" uint8_t DAT_14302e0d8[];
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
static inline void Help_1(Object2*& item)
{
    (&item->m70)[0] = 0;
    (&item->m72)[0] = 0;
}

static __forceinline void Help_2(Object2*& item, void* apArg2, void* apArg3)
{
    (&item->m50)[0] = apArg2;
    (&item->m58)[0] = apArg3;
    (&item->m60)[0] = 0;
}

uint32_t BSTArray_Add(Object* apArg1, void* apArg2, void* apArg3)
{
    uint32_t result;
    
    Functor functor;

    (&functor.m0)[0] = DAT_14302e0d8;
    (&functor.m8)[0] = apArg1;
    uint32_t hoist0 = (&apArg1->m10)[0];
    result = BSTArrayBase_AddUninitialized(0x18 + ((uint8_t*)apArg1), &functor, hoist0, 0x80);
    {
      Object2* item;
    if (0xFFFFFFFF != result)
    {
        auto t1 = (uint8_t*)apArg1->m8;
        item = (Object2*)(t1 + ((uint64_t)result << 7));
        if (item)
        {
            (&item->m0)[0] = 0;
            (&item->m10)[0] = NiPoint3_ZERO;
            (&item->m14)[0] = DAT_145c08da4;
            (&item->m18)[0] = DAT_145c08da8;
            (&item->m48)[0] = 0;
            (&item->m20)[0] = 0;
            (&item->m30)[0] = 0;
            (&item->m40)[0] = 0;
            {
                  Object2*& item_in1 = item;
                  void* apArg2_in1 = apArg2;
                  void* apArg3_in1 = apArg3;
                  (&item_in1->m50)[0] = apArg2_in1;
                  (&item_in1->m58)[0] = apArg3_in1;
                  (&item_in1->m60)[0] = 0;
              }
            (&item->m68)[0] = 0;
            Help_1(item);
          }
        }
    }
    return result;
}
}   // namespace f4m_14253d330

// @f4 0x14253d3e0
// BSTArray<`anonymous namespace'::VelocitySample,BSTSmallArrayHeapAllocator<120> >::Add<float,float,bool>   bstarray.inl:653
namespace f4m_14253d3f0 {
// src: PC_PDB_2019 0x14253d3f0

namespace
{
    class VelocitySample
    {
    public:
        VelocitySample(float aP0, float aP1, bool aP2) : x(aP0), y(aP1), bFlag(aP2) {}

        float x;     // 0x00
        float y;     // 0x04
        bool bFlag;  // 0x08
    };
}

// src: RTTI (class key); the inline block lives at +0x08
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCapacity() const { return sizeFlags & 0x7fffffff; }
    void* GetData() { return (sizeFlags & 0x80000000) ? static_cast<void*>(inlineData) : heapData; }

    uint32_t sizeFlags;  // 0x00
    uint32_t unk04;      // 0x04
    union
    {
        uint8_t inlineData[N];  // 0x08
        void* heapData;         // 0x08
    };
};

template <class T, class Allocator>
class BSTArray
{
public:
    template <class A, class B, class C>
    unsigned int Add(A aP0, B aP1, C aP2)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(T));
        if (index != uint32_t(-1))
        {
            T* pEntry = static_cast<T*>(allocator.GetData()) + index;
            if (pEntry)
            {
                new (pEntry) T(aP0, aP1, aP2);
            }
        }
        return index;
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x80
};

template unsigned int BSTArray<VelocitySample, BSTSmallArrayHeapAllocator<120>>::Add<float, float, bool>(float, float, bool);
}   // namespace f4m_14253d3f0

// @f4 0x14253d590
// Find<IMovementPlannerAgent *,ArrayEqualFunctor<IMovementPlannerAgent *,IMovementPlannerAgent *>,BSTArrayHeapAllocator,IMovementPlannerAgent *>   bstarrayalg.h:197
namespace f4m_14253d5a0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14253d5a0

// @f4 0x14253d5e0
// Find<IMovementPlannerAgent *,BSTArrayHeapAllocator,IMovementPlannerAgent *>   bstarrayalg.h:220
namespace f4m_14253d5f0 {
struct TrackedObject;

// BSTArray<TrackedObject*>: the shared heap block followed by the element count.
struct ObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TrackedObject** items() const { return static_cast<TrackedObject**>(data); }

    uint32_t Find_2(TrackedObject* const& object) const;
};

// Index of the first slot holding object, or 0xffffffff.
uint32_t ObjectArray::Find_2(TrackedObject* const& object) const
{
    uint32_t index = 0xffffffff;
    for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
    {
        if (items()[i] == object)
            index = i;
    }
    return index;
}
}   // namespace f4m_14253d5f0

// @f4 0x14253d630
// AutoRegisterCreator<MovementPlannerArbiter,BSTCreateFactoryManager<BSFixedString,MovementArbiter,32> >::AutoRegisterCreator<MovementPlannerArbiter,BSTCreateFactoryManager<BSFixedString,MovementArbiter   bstcreatefactory.h:124
namespace f4m_14253d640 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementPlannerArbiter;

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
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementArbiter>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementPlannerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPlannerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >(key)
{
}
}   // namespace f4m_14253d640

// @f4 0x14253d680
// AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter,MovementArbiter>,BSTCreateFactoryManager<BSFixedString,MovementArbiter,32> >::AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter,   bstfactory.h:205
namespace f4m_14253d690 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementPlannerArbiter;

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
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementArbiter>* creator = this;
    BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_14253d690

// @f4 0x14253d6d0
// AutoRegisterMovementArbiterCreator<MovementPlannerArbiter>::AutoRegisterMovementArbiterCreator<MovementPlannerArbiter>   movementarbiter.h:157
namespace f4m_14253d6e0 {
// Vtables stored into the object during construction.
extern void* DAT_143033898;
extern void* DAT_1430338d8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_2(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, CreatorObject** owner);
void MovementArbiter_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementArbiterCreator_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_143033898;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_2(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_1430338d8;
    MovementArbiter_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_14253d6e0

// @f4 0x14253d740
// BSTArray<IMovementPlannerAgent *,BSTArrayHeapAllocator>::BSTArray<IMovementPlannerAgent *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14253d750 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14253d750

// @f4 0x14253d760
// BSTArray<`anonymous namespace'::VelocitySample,BSTSmallArrayHeapAllocator<120> >::BSTArray<`anonymous namespace'::VelocitySample,BSTSmallArrayHeapAllocator<120> >   bstarray.inl:56
namespace f4m_14253d770 {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142d18d38;

struct BSTSmallArray_14253d770 {
    uint32_t capacity;
    uint32_t pad04;
    uint8_t unk08[0x78];
    uint32_t size;
    uint32_t pad84;
    void* allocator;
};

extern "C" BSTSmallArray_14253d770* BSTArray_ctor_2(BSTSmallArray_14253d770* self, uint32_t count)
{
    self->capacity = 0x80000000U;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x80);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142d18d38;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(reinterpret_cast<uint8_t*>(self) + 0x80, &functor, count, 0xC);
    return self;
}
}   // namespace f4m_14253d770

// @f4 0x14253d7d0
// BSTArray<MovementPlannerAgentReturnDataSmallDelta,BSTAlignedScrapArrayAllocator<16>::Allocator>::BSTArray<MovementPlannerAgentReturnDataSmallDelta,BSTAlignedScrapArrayAllocator<16>::Allocator>   bstarray.inl:56
namespace f4m_14253d7e0 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const DAT_14302e0d8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);
extern void BSTAlignedScrapArrayAllocatorBase_ctor(void*);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedScrapArrayFor80ByteEntries(uint8_t* fields, uint32_t count) {
    BSTAlignedScrapArrayAllocatorBase_ctor(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {DAT_14302e0d8, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x80);
    return fields;
}
}   // namespace f4m_14253d7e0

// @f4 0x14253d870
// BSTSmallArray<`anonymous namespace'::VelocitySample,10>::BSTSmallArray<`anonymous namespace'::VelocitySample,10>   bstsmallarray.inl:141
namespace f4m_14253d880 {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142d18d38;

struct BSTSmallArray_14253d770 {
    uint32_t capacity;
    uint32_t pad04;
    uint8_t unk08[0x78];
    uint32_t size;
    uint32_t pad84;
    void* allocator;
};

extern "C" BSTSmallArray_14253d770* BSTSmallArray_ctor(BSTSmallArray_14253d770* self, uint32_t count)
{
    self->capacity = 0x80000000U;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x80);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142d18d38;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(reinterpret_cast<uint8_t*>(self) + 0x80, &functor, count, 0xC);
    return self;
}
}   // namespace f4m_14253d880

// @f4 0x14253dad0
// VelocityObstacle::ObstaclePolygon::ObstaclePolygon
namespace f4m_14253dae0 {
void VelocityObstacle_Polygon_ctor(void* object, const void* source);

// Copies the source into the object: the common part with VelocityObstacle_Polygon_ctor, then the 32-bit value at +0xA0; returns the object.
char* VelocityObstacle_ObstaclePolygon_ctor(char* object, const char* source)
{
    VelocityObstacle_Polygon_ctor(object, source);
    *reinterpret_cast<uint32_t*>(object + 0xA0) = *reinterpret_cast<const uint32_t*>(source + 0xA0);
    return object;
}
}   // namespace f4m_14253dae0

// @f4 0x14253db80
// BSTArray<IMovementPlannerAgent *,BSTArrayHeapAllocator>::~BSTArray<IMovementPlannerAgent *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14253db90 {
struct IMovementPlannerAgent;  // IMovementPlannerAgent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<IMovementPlannerAgent*, BSTArrayHeapAllocator>
struct IMovementPlannerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IMovementPlannerAgentPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14253db90

// @f4 0x14253dbc0
// BSTArray<`anonymous namespace'::VelocitySample,BSTSmallArrayHeapAllocator<120> >::~BSTArray<`anonymous namespace'::VelocitySample,BSTSmallArrayHeapAllocator<120> >   bstarray.inl:155
namespace f4m_14253dbd0 {
// BSTArray_dtor_2: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14253dbd0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_14253dbd0 {
    void BSTArray_dtor_2();

    SmallArrayAllocator_14253dbd0 allocator;  // 00
    BSTArrayBase              base;       // 80
};

void SmallArray_14253dbd0::BSTArray_dtor_2()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_14253dbd0

// @f4 0x14253dc00
// BSTArray<MovementPlannerAgentReturnDataSmallDelta,BSTAlignedScrapArrayAllocator<16>::Allocator>::~BSTArray<MovementPlannerAgentReturnDataSmallDelta,BSTAlignedScrapArrayAllocator<16>::Allocator>   bstarray.inl:155
namespace f4m_14253dc10 {
struct Ref
{
    virtual void Delete(uint32_t flags);
    volatile long refCount;
    long a;
};

struct Elem
{
    char pad[0x48];
    Ref* ref;
    char pad2[0x80 - 0x50];
};

void BSTAlignedScrapArrayAllocatorBase_Deallocate(void* self);
void BSTArrayBase_dtor(void* self);
void BSTAlignedScrapArrayAllocatorBase_dtor(void* self);

struct Container
{
    void* field0;
    Elem* data;
    char pad[0x18 - 0x10];
    uint32_t count;

    void BSTArray_dtor_3();
};

void Container::BSTArray_dtor_3()
{
    Elem* e = data;
    if (e)
    {
        uint32_t n0 = count;
        if (n0)
        {
            uint64_t n = n0;
            do
            {
                Ref* r = e->ref;
                if (r)
                {
                    if (_InterlockedDecrement(&r->refCount) == 0)
                        r->Delete(1);
                }
                ++e;
                --n;
            } while (n);
        }
        BSTAlignedScrapArrayAllocatorBase_Deallocate(this);
        count = 0;
    }
    BSTArrayBase_dtor(&count);
    BSTAlignedScrapArrayAllocatorBase_dtor(this);
}
}   // namespace f4m_14253dc10

// @f4 0x14253dcc0
// BSTSmallArray<`anonymous namespace'::VelocitySample,10>::~BSTSmallArray<`anonymous namespace'::VelocitySample,10>
namespace f4m_14253dcd0 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14253dcd0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_14253dcd0 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_14253dcd0 allocator;  // 00
    BSTArrayBase              base;       // 80
};

void SmallArray_14253dcd0::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_14253dcd0

// @f4 0x14253ddf0
// BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters,BSTSmartPointerIntrusiveRefCount> >,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14253de00 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted14253de00 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer14253de00 {
    RefCounted14253de00* object;

    SmartPointer14253de00* BSTSmartPointer_op_assign(const SmartPointer14253de00& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer14253de00* SmartPointer14253de00::BSTSmartPointer_op_assign(const SmartPointer14253de00& other)
{
    RefCounted14253de00* newObject = other.object;
    RefCounted14253de00* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_14253de00

// @f4 0x14253de30
// BSTSmartPointer<MovementArbitrationScheme<MovementVector>,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14253de40 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted14253de40 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer14253de40 {
    RefCounted14253de40* object;

    SmartPointer14253de40* BSTSmartPointer_op_assign_2(const SmartPointer14253de40& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer14253de40* SmartPointer14253de40::BSTSmartPointer_op_assign_2(const SmartPointer14253de40& other)
{
    RefCounted14253de40* newObject = other.object;
    RefCounted14253de40* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_14253de40

// @f4 0x14253de70
// BSTSmartPointer<MovementArbitrationScheme<NiPoint3>,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14253de80 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted14253de80 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer14253de80 {
    RefCounted14253de80* object;

    SmartPointer14253de80* BSTSmartPointer_op_assign_3(const SmartPointer14253de80& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer14253de80* SmartPointer14253de80::BSTSmartPointer_op_assign_3(const SmartPointer14253de80& other)
{
    RefCounted14253de80* newObject = other.object;
    RefCounted14253de80* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_14253de80

// @f4 0x14253e0a0
// AutoRegisterCreator<MovementPlannerArbiter,BSTCreateFactoryManager<BSFixedString,MovementArbiter,32> >::`scalar deleting destructor'
namespace f4m_14253e0b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14253e0b0

// @f4 0x14253e0f0
// AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter,MovementArbiter>,BSTCreateFactoryManager<BSFixedString,MovementArbiter,32> >::`scalar deleting destructor'
namespace f4m_14253e100 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14253e100

// @f4 0x14253e140
// AutoRegisterMovementArbiterCreator<MovementPlannerArbiter>::`scalar deleting destructor'
namespace f4m_14253e150 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementArbiterCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterMovementArbiterCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14253e150

// @f4 0x14253e190
// BSTDerivedCreator<MovementPlannerArbiter,MovementArbiter>::`scalar deleting destructor'
namespace f4m_14253e1a0 {
class MovementArbiter;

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
//   BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementArbiter>* BSTDerivedCreator_MovementPlannerArbiter_ScalarDeletingDestructor(IBSTCreator<MovementArbiter>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementArbiter>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14253e1a0

// @f4 0x14253e1e0
// IMovementAgentDataTracker<IMovementPlannerAgent,MovementPlannerAgentReturnDataSmallDelta>::`scalar deleting destructor'
namespace f4m_14253e1f0 {
// The event sink's virtual table.
extern const void* const DAT_1430338f8[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* IMovementAgentDataTracker_scalar_deleting_destructor(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_1430338f8;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_14253e1f0

// @f4 0x14253e230
// MovementAgentNullTracker<IMovementPlannerAgent,MovementPlannerAgentReturnDataSmallDelta>::`scalar deleting destructor'
namespace f4m_14253e240 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430338f8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MovementAgentNullTracker_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_1430338f8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14253e240

// @f4 0x14253e280
// VisitReturnData<BSTSmartPointer<IMovementParameters,BSTSmartPointerIntrusiveRefCount>,BSTAlignedScrapArrayAllocator<16>::Allocator>::`scalar deleting destructor'
namespace f4m_14253e290 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143033938[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* VisitReturnData_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143033938;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14253e290

// @f4 0x14253e2d0
// VisitReturnData<MovementVector,BSTAlignedScrapArrayAllocator<16>::Allocator>::`scalar deleting destructor'
namespace f4m_14253e2e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementVector;

// src: RTTI (WeightedModifierVisitor<MovementVector>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class WeightedModifierVisitor
{
public:
	virtual ~WeightedModifierVisitor() {}

	void* VisitReturnData_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* WeightedModifierVisitor<MovementVector>::VisitReturnData_scalar_deleting_destructor_2(unsigned int flags)
{
	this->WeightedModifierVisitor::~WeightedModifierVisitor();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14253e2e0

// @f4 0x14253e320
// VisitReturnData<NiPoint3,BSTAlignedScrapArrayAllocator<16>::Allocator>::`scalar deleting destructor'
namespace f4m_14253e330 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class NiPoint3;

// src: RTTI (WeightedModifierVisitor<NiPoint3>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class WeightedModifierVisitor
{
public:
	virtual ~WeightedModifierVisitor() {}

	void* VisitReturnData_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* WeightedModifierVisitor<NiPoint3>::VisitReturnData_scalar_deleting_destructor_3(unsigned int flags)
{
	this->WeightedModifierVisitor::~WeightedModifierVisitor();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14253e330

// @f4 0x14253e370
// WeightedModifierVisitor<BSTSmartPointer<IMovementParameters,BSTSmartPointerIntrusiveRefCount> >::`scalar deleting destructor'
namespace f4m_14253e380 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_143033938[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14253e380 {
    const void* const* vftable;

    EventSink14253e380* WeightedModifierVisitor_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14253e380* EventSink14253e380::WeightedModifierVisitor_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_143033938;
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
}   // namespace f4m_14253e380

// @f4 0x14253e3c0
// WeightedModifierVisitor<MovementVector>::`scalar deleting destructor'
namespace f4m_14253e3d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementVector;

// src: RTTI (WeightedModifierVisitor<MovementVector>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class WeightedModifierVisitor
{
public:
	virtual ~WeightedModifierVisitor() {}

	void* WeightedModifierVisitor_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* WeightedModifierVisitor<MovementVector>::WeightedModifierVisitor_scalar_deleting_destructor_2(unsigned int flags)
{
	this->WeightedModifierVisitor::~WeightedModifierVisitor();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14253e3d0

// @f4 0x14253e410
// WeightedModifierVisitor<NiPoint3>::`scalar deleting destructor'
namespace f4m_14253e420 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class NiPoint3;

// src: RTTI (WeightedModifierVisitor<NiPoint3>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class WeightedModifierVisitor
{
public:
	virtual ~WeightedModifierVisitor() {}

	void* WeightedModifierVisitor_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* WeightedModifierVisitor<NiPoint3>::WeightedModifierVisitor_scalar_deleting_destructor_3(unsigned int flags)
{
	this->WeightedModifierVisitor::~WeightedModifierVisitor();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14253e420

// @f4 0x14253e460
// IMovementPlannerSetArbitration::`scalar deleting destructor'
namespace f4m_14253e470 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementPlannerSetArbitration, vtable slot 0 is its scalar deleting destructor)
class IMovementPlannerSetArbitration
{
public:
	virtual ~IMovementPlannerSetArbitration() { IMovementInterface_dtor(this); }

	void* IMovementPlannerSetArbitration_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementPlannerSetArbitration::IMovementPlannerSetArbitration_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementPlannerSetArbitration::~IMovementPlannerSetArbitration();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14253e470

// @f4 0x14253e4c0
// MovementPlannerAgent::`scalar deleting destructor'
namespace f4m_14253e4d0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// MovementPlannerAgent (src: RTTI)
struct MovementPlannerAgent {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementPlannerAgent;
};

// src: RTTI vtable ??_7MovementPlannerAgent@@6B@
extern const void* const DAT_143033728[];
// src: RTTI vtable ??_7MovementPlannerAgent@@6BIMovementPlannerAgent@@@
extern const void* const DAT_1430337a0[];
void IPipelineStageInterface_dtor(void* object);
void MovementAgent_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementPlannerAgent vtable)
MovementPlannerAgent* MovementPlannerAgent_ScalarDeletingDestructor(MovementPlannerAgent* object, uint32_t flags)
{
    object->vtable = DAT_143033728;
    object->vtableIMovementPlannerAgent = DAT_1430337a0;
    IPipelineStageInterface_dtor(&object->vtableIMovementPlannerAgent);
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14253e4d0

// @f4 0x14253e540
// MovementPlannerAgentReturnDataSmallDelta::`scalar deleting destructor'
namespace f4m_14253e550 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    virtual void vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MovementPlannerAgentReturnDataSmallDelta_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m48 != 0)
    {
        Object2* value = apArg1->m48;
        if (_InterlockedDecrement((long*)&apArg1->m48->m8) == 0)
        {
            value->vf0(1);
        }
    }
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
}   // namespace f4m_14253e550

// @f4 0x14253e5b0
// MovementPlannerArbiter::`scalar deleting destructor'
namespace f4m_14253e5c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementPlannerArbiter_dtor(void*, int);

void* MovementPlannerArbiter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementPlannerArbiter_dtor(apArg1, apArg2);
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
}   // namespace f4m_14253e5c0

// @f4 0x14253e640
// BSTArray<IMovementPlannerAgent *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14253e650 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

// The engine's heap-backed array of pointers.  src: reasoned name
class EntryArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10
};

uint32_t BSTArray_Add_2(EntryArray* array, void* const& entry)
{
    const uint32_t available = array->capacity;
    HeapAllocatorFunctor allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != UINT32_MAX)
    {
        void** slot = static_cast<void**>(array->data) + index;
        if (slot)
            *slot = entry;
    }
    return index;
}
}   // namespace f4m_14253e650

// @f4 0x14253e6a0
// BSTArray<IMovementPlannerAgent *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14253e6b0 {
struct IMovementPlannerAgent;  // IMovementPlannerAgent

// BSTArray<IMovementPlannerAgent*, BSTArrayHeapAllocator>
struct IMovementPlannerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IMovementPlannerAgentPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IMovementPlannerAgent*));
}
}   // namespace f4m_14253e6b0

// @f4 0x14253e6e0
// BSTArray<`anonymous namespace'::VelocitySample,BSTSmallArrayHeapAllocator<120> >::AddUninitialized   bstarray.inl:731
namespace f4m_14253e6f0 {
// The storage of a small array: elements live in place until they outgrow the in-place buffer.  src: RTTI (functor's
// template argument)
template <uint32_t InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char inlineData[InlineBytes];
    };
};

// A small array of 12-byte elements with room for ten in place, laid out as the engine's dynamic array.
struct SmallRecordArray : BSTSmallArrayHeapAllocator<120>, BSTArrayBase {
    uint32_t BSTArray_AddUninitialized();
};

// Appends room for one element and returns its index, or -1 when the array could not grow.
uint32_t SmallRecordArray::BSTArray_AddUninitialized()
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> > functor(this);
    return AddUninitialized(functor, capacity, 12);
}
}   // namespace f4m_14253e6f0

// @f4 0x14253e720
// BSTArray<MovementPlannerAgentReturnDataSmallDelta,BSTAlignedScrapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14253e730 {
extern const void* const DAT_14302e0d8[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedScrapEntryOfSize80(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x10);
    const void* callback[] = {DAT_14302e0d8, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x18)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x80);
}
}   // namespace f4m_14253e730

// @f4 0x14253e760
// BSTObjectArena<VelocityObstacle::ObstacleMovingSphere,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14253e770 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary380(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x380) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x380);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_14253e770

// @f4 0x14253e7d0
// BSTObjectArena<VelocityObstacle::ObstaclePolygon,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14253e7e0 {
struct Page
{
    unsigned char data[0x1500];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1500 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_Begin(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_Begin(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace f4m_14253e7e0

// @f4 0x14253e840
// BSTArray<IMovementPlannerAgent *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14253e850 {
struct IMovementPlannerAgent;  // IMovementPlannerAgent

// BSTArray<IMovementPlannerAgent*, BSTArrayHeapAllocator>
struct IMovementPlannerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IMovementPlannerAgentPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14253e850

// @f4 0x14253e870
// BSTArray<`anonymous namespace'::VelocitySample,BSTSmallArrayHeapAllocator<120> >::Clear   bstarray.inl:1188
namespace f4m_14253e880 {
// BSTArray_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14253e880 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
};

struct SmallArray_14253e880 {
    void BSTArray_Clear(bool a_freeMemory);

    SmallArrayAllocator_14253e880 allocator;  // 00
    BSTArrayBase              base;       // 80
};

void SmallArray_14253e880::BSTArray_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_14253e880

// @f4 0x14253e8b0
// BSTArray<MovementPlannerAgentReturnDataSmallDelta,BSTAlignedScrapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_14253e8c0 {
struct Ref
{
    virtual void Delete(uint32_t flags);
    volatile long refCount;
    long a;
};

struct Elem
{
    char pad[0x48];
    Ref* ref;
    char pad2[0x80 - 0x50];
};

// BSTAlignedScrapArrayAllocatorBase::Deallocate
void BSTAlignedScrapArrayAllocatorBase_Deallocate(void* self);

// src: PC_PDB_2019 0x14253e8c0
struct Container
{
    void* field0;
    Elem* data;
    char pad[0x18 - 0x10];
    uint32_t count;

    void Clear(bool abFreeMemory);
};

void Container::Clear(bool abFreeMemory)
{
    Elem* e = data;
    if (e)
    {
        uint32_t n0 = count;
        if (n0)
        {
            uint64_t n = n0;
            do
            {
                Ref* r = e->ref;
                if (r)
                {
                    if (_InterlockedDecrement(&r->refCount) == 0)
                        r->Delete(1);
                }
                ++e;
                --n;
            } while (n);
        }
        if (abFreeMemory)
            BSTAlignedScrapArrayAllocatorBase_Deallocate(this);
        count = 0;
    }
}
}   // namespace f4m_14253e8c0

// @f4 0x14253e930
// BSTDerivedCreator<MovementPlannerArbiter,MovementArbiter>::Create   bstcreatefactory.h:110
namespace f4m_14253e940 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementArbiter;

class MovementPlannerArbiter;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementArbiter* MovementPlannerArbiter_ctor(void* memory);  // MovementPlannerArbiter's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>'s vtable, shared by the factory classes built on it). Makes a new MovementPlannerArbiter on the
// engine heap for this creator.
MovementArbiter* Create(BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x70, 0, false);
    if (memory) {
        return MovementPlannerArbiter_ctor(memory);
    }
    return 0;
}
}   // namespace f4m_14253e940

// @f4 0x14253e980
// BSTDerivedCreator<MovementPlannerArbiter,MovementArbiter>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementArbiter_DESTRUCTOR_DECLARED")
namespace f4m_14253e990 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementArbiter_DESTRUCTOR_DECLARED
#define MovementArbiter_DESTRUCTOR_DECLARED
class MovementArbiter {
public:
    virtual ~MovementArbiter();
};
#endif

void BSTDerivedCreator_Destroy(void*, MovementArbiter* product)
{
    delete product;
}
}   // namespace f4m_14253e990
#pragma pop_macro("MovementArbiter_DESTRUCTOR_DECLARED")

// @f4 0x14253e9a0
// BSTArray<IMovementPlannerAgent *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14253e9b0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_14253e9b0

// @f4 0x14253e9b0
// BSTArray<`anonymous namespace'::VelocitySample,BSTSmallArrayHeapAllocator<120> >::DestructItems   bstarray.inl:1452
namespace f4m_14253e9c0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_14253e9c0

// @f4 0x14253e9c0
// BSTArray<MovementPlannerAgentReturnDataSmallDelta,BSTAlignedScrapArrayAllocator<16>::Allocator>::DestructItems   bstarray.inl:1452
namespace f4m_14253e9d0 {
class BSIntrusiveRefCountedMovementData {
public:
    virtual ~BSIntrusiveRefCountedMovementData();
    long refCount;
};

class __declspec(align(16)) MovementPlannerAgentReturnDataSmallDelta {
public:
    ~MovementPlannerAgentReturnDataSmallDelta()
    {
        BSIntrusiveRefCountedMovementData* object = movementData;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    unsigned char beforeMovementData[0x48];
    BSIntrusiveRefCountedMovementData* movementData;
    unsigned char afterMovementData[0x30];
};

template<unsigned Alignment>
class BSTAlignedScrapArrayAllocator {
public:
    class Allocator {
    public:
        void* scrapHeap;
        void* data;
        unsigned capacity;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef MovementPlannerAgentReturnDataSmallDelta Delta;
template<>
// src: PC_PDB_2019 0x14253e9d0
void BSTArray<Delta, BSTAlignedScrapArrayAllocator<16>::Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    Delta* first = static_cast<Delta*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Delta();
}
}   // namespace f4m_14253e9d0

// @f4 0x14253ea90
// VisitReturnData<BSTSmartPointer<IMovementParameters,BSTSmartPointerIntrusiveRefCount>,BSTAlignedScrapArrayAllocator<16>::Allocator>::GetFirst   movementplannerarbiter.cpp:299
namespace f4m_14253eaa0 {
// Refcounted object stored by the visited array: vptr at +0, refcount at +8.
// src: reasoned (same pointee shape as the other intrusive-refcount BSTSmartPointer claims)
class RefObject {
public:
    virtual ~RefObject();
    volatile long refCount;   // +0x08
};

// The visited container: byte data block at +8, element count at +0x18.
// src: reasoned
struct VisitContainer {
    uint32_t unk00;    // +0x00
    uint32_t unk04;    // +0x04
    char*    data;     // +0x08, raw byte block
    uint32_t unk10;    // +0x10
    uint32_t unk14;    // +0x14
    uint32_t count;    // +0x18
};

// One element of the visited block: dword value at +0, refcounted pointer at +8 (16-byte stride).
// src: reasoned
struct VisitElement {
    uint32_t   value;    // +0x00
    uint32_t   unk04;    // +0x04
    RefObject* object;   // +0x08
};

// The visitor's out value: dword + refcounted pointer.
// src: reasoned
struct VisitOut {
    uint32_t   value;    // +0x00
    uint32_t   unk04;    // +0x04
    RefObject* object;   // +0x08
};

// The VisitReturnData<BSTSmartPointer<...>, Allocator> stand-in; vtable slot 1 is the target.
// src: RTTI (owner name in the pack)
class VisitReturnData {
public:
    virtual void v00();          // slot 0 (not modelled further)
    bool VisitReturnData_GetFirst(VisitOut* out);

    VisitContainer* container;   // +0x08
    int32_t         field10;     // +0x10, reset before the read
    int32_t         offset;      // +0x14, byte offset into container->data
};

bool VisitReturnData::VisitReturnData_GetFirst(VisitOut* out)
{
    VisitContainer* c = container;
    bool empty = c->count == 0;
    if (!empty) {
        field10 = 0;
        VisitElement* e = (VisitElement*)(c->data + offset);
        out->value = e->value;
        RefObject* pNew = e->object;
        RefObject* pOld = out->object;
        if (pNew != pOld) {
            if (pNew != nullptr) {
                _InterlockedIncrement(&pNew->refCount);
            }
            out->object = pNew;
            if (pOld != nullptr && _InterlockedDecrement(&pOld->refCount) == 0) {
                delete pOld;
            }
        }
    }
    return !empty;
}
}   // namespace f4m_14253eaa0

// @f4 0x14253eb00
// VisitReturnData<MovementVector,BSTAlignedScrapArrayAllocator<16>::Allocator>::GetFirst   movementplannerarbiter.cpp:299
namespace f4m_14253eb10 {
// src: PC_PDB_2019 0x14253eb10
struct W4Mod
{
    uint32_t f00;   // 0x00
    char     pad[0xc];
    __m128   v10;   // 0x10
    uint32_t f20;   // 0x20
};

struct W4Inner
{
    char     pad0[8];
    uint64_t arrayBase; // 0x08
    char     pad10[8];
    uint32_t flags;     // 0x18
};

struct W4Self
{
    char     pad0[8];
    W4Inner* pInner;  // 0x08
    uint32_t field10; // 0x10
    int32_t  index;   // 0x14
};


bool VisitReturnData_GetFirst_2(W4Self* self, W4Mod* out) {
    W4Inner* inner = self->pInner;
    bool empty = (inner->flags == 0);
    if (!empty) {
        int64_t idx = self->index;
        self->field10 = 0;
        const W4Mod* src = (const W4Mod*)(inner->arrayBase + idx);
        out->f00 = src->f00;
        out->v10 = src->v10;
        out->f20 = src->f20;
    }
    return !empty;
}
}   // namespace f4m_14253eb10

// @f4 0x14253eb40
// VisitReturnData<NiPoint3,BSTAlignedScrapArrayAllocator<16>::Allocator>::GetFirst   movementplannerarbiter.cpp:299
namespace f4m_14253eb50 {
struct Values
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct Source
{
    uint8_t unknown000[8];
    uint8_t* data;
    uint8_t unknown010[8];
    uint32_t count;
};

struct Object
{
    uint8_t unknown000[8];
    Source* source;
    uint32_t unknown010;
    int32_t index;
};

bool VisitReturnData_GetFirst_3(Object* object, Values* output)
{
    Source* source = object->source;
    bool empty = (source->count == 0);
    if (!empty)
    {
        int32_t index = object->index;
        object->unknown010 = 0;
        const Values* values = (const Values*)(source->data + index);
        output->unknown000 = values->unknown000;
        output->unknown004 = values->unknown004;
        output->unknown008 = values->unknown008;
        output->unknown00c = values->unknown00c;
    }
    return !empty;
}
}   // namespace f4m_14253eb50

// @f4 0x14253eb80
// VisitReturnData<BSTSmartPointer<IMovementParameters,BSTSmartPointerIntrusiveRefCount>,BSTAlignedScrapArrayAllocator<16>::Allocator>::GetNext   movementplannerarbiter.cpp:313
namespace f4m_14253eb90 {
struct RefObj
{
	void** vtable;
	volatile long ref;
};

struct SmartPtr
{
	RefObj* ptr;
	SmartPtr& operator=(const SmartPtr& other)
	{
		RefObj* next = other.ptr;
		RefObj* old = ptr;
		if (next != old)
		{
			if (next)
				_InterlockedIncrement(&next->ref);
			ptr = next;
			if (old)
			{
				if (!_InterlockedDecrement(&old->ref))
				{
					void** vt = old->vtable;
					typedef void (Fn)(RefObj*, unsigned int);
					((Fn*)vt[0])(old, 1);
				}
			}
		}
		return *this;
	}
};

struct DeltaArray
{
	char* f0;
	char* data;
	char* f10;
	unsigned int count;
};

struct Delta
{
	unsigned int weight;
	unsigned int pad;
	SmartPtr value;
};

struct VisitData
{
	void* vptr;
	DeltaArray* arr;
	unsigned int index;
	int deltaOffset;
};

struct WeightedModifier
{
	unsigned int weight;
	unsigned int pad;
	SmartPtr value;
};

// src: PC_PDB_2019 0x14253eb90
bool VisitReturnData_GetNext(VisitData* self, WeightedModifier* out)
{
	++self->index;
	bool b = self->arr->count > self->index;
	if (b)
	{
		Delta* d = (Delta*)((char*)self->arr->data + ((unsigned __int64)self->index << 7) + (unsigned __int64)(__int64)self->deltaOffset);
		out->weight = d->weight;
		out->value = d->value;
	}
	return b;
}
}   // namespace f4m_14253eb90

// @f4 0x14253ebf0
// VisitReturnData<MovementVector,BSTAlignedScrapArrayAllocator<16>::Allocator>::GetNext   movementplannerarbiter.cpp:313
namespace f4m_14253ec00 {
template <int Alignment>
struct BSTAlignedScrapArrayAllocator
{
    class Allocator
    {
    public:
        void* heap;
        void* data;
        uint32_t capacity;
    };
};

class MovementVector
{
public:
    MovementVector& operator=(const MovementVector& other)
    {
        direction = other.direction;
        speed = other.speed;
        return *this;
    }

    __m128 direction;
    float speed;
};

class IMovementParameters;

template <class T>
struct WeightedValue
{
    float weight;
    T value;
};

struct MovementParametersPointer
{
    IMovementParameters* object;
};

// One modifier's weighted results; the visitors walk one member of each.
__declspec(align(16)) struct MovementModifierData
{
    WeightedValue<MovementVector> vector;
    WeightedValue<NiPoint3> point;
    WeightedValue<MovementParametersPointer> parameters;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

template <class Allocator>
struct MovementModifierArray : Allocator, BSTArrayBase
{
    MovementModifierData* GetData() const { return static_cast<MovementModifierData*>(this->data); }
};

template <class T>
class WeightedModifierVisitor
{
public:
    virtual ~WeightedModifierVisitor();
};

template <class T, class Allocator>
class VisitReturnData : public WeightedModifierVisitor<T>
{
public:
    const MovementModifierArray<Allocator>* array;
    uint32_t index;
    WeightedValue<T> MovementModifierData::*member;

    bool VisitReturnData_GetNext_2(WeightedValue<T>& out);
};

// Steps to the next modifier and copies its weighted vector out; false past the end.
template <>
bool VisitReturnData<MovementVector, BSTAlignedScrapArrayAllocator<16>::Allocator>::VisitReturnData_GetNext_2(WeightedValue<MovementVector>& out)
{
    ++index;
    bool valid = array->size > index;
    if (valid)
        out = array->GetData()[index].*member;
    return valid;
}
}   // namespace f4m_14253ec00

// @f4 0x14253ec30
// VisitReturnData<NiPoint3,BSTAlignedScrapArrayAllocator<16>::Allocator>::GetNext   movementplannerarbiter.cpp:313
namespace f4m_14253ec40 {
struct FUN_14253ec40_Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct FUN_14253ec40_Outer {
    uint64_t unk00;
    FUN_14253ec40_Inner* inner;
    uint32_t unk10;
    int32_t unk14;
};

extern "C" bool VisitReturnData_GetNext_3(FUN_14253ec40_Outer* self, uint32_t* out)
{
    ++self->unk10;
    FUN_14253ec40_Inner* inner = self->inner;
    uint32_t count = self->unk10;
    bool valid = inner->unk18 > count;
    if (valid) {
        uint8_t* base = reinterpret_cast<uint8_t*>(inner->unk08);
        uint64_t offset = static_cast<uint64_t>(count) << 7;
        offset += static_cast<int64_t>(self->unk14);
        uint32_t* src = reinterpret_cast<uint32_t*>(base + offset);
        out[0] = src[0];
        out[1] = src[1];
        out[2] = src[2];
        out[3] = src[3];
    }
    return valid;
}
}   // namespace f4m_14253ec40

// @f4 0x14253ec80
// BSTArray<`anonymous namespace'::VelocitySample,BSTSmallArrayHeapAllocator<120> >::InitialReserve   bstarray.inl:1486
namespace f4m_14253ec90 {
extern const void* const DAT_142d18d38[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayForCByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142d18d38, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x80), callback, count, 0xc);
}
}   // namespace f4m_14253ec90

// @f4 0x14253ecc0
// BSTArray<MovementPlannerAgentReturnDataSmallDelta,BSTAlignedScrapArrayAllocator<16>::Allocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14253ecd0 {
extern const void* const DAT_14302e0d8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveAlignedScrapArrayFor80ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_14302e0d8, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x18), callback, count, 0x80);
}
}   // namespace f4m_14253ecd0

// @f4 0x14253ed00
// BSTArray<IMovementPlannerAgent *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14253ed10 {
struct IMovementPlannerAgent;  // IMovementPlannerAgent

// BSTArray<IMovementPlannerAgent*, BSTArrayHeapAllocator>
struct IMovementPlannerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void IMovementPlannerAgentPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(IMovementPlannerAgent*));
}
}   // namespace f4m_14253ed10

// @f4 0x14253ed70
// BSTSingletonImplicit<MovementAgentNullTracker<IMovementPlannerAgent,MovementPlannerAgentReturnDataSmallDelta> >::QInstance   bstsingleton.h:412
namespace f4m_14253ed80 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct StaticObject {
    void* vtable;
};

extern int DAT_146594c74;
extern uint32_t DAT_146594c80;
extern StaticObject DAT_146594c78;
extern char DAT_143033910;
extern void QInstance_10_destroy_instance();

void atexit_f(void (*function)());

static inline int BeginInit(int* flag)
{
    int state = *flag;
    if (state != 2) {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(flag), 1, 0);
        if (state == 1) {
            unsigned int tries = 0;
            do {
                unsigned long delay;
                if (tries < 10000) {
                    ++tries;
                    delay = 0;
                } else {
                    delay = 1;
                }
                Sleep(delay);
                state = *flag;
            } while (state == 1);
        }
    }
    return state;
}

// Returns a lazily constructed static object, guarded by a spin-wait initialisation flag.
StaticObject* BSTSingletonImplicit_QInstance()
{
    int state = BeginInit(&DAT_146594c74);
    if ((DAT_146594c80 & 1) == 0) {
        DAT_146594c80 |= 1;
        DAT_146594c78.vtable = &DAT_143033910;
        atexit_f(QInstance_10_destroy_instance);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_146594c74 = 2;
    }
    return &DAT_146594c78;
}
}   // namespace f4m_14253ed80

// @f4 0x14253eeb0
// BSTArray<IMovementPlannerAgent *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14253eec0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_14253eec0

// @f4 0x14253ef30
// MovementAgentNullTracker<IMovementPlannerAgent,MovementPlannerAgentReturnDataSmallDelta>::TrackAgentData   movementagentdatatracker.h:73
namespace f4m_14253ef40 {
struct IMovementPlannerAgent;
class MovementPlannerAgentReturnDataSmallDelta;
template <class Agent, class Data>
class MovementAgentNullTracker;

void MovementAgentNullTracker_TrackAgentData(MovementAgentNullTracker<IMovementPlannerAgent, MovementPlannerAgentReturnDataSmallDelta>*)
{
}
}   // namespace f4m_14253ef40

// @f4 0x14253ef40
// BSTArray<IMovementPlannerAgent *,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_14253ef50 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_14253ef50 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin(Source_14253ef50* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_14253ef50

// @f4 0x14253ef60
// BSTObjectArena<VelocityObstacle::ObstacleMovingSphere,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_14253ef70 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary380_14253ef70(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x380) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x380);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_14253ef70

// @f4 0x14253efd0
// BSTObjectArena<VelocityObstacle::ObstaclePolygon,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_14253efe0 {
struct Page
{
    unsigned char data[0x1500];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1500 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_begin(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_begin(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace f4m_14253efe0

// @f4 0x142b3cb00
// `dynamic initializer for 'IMovementPlannerAgent::StageString''   movementplannerarbiter.cpp:75
namespace f4m_142b3cb10 {
class BSFixedString;

extern BSFixedString IMovementPlannerAgent_StageString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_StageString();
extern int atexit_f(void (*cleanup)());

void init_StageString()
{
    BSFixedString_ctor(&IMovementPlannerAgent_StageString, "Planner Stage");
    atexit_f(destroy_StageString);
}
}   // namespace f4m_142b3cb10

// @f4 0x142b3cb30
// `dynamic initializer for 'IMovementPlannerSetArbitration::TypeString''   movementplannerarbiter.cpp:74
namespace f4m_142b3cb40 {
class BSFixedString;

extern BSFixedString IMovementPlannerSetArbitration_TypeString;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementPlannerSetArbitrationFixedString()
{
    BSFixedString_ctor(&IMovementPlannerSetArbitration_TypeString, "IMovementPlannerSetArbitration");
    atexit_f(destroy_TypeString);
}
}   // namespace f4m_142b3cb40

// @f4 0x142b3cb60
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3cb70 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3cb70

// @f4 0x142b3cb80
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3cb90 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3cb90

// @f4 0x142b3cba0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b3cbb0 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142b3cbb0

// @f4 0x142b3cbc0
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b3cbd0 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142b3cbd0

// @f4 0x142b3cbe0
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b3cbf0 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142b3cbf0

// @f4 0x142b3cd80
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3cd90 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3cd90

// @f4 0x142b3cef0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3cf00 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3cf00

// @f4 0x142b3cf10
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3cf20 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3cf20

// @f4 0x142c032c0
// `dynamic atexit destructor for 'IMovementPlannerAgent::StageString''
namespace f4m_142c032d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementPlannerAgent_StageString;
void BSFixedString_dtor(void *object);

void destroy_StageString() { BSFixedString_dtor(&IMovementPlannerAgent_StageString); }
}   // namespace f4m_142c032d0

// @f4 0x142c032d0
// `dynamic atexit destructor for 'IMovementPlannerSetArbitration::TypeString''
namespace f4m_142c032e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementPlannerSetArbitration_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString() { BSFixedString_dtor(&IMovementPlannerSetArbitration_TypeString); }
}   // namespace f4m_142c032e0

// @f4 0x142c032e0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementPlannerArbiter''
namespace f4m_142c032f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_14302ed88;
extern void* DAT_146594c58;

void destroy_autoRegisterMovementPlannerArbiter()
{
    DAT_146594c58 = &DAT_14302ed88;
}
}   // namespace f4m_142c032f0

// @f4 0x142c033f0
// `BSTSingletonImplicit<MovementAgentNullTracker<IMovementPlannerAgent,MovementPlannerAgentReturnDataSmallDelta> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142c03400 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_1430338f8;
extern void* DAT_146594c78;

void QInstance_10_destroy_instance_2()
{
    DAT_146594c78 = &DAT_1430338f8;
}
}   // namespace f4m_142c03400

// @f4 0x142c03400
// `MovementPlannerArbiter::QClassArbiterType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c03410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassArbiterType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c03410
