#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <float.h>

// @f4 0x142543b40
// IMovementQueryActorAvoidance::~IMovementQueryActorAvoidance   movementagentactoravoider.cpp:76
namespace f4m_142543b50 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_143034260;
extern "C" void IMovementInterface_dtor(Obj*);
void IMovementQueryActorAvoidance_dtor(Obj* self) { self->m_value = &DAT_143034260; IMovementInterface_dtor(self); }
}   // namespace f4m_142543b50

// @f4 0x142543cf0
// MovementAgentActorAvoider::GetPipelineStageInterface   movementagentactoravoider.cpp:188
namespace f4m_142543d00 {
class MovementAgentActorAvoider;

extern void* IMovementPathManagerAgent_StageString;  // an interface id
extern void* IMovementPlannerAgent_StageString;  // an interface id

// src: RTTI (slot 3 of MovementAgentActorAvoider's vtable); the function's name is not known. Returns the object's interface for the id
// it is asked for: +0x20 for IMovementPathManagerAgent_StageString, +0x18 for IMovementPlannerAgent_StageString, otherwise null.
void* MovementAgentActorAvoider_GetPipelineStageInterface(MovementAgentActorAvoider* object, void* const* id)
{
    void* key = *id;
    if (key == IMovementPathManagerAgent_StageString) {
        return object ? reinterpret_cast<char*>(object) + 0x20 : 0;
    }
    if (key == IMovementPlannerAgent_StageString) {
        return object ? reinterpret_cast<char*>(object) + 0x18 : 0;
    }
    return 0;
}
}   // namespace f4m_142543d00

// @f4 0x142543d30
// MovementAgentActorAvoider::RegisterWithController   movementagentactoravoider.cpp:251
namespace f4m_142543d40 {
class MovementAgentActorAvoider;

extern const void* IMovementQueryActorAvoidance_TypeString;  // an interface id

struct Registry_142543d40 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementAgentActorAvoider's vtable); the function's name is not known. Keeps the registry it is given at +0x38 and
// asks it (its second virtual function) for the interface IMovementQueryActorAvoidance_TypeString, stored at +0x28.
void MovementAgentActorAvoider_RegisterWithController(MovementAgentActorAvoider* object, Registry_142543d40* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_142543d40**>(bytes + 0x38) = registry;
    registry->Find(&IMovementQueryActorAvoidance_TypeString, bytes + 0x28);
}
}   // namespace f4m_142543d40

// @f4 0x142543d60
// MovementAgentActorAvoider::UnregisterWithController   movementagentactoravoider.cpp:265
namespace f4m_142543d70 {
// The name of the empty avoidance state.  src: reasoned name
extern "C" char IMovementQueryActorAvoidance_TypeString[];

// An avoidance object with a virtual release entry.  src: reasoned name
// (0x142543d70 is MovementAgentActorAvoider, virtual function slot 10)
struct AvoidanceObject
{
    virtual void unused00();
    virtual void unused08();
    virtual void unused10();
    virtual void unused18();
    virtual void SetName(const char* name);
};

// Actor avoidance state: a reference to an avoidance object at +0x38.
// src: RTTI (MovementAgentActorAvoider)
struct MovementAgentActorAvoider
{
    uint8_t unknown000[0x38];   // 0x00
    AvoidanceObject* target;    // 0x38

    void Reset();
};

// src: RTTI (MovementAgentActorAvoider, virtual function slot 10)
void MovementAgentActorAvoider::Reset()
{
    if (this->target != NULL) {
        this->target->SetName(IMovementQueryActorAvoidance_TypeString);
        this->target = NULL;
    }
}
}   // namespace f4m_142543d70

// @f4 0x142543da0
// MovementAgentActorAvoider::Activate   movementagentactoravoider.cpp:288
namespace f4m_142543db0 {
class MovementAgentActorAvoider;

struct Source_142543db0 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementAgentActorAvoider's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x30.
void MovementAgentActorAvoider_Activate(MovementAgentActorAvoider* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x30) = (*reinterpret_cast<Source_142543db0**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_142543db0

// @f4 0x142543dd0
// MovementAgentActorAvoider::Init   movementagentactoravoider.cpp:297
namespace f4m_142543de0 {
class IMovementParameters
{
public:
    virtual ~IMovementParameters();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04(uint32_t& handle) const;
};

// MovementAgent base first; the avoided actor's handle is kept at +0x68.
class MovementAgentActorAvoider
{
public:
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t actorHandle;

    void MovementAgentActorAvoider_Init(const IMovementParameters& source);
};

// Copies the actor handle reported by the source into this avoider.
void MovementAgentActorAvoider::MovementAgentActorAvoider_Init(const IMovementParameters& source)
{
    uint32_t handle;
    source.Unk04(handle);
    actorHandle = handle;
}
}   // namespace f4m_142543de0

// @f4 0x142543e00
// MovementAgentActorAvoider::GetAgentType   movementagentactoravoider.cpp:202
namespace f4m_142543e10 {
extern int DAT_146594d58;
extern unsigned char TypeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_TypeString();

void* MovementAgentActorAvoider_GetAgentType()
{
    if ((DAT_146594d58 & 1) == 0)
    {
        DAT_146594d58 = DAT_146594d58 | 1;
        BSFixedString_ctor(TypeString_f, "Actor Avoider");
        atexit_f(QClassAgentType_2_destroy_TypeString);
    }
    return TypeString_f;
}
}   // namespace f4m_142543e10

// @f4 0x142543e60
// MovementAgentActorAvoider::QClassAgentType   movementagentactoravoider.cpp:210
namespace f4m_142543e70 {
extern int DAT_146594d58;
extern unsigned char TypeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_TypeString();

void* MovementAgentActorAvoider_QClassAgentType()
{
    if ((DAT_146594d58 & 1) == 0)
    {
        DAT_146594d58 = DAT_146594d58 | 1;
        BSFixedString_ctor(TypeString_f, "Actor Avoider");
        atexit_f(QClassAgentType_2_destroy_TypeString);
    }
    return TypeString_f;
}
}   // namespace f4m_142543e70

// @f4 0x142543ec0
// MovementAgentActorAvoider::GetAgentSaveType   movementagentactoravoider.cpp:219
namespace f4m_142543ed0 {
// Returns a fixed byte-sized constant.
unsigned char MovementAgentActorAvoider_GetAgentSaveType() { return 11; }
}   // namespace f4m_142543ed0

// @f4 0x142543ed0
// MovementAgentActorAvoider::QClassAgentSaveType   movementagentactoravoider.cpp:227
namespace f4m_142543ee0 {
// Returns a fixed byte-sized constant.
unsigned char MovementAgentActorAvoider_QClassAgentSaveType() { return 11; }
}   // namespace f4m_142543ee0

// @f4 0x142543ee0
// MovementAgentActorAvoider::GetPlannerAgentType   movementagentactoravoider.cpp:234
namespace f4m_142543ef0 {
extern int DAT_146594d58;
extern unsigned char TypeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_TypeString();

void* MovementAgentActorAvoider_GetPlannerAgentType()
{
    if ((DAT_146594d58 & 1) == 0)
    {
        DAT_146594d58 = DAT_146594d58 | 1;
        BSFixedString_ctor(TypeString_f, "Actor Avoider");
        atexit_f(QClassAgentType_2_destroy_TypeString);
    }
    return TypeString_f;
}
}   // namespace f4m_142543ef0

// @f4 0x142543f40
// MovementAgentActorAvoider::GetPathManagerAgentType   movementagentactoravoider.cpp:241
namespace f4m_142543f50 {
extern int DAT_146594d58;
extern unsigned char TypeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_TypeString();

void* MovementAgentActorAvoider_GetPathManagerAgentType()
{
    if ((DAT_146594d58 & 1) == 0)
    {
        DAT_146594d58 = DAT_146594d58 | 1;
        BSFixedString_ctor(TypeString_f, "Actor Avoider");
        atexit_f(QClassAgentType_2_destroy_TypeString);
    }
    return TypeString_f;
}
}   // namespace f4m_142543f50

// @f4 0x142543fa0
// MovementAgentActorAvoider::UpdateSmallDelta   movementagentactoravoider.cpp:308
namespace f4m_142543fb0 {
struct Owner_142543fb0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual bool IsActive();
};

struct Avoider_142543fb0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Update(void* actor);
};

// src: RTTI (slot 2 of MovementAgentActorAvoider's vtable); the function's name is not known. While the owner (the
// pointer just before this base) is active, updates the avoider at +0x10 with the context's actor (+0x50).
void MovementAgentActorAvoider_UpdateSmallDelta(char* base, void* unused, char* context)
{
    Owner_142543fb0* owner = *reinterpret_cast<Owner_142543fb0**>(base - 8);
    if (owner->IsActive()) {
        reinterpret_cast<Avoider_142543fb0*>(base + 0x10)->Update(*reinterpret_cast<void**>(context + 0x50));
    }
}
}   // namespace f4m_142543fb0

// @f4 0x142543ff0
// MovementAgentActorAvoider::UpdateLargeDelta   movementagentactoravoider.cpp:319
namespace f4m_142544000 {
class MovementAgentActorAvoider;

void MovementAgentActorAvoider_UpdateLargeDelta(MovementAgentActorAvoider*)
{
}
}   // namespace f4m_142544000

// @f4 0x142544000
// MovementAgentActorAvoider::SetNewPath   movementagentactoravoider.cpp:331
namespace f4m_142544010 {
struct RenderResource
{
    virtual ~RenderResource();
    long references;
};

struct ResourcePtr
{
    RenderResource* resource;

    void Assign(RenderResource* replacement)
    {
        RenderResource* previous = resource;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            resource = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
                delete previous;
        }
    }
};

struct ResourceBinding
{
    uint64_t bindingState[4];
    ResourcePtr current;
};

void BSPathingRequest_RemoveAvoidNodes(RenderResource* resource, uint32_t state);

void MovementAgentActorAvoider_SetNewPath(ResourceBinding* binding, const ResourcePtr& source)
{
    binding->current.Assign(source.resource);
    BSPathingRequest_RemoveAvoidNodes(binding->current.resource, 2);
}
}   // namespace f4m_142544010

// @f4 0x142544050
// MovementAgentActorAvoider::PathManagerUpdate   movementagentactoravoider.cpp:346
namespace f4m_142544060 {
class BSPathingRequest;

class MovementActorAvoidanceParameters {
public:
  char pad0[0x18];
  unsigned Flags;
};
class MovementAvoidancePriority {
public:
  int iPriority;
  unsigned uiFlags;
};

extern MovementActorAvoidanceParameters &BSPathingRequest_QActorAvoidanceParameters(BSPathingRequest *self) throw();
extern bool MovementActorAvoidanceParameters_ShouldAvoidActor(const MovementActorAvoidanceParameters *self, unsigned int aiThisActorID,
                          const MovementAvoidancePriority &arThisActorPriority, unsigned int aiOtherActorID,
                          const MovementAvoidancePriority &arOtherActorPriority) throw();

extern bool DAT_1438aa330;
extern float DAT_1438aa3f0;
extern char IMovementQueryPathFollowing_TypeString[];
extern char IMovementPlannerSetArbitration_TypeString[];

struct AvoidActorInfo {
  NiPoint3 CurrentLocation, AvoidNodeLocation, MovementDirection;
  MovementAvoidancePriority Priority;
  unsigned iActorID;
  float fActorRadius, fTimeSinceLastCheck, fMovementSpeed;
  bool bTriggerRepath;
};

class IMovementPathManager {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void GetDistanceToStoppingPoint(float &arDistance) const;
};
class IMovementQuerySpeed {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual float GetSpeed() const;
};
class IMovementControllerRegisterInterface {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void *QueryInterface(const void *apID) const;
};

class IMovementState {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual float GetWidth() const;
  virtual float GetLength() const;
  virtual float GetHeight() const;
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual bool IsMoving() const;
};

struct MovementPathManagerUpdateData {
  float fTimeDelta;
};
struct MovementPathManagerAgentReturnData {
  int eResult;
};

class MovementAgent {
public:
  virtual ~MovementAgent();
  void *pAgentName;
  IMovementState *pMovementState;
};
class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent {
public:
  virtual void PathManagerUpdate(const MovementPathManagerUpdateData &arUpdateData,
                                 MovementPathManagerAgentReturnData &arReturnData) = 0;
};
class IMovementQueryActorAvoidance { public: virtual ~IMovementQueryActorAvoidance(); };

class MovementAgentActorAvoider : public MovementAgent, public IMovementPlannerAgent,
                                  public IMovementPathManagerAgent, public IMovementQueryActorAvoidance {
public:
  enum STATE { STATE_NONE };
  unsigned MyID;
  IMovementControllerRegisterInterface *pRegisterInterface;
  BSPathingRequest *spRequest;
  struct {
    AvoidActorInfo *data;
    unsigned capacity;
    unsigned pad;
    unsigned size;
  } AvoidActorsA;
  MovementAvoidancePriority Priority;
  STATE eState;

  virtual void PathManagerUpdate(const MovementPathManagerUpdateData &arUpdateData,
                                 MovementPathManagerAgentReturnData &arReturnData);
private:
  void UpdateAvoidActors(float afTimeDelta);
};

// src: PC_PDB_2019 0x142544060
void MovementAgentActorAvoider::PathManagerUpdate(const MovementPathManagerUpdateData &arUpdateData,
                                                  MovementPathManagerAgentReturnData &arReturnData) {
  arReturnData.eResult = 0;
  if (DAT_1438aa330 && eState == STATE_NONE) {
    if (spRequest && (BSPathingRequest_QActorAvoidanceParameters(spRequest).Flags & 3) == 1)
      return;
    UpdateAvoidActors(arUpdateData.fTimeDelta);
    IMovementPathManager *pPathManager =
        pRegisterInterface ? static_cast<IMovementPathManager *>(pRegisterInterface->QueryInterface(IMovementQueryPathFollowing_TypeString)) : 0;
    float fdistanceToStopingPoint = 0.0f;
    if (pPathManager)
      pPathManager->GetDistanceToStoppingPoint(fdistanceToStopingPoint);
    if (fdistanceToStopingPoint > pMovementState->GetLength() * 0.5f) {
      for (unsigned i = 0; i < AvoidActorsA.size && arReturnData.eResult == 0; ++i) {
        AvoidActorInfo &rinfo = AvoidActorsA.data[i];
        if (MovementActorAvoidanceParameters_ShouldAvoidActor(&BSPathingRequest_QActorAvoidanceParameters(spRequest), MyID, Priority, rinfo.iActorID, rinfo.Priority)) {
          if (rinfo.bTriggerRepath) {
            arReturnData.eResult = 3;
          } else if (pMovementState->IsMoving() && pRegisterInterface) {
            IMovementQuerySpeed *pSpeed =
                static_cast<IMovementQuerySpeed *>(pRegisterInterface->QueryInterface(IMovementPlannerSetArbitration_TypeString));
            if (pSpeed) {
              float fMinSpeed = DAT_1438aa3f0;
              if (pSpeed->GetSpeed() > fMinSpeed)
                arReturnData.eResult = 4;
            }
          }
        }
      }
    }
  }
}
}   // namespace f4m_142544060

// @f4 0x142544600
// MovementAgentActorAvoider::OnPathComplete   movementagentactoravoider.cpp:597
namespace f4m_142544610 {
struct Obj {
    char m_pad_0x0[0x28];
    void* m_guard;
    char m_pad_0x30[0x8];
    int m_value;
};

void MovementAgentActorAvoider_OnPathComplete(Obj* self) { if (self->m_guard) self->m_value = 0; }
}   // namespace f4m_142544610

// @f4 0x142544620
// MovementAgentActorAvoider::ClearPath   movementagentactoravoider.cpp:610
namespace f4m_142544630 {
// A reference-counted engine object.  src: reasoned name
struct RefObject {
    void** vtbl;              // 0x00
    volatile long refCount;   // 0x08
};

// The owning object: the released reference, the array data and its size.
// src: reasoned name
struct Owner {
    unsigned char unknown000[0x20];
    RefObject* object;        // 0x20
    void* arrayData;          // 0x28
    unsigned char unknown030[8];
    uint32_t arraySize;       // 0x38
};

// Destroys the object through its first virtual.  src: reasoned name
typedef void (__fastcall* DeleteThisFn)(RefObject*, uint32_t);
struct RefVtbl {
    DeleteThisFn deleteThis;  // 0x00
};

// Drops the owned reference and empties the array bookkeeping.
// src: reasoned name
void MovementAgentActorAvoider_ClearPath(Owner* self)
{
    RefObject* object = self->object;
    if (object != NULL) {
        self->object = NULL;
        if (_InterlockedDecrement(&object->refCount) == 0)
            ((RefVtbl*)object->vtbl)->deleteThis(object, 1);
    }

    if (self->arrayData != NULL)
        self->arraySize = 0;
}
}   // namespace f4m_142544630

// @f4 0x142544670
// MovementAgentActorAvoider::AreActorsToAvoidCloseBy   movementagentactoravoider.cpp:698
namespace f4m_142544680 {
struct Point {
  float x, y, z;
  float DistanceSquared(const Point &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct ActorMotion;
struct MotionQueries {
  void (*baseMethods[3])();
  void (*getPosition)(ActorMotion *, Point &);
  void (*movementMethods[7])();
  float (*getRadius)(ActorMotion *);
};
struct ActorMotion {
  MotionQueries *queries;
};
struct AvoidanceObstacle {
  Point position;
  float motion[9];
  float radius;
  float parameters[3];
};
struct AvoidanceQuery {
  void *dispatch;
  void *state[2];
  void *active;
  AvoidanceObstacle *obstacles;
  unsigned capacity;
  unsigned allocation;
  unsigned count;
};
struct MovementAgentActorAvoider {
  void *dispatch;
  void *movementState;
  ActorMotion *actor;
  void *agentState[2];
  AvoidanceQuery query;
};

bool MovementAgentActorAvoider_AreActorsToAvoidCloseBy(AvoidanceQuery *query, float margin) {
  bool hit = query->active != 0;
  if (hit) {
    hit = false;
    MovementAgentActorAvoider *avoider =
        reinterpret_cast<MovementAgentActorAvoider *>(
            reinterpret_cast<char *>(query) -
            offsetof(MovementAgentActorAvoider, query));
    Point position;
    avoider->actor->queries->getPosition(avoider->actor, position);
    float radius = avoider->actor->queries->getRadius(avoider->actor);

    for (unsigned i = 0; i < query->count && !hit; ++i) {

      float reach = radius + margin + query->obstacles[i].radius;
      hit = query->obstacles[i].position.DistanceSquared(position) <
            reach * reach;
    }
  }
  return hit;
}
}   // namespace f4m_142544680

// @f4 0x142544b80
// MovementAgentActorAvoider::SaveGame   movementagentactoravoider.cpp:675
namespace f4m_142544b90 {
struct BSPathingRequest;   // src: PDB 1.10.155

// BSPathingStreamWrite vtable, the serialization entry points in slot order.  // src: PDB 1.10.155
struct BSPathingStreamWrite;
struct BSPathingStreamWriteVtbl {
    bool(__fastcall* DoWrite)(BSPathingStreamWrite*, const void*);
    bool(__fastcall* DoWrite_2)(BSPathingStreamWrite*, float);
    bool(__fastcall* DoWrite_3)(BSPathingStreamWrite*, unsigned __int64);
    bool(__fastcall* DoWrite_4)(BSPathingStreamWrite*, __int64);
    bool(__fastcall* DoWrite_5)(BSPathingStreamWrite*, unsigned int);
    bool(__fastcall* DoWrite_6)(BSPathingStreamWrite*, int);
    bool(__fastcall* DoWrite_7)(BSPathingStreamWrite*, unsigned __int16);
    bool(__fastcall* DoWrite_8)(BSPathingStreamWrite*, __int16);
    bool(__fastcall* DoWrite_9)(BSPathingStreamWrite*, unsigned __int8);
    bool(__fastcall* DoWrite_10)(BSPathingStreamWrite*, char);
    bool(__fastcall* DoWrite_11)(BSPathingStreamWrite*, bool);
    bool(__fastcall* DoWriteNumericID)(BSPathingStreamWrite*, unsigned int);
    bool(__fastcall* DoWritePathingRequest)(BSPathingStreamWrite*, const void*);
};

struct BSPathingStreamWrite {
    BSPathingStreamWriteVtbl* vtable;
};

struct AvoidActorInfo;   // src: PDB 1.10.155

// BSTArray<AvoidActorInfo,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct AvoidActorInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// src: PDB 1.10.155
struct MovementAvoidancePriority {
    unsigned int iPriority;
    unsigned int iTieBreaker;
};

// The members of MovementAgentActorAvoider this function touches.  // src: PDB 1.10.155
struct MovementAgentActorAvoider {
    char pad[0x40];
    BSPathingRequest* spRequest;          // +0x40 BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>
    AvoidActorInfoArray AvoidActorsA;     // +0x48
    MovementAvoidancePriority Priority;   // +0x60
    enum STATE {
        FULL_AVOIDANCE,
        ADD_AVOID_NODES_ONLY,
    };
    STATE eState;                         // +0x68
};

void AvoidActorInfo_Write(AvoidActorInfo* info, BSPathingStreamWrite* arStream);   // AvoidActorInfo::Write  // src: PDB 1.10.155
void MovementAvoidancePriority_Write(MovementAvoidancePriority* priority, BSPathingStreamWrite* arStream);  // MovementAvoidancePriority::Write  // src: PDB 1.10.155

// MovementAgentActorAvoider::SaveGame  // src: PDB 1.10.155
void MovementAgentActorAvoider_SaveGame(MovementAgentActorAvoider* thisPtr, BSPathingStreamWrite* arStream)
{
    arStream->vtable->DoWritePathingRequest(arStream, &thisPtr->spRequest);

    uint64_t count = thisPtr->AvoidActorsA.size;
    arStream->vtable->DoWrite_5(arStream, (unsigned int)count);
    if ((unsigned int)count != 0) {
        uint64_t offset = 0;
        do {
            AvoidActorInfo* info = (AvoidActorInfo*)((char*)thisPtr->AvoidActorsA.data + offset);
            AvoidActorInfo_Write(info, arStream);
            offset += 64;
            --count;
        } while (count != 0);
    }

    MovementAvoidancePriority_Write(&thisPtr->Priority, arStream);
    arStream->vtable->DoWrite_5(arStream, thisPtr->eState);
}
}   // namespace f4m_142544b90

// @f4 0x142544c10
// MovementAgentActorAvoider::LoadGame   movementagentactoravoider.cpp:686
namespace f4m_142544c20 {
struct Stream
{
    typedef void (*Read)(Stream* stream, void* value);
    enum ReadSlot { ReadCount = 4, ReadIdentifier = 13 };
    const Read* dispatch;
};

struct Record
{
    uint8_t fields[64];
};

struct RecordArray
{
    Record* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

struct RecordBounds
{
    uint32_t first;
    uint32_t last;
};

void BSTArray_SetSize(RecordArray* records, uint32_t count);
void AvoidActorInfo_Read(Record* record, Stream* input);
void MovementAvoidancePriority_Read(RecordBounds* bounds, Stream* input);

struct RecordCollection
{
    uint8_t collectionState[0x40];
    uint64_t identifier;
    RecordArray records;
    RecordBounds bounds;
    uint32_t revision;

    void MovementAgentActorAvoider_LoadGame(Stream* input);
};

void RecordCollection::MovementAgentActorAvoider_LoadGame(Stream* input)
{
    input->dispatch[Stream::ReadIdentifier](input, &identifier);
    uint32_t count;
    input->dispatch[Stream::ReadCount](input, &count);
    BSTArray_SetSize(&records, count);
    for (uint32_t index = 0; index < count; ++index)
        AvoidActorInfo_Read(&records.entries[index], input);
    MovementAvoidancePriority_Read(&bounds, input);
    input->dispatch[Stream::ReadCount](input, &count);
    revision = count;
}
}   // namespace f4m_142544c20

// @f4 0x1425453a0
// `anonymous namespace'::FindAvoidInfoByNumericID   movementagentactoravoider.cpp:474
namespace f4m_1425453b0 {
struct Record_1425453b0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
};
bool FindAvoidInfoByNumericID_f(const Record_1425453b0* record, unsigned int expected)
{
    return record->unk2c == expected;
}
}   // namespace f4m_1425453b0

// @f4 0x1425453b0
// BSTArray<AvoidActorInfo,BSScrapArrayAllocator>::ConstructItems<AvoidActorInfo const &>   bstarray.inl:1352
namespace f4m_1425453c0 {
struct MovementPoint {
    float x, y, z;
    MovementPoint(const MovementPoint &other) : x(other.x), y(other.y), z(other.z) {}
};

struct ObstacleKey {
    int index;
    unsigned detail;
    ObstacleKey(const ObstacleKey &other) : index(other.index), detail(other.detail) {}
};

struct MovementRecord {
    MovementPoint position;
    MovementPoint avoidanceDirection;
    MovementPoint direction;
    ObstacleKey obstacle;
    unsigned actorHandle;
    float parameter;
    float elapsed;
    float threshold;
    unsigned char flags;
};

struct MovementRecordStorage {
    void *allocator;
    MovementRecord *data;
};

// src: reasoned from the movement avoidance update and array insertion
void ConstructAllocatedMovementAvoidanceRecords(MovementRecordStorage *storage, unsigned first, unsigned count,
                                       const MovementRecord &value) {
    MovementRecord *next = storage->data + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) MovementRecord(value);
}
}   // namespace f4m_1425453c0

// @f4 0x1425456a0
// BSTArray<AvoidActorInfo,BSTArrayHeapAllocator>::ConstructItems<AvoidActorInfo const &>   bstarray.inl:1352
namespace f4m_1425456b0 {
struct MovementPoint {
    float x, y, z;
    MovementPoint(const MovementPoint &other) : x(other.x), y(other.y), z(other.z) {}
};

struct ObstacleKey {
    int index;
    unsigned detail;
    ObstacleKey(const ObstacleKey &other) : index(other.index), detail(other.detail) {}
};

struct MovementRecord {
    MovementPoint position;
    MovementPoint avoidanceDirection;
    MovementPoint direction;
    ObstacleKey obstacle;
    unsigned actorHandle;
    float parameter;
    float elapsed;
    float threshold;
    unsigned char flags;
};

// src: reasoned from the movement avoidance update and array insertion
void ConstructMovementAvoidanceRecords(MovementRecord **storage, unsigned first, unsigned count,
                                       const MovementRecord &value) {
    MovementRecord *next = *storage + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) MovementRecord(value);
}
}   // namespace f4m_1425456b0

// @f4 0x142545c00
// Find<AvoidActorInfo,bool __cdecl(AvoidActorInfo const &,unsigned int),BSScrapArrayAllocator,unsigned int>   bstarrayalg.h:197
namespace f4m_142545c10 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t);

uint32_t Find_f(int64_t argument1,uint32_t *argument2,uint32_t argument3,uintptr_t argument4)

{
  uint32_t value1;
  char value2;
  uint32_t value3;
  
  value1 = *(uint32_t *)(argument1 + 0x18);
  value3 = 0xffffffff;
  while ((argument3 < value1 && (value3 == 0xffffffff))) {
    value2 = (char)(reinterpret_cast<StoredCallback1>(argument4)((uint64_t)((uint64_t)argument3 * 0x40 + *(int64_t *)(argument1 + 8)), (uint64_t)(*argument2)));
    if (value2 != '\0') {
      value3 = argument3;
    }
    argument3 = argument3 + 1;
  }
  return value3;
}
}   // namespace f4m_142545c10

// @f4 0x142545c80
// BSPathingStreamRead::Read<BSTArray<AvoidActorInfo,BSTArrayHeapAllocator> >   bspathingstream.h:122
namespace f4m_142545c90 {
class DispatchInterface142545c90_1d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t BSTArray_SetSize(uint64_t, uint32_t);
uint64_t AvoidActorInfo_Read(uint64_t, uint64_t);

uint8_t BSPathingStreamRead_Read(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    reinterpret_cast<DispatchInterface142545c90_1d*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value321 = outputValue1;
    BSTArray_SetSize(arg2, value321);
    const uint32_t value461 = outputValue1;
    uint32_t loopValue1 = 0;
    if (!(value461 <= 0)) {
        for (;;) {
            const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg2);
            AvoidActorInfo_Read(((static_cast<uint64_t>(loopValue1) << 6) + value611), arg1);
            loopValue1 = (loopValue1 + 1);
            const uint32_t value711 = outputValue1;
            if (!(loopValue1 < value711)) {
                break;
            }
        }
    }
    return 1;
}
}   // namespace f4m_142545c90

// @f4 0x142545ce0
// BSPathingStreamRead::Read<MovementAvoidancePriority>   bspathingstream.h:122
namespace f4m_142545cf0 {
// src: reasoned name

void MovementAvoidancePriority_Read(void*, void*);

bool BSPathingStreamRead_Read_2(char* rcx, char* rdx)
{
    MovementAvoidancePriority_Read(rdx, rcx);
    return 1;
}
}   // namespace f4m_142545cf0

// @f4 0x142545d00
// BSPathingStreamRead::ReadEnum<enum MovementAgentActorAvoider::STATE>   bspathingstream.h:142
namespace f4m_142545d10 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source142545d10 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum(Source142545d10* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_142545d10

// @f4 0x142545d20
// BSPathingStreamWrite::Write<BSTArray<AvoidActorInfo,BSTArrayHeapAllocator> >   bspathingstream.h:215
namespace f4m_142545d30 {
struct Elem_142545d30
{
    char data[0x40];
};

struct Array_142545d30
{
    Elem_142545d30* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10
};

class Stream_142545d30
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Reserve(uint32_t count);
};

void AvoidActorInfo_Write(Elem_142545d30* element, Stream_142545d30* stream);

bool BSPathingStreamWrite_Write(Stream_142545d30* stream, Array_142545d30* array)
{
    uint32_t count = array->size;
    stream->Reserve(count);
    for (uint32_t i = 0; i < count; ++i)
        AvoidActorInfo_Write(&array->data[i], stream);
    return true;
}
}   // namespace f4m_142545d30

// @f4 0x142545d80
// BSPathingStreamWrite::Write<MovementAvoidancePriority>   bspathingstream.h:215
namespace f4m_142545d90 {
// src: reasoned name

void MovementAvoidancePriority_Write(void*, void*);

bool BSPathingStreamWrite_Write_2(char* rcx, char* rdx)
{
    MovementAvoidancePriority_Write(rdx, rcx);
    return 1;
}
}   // namespace f4m_142545d90

// @f4 0x142545da0
// AutoRegisterCreator<MovementAgentActorAvoider,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementAgentActorAvoider,BSTCreateFactoryManager<BSFixedString,MovementAge   bstcreatefactory.h:124
namespace f4m_142545db0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementAgentActorAvoider;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent > {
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
class AutoRegisterCreator<MovementAgentActorAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementAgentActorAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_142545db0

// @f4 0x142545df0
// AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorAvoider,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorAvoide   bstfactory.h:205
namespace f4m_142545e00 {
struct FUN_142545e00_Registrar {
    void** vtable;
};

struct FUN_142545e00_Manager {
    uint8_t base[8];
    uint8_t factories[1];
};

FUN_142545e00_Manager* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* factories, const char* name, FUN_142545e00_Registrar** creator);

extern void* DAT_1430344b8[];

// Constructor: sets the vtable and registers this creator with the factory manager under the given name.
FUN_142545e00_Registrar* AutoRegisterFactory_ctor(FUN_142545e00_Registrar* self, const char* name)
{
    FUN_142545e00_Registrar* creator = self;
    self->vtable = DAT_1430344b8;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, name, &creator);
    return self;
}
}   // namespace f4m_142545e00

// @f4 0x142545e40
// AutoRegisterMovementAgentCreator<MovementAgentActorAvoider>::AutoRegisterMovementAgentCreator<MovementAgentActorAvoider>   movementagent.h:166
namespace f4m_142545e50 {
// Vtables stored into the object during construction.
extern void* DAT_1430344b8;
extern void* DAT_1430344f8;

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
    object->vtable = &DAT_1430344b8;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_1430344f8;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_142545e50

// @f4 0x142545eb0
// BSScrapArray<AvoidActorInfo>::BSScrapArray<AvoidActorInfo>   bsscraparray.inl:35
namespace f4m_142545ec0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<AvoidActorInfo>: a BSTArray<AvoidActorInfo, BSScrapArrayAllocator>.
class AvoidActorInfoScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    AvoidActorInfoScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
AvoidActorInfoScrapArray* AvoidActorInfoScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 64  /* sizeof(AvoidActorInfo) */);
    return this;
}
}   // namespace f4m_142545ec0

// @f4 0x142545f20
// BSTArray<AvoidActorInfo,BSScrapArrayAllocator>::BSTArray<AvoidActorInfo,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_142545f30 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<AvoidActorInfo, BSScrapArrayAllocator>
class AvoidActorInfoScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    AvoidActorInfoScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
AvoidActorInfoScrapBSTArray* AvoidActorInfoScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 64  /* sizeof(AvoidActorInfo) */);
    return this;
}
}   // namespace f4m_142545f30

// @f4 0x142545f90
// BSTArray<AvoidActorInfo,BSTArrayHeapAllocator>::BSTArray<AvoidActorInfo,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_142545fa0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_142545fa0

// @f4 0x142546110
// BSScrapArray<AvoidActorInfo>::~BSScrapArray<AvoidActorInfo>
namespace f4m_142546120 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_142546120

// @f4 0x142546140
// BSTArray<AvoidActorInfo,BSScrapArrayAllocator>::~BSTArray<AvoidActorInfo,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_142546150 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_142546150

// @f4 0x142546170
// BSTArray<AvoidActorInfo,BSTArrayHeapAllocator>::~BSTArray<AvoidActorInfo,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_142546180 {
struct AvoidActorInfo;  // AvoidActorInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>
struct AvoidActorInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void AvoidActorInfoArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_142546180

// @f4 0x1425462e0
// AutoRegisterCreator<MovementAgentActorAvoider,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_1425462f0 {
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
}   // namespace f4m_1425462f0

// @f4 0x142546330
// AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorAvoider,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_142546340 {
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
}   // namespace f4m_142546340

// @f4 0x142546380
// AutoRegisterMovementAgentCreator<MovementAgentActorAvoider>::`scalar deleting destructor'
namespace f4m_142546390 {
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
}   // namespace f4m_142546390

// @f4 0x1425463d0
// BSTDerivedCreator<MovementAgentActorAvoider,MovementAgent>::`scalar deleting destructor'
namespace f4m_1425463e0 {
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
//   BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementAgentActorAvoider_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_1425463e0

// @f4 0x142546420
// AvoidActorInfo::`scalar deleting destructor'
namespace f4m_142546430 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AvoidActorInfo_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_142546430

// @f4 0x142546470
// IMovementQueryActorAvoidance::`scalar deleting destructor'
namespace f4m_142546480 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementQueryActorAvoidance, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryActorAvoidance
{
public:
	virtual ~IMovementQueryActorAvoidance() { IMovementInterface_dtor(this); }

	void* IMovementQueryActorAvoidance_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementQueryActorAvoidance::IMovementQueryActorAvoidance_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementQueryActorAvoidance::~IMovementQueryActorAvoidance();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142546480

// @f4 0x1425464d0
// MovementAgentActorAvoider::`scalar deleting destructor'
namespace f4m_1425464e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementAgentActorAvoider_dtor(void*, int);

void* MovementAgentActorAvoider_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementAgentActorAvoider_dtor(apArg1, apArg2);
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
}   // namespace f4m_1425464e0

// @f4 0x142546530
// BSTArray<AvoidActorInfo,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_142546540 {
class ScrapHeap;

// src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* allocator; // 0x00
    void*      data;      // 0x08
    uint32_t   capacity;  // 0x10
};

struct Item_142546540
{
    uint8_t unk00[0x40];
};

struct Array_142546540 : BSScrapArrayAllocator, BSTArrayBase
{
    void     BSTArray_ConstructItems(uint32_t index, uint32_t count, const Item_142546540& item);
    uint32_t BSTArray_Add(const Item_142546540& item);
};

// Appends a copy of the item and returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t Array_142546540::BSTArray_Add(const Item_142546540& item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(Item_142546540));
    if (index != 0xFFFFFFFF)
    {
        BSTArray_ConstructItems(index, 1, item);
    }
    return index;
}
}   // namespace f4m_142546540

// @f4 0x1425465a0
// BSTArray<AvoidActorInfo,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1425465b0 {
uint64_t BSTArray_ConstructItems_2(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t BSTArray_Add_2(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor1(reinterpret_cast<BSTArrayHeapAllocator*>(arg1));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((arg1 + 16))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0x40));
    if (!(callResult571 == 0xffffffffu)) {
        BSTArray_ConstructItems_2(arg1, callResult571, 1, arg2);
    }
    return callResult571;
}
}   // namespace f4m_1425465b0

// @f4 0x142546610
// BSTArray<AvoidActorInfo,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_142546620 {
// Stand-in (Q5 flagged until include/ has the class): owner with a BSTArrayBase subobject at +0x10.
class Coll142546620 {
public:
    void* unk00;        // +0x00
    uint32_t f08;       // +0x08
    uint32_t unk0c;     // +0x0c
    BSTArrayBase f10;   // +0x10

    uint32_t BSTArray_Add_3();
};

extern void BSTArray_ConstructDefaultItems(Coll142546620*, uint32_t, int);

uint32_t Coll142546620::BSTArray_Add_3()
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)this);
    uint32_t r = f10.AddUninitialized(functor, f08, 0x40);
    if (r != 0xFFFFFFFFu) {
        BSTArray_ConstructDefaultItems(this, r, 1);
    }
    return r;
}
}   // namespace f4m_142546620

// @f4 0x142546670
// BSTObjectArena<VelocityObstacle::ObstacleMovingSphere,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_142546680 {
extern "C" void* BSTObjectArena_Reserve(void* self);

struct Cls_142546680 {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct Data_142546680 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" uint32_t BSTObjectArena_Add(Cls_142546680* self, Data_142546680* src)
{
    uint32_t* dst = static_cast<uint32_t*>(BSTObjectArena_Reserve(self));
    if (dst != nullptr) {
        dst[0] = src->unk00;
        dst[1] = src->unk04;
        dst[2] = src->unk08;
        dst[3] = src->unk0c;
        dst[4] = src->unk10;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        dst[5] = src->unk14;
        dst[6] = src->unk18;
    }
    return self->unk38 - 1;
}
}   // namespace f4m_142546680

// @f4 0x1425466d0
// BSTArray<AvoidActorInfo,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1425466e0 {
struct AvoidActorInfo;  // AvoidActorInfo
class ScrapHeap;

// BSTArray<AvoidActorInfo, BSScrapArrayAllocator>
struct AvoidActorInfoArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t AvoidActorInfoArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(AvoidActorInfo) */);
}
}   // namespace f4m_1425466e0

// @f4 0x142546710
// BSTArray<AvoidActorInfo,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142546720 {
struct AvoidActorInfo;  // AvoidActorInfo

// BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>
struct AvoidActorInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t AvoidActorInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(AvoidActorInfo) */);
}
}   // namespace f4m_142546720

// @f4 0x142546750
// BSTArray<AvoidActorInfo,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_142546760 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142546760

// @f4 0x142546780
// BSTArray<AvoidActorInfo,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_142546790 {
struct AvoidActorInfo;  // AvoidActorInfo

// BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>
struct AvoidActorInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void AvoidActorInfoArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142546790

// @f4 0x1425467b0
// BSTArray<AvoidActorInfo,BSScrapArrayAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1425467c0 {
// BSTArray<AvoidActorInfo,BSScrapArrayAllocator>::ConstructDefaultItems
// src: PC_PDB_2019 0x1425467c0
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};
extern const NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO

struct AvoidActorInfo
{
    NiPoint3 kPos;
    NiPoint3 kVelocity;
    char pad18[0xc];
    unsigned int uiHandle;   // +0x24
    void* pActor;            // +0x28
    unsigned int uiFlags;    // +0x30
    float fDistance;         // +0x34
    unsigned int uiPad38;    // +0x38
    bool bAvoid;             // +0x3c
    AvoidActorInfo() : kPos(NiPoint3_ZERO), kVelocity(NiPoint3_ZERO), uiHandle(0xFFFFFFFF), pActor(0), uiFlags(0), fDistance(3.402823466e+38f), uiPad38(0), bAvoid(false) {}
};

struct AvoidActorArray_1425467c0
{
    void* pHeap;
    AvoidActorInfo* pData;
    unsigned int uiCapacity;
    unsigned int pad14;
    unsigned int uiSize;

    void BSTArray_ConstructDefaultItems_2(unsigned int aiStartIndex, unsigned int aiCount);
};

void AvoidActorArray_1425467c0::BSTArray_ConstructDefaultItems_2(unsigned int aiStartIndex, unsigned int aiCount)
{
    AvoidActorInfo* p = pData + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++p)
        new (p) AvoidActorInfo();
}
}   // namespace f4m_1425467c0

// @f4 0x142546850
// BSTArray<AvoidActorInfo,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_142546860 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
extern NiPoint3 NiPoint3_ZERO;
struct MovementAvoidancePriority {
    int priority;
    unsigned flags;
    MovementAvoidancePriority() : priority(-1), flags(0) {}
};
struct AvoidActorInfo {
    NiPoint3 CurrentLocation, AvoidNodeLocation, MovementDirection;
    MovementAvoidancePriority Priority;
    unsigned iActorID;
    float fActorRadius, fTimeSinceLastCheck, fMovementSpeed;
    bool bTriggerRepath;

    AvoidActorInfo() : CurrentLocation(NiPoint3_ZERO), AvoidNodeLocation(NiPoint3_ZERO),
        iActorID(0), fActorRadius(0), fTimeSinceLastCheck(FLT_MAX), fMovementSpeed(0), bTriggerRepath(false) {}
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned, unsigned);
};

template<>
// src: PC_PDB_2019 0x142546860
void BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    AvoidActorInfo* next = static_cast<AvoidActorInfo*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) AvoidActorInfo;
}
}   // namespace f4m_142546860

// @f4 0x1425468f0
// BSTDerivedCreator<MovementAgentActorAvoider,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_142546900 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementAgentActorAvoider;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementAgentActorAvoider_ctor(void* memory);  // MovementAgentActorAvoider's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementAgentActorAvoider on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x70, 0, false);
    if (memory) {
        return MovementAgentActorAvoider_ctor(memory);
    }
    return 0;
}
}   // namespace f4m_142546900

// @f4 0x142546940
// BSTDerivedCreator<MovementAgentActorAvoider,MovementAgent>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142546950 {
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
}   // namespace f4m_142546950
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142546960
// BSTArray<AvoidActorInfo,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142546970 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_142546970

// @f4 0x142546970
// BSTArray<AvoidActorInfo,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142546980 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_142546980

// @f4 0x142546980
// BSTArray<AvoidActorInfo,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_142546990 {
// BSTArray_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 64-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_142546990 {
    void BSTArray_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_142546990::BSTArray_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 64);
}
}   // namespace f4m_142546990

// @f4 0x1425469f0
// BSPathingStream::Trait<AvoidActorInfo>::Read   movementagentactoravoider.cpp:158
namespace f4m_142546a00 {
// src: reasoned name

void AvoidActorInfo_Read(void*, void*);

bool BSPathingStream_Trait_Read(char* rcx, char* rdx)
{
    AvoidActorInfo_Read(rdx, rcx);
    return 1;
}
}   // namespace f4m_142546a00

// @f4 0x142546a10
// BSPathingStream::Trait<BSTArray<AvoidActorInfo,BSTArrayHeapAllocator> >::Read   bspathingstreamhelper.h:239
namespace f4m_142546a20 {
class DispatchInterface142546a20_1d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t BSTArray_SetSize(uint64_t, uint32_t);
uint64_t AvoidActorInfo_Read(uint64_t, uint64_t);

uint8_t BSPathingStream_Trait_Read_2(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    reinterpret_cast<DispatchInterface142546a20_1d*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value321 = outputValue1;
    BSTArray_SetSize(arg2, value321);
    const uint32_t value461 = outputValue1;
    uint32_t loopValue1 = 0;
    if (!(value461 <= 0)) {
        for (;;) {
            const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg2);
            AvoidActorInfo_Read(((static_cast<uint64_t>(loopValue1) << 6) + value611), arg1);
            loopValue1 = (loopValue1 + 1);
            const uint32_t value711 = outputValue1;
            if (!(loopValue1 < value711)) {
                break;
            }
        }
    }
    return 1;
}
}   // namespace f4m_142546a20

// @f4 0x142546a70
// BSPathingStream::Trait<MovementAvoidancePriority>::Read   bspathingstream.h:69
namespace f4m_142546a80 {
// src: reasoned name

void MovementAvoidancePriority_Read(void*, void*);

bool BSPathingStream_Trait_Read_3(char* rcx, char* rdx)
{
    MovementAvoidancePriority_Read(rdx, rcx);
    return 1;
}
}   // namespace f4m_142546a80

// @f4 0x142546a90
// AvoidActorInfo::Read   movementagentactoravoider.cpp:138
namespace f4m_142546aa0 {
// src: PC_PDB_2019 (BSPathingStreamRead: one reader per value type; the float is slot 1, the bool slot 10, a 4-byte
// id slot 12)
class BSPathingStreamRead
{
public:
    virtual void unresolved_vfunc_0();
    virtual void ReadFloat(float& afValue);         // slot 1 (+0x08)
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void ReadBool(bool& abValue);           // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();
    virtual void ReadID(unsigned int& auiID);       // slot 12 (+0x60)
};

// Reads a point's three coordinates.
inline void ReadPoint(BSPathingStreamRead& arStream, NiPoint3& arPoint)
{
    arStream.ReadFloat(arPoint.x);
    arStream.ReadFloat(arPoint.y);
    arStream.ReadFloat(arPoint.z);
}

// src: PC_PDB_2019 (MovementAvoidancePriority)
class MovementAvoidancePriority
{
public:
    void Read(BSPathingStreamRead& arStream);

    char cData[8];
};

// src: PC_PDB_2019 (AvoidActorInfo, 64 bytes)
struct AvoidActorInfo
{
    void Read(BSPathingStreamRead& arStream);

    NiPoint3 CurrentLocation;               // 0x00
    NiPoint3 AvoidNodeLocation;             // 0x0c
    NiPoint3 MovementDirection;             // 0x18
    MovementAvoidancePriority Priority;     // 0x24
    unsigned int iActorID;                  // 0x2c
    float fActorRadius;                     // 0x30
    float fTimeSinceLastCheck;              // 0x34
    float fMovementSpeed;                   // 0x38
    bool bTriggerRepath;                    // 0x3c
};

// Reads the avoided actor's id, the actor's location and the node it avoids, its radius and the time since the last
// check, its movement direction and speed, its priority and whether to repath.
// src: PC_PDB_2019 0x142546aa0
void AvoidActorInfo::Read(BSPathingStreamRead& arStream)
{
    arStream.ReadID(iActorID);
    ReadPoint(arStream, CurrentLocation);
    ReadPoint(arStream, AvoidNodeLocation);
    arStream.ReadFloat(fActorRadius);
    arStream.ReadFloat(fTimeSinceLastCheck);
    ReadPoint(arStream, MovementDirection);
    arStream.ReadFloat(fMovementSpeed);
    Priority.Read(arStream);
    arStream.ReadBool(bTriggerRepath);
}
}   // namespace f4m_142546aa0

// @f4 0x142546b80
// BSTObjectArena<VelocityObstacle::ObstacleMovingSphere,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_142546b90 {
struct Pool_142546b90;

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(Pool_142546b90* pool, unsigned int size);

struct Block_142546b90
{
    unsigned char data[0x380];
    Block_142546b90* next;
};

struct Pool_142546b90
{
    unsigned char pad_0[0x10];
    Block_142546b90** tail;
    Block_142546b90* current;
    Block_142546b90* recycled;
    unsigned char* cursor;
    Block_142546b90* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_142546b90(Pool_142546b90* pool)
{
    Block_142546b90* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x380)
    {
        Block_142546b90* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_142546b90*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x388);
        }
        if (fresh != 0)
        {
            Block_142546b90** link = &fresh->next;
            *link = 0;
            Block_142546b90** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x1c;
    return result;
}
}   // namespace f4m_142546b90

// @f4 0x142546c10
// BSTArray<AvoidActorInfo,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_142546c20 {
struct AvoidActorInfo;  // AvoidActorInfo
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<AvoidActorInfo, BSScrapArrayAllocator>
struct AvoidActorInfoArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void AvoidActorInfoArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 64  /* sizeof(AvoidActorInfo) */);
}
}   // namespace f4m_142546c20

// @f4 0x142546c50
// BSTArray<AvoidActorInfo,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_142546c60 {
class BSScrapArrayAllocator
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer() { return pBuffer; }
    bool Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize);
    bool Reallocate(unsigned int aMinNewSizeInItems, unsigned int aFrontCopyCount, unsigned int aShiftCount,
                    unsigned int aBackCopyCount, unsigned int aElemSize);
    void Deallocate();

protected:
    void* pHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

struct AvoidActorInfo
{
    ~AvoidActorInfo() {}
    uint64_t unk00[8];
};

template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            item->~T();
            ++item;
        }
    }

private:
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x142546c60
template <>
bool BSTArray<AvoidActorInfo, BSScrapArrayAllocator>::SetSize(unsigned int aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        Clear(false);
    }
    else if (aiNewSize == size)
    {
        result = true;
    }
    else if (aiNewSize > QAllocSize())
    {
        if (QAllocSize() == 0)
            result = Allocate(aiNewSize, sizeof(AvoidActorInfo));
        else
            result = Reallocate(aiNewSize, size, 0, 0, sizeof(AvoidActorInfo));
        if (result)
            ConstructDefaultItems(size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        DestructItems(aiNewSize, size - aiNewSize);
    }
    else
    {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result)
        size = aiNewSize;
    return result;
}
}   // namespace f4m_142546c60

// @f4 0x142546d90
// BSPathingStream::Trait<AvoidActorInfo>::Write   movementagentactoravoider.cpp:157
namespace f4m_142546da0 {
struct EventTarget;
struct EventData;

void AvoidActorInfo_Write(EventData* data, EventTarget* target);

// Forwards the event to the handler with the arguments swapped; always succeeds.
bool BSPathingStream_Trait_Write(EventTarget* target, EventData* data)
{
    AvoidActorInfo_Write(data, target);
    return true;
}
}   // namespace f4m_142546da0

// @f4 0x142546db0
// BSPathingStream::Trait<BSTArray<AvoidActorInfo,BSTArrayHeapAllocator> >::Write   bspathingstreamhelper.h:226
namespace f4m_142546dc0 {
// Saves an array of 0x40-byte records: writes the count through the stream, then each record.  Always succeeds.

class SaveStream
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void WriteCount(uint32_t a_count);  // slot 4
};

struct SavedRecord
{
	void AvoidActorInfo_Write(SaveStream* a_stream);  // save

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
};

struct SavedRecordArray
{
	SavedRecord* data;  // 00
	uint32_t capacity;  // 08
	uint32_t unk0C;     // 0C
	uint32_t size;      // 10
};

bool BSPathingStream_Trait_Write_2(SaveStream* a_stream, SavedRecordArray* a_records)
{
	uint32_t count = a_records->size;
	a_stream->WriteCount(count);
	for (uint32_t i = 0; i < count; ++i)
		a_records->data[i].AvoidActorInfo_Write(a_stream);
	return true;
}
}   // namespace f4m_142546dc0

// @f4 0x142546e10
// BSPathingStream::Trait<MovementAvoidancePriority>::Write   bspathingstream.h:64
namespace f4m_142546e20 {
// src: reasoned name

void MovementAvoidancePriority_Write(void*, void*);

bool BSPathingStream_Trait_Write_3(char* rcx, char* rdx)
{
    MovementAvoidancePriority_Write(rdx, rcx);
    return 1;
}
}   // namespace f4m_142546e20

// @f4 0x142546e30
// AvoidActorInfo::Write   movementagentactoravoider.cpp:124
namespace f4m_142546e40 {
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1(float);
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10(unsigned int);
	virtual void V11(unsigned int);
};

struct Member24_Object
{
	char data[0x8];
};

struct Object
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	float f18;
	float f1c;
	float f20;
	Member24_Object k24;
	unsigned int u2c;
	float f30;
	float f34;
	float f38;
	unsigned char u3c;
};

void MovementAvoidancePriority_Write(void*, Arg1*);

void AvoidActorInfo_Write(Object* apThis, Arg1* apArg1)
{
	apArg1->V11(apThis->u2c);
	apArg1->V1(apThis->f0);
	apArg1->V1(apThis->f4);
	apArg1->V1(apThis->f8);
	apArg1->V1(apThis->fc);
	apArg1->V1(apThis->f10);
	apArg1->V1(apThis->f14);
	apArg1->V1(apThis->f30);
	apArg1->V1(apThis->f34);
	apArg1->V1(apThis->f18);
	apArg1->V1(apThis->f1c);
	apArg1->V1(apThis->f20);
	apArg1->V1(apThis->f38);
	MovementAvoidancePriority_Write(&apThis->k24, apArg1);
	apArg1->V10(apThis->u3c);
}
}   // namespace f4m_142546e40

// @f4 0x142b3d7f0
// `dynamic initializer for 'IMovementQueryActorAvoidance::TypeString''   movementagentactoravoider.cpp:72
namespace f4m_142b3d800 {
class BSFixedString;

extern BSFixedString IMovementQueryActorAvoidance_TypeString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_TypeString();
extern int atexit_f(void (*cleanup)());

void init_TypeString()
{
    BSFixedString_ctor(&IMovementQueryActorAvoidance_TypeString, "IMovementQueryActorAvoidance");
    atexit_f(destroy_TypeString);
}
}   // namespace f4m_142b3d800

// @f4 0x142b3d820
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3d830 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3d830

// @f4 0x142b3d840
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3d850 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3d850

// @f4 0x142b3d860
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b3d870 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142b3d870

// @f4 0x142b3d9a0
// `anonymous namespace'::`dynamic initializer for 'bUseActorAvoidanceSC''   movementagentactoravoider.cpp:43
namespace f4m_142b3d9b0 {
// dynamic initializer for 'bUseActorAvoidanceSC'  // src: PDB 1.10.155

extern unsigned int tls_index;            // thread-local guard index
extern __declspec(thread) int etMemContextS;  // dynamic-initialization guard
extern void* SettingT_pCollection;                   // INISettingCollection instance
extern unsigned char DAT_1438aa328[];         // bUseActorAvoidanceSC setting

void SettingT_InitCollection();                 // initialize the settings collection
__int64 atexit_f(__int64);       // register an atexit callback
void destroy_bUseActorAvoidanceSC();                 // atexit destructor for the setting  // src: PDB 1.10.155

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 init_bUseActorAvoidanceSC()
{
    int savedGuard = etMemContextS;
    etMemContextS = 99;

    SettingT_InitCollection();
    void* collection = SettingT_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, DAT_1438aa328);

    __int64 destructor = (__int64)&destroy_bUseActorAvoidanceSC;
    etMemContextS = savedGuard;
    return atexit_f(destructor);
}
}   // namespace f4m_142b3d9b0

// @f4 0x142b3db50
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3db60 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3db60

// @f4 0x142b3de10
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3de20 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3de20

// @f4 0x142b3de30
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3de40 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3de40

// @f4 0x142b3de50
// `anonymous namespace'::`dynamic initializer for 'iMaxActorsToAvoidSC''   movementagentactoravoider.cpp:53
namespace f4m_142b3de60 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1438aa3d0;   // INISetting "iMaxActorsToAvoid:Pathfinding"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_iMaxActorsToAvoidSC();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxActorsToAvoid:Pathfinding": registers it with the INISettingCollection.
// src: STRING "iMaxActorsToAvoid:Pathfinding" (the key of the setting at DAT_1438aa3d0)
void InitINISetting_iMaxActorsToAvoid_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438aa3d0);
    etMemContextS = uiSaved;
    atexit_f(destroy_iMaxActorsToAvoidSC);
}
}   // namespace f4m_142b3de60

// @f4 0x142c03640
// `dynamic atexit destructor for 'IMovementQueryActorAvoidance::TypeString''
namespace f4m_142c03650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryActorAvoidance_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString() { BSFixedString_dtor(&IMovementQueryActorAvoidance_TypeString); }
}   // namespace f4m_142c03650

// @f4 0x142c03650
// `MovementAgentActorAvoider::QClassAgentType'::`2'::`dynamic atexit destructor for 'TypeString''
namespace f4m_142c03660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TypeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_TypeString() { BSFixedString_dtor(&TypeString_f); }
}   // namespace f4m_142c03660

// @f4 0x142c03660
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementAgentActorAvoider''
namespace f4m_142c03670 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594d40;

void destroy_autoRegisterMovementAgentActorAvoider()
{
    DAT_146594d40 = &DAT_142c69048;
}
}   // namespace f4m_142c03670

// @f4 0x142c03670
// `anonymous namespace'::`dynamic atexit destructor for 'bUseActorAvoidanceSC''
namespace f4m_142c03680 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438aa328;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseActorAvoidance:Pathfinding" (the key of the setting at DAT_1438aa328)
void DestroyINISetting_bUseActorAvoidance_Pathfinding()
{
	DAT_1438aa328 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438aa328));
	Setting_dtor(&DAT_1438aa328);
}
}   // namespace f4m_142c03680

// @f4 0x142c036f0
// `dynamic atexit destructor for 'fAvoidNodeRadiusAddSC''
namespace f4m_142c03700 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* fAvoidNodeRadiusAddSC_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAvoidNodeRadiusAdd:Pathfinding" (the key of the setting at fAvoidNodeRadiusAddSC_f)
void DestroyINISetting_fAvoidNodeRadiusAdd_Pathfinding()
{
	fAvoidNodeRadiusAddSC_f = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&fAvoidNodeRadiusAddSC_f));
	Setting_dtor(&fAvoidNodeRadiusAddSC_f);
}
}   // namespace f4m_142c03700

// @f4 0x142c03730
// `anonymous namespace'::`dynamic atexit destructor for 'fAvoidanceTimeDeltaSC''
namespace f4m_142c03740 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438aa3b8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAvoidanceTimeDelta:Pathfinding" (the key of the setting at DAT_1438aa3b8)
void DestroyINISetting_fAvoidanceTimeDelta_Pathfinding()
{
	DAT_1438aa3b8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438aa3b8));
	Setting_dtor(&DAT_1438aa3b8);
}
}   // namespace f4m_142c03740

// @f4 0x142c03770
// `anonymous namespace'::`dynamic atexit destructor for 'fMaxAvoidanceRadiusSC''
namespace f4m_142c03780 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438aa3a0;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxAvoidanceRadius:Pathfinding" (the key of the setting at DAT_1438aa3a0)
void DestroyINISetting_fMaxAvoidanceRadius_Pathfinding()
{
	DAT_1438aa3a0 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438aa3a0));
	Setting_dtor(&DAT_1438aa3a0);
}
}   // namespace f4m_142c03780

// @f4 0x142c037b0
// `anonymous namespace'::`dynamic atexit destructor for 'fMaxDistanceMovedSC''
namespace f4m_142c037c0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438aa358;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

void destroy_fMaxDistanceMovedSC()
{
	DAT_1438aa358 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438aa358));
	Setting_dtor(&DAT_1438aa358);
}
}   // namespace f4m_142c037c0

// @f4 0x142c037f0
// `anonymous namespace'::`dynamic atexit destructor for 'fMaxTimeBlockedByActorsSC''
namespace f4m_142c03800 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438aa3e8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxTimeBlockedByActors:Pathfinding" (the key of the setting at DAT_1438aa3e8)
void DestroyINISetting_fMaxTimeBlockedByActors_Pathfinding()
{
	DAT_1438aa3e8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438aa3e8));
	Setting_dtor(&DAT_1438aa3e8);
}
}   // namespace f4m_142c03800

// @f4 0x142c03830
// `anonymous namespace'::`dynamic atexit destructor for 'fMaxTimeSizeAvoidNodeSC''
namespace f4m_142c03840 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438aa370;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxTimeSizeAvoidNode:Pathfinding" (the key of the setting at DAT_1438aa370)
void DestroyINISetting_fMaxTimeSizeAvoidNode_Pathfinding()
{
	DAT_1438aa370 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438aa370));
	Setting_dtor(&DAT_1438aa370);
}
}   // namespace f4m_142c03840

// @f4 0x142c03870
// `anonymous namespace'::`dynamic atexit destructor for 'fMinAvoidanceRadiusSC''
namespace f4m_142c03880 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438aa388;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMinAvoidanceRadius:Pathfinding" (the key of the setting at DAT_1438aa388)
void DestroyINISetting_fMinAvoidanceRadius_Pathfinding()
{
	DAT_1438aa388 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438aa388));
	Setting_dtor(&DAT_1438aa388);
}
}   // namespace f4m_142c03880

// @f4 0x142c038b0
// `anonymous namespace'::`dynamic atexit destructor for 'fMinDistanceMovedSC''
namespace f4m_142c038c0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438aa340;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

void destroy_fMinDistanceMovedSC()
{
	DAT_1438aa340 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438aa340));
	Setting_dtor(&DAT_1438aa340);
}
}   // namespace f4m_142c038c0

// @f4 0x142c038f0
// `anonymous namespace'::`dynamic atexit destructor for 'iMaxActorsToAvoidSC''
namespace f4m_142c03900 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438aa3d0;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iMaxActorsToAvoid:Pathfinding" (the key of the setting at DAT_1438aa3d0)
void DestroyINISetting_iMaxActorsToAvoid_Pathfinding()
{
	DAT_1438aa3d0 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438aa3d0));
	Setting_dtor(&DAT_1438aa3d0);
}
}   // namespace f4m_142c03900
