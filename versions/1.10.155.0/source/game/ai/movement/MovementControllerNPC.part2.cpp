#include "f4_common.h"
#include "Actor.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <new>
#include <stdlib.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140f274f0
// MovementControllerNPC::MovementControllerNPC   movementcontrollernpc.cpp:106
namespace f4m_140f27500 {
void BSTArrayBase_ctor(BSTArrayBase* p);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* p);

class MovementControllerAI {
public:
    MovementControllerAI(unsigned int a);
    virtual ~MovementControllerAI() {}
    unsigned char pad[0x118];
};

class IMovementMessageInterface { public: virtual ~IMovementMessageInterface() {} };
class IMovementMotionDrivenControl { public: virtual ~IMovementMotionDrivenControl() {} };
class IMovementSelectIdle { public: virtual ~IMovementSelectIdle() {} };
class IMovementDirectControl { public: virtual ~IMovementDirectControl() {} };
class IMovementPlannerDirectControl { public: virtual ~IMovementPlannerDirectControl() {} };
class IMovementQueryAnimDeltas { public: virtual ~IMovementQueryAnimDeltas() {} };

struct InitSpinLock : BSSpinLock {
    InitSpinLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct MovementMessage {};
struct MovementMessagePlayIdle {};
struct OptWarpToMessage {};

template <class T, class Allocator>
struct BSTArray {
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    Allocator allocator;
    BSTArrayBase base;
};

enum MOVEMENT_TYPE { MOVEMENT_TYPE_DEFAULT = 2 };
enum QUEUED_MOVEMENT_TYPE_CHANGE { QUEUED_NONE = 0 };

class MovementControllerNPC : public MovementControllerAI,
    public IMovementMessageInterface,
    public IMovementMotionDrivenControl,
    public IMovementSelectIdle,
    public IMovementDirectControl,
    public IMovementPlannerDirectControl,
    public IMovementQueryAnimDeltas
{
public:
    MovementControllerNPC(Actor* apControlledActor); // src: PC_PDB_2019 0x140f27500

private:
    InitSpinLock MessageLock;
    BSTArray<MovementMessage*, BSTArrayHeapAllocator> spMessagesA;
    BSTArray<OptWarpToMessage, BSTArrayHeapAllocator> WarpToMessagesA;
    MovementMessagePlayIdle* spIdleMessage;
    Actor* pActor;
    MOVEMENT_TYPE eMovementType;
    QUEUED_MOVEMENT_TYPE_CHANGE eQueuedChange;
    bool bFlying;
    bool bControlsDriven;
    bool bDirectControl;
    bool bPlannerDirectControl;
    bool bSetLoaded;
    bool bFullSetLoaded;
    bool bStaticPath;
    bool bCurrentlyInSmallDeltaUpdate;
};

MovementControllerNPC::MovementControllerNPC(Actor* apControlledActor)
    : MovementControllerAI(apControlledActor ? apControlledActor->iFormID : 0),
      MessageLock(),
      spMessagesA(),
      WarpToMessagesA(),
      spIdleMessage(nullptr),
      pActor(apControlledActor),
      eMovementType(MOVEMENT_TYPE_DEFAULT),
      eQueuedChange(QUEUED_NONE),
      bFlying(false),
      bControlsDriven(false),
      bDirectControl(false),
      bPlannerDirectControl(false),
      bSetLoaded(false),
      bFullSetLoaded(false),
      bStaticPath(false),
      bCurrentlyInSmallDeltaUpdate(false)
{
}
}   // namespace f4m_140f27500

// @f4 0x140f28140
// MovementControllerNPC::StopIdle   movementcontrollernpc.cpp:874
namespace f4m_140f28150 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};
class TESObjectREFR;
class BGSAction;
class TESIdleForm;
class ActionInput {
public:
    enum ACTIONPRIORITY { kNormal = 2 };
    struct Data { float fData; Data(float value) : fData(value) {} };
protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);
public:
    virtual ~ActionInput();
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data actionData;
};
class ActionOutput {
public:
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned int uiSequenceIndex;
    ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
    BGSActionData(TESObjectREFR* ref, BGSAction* action, const Data& data)
        : ActionInput(kNormal, ref, action, 0, data), uiFlags(0) {}
    virtual ~BGSActionData() {}
    unsigned int uiFlags;
};
class TESActionData : public BGSActionData {
public:
    TESActionData(TESObjectREFR* ref, BGSAction* action, const Data& data) : BGSActionData(ref, action, data) {}
    virtual bool DoIt();
};
class IAnimationGraphManagerHolder {
public:
    bool SetGraphVariable(const BSFixedString&, float);
};
class BGSDefaultObjectManager {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    BGSAction* pObjectArray[394];
};
class MovementControllerNPC {
public:
    virtual bool StopIdle(float afIdleStopTime) const;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    TESObjectREFR* actor;
};
extern BSFixedString FixedStrings_strIdleStopTime;
template <class T> class BSTSingletonImplicit { public: static T& QInstance(); };

// src: PC_PDB_2019 0x140f28150
bool MovementControllerNPC::StopIdle(float afIdleStopTime) const
{
    if (actor) {
        IAnimationGraphManagerHolder* holder = (IAnimationGraphManagerHolder*)((char*)actor + 0x48);
        holder->SetGraphVariable(FixedStrings_strIdleStopTime, afIdleStopTime);
        TESActionData action(actor, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pObjectArray[70], ActionInput::Data(0.0f));
        return action.DoIt();
    }
    return false;
}
}   // namespace f4m_140f28150

// @f4 0x140f28610
// MovementControllerNPC::GetSprinting   movementcontrollernpc.cpp:171
namespace f4m_140f28620 {
class BSFixedString {
    const char* value;
public:
    BSFixedString(const char*);
    ~BSFixedString();
};

struct IMovementInterface {
    virtual ~IMovementInterface();
};

class IMovementSetSprinting : public IMovementInterface {
public:
    virtual void SetSprinting(bool) = 0;
    virtual bool GetSprinting() const = 0;
};

extern BSFixedString DAT_145ad3030;
extern unsigned int DAT_145ad3038;
void QClassType_2_destroy_typeString();

class MovementControllerAI {
public:
    virtual ~MovementControllerAI();
    virtual void UnknownMovementSlot1();
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
};

class MovementControllerNPC : public MovementControllerAI {
public:
    bool GetSprinting() const;
};

// src: PC_PDB_2019 0x140f28620
bool MovementControllerNPC::GetSprinting() const {
    if (!(DAT_145ad3038 & 1)) {
        DAT_145ad3038 |= 1;
        new (&DAT_145ad3030) BSFixedString("IMovementSetSprinting");
        atexit(QClassType_2_destroy_typeString);
    }
    bool bResult = false;
    const IMovementSetSprinting* sprinting = static_cast<const IMovementSetSprinting*>(GetInterface(DAT_145ad3030));
    if (sprinting) {
        bResult = sprinting->GetSprinting();
    }
    return bResult;
}
}   // namespace f4m_140f28620

// @f4 0x140f28c30
// MovementControllerNPC::SetAIDriven   movementcontrollernpc.cpp:380
namespace f4m_140f28c40 {
typedef uint64_t vfunc_t(...);

class MovementControllerNPC;
class MovementControllerNPC {
public:
    void SetAIDriven();
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140f28c40
void MovementControllerNPC::SetAIDriven()
{
    uint8_t *self = (uint8_t *)this;
    char v2;
    uint8_t *v4;

    MemoryContextScope ctx0(0x4c);
    if (self[0x1a1] != (uint8_t)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(self + 0x130) + 0x28)))((self + 0x130));
        self[0x1a1] = (uint8_t)0x0;
        v4 = self + 0x128;
        v2 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 0x20)))(v4));
        if (v2 != '\0') {
            (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 0x10)))(v4);
            return;
        }
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 8)))(v4);
    }
    return;
}
}   // namespace f4m_140f28c40

// @f4 0x140f28cd0
// MovementControllerNPC::SetControlsDriven   movementcontrollernpc.cpp:388
namespace f4m_140f28ce0 {
typedef uint64_t vfunc_t(...);

class MovementControllerNPC;
class MovementControllerNPC {
public:
    void SetControlsDriven();
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140f28ce0
void MovementControllerNPC::SetControlsDriven()
{
    uint8_t *self = (uint8_t *)this;
    char v2;
    uint8_t *v4;

    MemoryContextScope ctx0(0x4c);
    if (self[0x1a1] != (uint8_t)0x1) {
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(self + 0x130) + 0x28)))((self + 0x130));
        self[0x1a1] = (uint8_t)0x1;
        v4 = self + 0x128;
        v2 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 0x20)))(v4));
        if (v2 != '\0') {
            (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 0x10)))(v4);
            return;
        }
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 8)))(v4);
    }
    return;
}
}   // namespace f4m_140f28ce0

// @f4 0x140f28e10
// MovementControllerNPC::SetFlying   movementcontrollernpc.cpp:337
namespace f4m_140f28e20 {
// src: PC_PDB_2019 0x140f28e20 (MovementControllerNPC::SetFlying, Game/AI/Movement/MovementControllerNPC.cpp)
// Runs in the AI memory context (0x4c). When the flying flag changes and the controller is motion driven, the
// motion-driven controls are set up again.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

// src: RTTI (IMovementMotionDrivenControl); slot names from the MovementControllerNPC vtable for this interface
class IMovementMotionDrivenControl
{
public:
    virtual ~IMovementMotionDrivenControl();
    virtual void SetAnimationDriven();   // 01
    virtual void SetMotionDriven();      // 02
    virtual void Unk03();                // 03
    virtual bool IsMotionDriven();       // 04  reasoned: true for the motion-driven movement types
};

// src: PC_PDB_2019 (MovementControllerNPC: MovementControllerAI at 0, interfaces from 0x120)
class MovementControllerNPC
{
public:
    void SetFlying(bool abFlying);

    char MovementControllerAIBase[0x128];                     // 000 MovementControllerAI + IMovementMessageInterface
    IMovementMotionDrivenControl MotionDrivenControl;         // 128
    char OtherInterfaces[0x1a0 - 0x130];
    bool bFlying;                                             // 1a0
};

void MovementControllerNPC::SetFlying(bool abFlying)
{
    MemoryContextScope scope(0x4c);
    if (abFlying != bFlying)
    {
        bFlying = abFlying;
        if (MotionDrivenControl.IsMotionDriven())
            MotionDrivenControl.SetMotionDriven();
    }
}
}   // namespace f4m_140f28e20

// @f4 0x140f29500
// MovementControllerNPC::LoadGame   movementcontrollernpc.cpp:1274
namespace f4m_140f29510 {
class BGSLoadGameBuffer {};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BSPathingStreamRead {
public:
  void Read(unsigned &value) { DoRead(value); }
  void Read(bool &value) { DoRead(value); }
  void Read(float &value) { DoRead(value); }
  void Read(NiPoint3 &value) {
    Read(value.x);
    Read(value.y);
    Read(value.z);
  }
  virtual bool DoRead(bool &);
  virtual bool DoRead(char &);
  virtual bool DoRead(unsigned char &);
  virtual bool DoRead(short &);
  virtual bool DoRead(unsigned short &);
  virtual bool DoRead(int &);
  virtual bool DoRead(unsigned &);
  virtual bool DoRead(__int64 &);
  virtual bool DoRead(unsigned __int64 &);
  virtual bool DoRead(float &);
  virtual bool DoRead(BSFixedString &);
  virtual ~BSPathingStreamRead();
};
class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *);
  virtual ~PathingStreamLoadGame();
  virtual unsigned GetDynamicDataVersionNumber() const;
  BGSLoadGameBuffer *apLoadGameBuffer;
};
class MovementMessage {
public:
  virtual ~MovementMessage();
  virtual unsigned GetMessageType() const;
  virtual unsigned GetClassType() const;
  virtual void Write(class BSPathingStreamWrite &) const;
  virtual void Read(BSPathingStreamRead &);
  volatile long uiRefCount;
};
class MovementMessagePlayIdle : public MovementMessage {
public:
  MovementMessagePlayIdle();
  char idleData[0xb8 - 0x10];
  static void *operator new(size_t bytes) {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  static void operator delete(void *ptr) {
    MemoryManager::Instance().Deallocate(ptr, false);
  }
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPointer;
  void Set(T *next) {
    T *old = pPointer;
    if (next != old) {
      if (next)
        _InterlockedIncrement(&next->uiRefCount);
      pPointer = next;
      if (old && !_InterlockedDecrement(&old->uiRefCount))
        delete old;
    }
  }
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  bool SetSize(unsigned count);
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh;
  void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  void Read(BSPathingStreamRead &);
};
struct OptWarpToMessage {
  BSPathingLocation Location;
  NiPoint3 Angle;
  unsigned uiMessageCount;
  void Read(BSPathingStreamRead &stream) {
    Location.Read(stream);
    stream.Read(Angle);
    stream.Read(uiMessageCount);
  }
};
struct IMovementInterface {
  virtual ~IMovementInterface();
};
class IMovementMotionDrivenControl : public IMovementInterface {
public:
  virtual ~IMovementMotionDrivenControl();
  virtual void SetAnimationDriven();
  virtual void SetMotionDriven();
};
class Actor;
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual bool RegisterInterface(const BSFixedString &,
                                 struct IMovementInterface &);
  virtual IMovementInterface *GetInterface(const BSFixedString &);
  virtual const IMovementInterface *GetInterface(const BSFixedString &) const;
  char controllerData[0x150 - 8];
  BSSpinLock MessageLock;
  BSTArray<BSTSmartPointer<MovementMessage>> spMessagesA;
  BSTArray<OptWarpToMessage> WarpToMessagesA;
  BSTSmartPointer<MovementMessagePlayIdle> spIdleMessage;
  Actor *pActor;
  enum MOVEMENT_TYPE { MOTION_DRIVEN = 1 };
  MOVEMENT_TYPE eMovementType;
  unsigned eQueuedChange;
  bool bFlying, bControlsDriven, bDirectControl, bPlannerDirectControl,
      bSetLoaded, bFullSetLoaded, bStaticPath;
  void LoadGame(BGSLoadFormBuffer &arStream);

private:
  void ForceCurrentMovementType(MOVEMENT_TYPE);
};
struct LoadAgent {
  MovementControllerNPC *pController;
};
struct LoadArbiter {
  MovementControllerNPC *pController;
};
template <class T, template <class> class Policy, unsigned N>
class BSTPathingFactoryManager {
public:
  static bool Read(BSPathingStreamRead &, BSTSmartPointer<T, Policy> &);
};
extern void ForEachArbiterInPathingStream_f(LoadArbiter &, BSPathingStreamRead &);
extern void ForEachAgentInPathingStream_f(LoadAgent &, BSPathingStreamRead &);
extern BSFixedString IMovementSetTweener_TypeString;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned value) : saved(etMemContextS) {
    etMemContextS = value;
  }
  ~MemoryContext() { etMemContextS = saved; }
};

// src: PC_PDB_2019 0x140f29510
void MovementControllerNPC::LoadGame(BGSLoadFormBuffer &arStream) {
  MemoryContext context(76);
  PathingStreamLoadGame loadStream(&arStream);
  unsigned messageCount;
  loadStream.Read(messageCount);
  spMessagesA.SetSize(messageCount);
  for (unsigned i = 0; i < messageCount; ++i)
    BSTPathingFactoryManager<MovementMessage, BSTSmartPointerIntrusiveRefCount,
                             64>::Read(loadStream, spMessagesA[i]);

  unsigned warpCount;
  loadStream.Read(warpCount);
  WarpToMessagesA.SetSize(warpCount);
  for (unsigned i = 0; i < warpCount; ++i)
    WarpToMessagesA[i].Read(loadStream);
  unsigned temp;
  loadStream.Read(temp);
  eMovementType = static_cast<MOVEMENT_TYPE>(temp);
  loadStream.Read(bFlying);
  loadStream.Read(bControlsDriven);
  loadStream.Read(bDirectControl);
  loadStream.Read(bPlannerDirectControl);
  loadStream.Read(bSetLoaded);
  loadStream.Read(bFullSetLoaded);
  loadStream.Read(bStaticPath);
  ForceCurrentMovementType(eMovementType);
  LoadArbiter loadArbiters = {this};
  ForEachArbiterInPathingStream_f(loadArbiters, loadStream);
  LoadAgent loadAgents = {this};
  ForEachAgentInPathingStream_f(loadAgents, loadStream);
  bool bshouldLoad = true;
  loadStream.Read(bshouldLoad);
  if (bshouldLoad) {
    spIdleMessage.Set(0);
    bool breadIdleMessage = false;
    loadStream.Read(breadIdleMessage);
    if (breadIdleMessage) {
      spIdleMessage.Set(new MovementMessagePlayIdle());
      spIdleMessage.pPointer->Read(loadStream);
    }
  }
  if (eMovementType == MOTION_DRIVEN) {
    IMovementMotionDrivenControl *control =
        static_cast<IMovementMotionDrivenControl *>(
            GetInterface(IMovementSetTweener_TypeString));
    if (control)
      control->SetMotionDriven();
  }
  if (loadStream.GetDynamicDataVersionNumber() >= 2 &&
      loadStream.GetDynamicDataVersionNumber() < 4) {
    bool temp = false;
    loadStream.Read(temp);
  }
}
}   // namespace f4m_140f29510

// @f4 0x140f298e0
// MovementControllerNPC::ProcessMessages   movementcontrollernpc.cpp:1666
namespace f4m_140f298f0 {
class MovementMessage {
public:
  virtual ~MovementMessage();
  long refCount;
};
struct MessagePtr {
  MovementMessage *ptr;
  MessagePtr(const MessagePtr &m) {
    if (m.ptr) {
      MovementMessage *p = m.ptr;
      _InterlockedIncrement(&p->refCount);
      ptr = p;
    } else
      ptr = 0;
  }
  ~MessagePtr() {
    MovementMessage *p = ptr;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class BSPathingLocation {
  char pathData[0x30];

public:
  ~BSPathingLocation();
};
struct OptWarpToMessage {
  BSPathingLocation location;
  NiPoint3 rotation;
  unsigned index;
};
class MovementMessageWarpToLocation : public MovementMessage {
public:
  char warpData[0x50 - sizeof(MovementMessage)];
  MovementMessageWarpToLocation(const BSPathingLocation &, const NiPoint3 &);
  virtual ~MovementMessageWarpToLocation();
};
struct BSScrapArrayAllocator {
  void *heap, *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
  void Deallocate();
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
template <class T, class A> struct MessageArray : A, BSTArrayBase {
  void clear() {
    T *p = static_cast<T *>(this->data);
    if (p) {
      if (size) {
        size_t n = size;
        do {
          p->~T();
          ++p;
        } while (--n);
      }
      size = 0;
    }
  }
};
template <class T>
struct ScrapMessages : MessageArray<T, BSScrapArrayAllocator> {
  ScrapMessages() { BSTArrayBase_ctor(this); }
  ~ScrapMessages() {
    T *p = static_cast<T *>(this->data);
    if (p) {
      if (this->size) {
        size_t n = this->size;
        do {
          p->~T();
          ++p;
        } while (--n);
      }
      this->Deallocate();
      this->size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
};
extern bool BSTArray_CopyTo(void *, void *);
extern bool BSTArray_CopyTo_2(void *, void *);
extern int Actor_GetProcessLevel(const Actor *);
extern int Actor_ProcessMessage(Actor *, const MovementMessage &);
extern int Actor_GetDesiredProcessLevel(const Actor *);
class MovementControllerNPC {
public:
  char movementState[0x150];
  BSSpinLock MessageLock;
  MessageArray<MessagePtr, BSTArrayHeapAllocator> spMessagesA;
  MessageArray<OptWarpToMessage, BSTArrayHeapAllocator> WarpToMessagesA;
  MovementMessage *spIdleMessage;
  Actor *pActor;
  int dispatch(const MovementMessage &message, int level) {
    int result = Actor_ProcessMessage(pActor, message);
    if (Actor_GetDesiredProcessLevel(pActor) != level ||
        (static_cast<unsigned char>(pActor->iFormFlags >> 11) & 1) ||
        (static_cast<unsigned char>(pActor->iFormFlags >> 5) & 1))
      result = 0;
    return result;
  }
  void ProcessMessages();
};
// src: PC_PDB_2019 0x140f298f0
void MovementControllerNPC::ProcessMessages() {
  ScrapMessages<MessagePtr> messages;
  ScrapMessages<OptWarpToMessage> warpToMessages;
  {
    BSAutoLock<BSSpinLock> guard(MessageLock);
    BSTArray_CopyTo(&spMessagesA, &messages);
    spMessagesA.clear();
    BSTArray_CopyTo_2(&WarpToMessagesA, &warpToMessages);
    WarpToMessagesA.clear();
  }
  if (pActor) {
    int level = Actor_GetProcessLevel(pActor);
    int result = 1;
    unsigned warp = 0;
    for (unsigned i = 0; i < messages.size && result == 1; ++i) {
      for (; warp < warpToMessages.size && warpToMessages[warp].index <= i &&
             result == 1;
           ++warp) {
        OptWarpToMessage &item = warpToMessages[warp];
        result = dispatch(
            MovementMessageWarpToLocation(item.location, item.rotation), level);
      }
      if (result == 1) {
        MessagePtr message = messages[i];
        if (message.ptr)
          result = dispatch(*message.ptr, level);
      }
    }
    for (; warp < warpToMessages.size && result == 1; ++warp) {
      OptWarpToMessage &item = warpToMessages[warp];
      result = dispatch(
          MovementMessageWarpToLocation(item.location, item.rotation), level);
    }
  }
}
}   // namespace f4m_140f298f0

// @f4 0x140f29c80
// MovementControllerNPC::HasNewPathMessage   movementcontrollernpc.cpp:1716
namespace f4m_140f29c90 {
// src: PC_PDB_2019 0x140f29c90

namespace BSCRC32 {
enum ForceCaseMode { FCM_NONE = 0 };
unsigned int GenerateCRC(unsigned int& arCRC, const char* __restrict apString, ForceCaseMode aeForceCase, unsigned int auiStart);
}

// MovementMessageNewPath::GetClassType's lazily computed type CRC (bss, runtime-initialized).
extern unsigned int DAT_145ac67f8;

class MovementMessage {
public:
    virtual ~MovementMessage();
    virtual unsigned int GetMessageType() const;  // forwards to GetType
    virtual unsigned int GetType() const = 0;

    volatile long iRefCount;
};

class MovementMessageNewPath : public MovementMessage {
public:
    static unsigned int GetClassType() {
        if (DAT_145ac67f8 == 0) {
            BSCRC32::GenerateCRC(DAT_145ac67f8, "MovementMessageNewPath", BSCRC32::FCM_NONE, 0);
        }
        return DAT_145ac67f8;
    }
};

template <class T>
struct BSTSmartPointer {
    T* pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

class MovementControllerNPC {
public:
    bool HasNewPathMessage() const;

    // MovementControllerAI and the six interface bases (0x000-0x150) are not modelled.
    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    mutable BSSpinLock MessageLock;
    BSTArray<BSTSmartPointer<MovementMessage>, BSTArrayHeapAllocator> spMessagesA;
};

bool MovementControllerNPC::HasNewPathMessage() const
{
    BSAutoLock<BSSpinLock> lock(MessageLock);
    bool bFound = false;
    for (uint32_t i = 0; !bFound && i < spMessagesA.size; ++i) {
        MovementMessage* pMessage = spMessagesA[i].pObject;
        bFound = pMessage && pMessage->GetType() == MovementMessageNewPath::GetClassType();
    }
    return bFound;
}
}   // namespace f4m_140f29c90

// @f4 0x140f2b8e0
// BSTArray<OptWarpToMessage,BSTArrayHeapAllocator>::Add<BSPathingLocation const &,NiPoint3 const &,unsigned int>   bstarray.inl:653
namespace f4m_140f2b8f0 {

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f2b8f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class BSNavmeshInfo;

// A 3-float point.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

// A point on a navmesh.  src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& arLocation);

    NiPoint3 Position;
    uint32_t unk0c;
    const BSNavmeshInfo* pNavMesh;
    void* pNavMeshes;
    void* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// A request to warp to a location.  src: PC_PDB_2019 OptWarpToMessage
struct OptWarpToMessage {
    OptWarpToMessage(const BSPathingLocation& arLocation, const NiPoint3& arAngle, uint32_t auiMessageCount)
        : Location(arLocation), Angle(arAngle), uiMessageCount(auiMessageCount)
    {
    }

    BSPathingLocation Location;
    NiPoint3 Angle;
    uint32_t uiMessageCount;
};

// BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140f2b8f0
class Unknown140f2b8f0 : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Add<const BSPathingLocation&, const NiPoint3&, unsigned int>: appends a message and returns its index.
    // src: PC_PDB_2019 0x140f2b8f0
    uint32_t BSTArray_Add(const BSPathingLocation& aP0, const NiPoint3& aP1, uint32_t aP2);
};

uint32_t Unknown140f2b8f0::BSTArray_Add(const BSPathingLocation& aP0, const NiPoint3& aP1, uint32_t aP2)
{
    Unknown140f2b8f0Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(OptWarpToMessage));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<OptWarpToMessage*>(data) + index) OptWarpToMessage(aP0, aP1, aP2);
    }
    return index;
}
}   // namespace f4m_140f2b8f0

// @f4 0x140f2ba90
// BSTArray<OptWarpToMessage,BSTArrayHeapAllocator>::ConstructItems<BSPathingLocation const &,NiPoint3 const &,unsigned int>   bstarray.inl:1380
namespace f4m_140f2baa0 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    NiPoint3() {}
};
class BSPathingLocation;
extern void BSPathingLocation_ctor(BSPathingLocation*, const BSPathingLocation*);
class BSPathingLocation {
    NiPoint3 Location;
    const void* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
public:
    BSPathingLocation(const BSPathingLocation& rhs) { BSPathingLocation_ctor(this, &rhs); }
};
struct OptWarpToMessage {
    BSPathingLocation Location;
    NiPoint3 Angle;
    unsigned uiMessageCount;
    OptWarpToMessage(const BSPathingLocation& location, const NiPoint3& angle, unsigned count)
        : Location(location), Angle(angle), uiMessageCount(count) {}
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned, unsigned, P0, P1, P2);
};
template<> template<>
// src: PC_PDB_2019 0x140f2baa0
void BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>::ConstructItems<
    const BSPathingLocation&, const NiPoint3&, unsigned>(
    unsigned aiStartIndex, unsigned aiCount, const BSPathingLocation& aP0,
    const NiPoint3& aP1, unsigned aP2)
{
    OptWarpToMessage* next = static_cast<OptWarpToMessage*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) OptWarpToMessage(aP0, aP1, aP2);
}
}   // namespace f4m_140f2baa0

// @f4 0x140f2c070
// `anonymous namespace'::ForEachAgentInPathingStream<`anonymous namespace'::LoadAgent>   movementcontrollernpc.cpp:1032
namespace f4m_140f2c080 {
// src: PC_PDB_2019 (BSFixedString: the pooled string pointer)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* pData;   // 0x00
};

// src: PC_PDB_2019 (BSCRC32 is a namespace)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSPathingStreamRead: a virtual reader; slot 4 reads a 32-bit value, slot 8 a byte)
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void ReadUInt32(unsigned int* apValue);   // slot 4 (+0x20), src: reasoned name
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void ReadUInt8(unsigned char* apValue);   // slot 8 (+0x40), src: reasoned name
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>: pPtr)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(T* apObject)
    {
        if (apObject != pPtr)
        {
            T* pOld = pPtr;
            if (apObject)
                _InterlockedIncrement(&apObject->uiRefCount);
            pPtr = apObject;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;   // 0x00
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted: the reference count)
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;   // 0x00
};

// src: PC_PDB_2019 (MovementAgent: virtual, BSIntrusiveRefCounted at 8)
class MovementAgent : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementAgent();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void LoadGame(BSPathingStreamRead& arStream);   // slot 12 (+0x60)

    static bool GetTypeFromSaveType(unsigned char aucSaveType, BSFixedString& arType);
};

// src: PC_PDB_2019 (MovementControllerAI::GetMovementAgent)
class MovementControllerAI
{
public:
    bool GetMovementAgent(const BSFixedString& arType, BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& arspAgent) const;
};

// src: PC_PDB_2019 (IBSTCreator<T>: the factory interface)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* CreateImpl() const;   // slot 1 (+0x8)
};

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;                       // 0x00
    Value value;                   // 0x08
    BSTScatterTableEntry* pNext;   // 0x10
};

// src: PC_PDB_2019 (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 BSTFactoryManager<BSFixedString,IBSTCreator<MovementAgent>,64,BSTSingletonImplicit>
// (a static hash map from the name to its creator; same layout as the verified 32-entry manager)
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef BSTScatterTableEntry<Key, const Creator*> Entry;

    virtual ~BSTFactoryManager();   // src: reasoned (8 bytes before the hash map, which starts at +0x08)

    // The entry holding the key, or null (one exit, as the table's kernel lookup).
    const Entry* FindEntry(const Entry* apTable, unsigned int auiHashValue, const Key& aKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key.pData == aKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    const Entry* Find(const Key& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return FindEntry(pEntries, uiHash, aKey);
    }

    unsigned int uiPad08;        // 0x08
    unsigned int uiCapacity;     // 0x0c
    unsigned int uiFree;         // 0x10
    unsigned int uiGood;         // 0x14
    const Entry* pSentinel;      // 0x18
    Entry StaticEntries[N];      // 0x20
    Entry* pEntries;             // 0x620
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<MovementAgent>, 64, BSTSingletonImplicit> MovementAgentFactory;

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::LoadAgent, operator() 0x140f2dcb0: loads one saved agent)
struct LoadAgent
{
    BSContainer::ForEachResult operator()(BSPathingStreamRead& arStream)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        BSFixedString agentType;
        unsigned char ucagentType;
        arStream.ReadUInt8(&ucagentType);
        MovementAgent::GetTypeFromSaveType(ucagentType, agentType);

        BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> spagent;
        if (!rController.GetMovementAgent(agentType, spagent))
        {
            MovementAgent* pAgent = 0;
            const MovementAgentFactory& rFactory = BSTSingletonImplicit<MovementAgentFactory>::QInstance();
            const MovementAgentFactory::Entry* pEntry = rFactory.Find(agentType);
            if (pEntry)
            {
                const IBSTCreator<MovementAgent>* pCreator = pEntry->value;
                if (pCreator)
                    pAgent = pCreator->CreateImpl();
            }
            spagent = pAgent;
        }

        if (spagent)
            spagent->LoadGame(arStream);
        else
            eResult = BSContainer::kStop;
        return eResult;
    }

    const MovementControllerAI& rController;   // 0x00 (src: reasoned: the controller the agents are loaded into)
};

template <class F>
void ForEachAgentInPathingStream(F& arFunctor, BSPathingStreamRead& arStream);

// src: PC_PDB_2019 0x140f2c080
template <class F>
void ForEachAgentInPathingStream(F& arFunctor, BSPathingStreamRead& arStream)
{
    unsigned int isavedAgentCount = 0;
    arStream.ReadUInt32(&isavedAgentCount);
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < isavedAgentCount; ++i)
    {
        if (eResult != BSContainer::kContinue)
            break;
        eResult = arFunctor(arStream);
    }
}

template void ForEachAgentInPathingStream<LoadAgent>(LoadAgent& arFunctor, BSPathingStreamRead& arStream);
}
}   // namespace f4m_140f2c080

// @f4 0x140f2c240
// `anonymous namespace'::ForEachArbiterInPathingStream<`anonymous namespace'::LoadArbiter>   movementcontrollernpc.cpp:1048
namespace f4m_140f2c250 {
// src: PC_PDB_2019 (BSFixedString: the pooled string pointer)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* pData;   // 0x00
};

// src: PC_PDB_2019 (BSCRC32 is a namespace)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSPathingStreamRead: a virtual reader; slot 4 reads a 32-bit value, slot 8 a byte)
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void ReadUInt32(unsigned int* apValue);   // slot 4 (+0x20), src: reasoned name
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void ReadUInt8(unsigned char* apValue);   // slot 8 (+0x40), src: reasoned name
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>: pPtr)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(T* apObject)
    {
        if (apObject != pPtr)
        {
            T* pOld = pPtr;
            if (apObject)
                _InterlockedIncrement(&apObject->uiRefCount);
            pPtr = apObject;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;   // 0x00
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted: the reference count)
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;   // 0x00
};

// src: PC_PDB_2019 (MovementArbiter: virtual, BSIntrusiveRefCounted at 8)
class MovementArbiter : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementArbiter();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void LoadGame(BSPathingStreamRead& arStream);   // slot 14 (+0x70)

    static bool GetTypeFromSaveType(unsigned char aucSaveType, BSFixedString& arType);
};

// src: PC_PDB_2019 (MovementControllerAI::GetMovementArbiter)
class MovementControllerAI
{
public:
    bool GetMovementArbiter(const BSFixedString& arType, BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>& arspArbiter) const;
};

// src: PC_PDB_2019 (IBSTCreator<T>: the factory interface)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* CreateImpl() const;   // slot 1 (+0x8)
};

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;                       // 0x00
    Value value;                   // 0x08
    BSTScatterTableEntry* pNext;   // 0x10
};

// src: PC_PDB_2019 (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 BSTFactoryManager<BSFixedString,IBSTCreator<MovementArbiter>,32,BSTSingletonImplicit>
// (a static hash map from the name to its creator)
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef BSTScatterTableEntry<Key, const Creator*> Entry;

    virtual ~BSTFactoryManager();   // src: reasoned (8 bytes before the hash map, which starts at +0x08)

    // The entry holding the key, or null (one exit, as the table's kernel lookup).
    const Entry* FindEntry(const Entry* apTable, unsigned int auiHashValue, const Key& aKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key.pData == aKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    const Entry* Find(const Key& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return FindEntry(pEntries, uiHash, aKey);
    }

    unsigned int uiPad08;        // 0x08
    unsigned int uiCapacity;     // 0x0c
    unsigned int uiFree;         // 0x10
    unsigned int uiGood;         // 0x14
    const Entry* pSentinel;      // 0x18
    Entry StaticEntries[N];      // 0x20
    Entry* pEntries;             // 0x320
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<MovementArbiter>, 32, BSTSingletonImplicit> MovementArbiterFactory;

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::LoadArbiter: loads one saved arbiter)
struct LoadArbiter
{
    BSContainer::ForEachResult operator()(BSPathingStreamRead& arStream)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        BSFixedString arbiterType;
        unsigned char ucarbiterType;
        arStream.ReadUInt8(&ucarbiterType);
        MovementArbiter::GetTypeFromSaveType(ucarbiterType, arbiterType);

        BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> sparbiter;
        if (!rController.GetMovementArbiter(arbiterType, sparbiter))
        {
            MovementArbiter* pArbiter = 0;
            const MovementArbiterFactory& rFactory = BSTSingletonImplicit<MovementArbiterFactory>::QInstance();
            const MovementArbiterFactory::Entry* pEntry = rFactory.Find(arbiterType);
            if (pEntry)
            {
                const IBSTCreator<MovementArbiter>* pCreator = pEntry->value;
                if (pCreator)
                    pArbiter = pCreator->CreateImpl();
            }
            sparbiter = pArbiter;
        }

        if (sparbiter)
            sparbiter->LoadGame(arStream);
        else
            eResult = BSContainer::kStop;
        return eResult;
    }

    const MovementControllerAI& rController;   // 0x00 (src: reasoned: the controller the arbiters are loaded into)
};

template <class F>
void ForEachArbiterInPathingStream(F& arFunctor, BSPathingStreamRead& arStream);

// src: PC_PDB_2019 0x140f2c250
template <class F>
void ForEachArbiterInPathingStream(F& arFunctor, BSPathingStreamRead& arStream)
{
    unsigned int isavedArbiterCount = 0;
    arStream.ReadUInt32(&isavedArbiterCount);
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < isavedArbiterCount; ++i)
    {
        if (eResult != BSContainer::kContinue)
            break;
        eResult = arFunctor(arStream);
    }
}

template void ForEachArbiterInPathingStream<LoadArbiter>(LoadArbiter& arFunctor, BSPathingStreamRead& arStream);
}
}   // namespace f4m_140f2c250

// @f4 0x140f2de10
// `anonymous namespace'::LoadArbiter::operator()   movementcontrollernpc.cpp:1134
namespace f4m_140f2de20 {

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString destructor)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

void BSFixedString_ctor(BSFixedString* string);

class Unknown140f2de20Arg {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40(bool* value);
};

void MovementArbiter_GetTypeFromSaveType(bool value, BSFixedString* string);

// A reference-counted object whose count sits at 0x08.
class Unknown140f2de20Object {
public:
    virtual ~Unknown140f2de20Object();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70(Unknown140f2de20Arg* arg);

    uint32_t refCount;
};

// Holds a reference to an Unknown140f2de20Object.
class Unknown140f2de20Ptr {
public:
    Unknown140f2de20Ptr() : object(nullptr) {}
    ~Unknown140f2de20Ptr()
    {
        Unknown140f2de20Object* held = object;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount))) {
            delete held;
        }
    }
    Unknown140f2de20Ptr& operator=(Unknown140f2de20Object* other)
    {
        if (other != object) {
            Unknown140f2de20Object* old = object;
            if (other) {
                _InterlockedIncrement(reinterpret_cast<long*>(&other->refCount));
            }
            object = other;
            if (old && !_InterlockedDecrement(reinterpret_cast<long*>(&old->refCount))) {
                delete old;
            }
        }
        return *this;
    }

    Unknown140f2de20Object* object;
};

class Unknown140f2de20Value {
public:
    virtual void Unk00();
    virtual Unknown140f2de20Object* Unk08();
};

struct Unknown140f2de20Entry {
    const char* key;
    Unknown140f2de20Value* value;
    Unknown140f2de20Entry* next;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const char* key, uint32_t seed);

// A manager holding a hash table of values keyed by name, its entries in a buffer of its own.
class Unknown140f2f950 {
public:
    Unknown140f2de20Entry* Find(const BSFixedString& key) const
    {
        Unknown140f2de20Entry* result = nullptr;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key.data, 0);
        if (entries) {
            Unknown140f2de20Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key.data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk14;
    Unknown140f2de20Entry* sentinel;
    Unknown140f2de20Entry buffer[32];
    Unknown140f2de20Entry* entries;
};

Unknown140f2f950* BSTSingletonImplicit_QInstance();

class Unknown1424ee570;
bool MovementControllerAI_GetMovementArbiter(Unknown1424ee570* owner, BSFixedString* name, Unknown140f2de20Ptr* out);

class Unknown140f2de20 {
public:
    Unknown1424ee570* unk00;

    int LoadArbiter_op_call(Unknown140f2de20Arg* arg);
};

// Reads a flag from the argument and builds a name from it, then looks the object up by that name, first through the
// owner and then through the manager's table, and lets the object found read the argument.
int Unknown140f2de20::LoadArbiter_op_call(Unknown140f2de20Arg* arg)
{
    int result = 1;
    BSFixedString name;
    BSFixedString_ctor(&name);
    bool flag;
    arg->Unk40(&flag);
    MovementArbiter_GetTypeFromSaveType(flag, &name);
    Unknown140f2de20Ptr object;
    if (!MovementControllerAI_GetMovementArbiter(unk00, &name, &object)) {
        Unknown140f2de20Object* found = nullptr;
        Unknown140f2de20Entry* entry = BSTSingletonImplicit_QInstance()->Find(name);
        if (entry) {
            Unknown140f2de20Value* value = entry->value;
            if (value) {
                found = value->Unk08();
            }
        }
        object = found;
    }
    if (object.object) {
        object.object->Unk70(arg);
    } else {
        result = 0;
    }
    return result;
}
}   // namespace f4m_140f2de20
