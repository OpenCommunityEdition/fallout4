#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <math.h>
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <cstdint>
#include <cmath>
#include <emmintrin.h>
#include <float.h>

// @f4 0x141196960
// CombatBehaviorSearch::Update   combatbehaviorsearch.cpp:417
namespace f4m_141196970 {
class Actor;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned v = 0) { value = v; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();

  void IncRefCount() {
    _InterlockedIncrement(reinterpret_cast<long *>(&m_uiRefCount));
  }
  void DecRefCount() {
    if (!((_InterlockedExchangeAdd(reinterpret_cast<long *>(&m_uiRefCount),
                                   -1) -
           1) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x134 - sizeof(TESObjectREFR)];
  unsigned movementFlags : 11;
  unsigned nStance : 3;
  unsigned nGunState : 4;
  unsigned interactionFlags : 14;
  bool IsAttackReady() const throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Assign(T *p) {
    T *old = ptr;
    if (old != p) {
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
  }
};
extern const ActorHandle BSUntypedPointerHandle_hNull;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Assign(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Assign(0);
      }
    } else
      out.Assign(0);
    return out.ptr != 0;
  }
};

typedef BSPointerHandleManagerInterface<Actor, HandleManager>
    ActorHandleManager;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, ActorHandle h)
      : direct(a), handle(a ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorHandleManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else
      actor = source.direct;
  }
};
class BSPathingLocation;
class BSPathingLOSGridMap {
public:
  bool IsLocationSeen(const BSPathingLocation &) const throw();
};
struct CombatGroup {
  char groupState[0xa0];
  BSPathingLOSGridMap *spPathingLOSGridMap;
};
struct CombatController {
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  char inventoryState[0x68 - 0x48];
  ActorHandle hAttacker;
  char targetState[0x178 - 0x6c];
  Actor *spCachedAttacker;
};
struct CombatBehaviorController {
  char executionState[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char threadState[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool) throw();
  void Ascend() throw();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
extern const float DAT_142c4b1c4;
struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
  unsigned char edgeData[3];
};
class BSNavmesh {
public:
  virtual ~BSNavmesh() throw();
  long refCount;
  char vertices[0x28 - 12];
  BSNavmeshTriangle *Triangles;
  char GetNeighborCount(unsigned short) const throw();
};
// @f4-second-body 0x1411affc0
char BSNavmesh::GetNeighborCount(unsigned short apTriangle) const throw() {
  char count = 0;
  const unsigned short *side = Triangles[apTriangle].Triangles;
  size_t i = 3;
  do {
    if (*side != 0xffff)
      ++count;
    ++side;
  } while (--i);
  return count;
}
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *mesh = ptr;
    if (mesh && !_InterlockedDecrement(&mesh->refCount))
      delete mesh;
  }
};
struct FindTriangleForLocationFilter {
  virtual ~FindTriangleForLocationFilter() throw() {}
  virtual bool Check() = 0;
};
struct FindTriangleForLocationFilterCheckDeltaZ
    : FindTriangleForLocationFilter {
  float fMinHeight, fMaxHeight;
};
struct FindTriangleForLocationTraversableFilter
    : FindTriangleForLocationFilterCheckDeltaZ {
  bool Check();
  unsigned char ucTraversalFlags;
  FindTriangleForLocationTraversableFilter(unsigned char, float, float) throw();
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  const void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation() throw();
  ~BSPathingLocation() throw();
  bool ForceResolveNavMeshInfo(FindTriangleForLocationFilter &) throw();
  bool HasNavMeshData() const throw();
  bool GetNavMesh(
      BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &) const
      throw();
};
class BSPathingRequest {
public:
  char requestData[0xdc];
  unsigned char ucTraversalFlags;
};
class CombatPath : public NiRefObject {
public:
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Update();
  virtual void Slot6();
  virtual void Start();
  virtual void Slot8();
  virtual bool GetDestination(BSPathingLocation &) const;
  virtual void Slot10();
  virtual bool HasDestination() const;
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual BSPathingRequest *GetRequest();
  unsigned hActor, eState;
  bool Failed() const { return eState == 6; }
  bool Active() const { return eState >= 1 && eState <= 4; }
};
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const NiPoint3 &) throw();
};
struct AITimer {
  float fStartTime, fTargetTime;
};
class CombatBehaviorSearch {
public:
  NiPointer<CombatPath> spPath;
  AITimer CheckTimer;
  void Update() throw();
};
extern float AITimer_fTimer;
extern float DAT_143723bb8, DAT_143723ba0, DAT_143723b88, DAT_143723b70,
    DAT_143723bd0;
// src: PC_PDB_2019 0x141196970
void CombatBehaviorSearch::Update() throw() {
  spPath.ptr->Update();
  if (spPath.ptr->Failed()) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  } else if (!spPath.ptr->Active()) {
    CombatBehaviorController_pCurrentThread->Ascend();
  } else if (AITimer_fTimer - CheckTimer.fStartTime >= CheckTimer.fTargetTime) {
    BSPathingLocation destination;
    CombatController *controller = CurrentController();
    ActorRef spattacker(
        ActorSource(controller->spCachedAttacker, controller->hAttacker));
    CombatGroup *group = CurrentController()->pCombatGroup;
    Actor *attacker = spattacker.actor;
    bool aiming = attacker->nStance >= 2 && attacker->nStance <= 5 &&
                  (attacker->nGunState == 6 || attacker->nGunState == 8) &&
                  attacker->IsAttackReady();
    if (group->spPathingLOSGridMap &&
        (aiming || spPath.ptr->HasDestination()) &&
        spPath.ptr->GetDestination(destination)) {
      float radius = aiming ? DAT_143723bb8 : DAT_143723ba0;
      float distanceSq = CombatUtilities::CalculateDistanceSquared(
          attacker, destination.Location);
      if (distanceSq < radius * radius) {
        BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh;
        FindTriangleForLocationTraversableFilter filter(
            spPath.ptr->GetRequest()->ucTraversalFlags, 0, DAT_142c4b1c4);
        if (destination.ForceResolveNavMeshInfo(filter) &&
            destination.HasNavMeshData() && destination.GetNavMesh(spmesh) &&
            group->spPathingLOSGridMap->IsLocationSeen(destination)) {
          char neighbors = spmesh.ptr->GetNeighborCount(destination.usTriangle);
          if (neighbors <= 2 && !aiming)
            radius = neighbors == 2 ? DAT_143723b88 : DAT_143723b70;
          if (distanceSq < radius * radius)
            CombatBehaviorController_pCurrentThread->Ascend();
        }
      }
    }
    float interval = DAT_143723bd0;
    CheckTimer.fStartTime = AITimer_fTimer;
    CheckTimer.fTargetTime = interval;
  }
}
}   // namespace f4m_141196970

// @f4 0x141198570
// CombatBehaviorSearchLocation::CheckSearchLocationSeen   combatbehaviorsearch.cpp:918
namespace f4m_141198580 {
struct Bounds_141198580
{
    uint8_t unk00[0x20];
};

struct Source_141198580
{
    uint8_t unk00[0x20];
};

struct Object_141198580
{
    uint8_t unk00[0x30];
    Bounds_141198580 unk30;
    uint8_t unk50[4];
    float unk54;
    uint8_t unk58[8];
    uint8_t unk60[0x20];
};

extern float DAT_143723cd8;

void TESObjectREFR_GetWorldLocation(const Source_141198580* source, Bounds_141198580* destination);
float BGSWorldLocation_GetDistanceSquared(const Bounds_141198580* left, const Bounds_141198580* right);
void BSPathingLocation_ClearTriangleData(uint8_t* entry);
bool CombatUtilities_CheckNavmeshLineOfSight(uint8_t* entry, const Bounds_141198580* bounds);

bool CombatBehaviorSearchLocation_CheckSearchLocationSeen(Object_141198580* object, const Source_141198580* source)
{
    bool changed = false;
    Bounds_141198580 bounds;
    TESObjectREFR_GetWorldLocation(source, &bounds);
    float limit = DAT_143723cd8 + object->unk54;
    float distance = BGSWorldLocation_GetDistanceSquared(&bounds, &object->unk30);
    if (distance < limit * limit)
    {
        BSPathingLocation_ClearTriangleData(object->unk60);
        if (CombatUtilities_CheckNavmeshLineOfSight(object->unk60, &bounds))
            changed = true;
    }
    return changed;
}
}   // namespace f4m_141198580

// @f4 0x141198f80
// CombatBehaviorSearchInvestigateDoor::Exit   combatbehaviorsearch.cpp:1145
namespace f4m_141198f90 {
extern const float DAT_142c4b1f4;

// DEG_360 and DEG_180.

extern const float DEG_360_f;

extern const float DEG_180_f;



class NiRefObject {

public:

    virtual ~NiRefObject();

    virtual void DeleteThis();



    long uiRefCount;

};



// The low 10 bits of the count are references.

class BSHandleRefObject : public NiRefObject {

public:

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }

    void DecRefCount()

    {

        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0) {

            DeleteThis();

        }

    }

};



class BaseFormComponent {

public:

    virtual ~BaseFormComponent();

};



class TESFile;



class TESForm : public BaseFormComponent {

public:

    TESFile** pSourceFiles;

    uint32_t iFormFlags;

    uint32_t iFormID;

    uint16_t iInGameFormFlags;

    uint8_t cFormType;

};



// The virtual functions before the heading getter are not named here.

class TESObjectREFR : public TESForm, public BSHandleRefObject {

public:

    virtual void Unk000();

    virtual void Unk001();

    virtual void Unk002();

    virtual void Unk003();

    virtual void Unk004();

    virtual void Unk005();

    virtual void Unk006();

    virtual void Unk007();

    virtual void Unk008();

    virtual void Unk009();

    virtual void Unk00A();

    virtual void Unk00B();

    virtual void Unk00C();

    virtual void Unk00D();

    virtual void Unk00E();

    virtual void Unk00F();

    virtual void Unk010();

    virtual void Unk011();

    virtual void Unk012();

    virtual void Unk013();

    virtual void Unk014();

    virtual void Unk015();

    virtual void Unk016();

    virtual void Unk017();

    virtual void Unk018();

    virtual void Unk019();

    virtual void Unk01A();

    virtual void Unk01B();

    virtual void Unk01C();

    virtual void Unk01D();

    virtual void Unk01E();

    virtual void Unk01F();

    virtual void Unk020();

    virtual void Unk021();

    virtual void Unk022();

    virtual void Unk023();

    virtual void Unk024();

    virtual void Unk025();

    virtual void Unk026();

    virtual void Unk027();

    virtual void Unk028();

    virtual void Unk029();

    virtual void Unk02A();

    virtual void Unk02B();

    virtual void Unk02C();

    virtual void Unk02D();

    virtual void Unk02E();

    virtual void Unk02F();

    virtual void Unk030();

    virtual void Unk031();

    virtual void Unk032();

    virtual void Unk033();

    virtual void Unk034();

    virtual void Unk035();

    virtual void Unk036();

    virtual void Unk037();

    virtual void Unk038();

    virtual void Unk039();

    virtual void Unk03A();

    virtual void Unk03B();

    virtual void Unk03C();

    virtual void Unk03D();

    virtual void Unk03E();

    virtual void Unk03F();

    virtual void Unk040();

    virtual void Unk041();

    virtual void Unk042();

    virtual void Unk043();

    virtual void Unk044();

    virtual void Unk045();

    virtual void Unk046();

    virtual void Unk047();

    virtual void Unk048();

    virtual void Unk049();

    virtual void Unk04A();

    virtual void Unk04B();

    virtual void Unk04C();

    virtual void Unk04D();

    virtual void Unk04E();

    virtual void Unk04F();

    virtual void Unk050();

    virtual void Unk051();

    virtual void Unk052();

    virtual void Unk053();

    virtual void Unk054();

    virtual void Unk055();

    virtual void Unk056();

    virtual void Unk057();

    virtual void Unk058();

    virtual void Unk059();

    virtual void Unk05A();

    virtual void Unk05B();

    virtual void Unk05C();

    virtual void Unk05D();

    virtual void Unk05E();

    virtual void Unk05F();

    virtual void Unk060();

    virtual void Unk061();

    virtual void Unk062();

    virtual void Unk063();

    virtual void Unk064();

    virtual void Unk065();

    virtual void Unk066();

    virtual void Unk067();

    virtual void Unk068();

    virtual void Unk069();

    virtual void Unk06A();

    virtual void Unk06B();

    virtual void Unk06C();

    virtual void Unk06D();

    virtual void Unk06E();

    virtual void Unk06F();

    virtual void Unk070();

    virtual void Unk071();

    virtual void Unk072();

    virtual void Unk073();

    virtual void Unk074();

    virtual void Unk075();

    virtual void Unk076();

    virtual void Unk077();

    virtual void Unk078();

    virtual void Unk079();

    virtual void Unk07A();

    virtual void Unk07B();

    virtual void Unk07C();

    virtual void Unk07D();

    virtual void Unk07E();

    virtual void Unk07F();

    virtual void Unk080();

    virtual void Unk081();

    virtual void Unk082();

    virtual void Unk083();

    virtual void Unk084();

    virtual void Unk085();

    virtual void Unk086();

    virtual void Unk087();

    virtual void Unk088();

    virtual void Unk089();

    virtual void Unk08A();

    virtual void Unk08B();

    virtual void Unk08C();

    virtual void Unk08D();

    virtual void Unk08E();

    virtual void Unk08F();

    virtual void Unk090();

    virtual void Unk091();

    virtual void Unk092();

    virtual void Unk093();

    virtual void Unk094();

    virtual void Unk095();

    virtual void Unk096();

    virtual void Unk097();

    virtual void Unk098();

    virtual void Unk099();

    virtual void Unk09A();

    virtual void Unk09B();

    virtual void Unk09C();

    virtual void Unk09D();

    virtual void Unk09E();

    virtual void Unk09F();

    virtual void Unk0A0();

    virtual void Unk0A1();

    virtual void Unk0A2();

    virtual void Unk0A3();

    virtual void Unk0A4();

    virtual void Unk0A5();

    virtual void Unk0A6();

    virtual void Unk0A7();

    virtual void Unk0A8();

    virtual void Unk0A9();

    virtual void Unk0AA();

    virtual void Unk0AB();

    virtual void Unk0AC();

    virtual void Unk0AD();

    virtual void Unk0AE();

    virtual void Unk0AF();

    virtual void Unk0B0();

    virtual void Unk0B1();

    virtual void Unk0B2();

    virtual void Unk0B3();

    virtual void Unk0B4();

    virtual void Unk0B5();

    virtual void Unk0B6();

    virtual void Unk0B7();

    virtual void Unk0B8();

    virtual void Unk0B9();

    virtual void Unk0BA();

    virtual void Unk0BB();

    virtual void Unk0BC();

    virtual void Unk0BD();

    virtual void Unk0BE();

    virtual void Unk0BF();

    virtual void Unk0C0();

    virtual void Unk0C1();

    virtual void Unk0C2();

    virtual void Unk0C3();

    virtual void Unk0C4();

    virtual void Unk0C5();

    virtual float GetHeadingAngle() const;

};



class Actor : public TESObjectREFR {

public:

    // src: PC_PDB_2019 0x140d720c0

    void SetHeading(float afAngle);

    // src: PC_PDB_2019 0x140d96fc0

    void FadeIn();

};



template <class T>

class NiPointer {

public:

    NiPointer() : m_pObject(nullptr) {}

    ~NiPointer()

    {

        if (m_pObject) {

            m_pObject->DecRefCount();

        }

    }



    NiPointer& operator=(T* apObject)

    {

        T* pOld = m_pObject;

        if (pOld != apObject) {

            if (apObject) {

                apObject->IncRefCount();

            }

            m_pObject = apObject;

            if (pOld) {

                pOld->DecRefCount();

            }

        }

        return *this;

    }



    T* m_pObject;

};



template <int I, int J>

class BSUntypedPointerHandle {

public:

    BSUntypedPointerHandle() : iBits(0) {}

    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}



    unsigned int iBits;

};



template <class T, class Handle>

class BSPointerHandle : public Handle {

public:

    BSPointerHandle() {}

    bool IsValid() const { return this->iBits != 0; }

};



typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;



// The handle that names no object.

extern const ActorHandle BSUntypedPointerHandle_hNull;



template <class Handle>

class BSPointerHandleManager {

public:

    struct Entry {

        unsigned int iHandleEntryBits;

        NiPointer<BSHandleRefObject> spPointer;

    };

};



class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {

};



// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];



template <class T, class Manager>

class BSPointerHandleManagerInterface {

public:

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);

};



// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.

// src: PC_PDB_2019 0x140023870 (Actor)

template <class T, class Manager>

bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)

{

    const unsigned int iBits = aHandle.iBits;

    if (iBits) {

        const unsigned int iIndex = iBits & 0x1fffff;

        const unsigned int iAge = iBits & 0x3e00000;

        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];

        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);

        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge

            || (static_cast<unsigned int>(spSmartPointerOut.m_pObject->uiRefCount) >> 11) != iIndex) {

            spSmartPointerOut = nullptr;

        }

    } else {

        spSmartPointerOut = nullptr;

    }

    return spSmartPointerOut.m_pObject != nullptr;

}



// A cached object, or a handle to look up when nothing is cached.

template <class T>

struct CombatHandlePtrProxy {

    T* pObject;

    ActorHandle handle;



    CombatHandlePtrProxy(T* pCached, const ActorHandle& aFallback)

        : pObject(pCached)

        , handle(pCached ? BSUntypedPointerHandle_hNull : aFallback) {}

};



template <class T>

class CombatHandlePtr {

public:

    NiPointer<T> spObject;

    T* pObject;



    CombatHandlePtr(const CombatHandlePtrProxy<T>& aProxy) : spObject()

    {

        if (aProxy.handle.IsValid()) {

            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aProxy.handle, spObject);

            pObject = spObject.m_pObject;

        } else {

            pObject = aProxy.pObject;

        }

    }



    operator T*() const { return pObject; }

    T* operator->() const { return pObject; }

};



class CombatController {

public:

    ActorHandle GetAttackerHandle() const { return attackerHandle; }

    CombatHandlePtrProxy<Actor> GetAttacker() const

    {

        return CombatHandlePtrProxy<Actor>(pCachedAttacker, GetAttackerHandle());

    }



    uint64_t unk00[13];

    ActorHandle attackerHandle;   // +0x68

    uint32_t unk6c;

    uint64_t unk70[33];

    Actor* pCachedAttacker;       // +0x178

};



class CombatBehaviorController {

public:

    uint64_t unk00[13];

    CombatController* pCombatController; // +0x68

};



class CombatBehaviorThread {

public:

    uint64_t unk00[43];

    CombatBehaviorController* pController; // +0x158

};



// The behavior thread being run on this thread.

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;



struct AITimer {

    float fStartTime;

    float fTimer;



    bool IsActive() const { return DAT_142c4b1f4 < fTimer; }

};



class CombatPath;

class TESObjectREFR;



class CombatBehaviorAction {

};



class CombatBehaviorSearchInvestigateDoor : public CombatBehaviorAction {

public:

    void Exit() throw();



    NiPointer<CombatPath> spPath;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSearchDoor;

    AITimer FadeTimer;

};



// An attacker still fading out is turned around and faded back in.

// src: PC_PDB_2019 0x141198f90

void CombatBehaviorSearchInvestigateDoor::Exit() throw()

{

    if (FadeTimer.IsActive()) {

        CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());

        if (spattacker) {

            float fHeading = fmodf(spattacker->GetHeadingAngle() + DEG_180_f, DEG_360_f);

            if (!(fHeading >= 0.0f)) {

                fHeading += DEG_360_f;

            }

            spattacker->SetHeading(fHeading);

            spattacker->FadeIn();

        }

    }

}
}   // namespace f4m_141198f90

// @f4 0x14119d160
// CombatUtilities::CalculateDistance<CombatHandlePtr<Actor>,BGSWorldLocation>   combatutilities.h:139
namespace f4m_14119d170 {
extern "C" {
    float CombatUtilities_CalculateDistanceSquared(void* param);
}

extern "C" float CombatUtilities_CalculateDistance(void* param_rcx)
{
    struct UnkStruct_14110a870 {
        uint64_t unk00;
        void* unk08;
    };

    UnkStruct_14110a870* self = (UnkStruct_14110a870*)param_rcx;
    return sqrtf(CombatUtilities_CalculateDistanceSquared(self->unk08));
}
}   // namespace f4m_14119d170

// @f4 0x1411a8890
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddGoalNode   combatpathbuilder.inl:266
namespace f4m_1411a88a0 {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct PathPoint {
  float x, y, z;
  PathPoint() {}
  PathPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  PathPoint &operator=(const PathPoint &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  PathPoint operator-(const PathPoint &v) const {
    return PathPoint(x - v.x, y - v.y, z - v.z);
  }
  PathPoint(const PathPoint &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const PathPoint &p) const {
    PathPoint delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct SearchEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathNodeLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  PathNodeLocation(const PathNodeLocation &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct SearchNode {
  float cost, heuristic;
  PathNodeLocation location;
  SearchEdge entry;
  unsigned __int64 key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode(const PathNodeLocation &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct CoverSet;
struct SearchSettings {
  char parameters[0xc0];
  float radius;
  char filters[0x94];
  CoverSet *cover;
};
struct StandardTunnelCostPolicy {
  char state[0x18];
  float fallback;
  float price(const PathNodeLocation &parent, const PathNodeLocation &location,
              const SearchEdge &edge, float length) const;
};
struct GoalPolicy {
  char state[0x40];
  float heuristic(const PathNodeLocation &location) const;
};
struct InvestigateLocationTunnelSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x1d0 - 0x178];
  GoalPolicy goal;
  StandardTunnelCostPolicy policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const PathPoint &, float);
inline Coverage classify(const SearchSettings &settings,
                         const PathPoint &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const StandardTunnelCostPolicy &,
                           const PathNodeLocation &, const PathNodeLocation &,
                           const SearchEdge &, float);
inline float StandardTunnelCostPolicy::price(const PathNodeLocation &parent,
                                             const PathNodeLocation &location,
                                             const SearchEdge &edge,
                                             float length) const {
  if (edge.surface.triangle == 0xffff)
    return fallback;
  return CombatPathingSearchPolicyStandard_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve(void *);
extern void AStarQueue_AddNode(void *, SearchNode *);
extern float DAT_143724398;
extern const float DAT_142c48d68;
extern const float DAT_143723ca8;
extern float CombatPathingGoalPolicyFindCover_GetGoalHeuristic(const GoalPolicy &, const PathNodeLocation &);
inline float GoalPolicy::heuristic(const PathNodeLocation &location) const {
  if (location.edge == 0xffff)
    return DAT_143723ca8;
  return CombatPathingGoalPolicyFindCover_GetGoalHeuristic(*this, location);
}
// src: RTTI identifies the InvestigateLocation goal and Standard tunnel policy.
SearchNode *CombatNavmeshSearchT_AddGoalNode(InvestigateLocationTunnelSearch *search,
                          SearchNode *source, const PathPoint &position,
                          unsigned short edge) {
  SearchNode *result = 0;
  TraversalFlags flags(source->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = source->location.depth;
  float lengthSoFar = source->location.distance;
  Coverage covered = classify(*search->settings, source->location.position);
  PathNodeLocation location(source->location);
  location.edge = edge;
  location.depth = level;
  location.flags = covered.flag() | flags;
  location.distance = lengthSoFar;
  location.position = position;
  float cost = source->location.hasTraversalFlag() ? DAT_143724398 : 1.0f;
  cost *= search->goal.heuristic(location);
  if (cost < DAT_142c48d68) {
    SearchNode *parent = source->parent ? source->parent : source;
    // Tunnel pricing tests the default-constructed edge's triangle index.
    SearchEdge segmentKey;
    float length =
        sqrtf(location.position.distanceSquared(parent->location.position));
    float segment =
        search->policy.price(parent->location, location, segmentKey, length);
    if (segment < DAT_142c48d68) {
      location.distance = parent->location.distance + length;
      ++location.depth;
      float accumulated = parent->cost;
      SearchNode *node =
          ::new (BSTObjectArena_Reserve(search->pool)) SearchNode(location);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_AddNode(search->openList, node);
      node->parent = parent;
      node->entry = source->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace f4m_1411a88a0

// @f4 0x1411a8b40
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::AddGoalNode   combatpathbuilder.inl:266
namespace f4m_1411a8b50 {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template<class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
  AStarNode(const CombatNavmeshSearchNode &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct CoverSet;
struct SearchSettings {
  char parameters[0xc0];
  float radius;
  char filters[0x94];
  CoverSet *cover;
};
class CombatPathingSearchPolicyStandard {
public:
  char state[0x18];

  float price(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &location,
              const BSFastNavmeshEdgeHandle &edge, float length) const;
};
class CombatPathingGoalPolicyInvestigateLocation {
public:
  char state[0x40];
  float heuristic(const CombatNavmeshSearchNode &location) const;
};
class CombatNavmeshSearch {
public:
  virtual SearchNode *AddGoalNode(SearchNode &, const NiPoint3 &, unsigned short) = 0;
  char header[8];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x1d0 - 0x178];
};
template<class Goal, class Policy> class CombatNavmeshSearchT : public CombatNavmeshSearch, public Goal, public Policy {
public:
  virtual SearchNode *AddGoalNode(SearchNode &arNode, const NiPoint3 &arLocation, unsigned short ausUserData);
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyStandard &,
                           const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &,
                           const BSFastNavmeshEdgeHandle &, float);
inline float CombatPathingSearchPolicyStandard::price(const CombatNavmeshSearchNode &parent,
                                             const CombatNavmeshSearchNode &location,
                                             const BSFastNavmeshEdgeHandle &edge,
                                             float length) const {
  return CombatPathingSearchPolicyStandard_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve(void *);
extern void AStarQueue_AddNode(void *, SearchNode *);
extern float DAT_143724398;
extern const float DAT_142c48d68;
extern const float DAT_143723ca8;
extern float CombatPathingGoalPolicyFindCover_GetGoalHeuristic(const CombatPathingGoalPolicyInvestigateLocation &, const CombatNavmeshSearchNode &);
inline float CombatPathingGoalPolicyInvestigateLocation::heuristic(const CombatNavmeshSearchNode &location) const {
  if (location.edge == 0xffff)
    return DAT_143723ca8;
  return CombatPathingGoalPolicyFindCover_GetGoalHeuristic(*this, location);
}
// src: PC_PDB_2019 0x1411a8b50
template<> SearchNode *CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::AddGoalNode(
    SearchNode &arNode, const NiPoint3 &arLocation, unsigned short ausUserData) {
  SearchNode *goalNode = 0;
  TraversalFlags flags(arNode.location.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode.location.depth;
  float lengthSoFar = arNode.location.distance;
  Coverage covered = classify(*this->settings, arNode.location.position);
  CombatNavmeshSearchNode location(arNode.location);
  location.edge = ausUserData;
  location.depth = level;
  location.flags = covered.flag() | flags;
  location.distance = lengthSoFar;
  location.position = arLocation;
  float cost = arNode.location.hasTraversalFlag() ? DAT_143724398 : 1.0f;
  cost *= this->heuristic(location);
  if (cost < DAT_142c48d68) {
    SearchNode *parent = arNode.parent ? arNode.parent : &arNode;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(location.position.distanceSquared(parent->location.position));
    float segment =
        this->price(parent->location, location, segmentKey, length);
    if (segment < DAT_142c48d68) {
      location.distance = parent->location.distance + length;
      ++location.depth;
      float accumulated = parent->cost;
      SearchNode *node =
          ::new (BSTObjectArena_Reserve(this->pool)) SearchNode(location);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_AddNode(this->openList, node);
      node->parent = parent;
      node->entry = arNode.entry;
      goalNode = node;
    }
  }
  return goalNode;
}
}   // namespace f4m_1411a8b50

// @f4 0x1411a8de0
// CombatNavmeshSearchT<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddGoalNode   combatpathbuilder.inl:266
namespace f4m_1411a8df0 {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct PathPoint {
  float x, y, z;
  PathPoint() {}
  PathPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  PathPoint &operator=(const PathPoint &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  PathPoint operator-(const PathPoint &v) const {
    return PathPoint(x - v.x, y - v.y, z - v.z);
  }
  PathPoint(const PathPoint &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const PathPoint &p) const {
    PathPoint delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct SearchEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathNodeLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  PathNodeLocation(const PathNodeLocation &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct SearchNode {
  float cost, heuristic;
  PathNodeLocation location;
  SearchEdge entry;
  unsigned __int64 key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode(const PathNodeLocation &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct CoverSet;
struct SearchSettings {
  char parameters[0xc0];
  float radius;
  char filters[0x94];
  CoverSet *cover;
};
struct ChargeTunnelCostPolicy {
  char state[0x18];
  float fallback;
  float price(const PathNodeLocation &parent, const PathNodeLocation &location,
              const SearchEdge &edge, float length) const;
};
struct ChargeTunnelSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x220 - 0x178];
  ChargeTunnelCostPolicy policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const PathPoint &, float);
inline Coverage classify(const SearchSettings &settings,
                         const PathPoint &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const ChargeTunnelCostPolicy &,
                           const PathNodeLocation &, const PathNodeLocation &,
                           const SearchEdge &, float);
inline float ChargeTunnelCostPolicy::price(const PathNodeLocation &parent,
                                           const PathNodeLocation &location,
                                           const SearchEdge &edge,
                                           float length) const {
  if (edge.surface.triangle == 0xffff)
    return fallback;
  return CombatPathingSearchPolicyStandard_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve(void *);
extern void AStarQueue_AddNode(void *, SearchNode *);
extern float DAT_143724398;
extern const float DAT_142c48d68;

SearchNode *CombatNavmeshSearchT_AddGoalNode_2(ChargeTunnelSearch *search, SearchNode *source,
                          const PathPoint &position, unsigned short edge) {
  SearchNode *result = 0;
  TraversalFlags flags(source->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = source->location.depth;
  float lengthSoFar = source->location.distance;
  Coverage covered = classify(*search->settings, source->location.position);
  PathNodeLocation location(source->location);
  location.edge = edge;
  location.depth = level;
  location.flags = covered.flag() | flags;
  location.distance = lengthSoFar;
  location.position = position;
  const PathPoint candidatePoint = location.position;
  float cost = source->location.hasTraversalFlag() ? DAT_143724398 : 1.0f;
  cost *= DAT_142c48d68;
  if (cost < DAT_142c48d68) {
    SearchNode *parent = source->parent ? source->parent : source;

    SearchEdge segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(parent->location.position));
    float segment =
        search->policy.price(parent->location, location, segmentKey, length);
    if (segment < DAT_142c48d68) {
      location.distance = parent->location.distance + length;
      ++location.depth;
      float accumulated = parent->cost;
      SearchNode *node =
          ::new (BSTObjectArena_Reserve(search->pool)) SearchNode(location);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_AddNode(search->openList, node);
      node->parent = parent;
      node->entry = source->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace f4m_1411a8df0

// @f4 0x1411a9060
// CombatNavmeshSearchT<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyStandard>::AddGoalNode   combatpathbuilder.inl:266
namespace f4m_1411a9070 {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct PathPoint {
  float x, y, z;
  PathPoint() {}
  PathPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  PathPoint &operator=(const PathPoint &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  PathPoint operator-(const PathPoint &v) const {
    return PathPoint(x - v.x, y - v.y, z - v.z);
  }
  PathPoint(const PathPoint &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const PathPoint &p) const {
    PathPoint delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct SearchEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathNodeLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  PathNodeLocation(const PathNodeLocation &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct SearchNode {
  float cost, heuristic;
  PathNodeLocation location;
  SearchEdge entry;
  unsigned __int64 key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode(const PathNodeLocation &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct CoverSet;
struct SearchSettings {
  char parameters[0xc0];
  float radius;
  char filters[0x94];
  CoverSet *cover;
};
struct StandardCostPolicy {};
struct SearchStandardSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x220 - 0x178];
  StandardCostPolicy policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const PathPoint &, float);
inline Coverage classify(const SearchSettings &settings,
                         const PathPoint &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const StandardCostPolicy &, const PathNodeLocation &,
                           const PathNodeLocation &, const SearchEdge &, float);
extern void *BSTObjectArena_Reserve(void *);
extern void AStarQueue_AddNode(void *, SearchNode *);
extern float DAT_143724398;
extern const float DAT_142c48d68;
// src: RTTI identifies the Search goal and Standard search policy.
SearchNode *CombatNavmeshSearchT_AddGoalNode_3(SearchStandardSearch *search, SearchNode *source,
                          const PathPoint &position, unsigned short edge) {
  SearchNode *result = 0;
  TraversalFlags flags(source->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = source->location.depth;
  float lengthSoFar = source->location.distance;
  Coverage covered = classify(*search->settings, source->location.position);
  PathNodeLocation location(source->location);
  location.edge = edge;
  location.depth = level;
  location.flags = covered.flag() | flags;
  location.distance = lengthSoFar;
  location.position = position;
  const PathPoint candidatePoint = location.position;
  float cost = source->location.hasTraversalFlag() ? DAT_143724398 : 1.0f;
  cost *= DAT_142c48d68;
  if (cost < DAT_142c48d68) {
    SearchNode *parent = source->parent ? source->parent : source;
    SearchEdge segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(parent->location.position));
    float segment = CombatPathingSearchPolicyStandard_CalculateCost(search->policy, parent->location, location,
                                  segmentKey, length);
    if (segment < DAT_142c48d68) {
      location.distance = parent->location.distance + length;
      ++location.depth;
      float accumulated = parent->cost;
      SearchNode *node =
          ::new (BSTObjectArena_Reserve(search->pool)) SearchNode(location);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_AddNode(search->openList, node);
      node->parent = parent;
      node->entry = source->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace f4m_1411a9070

// @f4 0x1411a92e0
// CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddGoalNode   combatpathbuilder.inl:266
namespace f4m_1411a92f0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct PathPoint {
  float x, y, z;
  PathPoint() {}
  PathPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  PathPoint &operator=(const PathPoint &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  PathPoint operator-(const PathPoint &v) const {
    return PathPoint(x - v.x, y - v.y, z - v.z);
  }
  PathPoint(const PathPoint &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const PathPoint &p) const {
    PathPoint delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct SearchEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathNodeLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  PathNodeLocation(const PathNodeLocation &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct SearchNode {
  float cost, heuristic;
  PathNodeLocation location;
  SearchEdge entry;
  unsigned __int64 key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode(const PathNodeLocation &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct CoverSet;
struct SearchSettings {
  char parameters[0xc0];
  float radius;
  char filters[0x94];
  CoverSet *cover;
};
struct StandardTunnelCostPolicy {
  char state[0x18];
  float fallback;
  float price(const PathNodeLocation &parent, const PathNodeLocation &location,
              const SearchEdge &edge, float length) const;
};
struct FindTargetLocationTunnelSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x200 - 0x178];
  StandardTunnelCostPolicy policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const PathPoint &, float);
inline Coverage classify(const SearchSettings &settings,
                         const PathPoint &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const StandardTunnelCostPolicy &,
                           const PathNodeLocation &, const PathNodeLocation &,
                           const SearchEdge &, float);
inline float StandardTunnelCostPolicy::price(const PathNodeLocation &parent,
                                             const PathNodeLocation &location,
                                             const SearchEdge &edge,
                                             float length) const {
  if (edge.surface.triangle == 0xffff)
    return fallback;
  return CombatPathingSearchPolicyStandard_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve(void *);
extern void AStarQueue_AddNode(void *, SearchNode *);
extern float DAT_143724398;
extern const float DAT_142c48d68;
// src: RTTI identifies the FindTargetLocation goal and Standard tunnel policy.
SearchNode *CombatNavmeshSearchT_AddGoalNode_4(FindTargetLocationTunnelSearch *search,
                          SearchNode *source, const PathPoint &position,
                          unsigned short edge) {
  SearchNode *result = 0;
  TraversalFlags flags(source->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = source->location.depth;
  float lengthSoFar = source->location.distance;
  Coverage covered = classify(*search->settings, source->location.position);
  PathNodeLocation location(source->location);
  location.edge = edge;
  location.depth = level;
  location.flags = covered.flag() | flags;
  location.distance = lengthSoFar;
  location.position = position;
  const PathPoint candidatePoint = location.position;
  float cost = source->location.hasTraversalFlag() ? DAT_143724398 : 1.0f;
  cost *= DAT_142c48d68;
  if (cost < DAT_142c48d68) {
    SearchNode *parent = source->parent ? source->parent : source;
    // Tunnel pricing tests the default-constructed edge's triangle index.
    SearchEdge segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(parent->location.position));
    float segment =
        search->policy.price(parent->location, location, segmentKey, length);
    if (segment < DAT_142c48d68) {
      location.distance = parent->location.distance + length;
      ++location.depth;
      float accumulated = parent->cost;
      SearchNode *node =
          ::new (BSTObjectArena_Reserve(search->pool)) SearchNode(location);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_AddNode(search->openList, node);
      node->parent = parent;
      node->entry = source->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace f4m_1411a92f0

// @f4 0x1411a9560
// CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>::AddGoalNode   combatpathbuilder.inl:266
namespace f4m_1411a9570 {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct PathPoint {
  float x, y, z;
  PathPoint() {}
  PathPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  PathPoint &operator=(const PathPoint &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  PathPoint operator-(const PathPoint &v) const {
    return PathPoint(x - v.x, y - v.y, z - v.z);
  }
  PathPoint(const PathPoint &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const PathPoint &p) const {
    PathPoint delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct SearchEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathNodeLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  PathNodeLocation(const PathNodeLocation &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct SearchNode {
  float cost, heuristic;
  PathNodeLocation location;
  SearchEdge entry;
  unsigned __int64 key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode(const PathNodeLocation &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct CoverSet;
struct SearchSettings {
  char parameters[0xc0];
  float radius;
  char filters[0x94];
  CoverSet *cover;
};
struct StandardCostPolicy {};
struct SearchWanderStandardSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x200 - 0x178];
  StandardCostPolicy policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const PathPoint &, float);
inline Coverage classify(const SearchSettings &settings,
                         const PathPoint &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const StandardCostPolicy &, const PathNodeLocation &,
                           const PathNodeLocation &, const SearchEdge &, float);
extern void *BSTObjectArena_Reserve(void *);
extern void AStarQueue_AddNode(void *, SearchNode *);
extern float DAT_143724398;
extern const float DAT_142c48d68;
// src: RTTI identifies the SearchWander goal and Standard search policy.
SearchNode *CombatNavmeshSearchT_AddGoalNode_5(SearchWanderStandardSearch *search,
                          SearchNode *source, const PathPoint &position,
                          unsigned short edge) {
  SearchNode *result = 0;
  TraversalFlags flags(source->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = source->location.depth;
  float lengthSoFar = source->location.distance;
  Coverage covered = classify(*search->settings, source->location.position);
  PathNodeLocation location(source->location);
  location.edge = edge;
  location.depth = level;
  location.flags = covered.flag() | flags;
  location.distance = lengthSoFar;
  location.position = position;
  const PathPoint candidatePoint = location.position;
  float cost = source->location.hasTraversalFlag() ? DAT_143724398 : 1.0f;
  cost *= DAT_142c48d68;
  if (cost < DAT_142c48d68) {
    SearchNode *parent = source->parent ? source->parent : source;
    SearchEdge segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(parent->location.position));
    float segment = CombatPathingSearchPolicyStandard_CalculateCost(search->policy, parent->location, location,
                                  segmentKey, length);
    if (segment < DAT_142c48d68) {
      location.distance = parent->location.distance + length;
      ++location.depth;
      float accumulated = parent->cost;
      SearchNode *node =
          ::new (BSTObjectArena_Reserve(search->pool)) SearchNode(location);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_AddNode(search->openList, node);
      node->parent = parent;
      node->entry = source->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace f4m_1411a9570

// @f4 0x1411a97f0
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode   combatpathbuilder.inl:242
namespace f4m_1411a9800 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    __forceinline NiPoint3 operator-(const NiPoint3& o) const {
        NiPoint3 r = { x - o.x, y - o.y, z - o.z };
        return r;
    }
    __forceinline float Length() const {
        float sq = x * x;
        sq += y * y;
        sq += z * z;
        return sqrtf(sq);
    }
    __forceinline float LengthSq() const {
        return y * y + x * x + z * z;
    }
    __forceinline bool operator==(const NiPoint3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    __forceinline bool operator!=(const NiPoint3& o) const {
        return !(*this == o);
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavmesh;
    uint16_t usEdge;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t uiFlags;
    __forceinline BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) {
        pNavmesh = o.pNavmesh;
        usEdge = o.usEdge;
        uiFlags = o.uiFlags;
        return *this;
    }
};

class CombatNavmeshSearchNode {
public:
    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 kPoint;
    uint32_t unk1c;
};

template <class NodeT, class EdgeT>
class AStarNode {
public:
    float fCost;
    uint32_t unk04;
    NodeT kNode;
    uint64_t unk28;
    EdgeT kEdge;
    uint64_t unk48;
    AStarNode* pParent;
};

template <class NodeT, class EdgeT, uint32_t N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    uint8_t unk00[0x1c8];
    AStarNode<NodeT, EdgeT>* AddNode(uint64_t auiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    __forceinline float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                                      const BSFastNavmeshEdgeHandle& arEdge, float afDist) const {
        if (arEdge.usEdge == 0xFFFF) {
            return fTunnelCost;
        }
        return BasePolicy::CalculateCost(arFrom, arTo, arEdge, afDist);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    GoalPolicy kGoalPolicy;
    SearchPolicy kSearchPolicy;

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(
        const CombatNavmeshSearchNode& arNode,
        const BSFastNavmeshEdgeHandle& arEdge,
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
        float afCostMultiplier);
};


class CombatPathingGoalPolicyInvestigateLocation {
public:
    uint8_t unk00[0x40];
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;
};

// src: PC_PDB_2019 0x1411a9800
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode(
    const CombatNavmeshSearchNode& arNode,
    const BSFastNavmeshEdgeHandle& arEdge,
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
    float afCostMultiplier)
{
    const CombatNavmeshSearchNode& rParent = apParent->kNode;
    NiPoint3 diff = rParent.kPoint - arNode.kPoint;
    float fCost = kSearchPolicy.CalculateCost(rParent, arNode, arEdge, diff.Length());
    if (fCost > 1073741824.0f) {
        fCost = 1073741824.0f;
    } else if (fCost < 0.0f) {
        fCost = 0.0f;
    }
    float fParentCost = apParent->fCost;
    uint32_t uiKey = (arNode.pNavmesh->GetNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = kGoalPolicy.GetHeuristic(arNode);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNew =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uiKey, arNode, fCost * afCostMultiplier + fParentCost, fHeur);
    if (pNew) {
        pNew->pParent = apParent;
        pNew->kEdge = arEdge;
    }
    return pNew;
}
}   // namespace f4m_1411a9800

// @f4 0x1411a9930
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::AddNode   combatpathbuilder.inl:242
namespace f4m_1411a9940 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    __forceinline NiPoint3 operator-(const NiPoint3& o) const {
        NiPoint3 r = { x - o.x, y - o.y, z - o.z };
        return r;
    }
    __forceinline float Length() const {
        float sq = x * x;
        sq += y * y;
        sq += z * z;
        return sqrtf(sq);
    }
    __forceinline float LengthSq() const {
        return y * y + x * x + z * z;
    }
    __forceinline bool operator==(const NiPoint3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    __forceinline bool operator!=(const NiPoint3& o) const {
        return !(*this == o);
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavmesh;
    uint16_t usEdge;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t uiFlags;
    __forceinline BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) {
        pNavmesh = o.pNavmesh;
        usEdge = o.usEdge;
        uiFlags = o.uiFlags;
        return *this;
    }
};

class CombatNavmeshSearchNode {
public:
    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 kPoint;
    uint32_t unk1c;
};

template <class NodeT, class EdgeT>
class AStarNode {
public:
    float fCost;
    uint32_t unk04;
    NodeT kNode;
    uint64_t unk28;
    EdgeT kEdge;
    uint64_t unk48;
    AStarNode* pParent;
};

template <class NodeT, class EdgeT, uint32_t N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    uint8_t unk00[0x1c8];
    AStarNode<NodeT, EdgeT>* AddNode(uint64_t auiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    __forceinline float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                                      const BSFastNavmeshEdgeHandle& arEdge, float afDist) const {
        if (arEdge.usEdge == 0xFFFF) {
            return fTunnelCost;
        }
        return BasePolicy::CalculateCost(arFrom, arTo, arEdge, afDist);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    GoalPolicy kGoalPolicy;
    SearchPolicy kSearchPolicy;

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(
        const CombatNavmeshSearchNode& arNode,
        const BSFastNavmeshEdgeHandle& arEdge,
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
        float afCostMultiplier);
};


class CombatPathingGoalPolicyInvestigateLocation {
public:
    uint8_t unk00[0x40];
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;
};

// src: PC_PDB_2019 0x1411a9940
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >::AddNode(
    const CombatNavmeshSearchNode& arNode,
    const BSFastNavmeshEdgeHandle& arEdge,
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
    float afCostMultiplier)
{
    const CombatNavmeshSearchNode& rParent = apParent->kNode;
    NiPoint3 diff = rParent.kPoint - arNode.kPoint;
    float fCost = kSearchPolicy.CalculateCost(rParent, arNode, arEdge, diff.Length());
    if (fCost > 1073741824.0f) {
        fCost = 1073741824.0f;
    } else if (fCost < 0.0f) {
        fCost = 0.0f;
    }
    float fParentCost = apParent->fCost;
    uint32_t uiKey = (arNode.pNavmesh->GetNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = kGoalPolicy.GetHeuristic(arNode);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNew =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uiKey, arNode, fCost * afCostMultiplier + fParentCost, fHeur);
    if (pNew) {
        pNew->pParent = apParent;
        pNew->kEdge = arEdge;
    }
    return pNew;
}
}   // namespace f4m_1411a9940

// @f4 0x1411a9a60
// CombatNavmeshSearchT<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode   combatpathbuilder.inl:242
namespace f4m_1411a9a70 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    __forceinline NiPoint3 operator-(const NiPoint3& o) const {
        NiPoint3 r = { x - o.x, y - o.y, z - o.z };
        return r;
    }
    __forceinline float Length() const {
        return sqrtf(y * y + x * x + z * z);
    }
    __forceinline float LengthSq() const {
        return y * y + x * x + z * z;
    }
    __forceinline bool operator==(const NiPoint3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    __forceinline bool operator!=(const NiPoint3& o) const {
        return !(*this == o);
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavmesh;
    uint16_t usEdge;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t uiFlags;
    __forceinline BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) {
        pNavmesh = o.pNavmesh;
        usEdge = o.usEdge;
        uiFlags = o.uiFlags;
        return *this;
    }
};

class CombatNavmeshSearchNode {
public:
    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 kPoint;
    uint32_t unk1c;
};

template <class NodeT, class EdgeT>
class AStarNode {
public:
    float fCost;
    uint32_t unk04;
    NodeT kNode;
    uint64_t unk28;
    EdgeT kEdge;
    uint64_t unk48;
    AStarNode* pParent;
};

template <class NodeT, class EdgeT, uint32_t N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    uint8_t unk00[0x1c8];
    AStarNode<NodeT, EdgeT>* AddNode(uint64_t auiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    __forceinline float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                                      const BSFastNavmeshEdgeHandle& arEdge, float afDist) const {
        if (arEdge.usEdge == 0xFFFF) {
            return fTunnelCost;
        }
        return BasePolicy::CalculateCost(arFrom, arTo, arEdge, afDist);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    GoalPolicy kGoalPolicy;
    SearchPolicy kSearchPolicy;

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(
        const CombatNavmeshSearchNode& arNode,
        const BSFastNavmeshEdgeHandle& arEdge,
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
        float afCostMultiplier);
};


extern "C" NiPoint3 NiPoint3_ZERO;
class CombatPathingGoalPolicySearch {
public:
    uint8_t unk00[0x30];
    NiPoint3 kTarget;
    uint8_t unk3c[0x14];
    __forceinline float GetHeuristic(const CombatNavmeshSearchNode& arNode) const {
        if (kTarget == NiPoint3_ZERO) return 0.0f; NiPoint3 d = arNode.kPoint - kTarget; return d.Length();
    }
};

// src: PC_PDB_2019 0x1411a9a70
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode(
    const CombatNavmeshSearchNode& arNode,
    const BSFastNavmeshEdgeHandle& arEdge,
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
    float afCostMultiplier)
{
    const CombatNavmeshSearchNode& rParent = apParent->kNode;
    NiPoint3 diff = rParent.kPoint - arNode.kPoint;
    float fCost = kSearchPolicy.CalculateCost(rParent, arNode, arEdge, diff.Length());
    if (fCost > 1073741824.0f) {
        fCost = 1073741824.0f;
    } else if (fCost < 0.0f) {
        fCost = 0.0f;
    }
    float fTotalCost = fCost * afCostMultiplier + apParent->fCost;
    uint32_t uiKey = (arNode.pNavmesh->GetNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = kGoalPolicy.GetHeuristic(arNode);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNew =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uiKey, arNode, fTotalCost, fHeur);
    if (pNew) {
        pNew->pParent = apParent;
        pNew->kEdge = arEdge;
    }
    return pNew;
}
}   // namespace f4m_1411a9a70

// @f4 0x1411a9c00
// CombatNavmeshSearchT<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyStandard>::AddNode   combatpathbuilder.inl:242
namespace f4m_1411a9c10 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    __forceinline NiPoint3 operator-(const NiPoint3& o) const {
        NiPoint3 r = { x - o.x, y - o.y, z - o.z };
        return r;
    }
    __forceinline float Length() const {
        return sqrtf(y * y + x * x + z * z);
    }
    __forceinline float LengthSq() const {
        return y * y + x * x + z * z;
    }
    __forceinline bool operator==(const NiPoint3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    __forceinline bool operator!=(const NiPoint3& o) const {
        return !(*this == o);
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavmesh;
    uint16_t usEdge;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t uiFlags;
    __forceinline BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) {
        pNavmesh = o.pNavmesh;
        usEdge = o.usEdge;
        uiFlags = o.uiFlags;
        return *this;
    }
};

class CombatNavmeshSearchNode {
public:
    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 kPoint;
    uint32_t unk1c;
};

template <class NodeT, class EdgeT>
class AStarNode {
public:
    float fCost;
    uint32_t unk04;
    NodeT kNode;
    uint64_t unk28;
    EdgeT kEdge;
    uint64_t unk48;
    AStarNode* pParent;
};

template <class NodeT, class EdgeT, uint32_t N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    uint8_t unk00[0x1c8];
    AStarNode<NodeT, EdgeT>* AddNode(uint64_t auiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    __forceinline float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                                      const BSFastNavmeshEdgeHandle& arEdge, float afDist) const {
        if (arEdge.usEdge == 0xFFFF) {
            return fTunnelCost;
        }
        return BasePolicy::CalculateCost(arFrom, arTo, arEdge, afDist);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    GoalPolicy kGoalPolicy;
    SearchPolicy kSearchPolicy;

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(
        const CombatNavmeshSearchNode& arNode,
        const BSFastNavmeshEdgeHandle& arEdge,
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
        float afCostMultiplier);
};


extern "C" NiPoint3 NiPoint3_ZERO;
class CombatPathingGoalPolicySearch {
public:
    uint8_t unk00[0x30];
    NiPoint3 kTarget;
    uint8_t unk3c[0x14];
    __forceinline float GetHeuristic(const CombatNavmeshSearchNode& arNode) const {
        if (kTarget.x == NiPoint3_ZERO.x && NiPoint3_ZERO.y == kTarget.y && NiPoint3_ZERO.z == kTarget.z) {
            return 0.0f;
        }
        float dx = arNode.kPoint.x - kTarget.x;
        float dy = arNode.kPoint.y - kTarget.y;
        float dz = arNode.kPoint.z - kTarget.z;
        return sqrtf(dy * dy + dx * dx + dz * dz);
    }
};

// src: PC_PDB_2019 0x1411a9c10
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >::AddNode(
    const CombatNavmeshSearchNode& arNode,
    const BSFastNavmeshEdgeHandle& arEdge,
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
    float afCostMultiplier)
{
    const CombatNavmeshSearchNode& rParent = apParent->kNode;
    NiPoint3 diff = rParent.kPoint - arNode.kPoint;
    float fCost = kSearchPolicy.CalculateCost(rParent, arNode, arEdge, diff.Length());
    if (fCost > 1073741824.0f) {
        fCost = 1073741824.0f;
    } else if (fCost < 0.0f) {
        fCost = 0.0f;
    }
    float fTotalCost = fCost * afCostMultiplier + apParent->fCost;
    uint32_t uiKey = (arNode.pNavmesh->GetNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = kGoalPolicy.GetHeuristic(arNode);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNew =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uiKey, arNode, fTotalCost, fHeur);
    if (pNew) {
        pNew->pParent = apParent;
        pNew->kEdge = arEdge;
    }
    return pNew;
}
}   // namespace f4m_1411a9c10

// @f4 0x1411a9d80
// CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode   combatpathbuilder.inl:242
namespace f4m_1411a9d90 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& other) const {
        NiPoint3 result = {x - other.x, y - other.y, z - other.z};
        return result;
    }
    float Length() const {
        return sqrtf(x * x + y * y + z * z);
    }
};

struct NavmeshInfoSource {
    virtual void Unknown0();
    virtual uint32_t GetNavmeshIndex();
};

struct PathingLocation {
    NavmeshInfoSource* navmesh;  // 0x00
    uint16_t triangle;           // 0x08
    uint16_t field_a;            // 0x0a
    uint32_t field_c;            // 0x0c
    NiPoint3 position;           // 0x10
};

struct PathingEdge {
    uint64_t target;    // 0x00
    uint16_t triangle;  // 0x08
    uint16_t field_a;   // 0x0a
    uint32_t field_c;   // 0x0c
    uint32_t field_10;  // 0x10
};

struct PathingSearchNode {
    float cost;                // 0x00
    uint32_t field_4;          // 0x04
    PathingLocation location;  // 0x08
};

struct GoalPolicy {
    uint64_t field_0;   // 0x00
    uint64_t field_8;   // 0x08
    uint64_t field_10;  // 0x10
    float defaultCost;  // 0x18
};

struct PathingOpenNode {
    uint8_t header[0x30];       // 0x00
    uint64_t edgeTarget;        // 0x30
    uint16_t edgeTriangle;      // 0x38
    uint16_t field_3a;          // 0x3a
    uint32_t field_3c;          // 0x3c
    uint32_t edgeField_10;      // 0x40
    uint32_t field_44;          // 0x44
    uint64_t field_48;          // 0x48
    PathingSearchNode* parent;  // 0x50
};

struct CombatNavmeshSearch {
    uint8_t header[0x1e8];  // 0x000
    NiPoint3 goal;          // 0x1e8
    uint32_t field_1f4;     // 0x1f4
    uint64_t field_1f8;     // 0x1f8
    GoalPolicy goalPolicy;  // 0x200
};

extern float DAT_143724110;

float CombatPathingSearchPolicyStandard_CalculateCost(GoalPolicy* policy, PathingLocation* from, PathingLocation* to, PathingEdge* edge,
                    float distance);
PathingOpenNode* AStarSearch_AddNode(CombatNavmeshSearch* search, uint32_t key, PathingLocation* location, float cost,
                               float distance);

PathingOpenNode* CombatNavmeshSearchT_AddNode(CombatNavmeshSearch* search, PathingLocation* location, PathingEdge* edge,
                               PathingSearchNode* parent, float scale) {
    GoalPolicy* policy = &search->goalPolicy;
    PathingLocation* from = &parent->location;
    NiPoint3 step = from->position - location->position;
    float stepCost;
    if (edge->triangle == 0xffff) {
        stepCost = policy->defaultCost;
    } else {
        stepCost = CombatPathingSearchPolicyStandard_CalculateCost(policy, from, location, edge, step.Length());
    }
    if (stepCost > DAT_143724110) {
        stepCost = DAT_143724110;
    } else if (stepCost < 0.0f) {
        stepCost = 0.0f;
    }
    float parentCost = parent->cost;
    uint32_t navmeshIndex = location->navmesh->GetNavmeshIndex();
    uint32_t key = location->triangle | (navmeshIndex << 16);
    PathingOpenNode* node = AStarSearch_AddNode(search, key, location, parentCost + stepCost * scale,
                                          (location->position - search->goal).Length());
    if (node) {
        node->parent = parent;
        node->edgeTarget = edge->target;
        node->edgeTriangle = edge->triangle;
        node->edgeField_10 = edge->field_10;
    }
    return node;
}
}   // namespace f4m_1411a9d90

// @f4 0x1411a9ee0
// CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>::AddNode   combatpathbuilder.inl:242
namespace f4m_1411a9ef0 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    __forceinline NiPoint3 operator-(const NiPoint3& o) const {
        NiPoint3 r = { x - o.x, y - o.y, z - o.z };
        return r;
    }
    __forceinline float Length() const {
        return sqrtf(y * y + x * x + z * z);
    }
    __forceinline float LengthSq() const {
        return y * y + x * x + z * z;
    }
    __forceinline bool operator==(const NiPoint3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    __forceinline bool operator!=(const NiPoint3& o) const {
        return !(*this == o);
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavmesh;
    uint16_t usEdge;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t uiFlags;
    __forceinline BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) {
        pNavmesh = o.pNavmesh;
        usEdge = o.usEdge;
        uiFlags = o.uiFlags;
        return *this;
    }
};

class CombatNavmeshSearchNode {
public:
    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 kPoint;
    uint32_t unk1c;
};

template <class NodeT, class EdgeT>
class AStarNode {
public:
    float fCost;
    uint32_t unk04;
    NodeT kNode;
    uint64_t unk28;
    EdgeT kEdge;
    uint64_t unk48;
    AStarNode* pParent;
};

template <class NodeT, class EdgeT, uint32_t N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    uint8_t unk00[0x1c8];
    AStarNode<NodeT, EdgeT>* AddNode(uint64_t auiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    __forceinline float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                                      const BSFastNavmeshEdgeHandle& arEdge, float afDist) const {
        if (arEdge.usEdge == 0xFFFF) {
            return fTunnelCost;
        }
        return BasePolicy::CalculateCost(arFrom, arTo, arEdge, afDist);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    GoalPolicy kGoalPolicy;
    SearchPolicy kSearchPolicy;

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(
        const CombatNavmeshSearchNode& arNode,
        const BSFastNavmeshEdgeHandle& arEdge,
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
        float afCostMultiplier);
};


class CombatPathingGoalPolicySearchWander {
public:
    uint8_t unk00[0x18];
    NiPoint3 kTarget;
    uint8_t unk24[0xc];
    __forceinline float GetHeuristic(const CombatNavmeshSearchNode& arNode) const {
        NiPoint3 d = arNode.kPoint - kTarget;
        return d.Length();
    }
};

// src: PC_PDB_2019 0x1411a9ef0
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >::AddNode(
    const CombatNavmeshSearchNode& arNode,
    const BSFastNavmeshEdgeHandle& arEdge,
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
    float afCostMultiplier)
{
    const CombatNavmeshSearchNode& rParent = apParent->kNode;
    NiPoint3 diff = rParent.kPoint - arNode.kPoint;
    float fCost = kSearchPolicy.CalculateCost(rParent, arNode, arEdge, diff.Length());
    if (fCost > 1073741824.0f) {
        fCost = 1073741824.0f;
    } else if (fCost < 0.0f) {
        fCost = 0.0f;
    }
    float fParentCost = apParent->fCost;
    uint32_t uiKey = (arNode.pNavmesh->GetNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = kGoalPolicy.GetHeuristic(arNode);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNew =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uiKey, arNode, fCost * afCostMultiplier + fParentCost, fHeur);
    if (pNew) {
        pNew->pParent = apParent;
        pNew->kEdge = arEdge;
    }
    return pNew;
}
}   // namespace f4m_1411a9ef0

// @f4 0x1411aa030
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode   combatpathbuilder.inl:219
namespace f4m_1411aa040 {
struct NavVec3 { float x, y, z; };
struct NavVt { void* f0; uint32_t (*GetType)(void*); };
struct NavObj { NavVt* vtbl; };
struct NavSrc { NavObj* q00; uint16_t w08; uint8_t pad0a[6]; NavVec3 pos; };
struct NavState {
    NavObj* q00; uint16_t w08, pad0a; uint32_t pad0c;
    NavVec3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct NavSub {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};
struct NavRef1D8 {
    uint8_t pad00[0x1c];
    float f1C;
};

extern "C" {
bool __fastcall CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* __fastcall AStarSearch_AddNode(void* self, uint64_t packed, const NavState* st, float farg, float dist);
}

struct NavSearchNode {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    NavSub* p170;
    uint8_t pad178[0x60];
    NavRef1D8* p1D8;
    uint8_t pad1e0[0x18];
    NavVec3 target;
    float pad204;
    float f208;

    // src: PC_PDB_2019 0x1411aa040
    void* AddStartNode(const NavSrc* src, float arg3);
};

void* NavSearchNode::AddStartNode(const NavSrc* src, float arg3) {
    NavSub* sub = this->p170;
    uint32_t hit = (sub->p158 && CombatPathingSearchArea_CheckPreferredLocation(sub->p158, const_cast<NavVec3*>(&src->pos), sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    NavObj* obj = src->q00;
    uint16_t w = src->w08;
    NavState st;
    float x = src->pos.x; float y = src->pos.y; float z = src->pos.z;
    st.f20 = 0.0f; st.w24 = 0;
    st.pos.x = x; st.pos.y = y; st.pos.z = z;
    st.q00 = obj; st.w08 = w;
    st.b27 = fl;
    NavVt* vt = obj->vtbl;
    st.b26 = 0;
    uint32_t hi = vt->GetType(obj);
    float dx = x - this->target.x;
    float dy = y - this->target.y;
    float dz = z - this->target.z;
    uint32_t packed = (hi << 16) | w;
    float d2 = dx * dx + dy * dy + dz * dz;
    float r1 = this->p1D8->f1C;
    float r0 = this->f208;
    float r = (r1 > r0) ? r1 : r0;
    float dist = 0.0f;
    if (d2 < 0.0f) {
        dist = -sqrtf(d2);
    } else if (d2 > r * r) {
        dist = sqrtf(d2) - r;
    }
    void* res = AStarSearch_AddNode(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
    return res;
}
}   // namespace f4m_1411aa040

// @f4 0x1411aa1d0
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::AddStartNode   combatpathbuilder.inl:219
namespace f4m_1411aa1e0 {
struct NavVec3 { float x, y, z; };
struct NavVt { void* f0; uint32_t (*GetType)(void*); };
struct NavObj { NavVt* vtbl; };
struct NavSrc { NavObj* q00; uint16_t w08; uint8_t pad0a[6]; NavVec3 pos; };
struct NavState {
    NavObj* q00; uint16_t w08, pad0a; uint32_t pad0c;
    NavVec3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct NavSub {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};
struct NavRef1D8 {
    uint8_t pad00[0x1c];
    float f1C;
};

extern "C" {
bool __fastcall CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* __fastcall AStarSearch_AddNode(void* self, uint64_t packed, const NavState* st, float farg, float dist);
}

struct NavSearchNode {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    NavSub* p170;
    uint8_t pad178[0x60];
    NavRef1D8* p1D8;
    uint8_t pad1e0[0x18];
    NavVec3 target;
    float pad204;
    float f208;

    // src: PC_PDB_2019 0x1411aa1e0
    void* CombatNavmeshSearchT_AddStartNode(const NavSrc* src, float arg3);
};

void* NavSearchNode::CombatNavmeshSearchT_AddStartNode(const NavSrc* src, float arg3) {
    NavSub* sub = this->p170;
    uint32_t hit = (sub->p158 && CombatPathingSearchArea_CheckPreferredLocation(sub->p158, const_cast<NavVec3*>(&src->pos), sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    NavObj* obj = src->q00;
    uint16_t w = src->w08;
    NavState st;
    float x = src->pos.x; float y = src->pos.y; float z = src->pos.z;
    st.f20 = 0.0f; st.w24 = 0;
    st.pos.x = x; st.pos.y = y; st.pos.z = z;
    st.q00 = obj; st.w08 = w;
    st.b27 = fl;
    NavVt* vt = obj->vtbl;
    st.b26 = 0;
    uint32_t hi = vt->GetType(obj);
    float dx = x - this->target.x;
    float dy = y - this->target.y;
    float dz = z - this->target.z;
    uint32_t packed = (hi << 16) | w;
    float d2 = dx * dx + dy * dy + dz * dz;
    float r1 = this->p1D8->f1C;
    float r0 = this->f208;
    float r = (r1 > r0) ? r1 : r0;
    float dist = 0.0f;
    if (d2 < 0.0f) {
        dist = -sqrtf(d2);
    } else if (d2 > r * r) {
        dist = sqrtf(d2) - r;
    }
    void* res = AStarSearch_AddNode(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
    return res;
}
}   // namespace f4m_1411aa1e0

// @f4 0x1411aa370
// CombatNavmeshSearchT<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode   combatpathbuilder.inl:219
namespace f4m_1411aa380 {
struct NavVec3_1411aa380 { float x, y, z; };
struct NavVt_1411aa380 { void* f0; uint32_t (*GetType)(void*); };
struct NavObj_1411aa380 { NavVt_1411aa380* vtbl; };
struct NavSrc_1411aa380 { NavObj_1411aa380* q00; uint16_t w08; uint8_t pad0a[6]; NavVec3_1411aa380 pos; };
struct NavState_1411aa380 {
    NavObj_1411aa380* q00; uint16_t w08, pad0a; uint32_t pad0c;
    NavVec3_1411aa380 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct NavSub_1411aa380 {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};

extern "C" {
bool __fastcall CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* __fastcall AStarSearch_AddNode(void* self, uint64_t packed, const NavState_1411aa380* st, float farg, float dist);
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
}

struct NavSearchNode_1411aa380 {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    NavSub_1411aa380* p170;
    uint8_t pad178[0x88];
    float tX;
    float tY;
    float tZ;

    void* AddStartNode(const NavSrc_1411aa380* src, float arg3);
};

// Adds the start triangle node to the combat navmesh A* search, computing distance to goal.
// src: PC_PDB_2019 0x1411aa380
void* NavSearchNode_1411aa380::AddStartNode(const NavSrc_1411aa380* src, float arg3) {
    NavSub_1411aa380* sub = this->p170;
    uint32_t hit = (sub->p158 && CombatPathingSearchArea_CheckPreferredLocation(sub->p158, const_cast<NavVec3_1411aa380*>(&src->pos), sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    NavObj_1411aa380* obj = src->q00;
    uint16_t w = src->w08;
    float x = src->pos.x;
    float y = src->pos.y;
    float z = src->pos.z;
    NavState_1411aa380 st;
    st.f20 = 0.0f;
    st.w24 = 0;
    st.pos.x = x; st.pos.y = y; st.pos.z = z;
    st.q00 = obj; st.w08 = w;
    st.b27 = fl;
    NavVt_1411aa380* vt = obj->vtbl;
    st.b26 = 0;
    uint32_t hi = vt->GetType(obj);
    uint32_t packed = (hi << 16) | w;
    float dist = 0.0f;
    if (this->tX != NiPoint3_ZERO || this->tY != DAT_145c08da4 || this->tZ != DAT_145c08da8) {
        float dx = x - this->tX;
        float dy = y - this->tY;
        float dz = z - this->tZ;
        dist = sqrtf(dx * dx + dy * dy + dz * dz);
    }
    void* res = AStarSearch_AddNode(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
    return res;
}
}   // namespace f4m_1411aa380

// @f4 0x1411aa4f0
// CombatNavmeshSearchT<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyStandard>::AddStartNode   combatpathbuilder.inl:219
namespace f4m_1411aa500 {
struct NavVec3_1411aa500 { float x, y, z; };
struct NavVt_1411aa500 { void* f0; uint32_t (*GetType)(void*); };
struct NavObj_1411aa500 { NavVt_1411aa500* vtbl; };
struct NavSrc_1411aa500 { NavObj_1411aa500* q00; uint16_t w08; uint8_t pad0a[6]; NavVec3_1411aa500 pos; };
struct NavState_1411aa500 {
    NavObj_1411aa500* q00; uint16_t w08, pad0a; uint32_t pad0c;
    NavVec3_1411aa500 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct NavSub_1411aa500 {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};

extern "C" {
bool __fastcall CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* __fastcall AStarSearch_AddNode(void* self, uint64_t packed, const NavState_1411aa500* st, float farg, float dist);
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
}

struct NavSearchNode_1411aa500 {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    NavSub_1411aa500* p170;
    uint8_t pad178[0x88];
    float tX;
    float tY;
    float tZ;

    void* AddStartNode(const NavSrc_1411aa500* src, float arg3);
};

// Adds the start triangle node to the combat navmesh A* search, computing distance to goal.
// src: PC_PDB_2019 0x1411aa500
void* NavSearchNode_1411aa500::AddStartNode(const NavSrc_1411aa500* src, float arg3) {
    NavSub_1411aa500* sub = this->p170;
    uint32_t hit = (sub->p158 && CombatPathingSearchArea_CheckPreferredLocation(sub->p158, const_cast<NavVec3_1411aa500*>(&src->pos), sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    NavObj_1411aa500* obj = src->q00;
    uint16_t w = src->w08;
    float x = src->pos.x;
    float y = src->pos.y;
    float z = src->pos.z;
    NavState_1411aa500 st;
    st.f20 = 0.0f;
    st.w24 = 0;
    st.pos.x = x; st.pos.y = y; st.pos.z = z;
    st.q00 = obj; st.w08 = w;
    st.b27 = fl;
    NavVt_1411aa500* vt = obj->vtbl;
    st.b26 = 0;
    uint32_t hi = vt->GetType(obj);
    uint32_t packed = (hi << 16) | w;
    float dist = 0.0f;
    if (this->tX != NiPoint3_ZERO || this->tY != DAT_145c08da4 || this->tZ != DAT_145c08da8) {
        float dx = x - this->tX;
        float dy = y - this->tY;
        float dz = z - this->tZ;
        dist = sqrtf(dx * dx + dy * dy + dz * dz);
    }
    void* res = AStarSearch_AddNode(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
    return res;
}
}   // namespace f4m_1411aa500

// @f4 0x1411aa670
// CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode   combatpathbuilder.inl:219
namespace f4m_1411aa680 {
struct _1411aa680_Vec3 { float x, y, z; };
struct _1411aa680_Vt { void* f0; uint32_t (*GetType)(void*); };
struct _1411aa680_Obj { _1411aa680_Vt* vtbl; };
struct _1411aa680_Src { _1411aa680_Obj* q00; uint16_t w08; uint8_t pad0a[6]; _1411aa680_Vec3 pos; };
struct _1411aa680_State {
    _1411aa680_Obj* q00; uint16_t w08, pad0a; uint32_t pad0c;
    _1411aa680_Vec3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct _1411aa680_Sub {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};
struct CombatNavmeshSearchT_1411aa680 {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    _1411aa680_Sub* p170;
    uint8_t pad178[0x70];
    _1411aa680_Vec3 target;
    void InitStartNode_1411aa680(_1411aa680_Src* src, float arg3);
};

extern "C" {
bool CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* AStarSearch_AddNode(CombatNavmeshSearchT_1411aa680* self, uint32_t packed, _1411aa680_State* st, float farg, float dist);
}

// Initializes a navmesh search start node and records it when the slot is empty.
// src: RTTI
void CombatNavmeshSearchT_1411aa680::InitStartNode_1411aa680(_1411aa680_Src* src, float arg3)
{
    _1411aa680_Sub* sub = this->p170;
    uint32_t hit = (sub->p158 && CombatPathingSearchArea_CheckPreferredLocation(sub->p158, &src->pos, sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    _1411aa680_Obj* obj = src->q00;
    uint16_t w = src->w08;
    _1411aa680_State st;
    float x = src->pos.x; float y = src->pos.y; float z = src->pos.z;
    st.w24 = 0; st.b26 = 0;
    st.pos.x = x; st.pos.y = y; st.pos.z = z;
    st.q00 = obj; st.w08 = w;
    st.f20 = 0.0f;
    st.b27 = fl;
    uint32_t hi = obj->vtbl->GetType(obj);
    uint32_t p = hi << 16;
    float dy = y - this->target.y;
    float dx = x - this->target.x;
    float dz = z - this->target.z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    uint32_t packed = w | p;
    void* res = AStarSearch_AddNode(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
}
}   // namespace f4m_1411aa680

// @f4 0x1411aa7c0
// CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>::AddStartNode   combatpathbuilder.inl:219
namespace f4m_1411aa7d0 {
struct _1411aa7d0_Vec3 { float x, y, z; };
struct _1411aa7d0_Vt { void* f0; uint32_t (*GetType)(void*); };
struct _1411aa7d0_Obj { _1411aa7d0_Vt* vtbl; };
struct _1411aa7d0_Src { _1411aa7d0_Obj* q00; uint16_t w08; uint8_t pad0a[6]; _1411aa7d0_Vec3 pos; };
struct _1411aa7d0_State {
    _1411aa7d0_Obj* q00; uint16_t w08, pad0a; uint32_t pad0c;
    _1411aa7d0_Vec3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct _1411aa7d0_Sub {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};
struct CombatNavmeshSearchT_1411aa7d0 {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    _1411aa7d0_Sub* p170;
    uint8_t pad178[0x70];
    _1411aa7d0_Vec3 target;
    void InitStartNode_1411aa7d0(_1411aa7d0_Src* src, float arg3);
};

extern "C" {
bool CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* AStarSearch_AddNode(CombatNavmeshSearchT_1411aa7d0* self, uint32_t packed, _1411aa7d0_State* st, float farg, float dist);
}

// Initializes a navmesh search start node and records it when the slot is empty.
// src: RTTI
void CombatNavmeshSearchT_1411aa7d0::InitStartNode_1411aa7d0(_1411aa7d0_Src* src, float arg3)
{
    _1411aa7d0_Sub* sub = this->p170;
    uint32_t hit = (sub->p158 && CombatPathingSearchArea_CheckPreferredLocation(sub->p158, &src->pos, sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    _1411aa7d0_Obj* obj = src->q00;
    uint16_t w = src->w08;
    _1411aa7d0_State st;
    float x = src->pos.x; float y = src->pos.y; float z = src->pos.z;
    st.w24 = 0; st.b26 = 0;
    st.pos.x = x; st.pos.y = y; st.pos.z = z;
    st.q00 = obj; st.w08 = w;
    st.f20 = 0.0f;
    st.b27 = fl;
    uint32_t hi = obj->vtbl->GetType(obj);
    uint32_t p = hi << 16;
    float dy = y - this->target.y;
    float dx = x - this->target.x;
    float dz = z - this->target.z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    uint32_t packed = w | p;
    void* res = AStarSearch_AddNode(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
}
}   // namespace f4m_1411aa7d0

// @f4 0x1411ac1d0
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CreateNode   combatpathbuilder.inl:503
namespace f4m_1411ac1e0 {
struct NavMeshInfo {
  virtual ~NavMeshInfo();
  virtual unsigned GetID() const;
};
struct PathPoint {
  float x, y, z;
  PathPoint &operator=(const PathPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float squaredDistance(const PathPoint &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct PathEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  PathLocation() : distance(0), edge(0), depth(0), flags(0) {}
  PathLocation &operator=(const PathLocation &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct SearchNode {
  float cost, heuristic;
  PathLocation location;
  PathEdge entry;
  PathKey key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode()
      : cost(0), heuristic(0), key(0), parent(0), previous(0), next(0) {}
};
struct NodeEntry {
  PathKey key;
  SearchNode *node;
};
struct NodePage {
  NodeEntry entries[84];
  NodePage *children[85];
  unsigned count;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct SearchIndex {
  unsigned size, capacity;
  NodePage *root;
  NodePage *freePages;
  bool find(const PathKey &key, SearchNode *&node) const {
    for (NodePage *page = root; page;) {
      unsigned first = 0, last = page->count;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->entries[mid].key)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->count && page->entries[last].key == key) {
          node = page->entries[last].node;
          return true;
        }
      }
      page = page->children[last];
    }
    return false;
  }
};
struct SearchLimits {
  char request[0x10];
  PathPoint center;
  char filter[0x130];
  float radius, distance;
};
struct CostPolicy;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const PathLocation &,
                           const PathLocation &, const PathEdge &, float);
struct CostPolicy {
  void *context[3];
  float fallback;
  float evaluateCost(const PathLocation &start, const PathLocation &dest,
                     const PathEdge &edge, float length) {
    return edge.surface.triangle == 0xffff
               ? fallback
               : CombatPathingSearchPolicyStandard_CalculateCost(*this, start, dest, edge, length);
  }
};
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct TunnelSearchInvestigateLocation {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[0x58];
  struct GoalPolicy {
    void *context[8];
  } goal;

  CostPolicy policy;
};
extern float CombatPathingGoalPolicyInvestigateLocation_GetHeuristic(TunnelSearchInvestigateLocation::GoalPolicy &,
                           const PathLocation &);
extern const float DAT_142c48d68;
extern void *BSTObjectArena_Reserve(void *);
extern bool BSTBTreePolicy_SetAtImpl(SearchIndex *, const PathKey &, SearchNode *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(SearchNode *&node, float cost) {
  if (cost >= node->cost)
    return Unchanged;
  else {
    SearchNode *old = node;
    if (old->previous)
      *old->previous = old->next;
    if (old->next)
      old->next->previous = old->previous;
    old->previous = 0;
    old->next = 0;
    node->cost = cost;
    return Improved;
  }
}
// src: RTTI on the calling combat tunnel search specialization.
SearchNode *CombatNavmeshSearchT_CreateNode(TunnelSearchInvestigateLocation *search,
                          SearchNode *source, const PathLocation &dest,
                          const PathEdge &edge) {
  SearchNode *node = 0;
  if (source) {
    SearchLimits *limits = search->limits;
    if (limits->radius >= DAT_142c48d68 ||
        dest.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(dest.position.squaredDistance(source->location.position));
      float distance = length + source->location.distance;
      if (distance <= limits->distance) {
        float cost =
            search->policy.evaluateCost(source->location, dest, edge, length);
        if (cost < DAT_142c48d68) {
          Frontier &frontier = search->frontierState;
          cost += source->cost;
          PathKey key = (dest.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(dest.surface.triangle);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve(frontier.pool);
            node = storage ? ::new (storage) SearchNode : 0;
            node->key = key;
            node->cost = cost;
            BSTBTreePolicy_SetAtImpl(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = dest;
            node->location.distance = distance;
            node->heuristic = CombatPathingGoalPolicyInvestigateLocation_GetHeuristic(search->goal, dest);
            node->entry = edge;
            break;
          case Improved:
            node->entry = edge;
            node->location.position = dest.position;
            node->location.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace f4m_1411ac1e0

// @f4 0x1411ac560
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::CreateNode   combatpathbuilder.inl:503
namespace f4m_1411ac570 {
struct NavMeshInfo {
  virtual ~NavMeshInfo();
  virtual unsigned GetID() const;
};
struct PathPoint {
  float x, y, z;
  PathPoint &operator=(const PathPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float squaredDistance(const PathPoint &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct PathEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  PathLocation() : distance(0), edge(0), depth(0), flags(0) {}
  PathLocation &operator=(const PathLocation &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct SearchNode {
  float cost, heuristic;
  PathLocation location;
  PathEdge entry;
  PathKey key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode()
      : cost(0), heuristic(0), key(0), parent(0), previous(0), next(0) {}
};
struct NodeEntry {
  PathKey key;
  SearchNode *node;
};
struct NodePage {
  NodeEntry entries[84];
  NodePage *children[85];
  unsigned count;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct SearchIndex {
  unsigned size, capacity;
  NodePage *root;
  NodePage *freePages;
  bool find(const PathKey &key, SearchNode *&node) const {
    for (NodePage *page = root; page;) {
      unsigned first = 0, last = page->count;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->entries[mid].key)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->count && page->entries[last].key == key) {
          node = page->entries[last].node;
          return true;
        }
      }
      page = page->children[last];
    }
    return false;
  }
};
struct SearchLimits {
  char request[0x10];
  PathPoint center;
  char filter[0x130];
  float radius, distance;
};
struct CostPolicy;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const PathLocation &,
                           const PathLocation &, const PathEdge &, float);
struct CostPolicy {
  void *context[3];
  float fallback;

};
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct TunnelSearchInvestigateLocation {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[0x58];
  struct GoalPolicy {
    void *context[8];
  } goal;

  CostPolicy policy;
};
extern float CombatPathingGoalPolicyInvestigateLocation_GetHeuristic(TunnelSearchInvestigateLocation::GoalPolicy &,
                           const PathLocation &);
extern const float DAT_142c48d68;
extern void *BSTObjectArena_Reserve(void *);
extern bool BSTBTreePolicy_SetAtImpl(SearchIndex *, const PathKey &, SearchNode *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(SearchNode *&node, float cost) {
  if (cost >= node->cost)
    return Unchanged;
  else {
    SearchNode *old = node;
    if (old->previous)
      *old->previous = old->next;
    if (old->next)
      old->next->previous = old->previous;
    old->previous = 0;
    old->next = 0;
    node->cost = cost;
    return Improved;
  }
}
// src: RTTI on the calling combat tunnel search specialization.
SearchNode *CombatNavmeshSearchT_CreateNode_2(TunnelSearchInvestigateLocation *search,
                          SearchNode *source, const PathLocation &dest,
                          const PathEdge &edge) {
  SearchNode *node = 0;
  if (source) {
    SearchLimits *limits = search->limits;
    if (limits->radius >= DAT_142c48d68 ||
        dest.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(dest.position.squaredDistance(source->location.position));
      float distance = length + source->location.distance;
      if (distance <= limits->distance) {
        float cost =
            CombatPathingSearchPolicyStandard_CalculateCost(search->policy, source->location, dest, edge, length);
        if (cost < DAT_142c48d68) {
          Frontier &frontier = search->frontierState;
          cost += source->cost;
          PathKey key = (dest.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(dest.surface.triangle);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve(frontier.pool);
            node = storage ? ::new (storage) SearchNode : 0;
            node->key = key;
            node->cost = cost;
            BSTBTreePolicy_SetAtImpl(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = dest;
            node->location.distance = distance;
            node->heuristic = CombatPathingGoalPolicyInvestigateLocation_GetHeuristic(search->goal, dest);
            node->entry = edge;
            break;
          case Improved:
            node->entry = edge;
            node->location.position = dest.position;
            node->location.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace f4m_1411ac570

// @f4 0x1411ac8e0
// CombatNavmeshSearchT<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CreateNode   combatpathbuilder.inl:503
namespace f4m_1411ac8f0 {
struct NavMeshInfo {
  virtual ~NavMeshInfo();
  virtual unsigned GetID() const;
};
struct PathPoint {
  float x, y, z;
  PathPoint &operator=(const PathPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float squaredDistance(const PathPoint &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct PathEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  PathLocation() : distance(0), edge(0), depth(0), flags(0) {}
  PathLocation &operator=(const PathLocation &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct SearchNode {
  float cost, heuristic;
  PathLocation location;
  PathEdge entry;
  PathKey key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode()
      : cost(0), heuristic(0), key(0), parent(0), previous(0), next(0) {}
};
struct NodeEntry {
  PathKey key;
  SearchNode *node;
};
struct NodePage {
  NodeEntry entries[84];
  NodePage *children[85];
  unsigned count;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct SearchIndex {
  unsigned size, capacity;
  NodePage *root;
  NodePage *freePages;
  bool find(const PathKey &key, SearchNode *&node) const {
    for (NodePage *page = root; page;) {
      unsigned first = 0, last = page->count;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->entries[mid].key)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->count && page->entries[last].key == key) {
          node = page->entries[last].node;
          return true;
        }
      }
      page = page->children[last];
    }
    return false;
  }
};
struct SearchLimits {
  char request[0x10];
  PathPoint center;
  char filter[0x130];
  float radius, distance;
};
struct CostPolicy;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const PathLocation &,
                           const PathLocation &, const PathEdge &, float);
struct CostPolicy {
  void *context[3];
  float fallback;
  float evaluateCost(const PathLocation &start, const PathLocation &dest,
                     const PathEdge &edge, float length) {
    return edge.surface.triangle == 0xffff
               ? fallback
               : CombatPathingSearchPolicyStandard_CalculateCost(*this, start, dest, edge, length);
  }
};
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct TunnelSearchSearch {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[0x58];
  struct GoalPolicy {
    void *context[10];
  } goal;

  CostPolicy policy;
};
extern float CombatPathingGoalPolicySearch_GetHeuristic(TunnelSearchSearch::GoalPolicy &,
                           const PathLocation &);
extern const float DAT_142c48d68;
extern void *BSTObjectArena_Reserve(void *);
extern bool BSTBTreePolicy_SetAtImpl(SearchIndex *, const PathKey &, SearchNode *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(SearchNode *&node, float cost) {
  if (cost >= node->cost)
    return Unchanged;
  else {
    SearchNode *old = node;
    if (old->previous)
      *old->previous = old->next;
    if (old->next)
      old->next->previous = old->previous;
    old->previous = 0;
    old->next = 0;
    node->cost = cost;
    return Improved;
  }
}
// src: RTTI on the calling combat tunnel search specialization.
SearchNode *CombatNavmeshSearchT_CreateNode_3(TunnelSearchSearch *search, SearchNode *source,
                          const PathLocation &dest, const PathEdge &edge) {
  SearchNode *node = 0;
  if (source) {
    SearchLimits *limits = search->limits;
    if (limits->radius >= DAT_142c48d68 ||
        dest.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(dest.position.squaredDistance(source->location.position));
      float distance = length + source->location.distance;
      if (distance <= limits->distance) {
        float cost =
            search->policy.evaluateCost(source->location, dest, edge, length);
        if (cost < DAT_142c48d68) {
          Frontier &frontier = search->frontierState;
          cost += source->cost;
          PathKey key = (dest.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(dest.surface.triangle);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve(frontier.pool);
            node = storage ? ::new (storage) SearchNode : 0;
            node->key = key;
            node->cost = cost;
            BSTBTreePolicy_SetAtImpl(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = dest;
            node->location.distance = distance;
            node->heuristic = CombatPathingGoalPolicySearch_GetHeuristic(search->goal, dest);
            node->entry = edge;
            break;
          case Improved:
            node->entry = edge;
            node->location.position = dest.position;
            node->location.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace f4m_1411ac8f0

// @f4 0x1411acc70
// CombatNavmeshSearchT<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyStandard>::CreateNode   combatpathbuilder.inl:503
namespace f4m_1411acc80 {
struct NavMeshInfo {
  virtual ~NavMeshInfo();
  virtual unsigned GetID() const;
};
struct PathPoint {
  float x, y, z;
  PathPoint &operator=(const PathPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float squaredDistance(const PathPoint &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct PathEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  PathLocation() : distance(0), edge(0), depth(0), flags(0) {}
  PathLocation &operator=(const PathLocation &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct SearchNode {
  float cost, heuristic;
  PathLocation location;
  PathEdge entry;
  PathKey key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode()
      : cost(0), heuristic(0), key(0), parent(0), previous(0), next(0) {}
};
struct NodeEntry {
  PathKey key;
  SearchNode *node;
};
struct NodePage {
  NodeEntry entries[84];
  NodePage *children[85];
  unsigned count;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct SearchIndex {
  unsigned size, capacity;
  NodePage *root;
  NodePage *freePages;
  bool find(const PathKey &key, SearchNode *&node) const {
    for (NodePage *page = root; page;) {
      unsigned first = 0, last = page->count;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->entries[mid].key)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->count && page->entries[last].key == key) {
          node = page->entries[last].node;
          return true;
        }
      }
      page = page->children[last];
    }
    return false;
  }
};
struct SearchLimits {
  char request[0x10];
  PathPoint center;
  char filter[0x130];
  float radius, distance;
};
struct CostPolicy;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const PathLocation &,
                           const PathLocation &, const PathEdge &, float);
struct CostPolicy {
  void *context[3];
  

};
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct TunnelSearchSearch {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[0x58];
  struct GoalPolicy {
    void *context[10];
  } goal;

  CostPolicy policy;
};
extern float CombatPathingGoalPolicySearch_GetHeuristic(TunnelSearchSearch::GoalPolicy &,
                           const PathLocation &);
extern const float DAT_142c48d68;
extern void *BSTObjectArena_Reserve(void *);
extern bool BSTBTreePolicy_SetAtImpl(SearchIndex *, const PathKey &, SearchNode *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(SearchNode *&node, float cost) {
  if (cost >= node->cost)
    return Unchanged;
  else {
    SearchNode *old = node;
    if (old->previous)
      *old->previous = old->next;
    if (old->next)
      old->next->previous = old->previous;
    old->previous = 0;
    old->next = 0;
    node->cost = cost;
    return Improved;
  }
}
// src: RTTI on the calling combat tunnel search specialization.
SearchNode *CombatNavmeshSearchT_CreateNode_4(TunnelSearchSearch *search, SearchNode *source,
                          const PathLocation &dest, const PathEdge &edge) {
  SearchNode *node = 0;
  if (source) {
    SearchLimits *limits = search->limits;
    if (limits->radius >= DAT_142c48d68 ||
        dest.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(dest.position.squaredDistance(source->location.position));
      float distance = length + source->location.distance;
      if (distance <= limits->distance) {
        float cost =
            CombatPathingSearchPolicyStandard_CalculateCost(search->policy, source->location, dest, edge, length);
        if (cost < DAT_142c48d68) {
          Frontier &frontier = search->frontierState;
          cost += source->cost;
          PathKey key = (dest.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(dest.surface.triangle);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve(frontier.pool);
            node = storage ? ::new (storage) SearchNode : 0;
            node->key = key;
            node->cost = cost;
            BSTBTreePolicy_SetAtImpl(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = dest;
            node->location.distance = distance;
            node->heuristic = CombatPathingGoalPolicySearch_GetHeuristic(search->goal, dest);
            node->entry = edge;
            break;
          case Improved:
            node->entry = edge;
            node->location.position = dest.position;
            node->location.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace f4m_1411acc80

// @f4 0x1411acff0
// CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CreateNode   combatpathbuilder.inl:503
namespace f4m_1411ad000 {
struct NavMeshInfo {
  virtual ~NavMeshInfo();
  virtual unsigned GetID() const;
};
struct PathPoint {
  float x, y, z;
  PathPoint &operator=(const PathPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float squaredDistance(const PathPoint &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct PathEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  PathLocation() : distance(0), edge(0), depth(0), flags(0) {}
  PathLocation &operator=(const PathLocation &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct SearchNode {
  float cost, heuristic;
  PathLocation location;
  PathEdge entry;
  PathKey key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode()
      : cost(0), heuristic(0), key(0), parent(0), previous(0), next(0) {}
};
struct NodeEntry {
  PathKey key;
  SearchNode *node;
};
struct NodePage {
  NodeEntry entries[84];
  NodePage *children[85];
  unsigned count;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct SearchIndex {
  unsigned size, capacity;
  NodePage *root;
  NodePage *freePages;
  bool find(const PathKey &key, SearchNode *&node) const {
    for (NodePage *page = root; page;) {
      unsigned first = 0, last = page->count;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->entries[mid].key)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->count && page->entries[last].key == key) {
          node = page->entries[last].node;
          return true;
        }
      }
      page = page->children[last];
    }
    return false;
  }
};
struct SearchLimits {
  char request[0x10];
  PathPoint center;
  char filter[0x130];
  float radius, distance;
};
struct CostPolicy;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const PathLocation &,
                           const PathLocation &, const PathEdge &, float);
struct CostPolicy {
  void *context[3];
  float fallback;
  float evaluateCost(const PathLocation &start, const PathLocation &dest,
                     const PathEdge &edge, float length) {
    return edge.surface.triangle == 0xffff
               ? fallback
               : CombatPathingSearchPolicyStandard_CalculateCost(*this, start, dest, edge, length);
  }
};
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct TunnelSearchSearchWander {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[0x70];
  PathPoint goal;
  char goalOptions[8];
  CostPolicy policy;
};
extern const float DAT_142c48d68;
extern void *BSTObjectArena_Reserve(void *);
extern bool BSTBTreePolicy_SetAtImpl(SearchIndex *, const PathKey &, SearchNode *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(SearchNode *&node, float cost) {
  if (cost >= node->cost)
    return Unchanged;
  else {
    SearchNode *old = node;
    if (old->previous)
      *old->previous = old->next;
    if (old->next)
      old->next->previous = old->previous;
    old->previous = 0;
    old->next = 0;
    node->cost = cost;
    return Improved;
  }
}
// src: RTTI identifies the calling tunnel search specialization.
SearchNode *CombatNavmeshSearchT_CreateNode_5(TunnelSearchSearchWander *search, SearchNode *source,
                          const PathLocation &dest, const PathEdge &edge) {
  SearchNode *node = 0;
  if (source) {
    SearchLimits *limits = search->limits;
    if (limits->radius >= DAT_142c48d68 ||
        dest.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(dest.position.squaredDistance(source->location.position));
      float distance = length + source->location.distance;
      if (distance <= limits->distance) {
        float cost =
            search->policy.evaluateCost(source->location, dest, edge, length);
        if (cost < DAT_142c48d68) {
          Frontier &frontier = search->frontierState;
          cost += source->cost;
          PathKey key = (dest.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(dest.surface.triangle);
          NodeUpdate status;
          if (frontier.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve(frontier.pool);
            node = storage ? ::new (storage) SearchNode : 0;
            node->key = key;
            node->cost = cost;
            BSTBTreePolicy_SetAtImpl(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = dest;
            node->location.distance = distance;
            node->heuristic =
                sqrtf(dest.position.squaredDistance(search->goal));
            node->entry = edge;
            break;
          case Improved:
            node->entry = edge;
            node->location.position = dest.position;
            node->location.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace f4m_1411ad000

// @f4 0x1411ad3b0
// CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>::CreateNode   combatpathbuilder.inl:503
namespace f4m_1411ad3c0 {
struct NavMeshInfo {
  virtual ~NavMeshInfo();
  virtual unsigned GetID() const;
};
struct PathPoint {
  float x, y, z;
  PathPoint &operator=(const PathPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float squaredDistance(const PathPoint &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct PathEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  PathLocation() : distance(0), edge(0), depth(0), flags(0) {}
  PathLocation &operator=(const PathLocation &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct SearchNode {
  float cost, heuristic;
  PathLocation location;
  PathEdge entry;
  PathKey key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode()
      : cost(0), heuristic(0), key(0), parent(0), previous(0), next(0) {}
};
struct NodeEntry {
  PathKey key;
  SearchNode *node;
};
struct NodePage {
  NodeEntry entries[84];
  NodePage *children[85];
  unsigned count;
};
struct SearchIndex {
  unsigned size, capacity;
  NodePage *root;
  NodePage *freePages;
  bool find(const PathKey &key, SearchNode *&node) const {
    for (NodePage *page = root; page;) {
      unsigned first = 0, last = page->count;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->entries[mid].key)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->count && page->entries[last].key == key) {
          node = page->entries[last].node;
          return true;
        }
      }
      page = page->children[last];
    }
    return false;
  }
};
struct SearchLimits {
  char request[0x10];
  PathPoint center;
  char filter[0x130];
  float radius, distance;
};
struct CostPolicy {
  void *context[3];
  float fallback;
};
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct CombatNavmeshSearchSearchWander {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[0x70];
  PathPoint goal;
  unsigned char goalOptions[8];
  CostPolicy policy;
};
extern const float DAT_142c48d68;
extern void *BSTObjectArena_Reserve(void *);
extern bool BSTBTreePolicy_SetAtImpl(SearchIndex *, const PathKey &, SearchNode *const &);
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const PathLocation &,
                           const PathLocation &, const PathEdge &, float);
enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(SearchNode *&node, float cost) {
  if (cost >= node->cost)
    return Unchanged;
  else {
    SearchNode *old = node;
    if (old->previous)
      *old->previous = old->next;
    if (old->next)
      old->next->previous = old->previous;
    old->previous = 0;
    old->next = 0;
    node->cost = cost;
    return Improved;
  }
}
SearchNode *CombatNavmeshSearchT_CreateNode_6(CombatNavmeshSearchSearchWander *search,
                          SearchNode *source, const PathLocation &dest,
                          const PathEdge &edge) {
  SearchNode *node = 0;
  if (source) {
    SearchLimits *limits = search->limits;
    if (limits->radius >= DAT_142c48d68 ||
        dest.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(dest.position.squaredDistance(source->location.position));
      float distance = length + source->location.distance;
      if (distance <= limits->distance) {
        float cost =
            CombatPathingSearchPolicyStandard_CalculateCost(search->policy, source->location, dest, edge, length);
        if (cost < DAT_142c48d68) {
          SearchIndex &index = search->frontierState.index;
          cost += source->cost;
          PathKey key = (dest.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(dest.surface.triangle);
          NodeUpdate status;
          if (index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve(search->frontierState.pool);
            if (storage)
              node = ::new (storage) SearchNode;
            else
              node = 0;
            node->key = key;
            node->cost = cost;
            BSTBTreePolicy_SetAtImpl(&index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = dest;
            node->location.distance = distance;
            node->heuristic =
                sqrtf(dest.position.squaredDistance(search->goal));
            node->entry = edge;
            break;
          case Improved:
            node->entry = edge;
            node->location.position = dest.position;
            node->location.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace f4m_1411ad3c0

// @f4 0x1411afea0
// CombatPathingGoalPolicyInvestigateLocation::GetHeuristic   combatbehaviorsearch.cpp:723
namespace f4m_1411afeb0 {
struct Inner
{
    uint8_t unknown000[0x1c];
    float unknown01c;
};

struct Object
{
    uint8_t unknown000[8];
    Inner* unknown008;
    uint8_t unknown010[0x18];
    float unknown028;
    float unknown02c;
    float unknown030;
    uint8_t unknown034[4];
    float unknown038;
};

struct Source
{
    uint8_t unknown000[0x10];
    float unknown010;
    float unknown014;
    float unknown018;
};

extern "C" __m128 DAT_142c49190;

float CombatPathingGoalPolicyInvestigateLocation_GetHeuristic(Object* object, Source* source)
{
    float dy = source->unknown014 - object->unknown02c;
    float dz = source->unknown018 - object->unknown030;
    float dx = source->unknown010 - object->unknown028;
    float distSq = dx * dx + dy * dy + dz * dz;
    float limit = object->unknown038;
    float threshold = object->unknown008->unknown01c;
    if (threshold <= limit)
        threshold = limit;
    if (distSq < 0.0f)
        return _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(sqrtf(distSq)), DAT_142c49190));
    if (distSq > threshold * threshold)
        return sqrtf(distSq) - threshold;
    return 0.0f;
}
}   // namespace f4m_1411afeb0

// @f4 0x1411aff20
// CombatPathingGoalPolicySearch::GetHeuristic   combatbehaviorsearch.cpp:281
namespace f4m_1411aff30 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Target
{
    uint8_t unknown000[0x30];
    float x;
    float y;
    float z;
};

struct Source
{
    uint8_t unknown000[0x10];
    float x;
    float y;
    float z;
};

float CombatPathingGoalPolicySearch_GetHeuristic(Target* target, Source* source)
{
    if (target->x == NiPoint3_ZERO && target->y == DAT_145c08da4 && target->z == DAT_145c08da8)
        return 0.0f;
    float deltaX = source->x - target->x;
    float deltaY = source->y - target->y;
    float deltaZ = source->z - target->z;
    return sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
}
}   // namespace f4m_1411aff30

// @f4 0x1411afff0
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::GetNodeConnections   combatpathbuilder.inl:394
namespace f4m_1411b0000 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : mesh(m), triangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return mesh == p.mesh && triangle == p.triangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), position(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), edge(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && edge == e.edge;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  unsigned edgeData;
  unsigned flags;
  unsigned char traversal;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *vertices;
  char vertexStorage[16];
  BSNavmeshTriangle *triangles;
  char triangleStorage[8];
  unsigned triangleCount;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = triangles[triangle];
    NiPoint3 center(vertices[t.vertices[0]]);
    center += vertices[t.vertices[1]];
    center += vertices[t.vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach(this, visitor) == 1;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float radius;
  char agentData[0x94];
  CombatPathingSearchArea *area;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct BlockedEdges {
  char requestState[0x60];
  BlockedEdgeList list;
};
struct SearchProgress {
  char state[0x2f];
  unsigned char flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  SearchProgress *progress;
  char searchData[0x48];
  BlockedEdges *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatPathingGoalPolicy {
protected:
  CombatNavmeshSearch *pSearch;
};
class CombatCoverSearch;
template <class T> struct BSTSmartPointer {
  T *pPtr;
};
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
};
class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicy {
  BSTSmartPointer<CombatCoverSearch> spCoverSearch;
  CombatPathingGoalPolicyLocation LocationPolicy;
  float fCoverRadius;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float DAT_1437240f8;
extern const float DAT_142c4caf0;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
struct BSScrapArrayAllocator {
  void *heap, *data;
  unsigned capacity;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *DAT_142c49db8[], *DAT_142c6ca70[], *DAT_142c496c8[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {DAT_142c49db8, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {DAT_142c6ca70, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = DAT_142c496c8;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
template <class S>
class CombatPathingSearchPolicyTunnel : public S {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411b0000
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyInvestigateLocation,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->location.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->list.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float lengthSq = delta.dot(delta);
      float projection = (source.location.position - point).dot(delta) /
                         (lengthSq > DAT_142c4caf0 ? lengthSq : DAT_142c4caf0);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.mesh->GetCenter(dest.triangle) - point) * DAT_1437240f8;
      if (spRequest->area &&
          !spRequest->area->Contains(point, spRequest->radius))
        continue;
      BSTArray_Add(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.mesh, dest.triangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace f4m_1411b0000

// @f4 0x1411b05e0
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::GetNodeConnections   combatpathbuilder.inl:394
namespace f4m_1411b05f0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : mesh(m), triangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return mesh == p.mesh && triangle == p.triangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), position(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), edge(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && edge == e.edge;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  unsigned edgeData;
  unsigned flags;
  unsigned char traversal;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *vertices;
  char vertexStorage[16];
  BSNavmeshTriangle *triangles;
  char triangleStorage[8];
  unsigned triangleCount;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = triangles[triangle];
    NiPoint3 center(vertices[t.vertices[0]]);
    center += vertices[t.vertices[1]];
    center += vertices[t.vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach(this, visitor) == 1;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float radius;
  char agentData[0x94];
  CombatPathingSearchArea *area;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct BlockedEdges {
  char requestState[0x60];
  BlockedEdgeList list;
};
struct SearchProgress {
  char state[0x2f];
  unsigned char flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  SearchProgress *progress;
  char searchData[0x48];
  BlockedEdges *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatPathingGoalPolicy {
protected:
  CombatNavmeshSearch *pSearch;
};
class CombatCoverSearch;
template <class T> struct BSTSmartPointer {
  T *pPtr;
};
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
};
class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicy {
  BSTSmartPointer<CombatCoverSearch> spCoverSearch;
  CombatPathingGoalPolicyLocation LocationPolicy;
  float fCoverRadius;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float DAT_1437240f8;
extern const float DAT_142c4caf0;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
struct BSScrapArrayAllocator {
  void *heap, *data;
  unsigned capacity;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *DAT_142c49db8[], *DAT_142c6ca70[], *DAT_142c496c8[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {DAT_142c49db8, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {DAT_142c6ca70, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = DAT_142c496c8;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_2(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411b05f0
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,
                          CombatPathingSearchPolicyStandard>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1)) {
    const PathTriangle &parent = source.parent ? source.parent->location.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->list.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float lengthSq = delta.dot(delta);
      float projection = (source.location.position - point).dot(delta) /
                         (lengthSq > DAT_142c4caf0 ? lengthSq : DAT_142c4caf0);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.mesh->GetCenter(dest.triangle) - point) * DAT_1437240f8;
      if (spRequest->area &&
          !spRequest->area->Contains(point, spRequest->radius))
        continue;
      BSTArray_Add(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.mesh, dest.triangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_2(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace f4m_1411b05f0

// @f4 0x1411b0bc0
// CombatNavmeshSearchT<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::GetNodeConnections   combatpathbuilder.inl:394
namespace f4m_1411b0bd0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : mesh(m), triangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return mesh == p.mesh && triangle == p.triangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), position(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), edge(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && edge == e.edge;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  unsigned edgeData;
  unsigned flags;
  unsigned char traversal;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *vertices;
  char vertexStorage[16];
  BSNavmeshTriangle *triangles;
  char triangleStorage[8];
  unsigned triangleCount;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = triangles[triangle];
    NiPoint3 center(vertices[t.vertices[0]]);
    center += vertices[t.vertices[1]];
    center += vertices[t.vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach(this, visitor) == 1;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float radius;
  char agentData[0x94];
  CombatPathingSearchArea *area;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct BlockedEdges {
  char requestState[0x60];
  BlockedEdgeList list;
};
struct SearchProgress {
  char state[0x2f];
  unsigned char flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  SearchProgress *progress;
  char searchData[0x48];
  BlockedEdges *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatPathingGoalPolicy {
protected:
  CombatNavmeshSearch *pSearch;
};
class Actor;
class BSPathingLOSGridMap;
class BSPathingLOSMap;
template <class T> class BSPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T> class BSTSmartPointer {
public:
  T *pPtr;
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy {
  BSPointerHandle<Actor> hTarget;
  BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;
  BSTArray<NiPoint3> SearchPoints;
  NiPoint3 SearchLocation;
  NiPoint3 LastSearchLocation;
  BSTSmartPointer<BSPathingLOSMap> spLOSMap;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float DAT_1437240f8;
extern const float DAT_142c4caf0;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
struct BSScrapArrayAllocator {
  void *heap, *data;
  unsigned capacity;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *DAT_142c49db8[], *DAT_142c6ca70[], *DAT_142c496c8[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {DAT_142c49db8, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {DAT_142c6ca70, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = DAT_142c496c8;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
template <class S>
class CombatPathingSearchPolicyTunnel : public S {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_3(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411b0bd0
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicySearch,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->location.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->list.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float lengthSq = delta.dot(delta);
      float projection = (source.location.position - point).dot(delta) /
                         (lengthSq > DAT_142c4caf0 ? lengthSq : DAT_142c4caf0);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.mesh->GetCenter(dest.triangle) - point) * DAT_1437240f8;
      if (spRequest->area &&
          !spRequest->area->Contains(point, spRequest->radius))
        continue;
      BSTArray_Add(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.mesh, dest.triangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_3(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace f4m_1411b0bd0

// @f4 0x1411b11b0
// CombatNavmeshSearchT<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyStandard>::GetNodeConnections   combatpathbuilder.inl:394
namespace f4m_1411b11c0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  class BSNavmesh *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : mesh(m), triangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return mesh == p.mesh && triangle == p.triangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), position(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), edge(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && edge == e.edge;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const PathTriangle &t, const NiPoint3 &p,
                          signed char f)
      : surface(t), position(p), distance(0), edge(0), depth(0), flags(f) {}
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
  AStarNode(const CombatNavmeshSearchNode &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  unsigned edgeData;
  unsigned flags;
  unsigned char traversal;
  bool IsTunnel() const { return ((flags >> 6) & 1) != 0; }
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *vertices;
  char vertexStorage[16];
  BSNavmeshTriangle *triangles;
  char triangleStorage[8];
  unsigned triangleCount;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = triangles[triangle];
    NiPoint3 center(vertices[t.vertices[0]]);
    center += vertices[t.vertices[1]];
    center += vertices[t.vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach(this, visitor) == 1;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float radius;
  char agentData[0x94];
  CombatPathingSearchArea *area;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
class CombatNavmeshSearch;
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct BlockedEdges {
  char requestState[0x60];
  BlockedEdgeList list;
};
struct SearchProgress {
  char state[0x2f];
  unsigned char flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  SearchProgress *progress;
  char searchData[0x48];
  BlockedEdges *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatPathingGoalPolicySearch {
  char policy[80];
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float DAT_1437240f8;
extern const float DAT_142c4caf0;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
struct BSScrapArrayAllocator {
  void *heap, *data;
  unsigned capacity;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *DAT_142c49db8[], *DAT_142c6ca70[], *DAT_142c496c8[];
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {DAT_142c49db8, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {DAT_142c6ca70, this};
    unsigned index = count.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = DAT_142c496c8;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_4(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
public:
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411b11c0
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicySearch,
                          CombatPathingSearchPolicyStandard>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &node = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1)) {
    const PathTriangle &parent =
        node.parent ? node.parent->location.surface : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(node.location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->list.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 delta = edgeVertexArray[1] - edgeVertexArray[0];
      float lengthSq = delta.dot(delta);
      float projection =
          (node.location.position - edgeVertexArray[0]).dot(delta) /
          (lengthSq > DAT_142c4caf0 ? lengthSq : DAT_142c4caf0);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      NiPoint3 point = edgeVertexArray[0];
      delta *= projection;
      point += delta;
      point += (dest.mesh->GetCenter(dest.triangle) - point) * DAT_1437240f8;
      if (spRequest->area &&
          !spRequest->area->Contains(point, spRequest->radius))
        continue;
      BSTArray_Add(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.mesh, dest.triangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_4(this, apNode, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace f4m_1411b11c0

// @f4 0x1411b1790
// CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::GetNodeConnections   combatpathbuilder.inl:394
namespace f4m_1411b17a0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : mesh(m), triangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return mesh == p.mesh && triangle == p.triangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), position(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), edge(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && edge == e.edge;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  unsigned edgeData;
  unsigned flags;
  unsigned char traversal;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *vertices;
  char vertexStorage[16];
  BSNavmeshTriangle *triangles;
  char triangleStorage[8];
  unsigned triangleCount;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = triangles[triangle];
    NiPoint3 center(vertices[t.vertices[0]]);
    center += vertices[t.vertices[1]];
    center += vertices[t.vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach(this, visitor) == 1;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float radius;
  char agentData[0x94];
  CombatPathingSearchArea *area;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct BlockedEdges {
  char requestState[0x60];
  BlockedEdgeList list;
};
struct SearchProgress {
  char state[0x2f];
  unsigned char flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  SearchProgress *progress;
  char searchData[0x48];
  BlockedEdges *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatPathingGoalPolicy {
protected:
  CombatNavmeshSearch *pSearch;
};
class Actor;
class BSPathingLOSGridMap;
class BSPathingLOSMap;
template <class T> class BSPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T> class BSTSmartPointer {
public:
  T *pPtr;
};
class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy {
  BSPointerHandle<Actor> hTarget;
  BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;
  NiPoint3 SearchLocation;
  BSTSmartPointer<BSPathingLOSMap> spLOSMap;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float DAT_1437240f8;
extern const float DAT_142c4caf0;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
struct BSScrapArrayAllocator {
  void *heap, *data;
  unsigned capacity;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *DAT_142c49db8[], *DAT_142c6ca70[], *DAT_142c496c8[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {DAT_142c49db8, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {DAT_142c6ca70, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = DAT_142c496c8;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
template <class S>
class CombatPathingSearchPolicyTunnel : public S {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_5(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411b17a0
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicySearchWander,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->location.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->list.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float lengthSq = delta.dot(delta);
      float projection = (source.location.position - point).dot(delta) /
                         (lengthSq > DAT_142c4caf0 ? lengthSq : DAT_142c4caf0);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.mesh->GetCenter(dest.triangle) - point) * DAT_1437240f8;
      if (spRequest->area &&
          !spRequest->area->Contains(point, spRequest->radius))
        continue;
      BSTArray_Add(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.mesh, dest.triangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_5(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace f4m_1411b17a0

// @f4 0x1411b1d80
// CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>::GetNodeConnections   combatpathbuilder.inl:394
namespace f4m_1411b1d90 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : mesh(m), triangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return mesh == p.mesh && triangle == p.triangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), position(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), edge(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && edge == e.edge;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  unsigned edgeData;
  unsigned flags;
  unsigned char traversal;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *vertices;
  char vertexStorage[16];
  BSNavmeshTriangle *triangles;
  char triangleStorage[8];
  unsigned triangleCount;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = triangles[triangle];
    NiPoint3 center(vertices[t.vertices[0]]);
    center += vertices[t.vertices[1]];
    center += vertices[t.vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach(this, visitor) == 1;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float radius;
  char agentData[0x94];
  CombatPathingSearchArea *area;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct BlockedEdges {
  char requestState[0x60];
  BlockedEdgeList list;
};
struct SearchProgress {
  char state[0x2f];
  unsigned char flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  SearchProgress *progress;
  char searchData[0x48];
  BlockedEdges *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatPathingGoalPolicy {
protected:
  CombatNavmeshSearch *pSearch;
};
class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy {
  unsigned hActor;
  void *spLOSGridMap;
  NiPoint3 WanderLocation;
  void *spLOSMap;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float DAT_1437240f8;
extern const float DAT_142c4caf0;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
struct BSScrapArrayAllocator {
  void *heap, *data;
  unsigned capacity;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *DAT_142c49db8[], *DAT_142c6ca70[], *DAT_142c496c8[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {DAT_142c49db8, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {DAT_142c6ca70, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = DAT_142c496c8;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_6(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411b1d90
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,
                          CombatPathingSearchPolicyStandard>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1)) {
    const PathTriangle &parent = source.parent ? source.parent->location.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->list.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float lengthSq = delta.dot(delta);
      float projection = (source.location.position - point).dot(delta) /
                         (lengthSq > DAT_142c4caf0 ? lengthSq : DAT_142c4caf0);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.mesh->GetCenter(dest.triangle) - point) * DAT_1437240f8;
      if (spRequest->area &&
          !spRequest->area->Contains(point, spRequest->radius))
        continue;
      BSTArray_Add(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.mesh, dest.triangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_6(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace f4m_1411b1d90

// @f4 0x1411b3b30
// CombatPathingGoalPolicySearch::IsGoal   combatbehaviorsearch.cpp:253
namespace f4m_1411b3b40 {
struct SearchPoint {
  float x, y, z;
  SearchPoint() {}
  SearchPoint(const SearchPoint &p) : x(p.x), y(p.y), z(p.z) {}
  SearchPoint &operator+=(const SearchPoint &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  SearchPoint &operator*=(float v) {
    x *= v;
    y *= v;
    z *= v;
    return *this;
  }
  SearchPoint &operator=(const SearchPoint &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  float distanceSquared(const SearchPoint &rhs) const {
    float dx = x - rhs.x, dy = y - rhs.y, dz = z - rhs.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct SearchFace {
  unsigned short vertices[3];
  char topology[18];
};
struct SearchMesh {
  virtual ~SearchMesh();
  virtual unsigned GetID() const = 0;
  char meshData[8];
  SearchPoint *vertices;
  char vertexData[0x10];
  SearchFace *faces;
  const SearchPoint &vertex(const SearchFace &face, unsigned corner) const {
    return vertices[face.vertices[corner]];
  }
};
struct SearchVisit {
  SearchMesh *mesh;
  unsigned short face;
  char faceData[6];
  SearchPoint position;
  float score, cost;
};
struct AgentInfo {
  char data[0xc0];
  float radius;
  char pathData[0x7c];
  unsigned handle;
};
struct SearchContext {
  char data[0x170];
  AgentInfo *agent;
  char nodeData[0x48];
  void *goal;
};
struct NavigationQuery;
struct SearchPolicy {
  SearchContext *context;
  char policyData[0x10];
  SearchPoint *points;
  unsigned capacity, allocation, count;
  char resultData[0x10];
  SearchPoint center;
  NavigationQuery *query;
};
struct ThreatManager;
extern ThreatManager *DAT_1458d3478;
extern float DAT_143723be8;
extern unsigned char BSPathingLOSMap_GetAt(NavigationQuery *, unsigned, unsigned short);
extern float CombatPathingRequest_GetSpeed(AgentInfo *);
extern bool CombatThreatMap_CheckLocationForThreats(ThreatManager *, const unsigned &,
                          const SearchPoint &, float, float);
enum VisitResult { Reject, Continue, Finish };
VisitResult CombatPathingGoalPolicySearch_IsGoal(SearchPolicy *search, const SearchVisit &visit) {
  VisitResult result = Reject;
  NavigationQuery *query = search->query;
  if (BSPathingLOSMap_GetAt(query, visit.mesh->GetID(), visit.face) & 128) {
    ThreatManager *manager = DAT_1458d3478;
    float cost = visit.cost;
    AgentInfo *agent = search->context->agent;
    float radius = agent->radius;
    unsigned handle = agent->handle;
    float arrival = cost / CombatPathingRequest_GetSpeed(agent);
    if (!CombatThreatMap_CheckLocationForThreats(manager, handle, visit.position, radius, arrival)) {
      float range = DAT_143723be8;
      result = Continue;
      unsigned count = search->count;
      for (unsigned i = 0; i < count && result == Continue; ++i) {
        result =
            (visit.position.distanceSquared(search->points[i]) < range * range)
                ? (search->context->goal ? Reject : Finish)
                : Continue;
      }
      if (result != Reject) {
        const SearchFace &face = visit.mesh->faces[visit.face];
        SearchPoint mid = visit.mesh->vertex(face, 0);
        mid += visit.mesh->vertex(face, 1);
        mid += visit.mesh->vertex(face, 2);
        mid *= 0.333333f;
        search->center = mid;
      }
    }
  }
  return result;
}
}   // namespace f4m_1411b3b40

// @f4 0x1411b3ed0
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::IsGoalNode   combatpathbuilder.inl:465
namespace f4m_1411b3ee0 {
// CombatNavmeshSearchT_IsGoalNode: 201 bytes, ?$CombatNavmeshSearchT@VCombatPathingGoalPolicyInvestigateLocation@@V?$CombatPathingSearchPolicyTunnel@VCombatPathingSearchPolicyStandard@@, virtual function slot 2.
// Real name (PC_PDB_2019): CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::IsGoalNode
// Declaration: virtual bool CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::IsGoalNode(AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> const* apNode)
// Decorated: ?IsGoalNode@?$CombatNavmeshSearchT@VCombatPathingGoalPolicyInvestigateLocation@@V?$CombatPathingSearchPolicyTunnel@VCombatPathingSearchPolicyStandard@@@@@@MEAA_NPEBV?$AStarNode@VCombatNavmeshSearchNode@@UBSFastNavmeshEdgeHandle@@@@@Z
// Original source file: Game/AI/Combat/CombatBehaviorSearch.cpp



// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;
extern float DAT_143723ca8;   // heuristic used for nodes without cover

class CombatNavmeshSearchNode
{
public:
    char pad0[0x24];
    unsigned short iCoverIndex;      // 0xFFFF when the node has no cover
    char cHeuristicUpdates;
};

template <class NODE, class EDGE>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;
};

template <class NODE, class EDGE>
class AStarQueue
{
public:
    void AddNode(AStarNode<NODE, EDGE>* apNode);
};

template <class NODE, class EDGE, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void BuildPathStart();

    char pad8[0x60];
    AStarQueue<NODE, EDGE> OpenQueue;            // 68
    char pad69[0xaf];
    AStarNode<NODE, EDGE>* pCurrentNode;         // 118
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);

public:
    char pad120[0xa0];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pGoalNode;   // 1C0
    char pad1c8[0x8];
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE,
        RESULT_GOAL,
        RESULT_PARTIAL_GOAL,
        RESULT_UPDATE_HEURISTIC,
        RESULT_CONTINUE,
        RESULT_WAYPOINT
    };
};

class CombatPathingGoalPolicyFindCover
{
public:
    float GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const;
    char pad0[0x40];
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const
    {
        if (arNode.iCoverIndex == 0xFFFF)
            return DAT_143723ca8;
        return GetGoalHeuristic(arNode);
    }
};

class CombatPathingSearchPolicyStandard
{
};

template <class BASE>
class CombatPathingSearchPolicyTunnel : public BASE
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};


// src: PC_PDB_2019 0x1411b3ee0
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
{
    CombatPathingGoalPolicy::RESULT eResult = IsGoal(apNode->NodeData);
    if (eResult == CombatPathingGoalPolicy::RESULT_WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_PARTIAL_GOAL)
    {
        pGoalNode = apNode;
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_UPDATE_HEURISTIC)
    {
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNode = pCurrentNode;
        CombatNavmeshSearchNode& rData = pNode->NodeData;
        float fHeuristic = GetHeuristic(rData);
        if (fHeuristic < FLT_MAX)
        {
            pNode->fHeuristic = fHeuristic;
            ++rData.cHeuristicUpdates;
            OpenQueue.AddNode(pNode);
        }
    }
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace f4m_1411b3ee0

// @f4 0x1411b3fa0
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::IsGoalNode   combatpathbuilder.inl:465
namespace f4m_1411b3fb0 {
// src: PC_PDB_2019 0x1411b3fb0
extern "C" float DAT_143723ca8;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* p;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& arRhs) : x(arRhs.x), y(arRhs.y), z(arRhs.z) {}
};

template <class T>
class CombatFlagsT {
public:
    T Flags;
    CombatFlagsT() : Flags(0) {}
    __forceinline void Set(T aFlag, bool abVal) {
        if (abVal) {
            Flags |= aFlag;
        } else {
            Flags &= ~aFlag;
        }
    }
};

class BSFastNavmesh {
public:
    virtual ~BSFastNavmesh();
    virtual uint32_t GetID() const;
};

struct BSFastNavmeshTriHandle {
    const BSFastNavmesh* pNavmesh;
    uint16_t usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arRhs)
        : pNavmesh(arRhs.pNavmesh), usTriangle(arRhs.usTriangle) {}

    __forceinline uint32_t GetKey() const {
        return (pNavmesh->GetID() << 16) | usTriangle;
    }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;

    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arRhs)
        : BSFastNavmeshTriHandle(arRhs), Location(arRhs.Location) {}
};

struct BSFastNavmeshEdgeHandle {
    uint64_t uiEdgeData[3];
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    CombatFlagsT<char> Flags;

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLoc)
        : BSFastNavmeshTriLocation(arLoc), fDistance(0.0f), usUserData(0), ucGoalIndex(0) {}
};

template <class NodeT, class LinkT>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    NodeT NodeData;
    LinkT ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class NodeT, class LinkT>
class AStarQueue {
public:
    uint64_t aQueueFields[21];
    void AddNode(AStarNode<NodeT, LinkT>* apNode);
};

class AStarSearchBase {
public:
    uint64_t uiBaseState;
};

template <class NodeT, class LinkT, int N>
class AStarSearch : public AStarSearchBase {
public:
    typedef AStarNode<NodeT, LinkT> StarNode;
    virtual ~AStarSearch();
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);

    uint64_t aHeapAndMap[11];
    AStarQueue<NodeT, LinkT> SearchQueue;
    StarNode* pBestNodeSoFar;
    StarNode* pLastSearchedNode;
    StarNode* pStartAStarNode;
    uint64_t aTimersAndConn[7];
    bool bIsRunningInTasklet;

    StarNode* AddNode(uint64_t auiKey, const NodeT& arNodeData, float afCost, float afHeuristic);
    void BuildPathStart();
};

class CombatPathingSearchArea {
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class BSPathingActorAttributes {
public:
    float fRadius;
    float fHeight;
    float fFloatHeight;
    void* pLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    uint64_t aReqPrefix[23];
    BSPathingActorAttributes ActorAttributes;
    uint64_t aReqSuffix[12];
};

class CombatPathingRequest : public BSPathingRequest {
public:
    uint32_t hActor;
    int32_t Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    void* pUpdatingPath;
};

class CombatPathBuilder;

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest> spRequest;
    uint64_t aArrays[9];
    const StarNode* pAlternateGoalNode;
    uint32_t eState;

protected:
    StarNode* AddWaypoint(const StarNode* apNode);
};

class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

class CombatPathingSearchPolicyCovered : public CombatPathingSearchPolicyStandard {
public:
    uint64_t aCovFields[2];
};

class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard {
public:
    uint64_t aChgFields[2];
};

class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
    uint64_t uiFlankField;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    bool bTunneled;
};

class CombatPathingGoalPolicy {
public:
    enum RESULT {
        RESULT_NONE = 0,
        RESULT_GOAL = 1,
        RESULT_ALTERNATE = 2,
        RESULT_RETRY = 3,
        RESULT_SKIP = 4,
        RESULT_WAYPOINT = 5
    };
    CombatNavmeshSearch* pSearch;
    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = 3.402823466e+38f;
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatCoverSearch;

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    NiPointer<CombatCoverSearch> spCoverSearch;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover {};

class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover {
public:
    float fThreatHeading;

    bool CheckAngle(const NiPoint3& arLocation) const;
    __forceinline RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const {
        if (arNode.ucGoalIndex != 1 && !CheckAngle(arNode.Location)) {
            return RESULT_NONE;
        }
        return CombatPathingGoalPolicyFindCover::IsGoal(arNode);
    }
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover {
public:
    uint64_t aGoalLocation[5];
    float fLOSDistance;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = (arNode.usUserData == 0xFFFF)
                      ? DAT_143723ca8
                      : CombatPathingGoalPolicyFindCover::GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
public:
    uint64_t aRetreatFields[9];
    float GetHeuristic(const CombatNavmeshSearchNode& arNode);
};

class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat {};

class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy {
public:
    NiPoint3 Location;
    bool bValid;
};

class CombatPathingGoalPolicyFindAttackLocation : public CombatPathingGoalPolicy {
public:
    uint64_t aAttackFields[18];

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode);

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float d = pSearch->pLastSearchedNode->fHeuristic;
        float h = (d > 0.0f) ? (d * 2.0f + 1024.0f) : 0.0f;
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

struct CombatTargetLocationSearch {
    uint64_t aPrefix[13];
    uint32_t eState;
    uint32_t uiGoalLocationIndex;
    uint64_t uiLock;
};

struct CombatDirectionalSearchData {
    uint64_t aPrefix[11];
    uint32_t uiGoalIndex;
};

class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicy {
public:
    uint64_t aStdFields[4];
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;

    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

class CombatChargingSearchData : public CombatDirectionalSearchData {};
class CombatFlankingSearchData : public CombatDirectionalSearchData {};

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatChargingSearchData> spSearchData;
    __forceinline RESULT IsGoal(const CombatNavmeshSearchNode& arNode) {
        RESULT res = RESULT_NONE;
        if (spTargetLocationSearch.m_pObject) {
            if (spTargetLocationSearch.m_pObject->eState != 3) {
                return RESULT_NONE;
            }
            res = RESULT_GOAL;
        } else {
            res = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? RESULT_GOAL : RESULT_NONE;
        }
        if (res == RESULT_GOAL) {
            spSearchData.m_pObject->uiGoalIndex = static_cast<uint32_t>(pSearch->pLastSearchedNode->iKey) & 0xFU;
        }
        return res;
    }
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatFlankingSearchData> spSearchData;
    __forceinline RESULT IsGoal(const CombatNavmeshSearchNode& arNode) {
        RESULT res = RESULT_NONE;
        if (spTargetLocationSearch.m_pObject) {
            if (spTargetLocationSearch.m_pObject->eState != 3) {
                return RESULT_NONE;
            }
            res = RESULT_GOAL;
        } else {
            res = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? RESULT_GOAL : RESULT_NONE;
        }
        if (res == RESULT_GOAL) {
            spSearchData.m_pObject->uiGoalIndex = static_cast<uint32_t>(pSearch->pLastSearchedNode->iKey) & 0xFU;
        }
        return res;
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);
};

template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::IsGoalNode(
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode) {
    CombatPathingGoalPolicy::RESULT res = CombatPathingGoalPolicyInvestigateLocation::IsGoal(apNode->NodeData);
    if (res == CombatPathingGoalPolicy::RESULT_WAYPOINT) {
        AddWaypoint(apNode);
        BuildPathStart();
    } else if (res == CombatPathingGoalPolicy::RESULT_ALTERNATE) {
        pAlternateGoalNode = apNode;
    } else if (res == CombatPathingGoalPolicy::RESULT_RETRY) {
        StarNode* pLast = pLastSearchedNode;
        if (CombatPathingGoalPolicyInvestigateLocation::RetryGoal(pLast->NodeData, pLast->fHeuristic)) {
            SearchQueue.AddNode(pLast);
        }
    }
    return res == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace f4m_1411b3fb0

// @f4 0x1411b8500
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::Search   combattunnelpath.inl:103
namespace f4m_1411b8510 {
extern "C" {
int CombatNavmeshSearchT_Search(void* self);
}

struct _1411b8510_Vec3 {
    float x;
    float y;
    float z;
    _1411b8510_Vec3& operator+=(const _1411b8510_Vec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct _1411b8510_Tri {
    uint16_t idx[3];
    uint16_t pad[9];
};

struct _1411b8510_Mesh {
    uint8_t pad00[0x10];
    _1411b8510_Vec3* verts;
    uint8_t pad18[0x10];
    _1411b8510_Tri* tris;
};

struct _1411b8510_Item40 {
    _1411b8510_Mesh* mesh;
    uint16_t triIdx;
    uint16_t pad0a;
    uint32_t pad0c;
    _1411b8510_Vec3 pos;
    float f1c;
    float f20;
    uint16_t u24;
    uint8_t b26;
    uint8_t b27;
};

struct _1411b8510_Item24 {
    _1411b8510_Mesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t u10;
    uint32_t pad14;
};

template <class T>
struct _1411b8510_Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void BSTArray_Insert(_1411b8510_Array<_1411b8510_Item40>* arr, uint32_t idx, const _1411b8510_Item40* item);
void BSTArray_Insert_2(_1411b8510_Array<_1411b8510_Item24>* arr, uint32_t idx, const _1411b8510_Item24* item);
void BSTArray_Add_2(void* arr1a8, _1411b8510_Item40* item);
}

struct CombatPathingGoalPolicyInvestigateLocation_1411b8510 {};
struct CombatPathingSearchPolicyStandard_1411b8510 {};
template <class T0, class T1>
struct CombatNavmeshSearchTunnel_1411b8510 {
    uint8_t pad000[0x178];
    _1411b8510_Array<_1411b8510_Item40> a178;
    _1411b8510_Array<_1411b8510_Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x6c];
    uint8_t flag;
    int UpdateSearchTunnel_1411b8510();
};

static inline uint32_t _1411b8510_Find(_1411b8510_Array<_1411b8510_Item24>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel_1411b8510<T0, T1>::UpdateSearchTunnel_1411b8510() {
    int ret = CombatNavmeshSearchT_Search(this);
    if (this->flag) {
        _1411b8510_Array<_1411b8510_Item24>* p190 = &this->a190;
        _1411b8510_Array<_1411b8510_Item40>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = _1411b8510_Find(p190, 0xffff);
        if (idx < (uint32_t)-1) {
            _1411b8510_Item40* arr = p178->data_ptr();
            _1411b8510_Mesh* mesh = arr[idx].mesh;
            const _1411b8510_Tri& tri = mesh->tris[arr[idx].triIdx];
            const _1411b8510_Vec3* verts = mesh->verts;
            _1411b8510_Vec3 s = verts[tri.idx[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.idx[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].pos.x != cx || arr[0].pos.y != cy || arr[0].pos.z != cz)) {
                {
                    _1411b8510_Item40 tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.triIdx = arr[0].triIdx;
                    tmp.pos = arr[0].pos;
                    tmp.f20 = arr[0].f20;
                    tmp.u24 = arr[0].u24;
                    tmp.b26 = arr[0].b26;
                    tmp.b27 = arr[0].b27;
                    BSTArray_Insert(p178, 0, &tmp);
                }
                {
                    _1411b8510_Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.u10 = 0xffff;
                    BSTArray_Insert_2(p190, 0, &tmp2);
                }
                BSTArray_Add_2(p1a8, p178->data_ptr());
                idx = 1;
            }
            _1411b8510_Item40* elem = &p178->data_ptr()[idx];
            elem->pos.x = cx;
            elem->pos.y = cy;
            elem->pos.z = cz;
            BSTArray_Add_2(p1a8, elem);
        }
    }
    return ret;
}

template int CombatNavmeshSearchTunnel_1411b8510<CombatPathingGoalPolicyInvestigateLocation_1411b8510, CombatPathingSearchPolicyStandard_1411b8510>::UpdateSearchTunnel_1411b8510();
}   // namespace f4m_1411b8510

// @f4 0x1411b8750
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyStandard>::Search   combattunnelpath.inl:103
namespace f4m_1411b8760 {
extern "C" {
int CombatNavmeshSearchT_Search_2(void* self);
}

struct _1411b8760_Vec3 {
    float x;
    float y;
    float z;
    _1411b8760_Vec3& operator+=(const _1411b8760_Vec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct _1411b8760_Tri {
    uint16_t idx[3];
    uint16_t pad[9];
};

struct _1411b8760_Mesh {
    uint8_t pad00[0x10];
    _1411b8760_Vec3* verts;
    uint8_t pad18[0x10];
    _1411b8760_Tri* tris;
};

struct _1411b8760_Item40 {
    _1411b8760_Mesh* mesh;
    uint16_t triIdx;
    uint16_t pad0a;
    uint32_t pad0c;
    _1411b8760_Vec3 pos;
    float f1c;
    float f20;
    uint16_t u24;
    uint8_t b26;
    uint8_t b27;
};

struct _1411b8760_Item24 {
    _1411b8760_Mesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t u10;
    uint32_t pad14;
};

template <class T>
struct _1411b8760_Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void BSTArray_Insert(_1411b8760_Array<_1411b8760_Item40>* arr, uint32_t idx, const _1411b8760_Item40* item);
void BSTArray_Insert_2(_1411b8760_Array<_1411b8760_Item24>* arr, uint32_t idx, const _1411b8760_Item24* item);
void BSTArray_Add_2(void* arr1a8, _1411b8760_Item40* item);
}

struct CombatPathingGoalPolicySearch_1411b8760 {};
struct CombatPathingSearchPolicyStandard_1411b8760 {};
template <class T0, class T1>
struct CombatNavmeshSearchTunnel_1411b8760 {
    uint8_t pad000[0x178];
    _1411b8760_Array<_1411b8760_Item40> a178;
    _1411b8760_Array<_1411b8760_Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x7c];
    uint8_t flag;
    int UpdateSearchTunnel_1411b8760();
};

static inline uint32_t _1411b8760_Find(_1411b8760_Array<_1411b8760_Item24>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel_1411b8760<T0, T1>::UpdateSearchTunnel_1411b8760() {
    int ret = CombatNavmeshSearchT_Search_2(this);
    if (this->flag) {
        _1411b8760_Array<_1411b8760_Item24>* p190 = &this->a190;
        _1411b8760_Array<_1411b8760_Item40>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = _1411b8760_Find(p190, 0xffff);
        if (idx < (uint32_t)-1) {
            _1411b8760_Item40* arr = p178->data_ptr();
            _1411b8760_Mesh* mesh = arr[idx].mesh;
            const _1411b8760_Tri& tri = mesh->tris[arr[idx].triIdx];
            const _1411b8760_Vec3* verts = mesh->verts;
            _1411b8760_Vec3 s = verts[tri.idx[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.idx[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].pos.x != cx || arr[0].pos.y != cy || arr[0].pos.z != cz)) {
                {
                    _1411b8760_Item40 tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.triIdx = arr[0].triIdx;
                    tmp.pos = arr[0].pos;
                    tmp.f20 = arr[0].f20;
                    tmp.u24 = arr[0].u24;
                    tmp.b26 = arr[0].b26;
                    tmp.b27 = arr[0].b27;
                    BSTArray_Insert(p178, 0, &tmp);
                }
                {
                    _1411b8760_Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.u10 = 0xffff;
                    BSTArray_Insert_2(p190, 0, &tmp2);
                }
                BSTArray_Add_2(p1a8, p178->data_ptr());
                idx = 1;
            }
            _1411b8760_Item40* elem = &p178->data_ptr()[idx];
            elem->pos.x = cx;
            elem->pos.y = cy;
            elem->pos.z = cz;
            BSTArray_Add_2(p1a8, elem);
        }
    }
    return ret;
}

template int CombatNavmeshSearchTunnel_1411b8760<CombatPathingGoalPolicySearch_1411b8760, CombatPathingSearchPolicyStandard_1411b8760>::UpdateSearchTunnel_1411b8760();
}   // namespace f4m_1411b8760

// @f4 0x1411b89a0
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>::Search   combattunnelpath.inl:103
namespace f4m_1411b89b0 {
extern "C" {
int CombatNavmeshSearchT_Search_3(void* self);
}

struct _1411b89b0_Vec3 {
    float x;
    float y;
    float z;
    _1411b89b0_Vec3& operator+=(const _1411b89b0_Vec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct _1411b89b0_Tri {
    uint16_t idx[3];
    uint16_t pad[9];
};

struct _1411b89b0_Mesh {
    uint8_t pad00[0x10];
    _1411b89b0_Vec3* verts;
    uint8_t pad18[0x10];
    _1411b89b0_Tri* tris;
};

struct _1411b89b0_Item40 {
    _1411b89b0_Mesh* mesh;
    uint16_t triIdx;
    uint16_t pad0a;
    uint32_t pad0c;
    _1411b89b0_Vec3 pos;
    float f1c;
    float f20;
    uint16_t u24;
    uint8_t b26;
    uint8_t b27;
};

struct _1411b89b0_Item24 {
    _1411b89b0_Mesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t u10;
    uint32_t pad14;
};

template <class T>
struct _1411b89b0_Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void BSTArray_Insert(_1411b89b0_Array<_1411b89b0_Item40>* arr, uint32_t idx, const _1411b89b0_Item40* item);
void BSTArray_Insert_2(_1411b89b0_Array<_1411b89b0_Item24>* arr, uint32_t idx, const _1411b89b0_Item24* item);
void BSTArray_Add_2(void* arr1a8, _1411b89b0_Item40* item);
}

struct CombatPathingGoalPolicySearchWander_1411b89b0 {};
struct CombatPathingSearchPolicyStandard_1411b89b0 {};
template <class T0, class T1>
struct CombatNavmeshSearchTunnel_1411b89b0 {
    uint8_t pad000[0x178];
    _1411b89b0_Array<_1411b89b0_Item40> a178;
    _1411b89b0_Array<_1411b89b0_Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x5c];
    uint8_t flag;
    int UpdateSearchTunnel_1411b89b0();
};

static inline uint32_t _1411b89b0_Find(_1411b89b0_Array<_1411b89b0_Item24>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel_1411b89b0<T0, T1>::UpdateSearchTunnel_1411b89b0() {
    int ret = CombatNavmeshSearchT_Search_3(this);
    if (this->flag) {
        _1411b89b0_Array<_1411b89b0_Item24>* p190 = &this->a190;
        _1411b89b0_Array<_1411b89b0_Item40>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = _1411b89b0_Find(p190, 0xffff);
        if (idx < (uint32_t)-1) {
            _1411b89b0_Item40* arr = p178->data_ptr();
            _1411b89b0_Mesh* mesh = arr[idx].mesh;
            const _1411b89b0_Tri& tri = mesh->tris[arr[idx].triIdx];
            const _1411b89b0_Vec3* verts = mesh->verts;
            _1411b89b0_Vec3 s = verts[tri.idx[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.idx[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].pos.x != cx || arr[0].pos.y != cy || arr[0].pos.z != cz)) {
                {
                    _1411b89b0_Item40 tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.triIdx = arr[0].triIdx;
                    tmp.pos = arr[0].pos;
                    tmp.f20 = arr[0].f20;
                    tmp.u24 = arr[0].u24;
                    tmp.b26 = arr[0].b26;
                    tmp.b27 = arr[0].b27;
                    BSTArray_Insert(p178, 0, &tmp);
                }
                {
                    _1411b89b0_Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.u10 = 0xffff;
                    BSTArray_Insert_2(p190, 0, &tmp2);
                }
                BSTArray_Add_2(p1a8, p178->data_ptr());
                idx = 1;
            }
            _1411b89b0_Item40* elem = &p178->data_ptr()[idx];
            elem->pos.x = cx;
            elem->pos.y = cy;
            elem->pos.z = cz;
            BSTArray_Add_2(p1a8, elem);
        }
    }
    return ret;
}

template int CombatNavmeshSearchTunnel_1411b89b0<CombatPathingGoalPolicySearchWander_1411b89b0, CombatPathingSearchPolicyStandard_1411b89b0>::UpdateSearchTunnel_1411b89b0();
}   // namespace f4m_1411b89b0
