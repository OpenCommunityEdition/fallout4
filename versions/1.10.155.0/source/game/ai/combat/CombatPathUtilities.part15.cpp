#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>
#include "BSPathingLocation.h"
#include <cstddef>
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <type_traits>
#include <cstdint>
#include <emmintrin.h>
#include <math.h>

// @f4 0x1411f7910
// CombatPathUtilities::CreatePath   combatpathutilities.cpp:115
namespace f4m_1411f7920 {
class TESForm;
class CombatPath;

// src: PDB 1.10.155
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}

    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z)
    {
    }

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }
};

// src: PDB 1.10.155
template <class T>
struct CombatFlagsT
{
    T Flags;
};

// src: PDB 1.10.155
struct BGSWorldLocation
{
    NiPoint3 Point;
    TESForm* pSpace;
};

// src: PDB 1.10.155
struct CombatPathDestinationLocation
{
    BGSWorldLocation Destination;
    float fRadius;
};

// src: PDB 1.10.155
struct ActorState
{
    void* pVfTable;
    unsigned int uiMovementFlags;  // bit 14..16: nFlyState
};

// src: PDB 1.10.155
struct Actor
{
    char cBase[0x128];
    ActorState State;
};

// src: PDB 1.10.155
struct CombatPathUtilities
{
    static CombatPath* CreatePath(Actor* apActor, NiPoint3 const& arDestination, float afRadius,
                                  CombatFlagsT<__int64> aParameters);
};

TESForm* TESObjectREFR_GetSpace(Actor* apActor);
CombatPath* CombatPathUtilities_CreateCombatPath(Actor* apActor, CombatPathDestinationLocation const& arDestination,
                          CombatFlagsT<__int64> aParameters);
CombatPath* CombatPathUtilities_CreateCombatPath_2(Actor* apActor, CombatPathDestinationLocation const& arDestination,
                          CombatFlagsT<__int64> aParameters);

// src: PC_PDB_2019 0x1411f7920
CombatPath* CombatPathUtilities::CreatePath(Actor* apActor, NiPoint3 const& arDestination, float afRadius,
                                            CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationLocation destination;
    destination.Destination.pSpace = TESObjectREFR_GetSpace(apActor);
    NiPoint3 point = arDestination;
    destination.Destination.Point = point;
    destination.fRadius = afRadius;

    unsigned int flyState = (apActor->State.uiMovementFlags >> 14) & 7;
    if (flyState == 0 || flyState == 5)
        return CombatPathUtilities_CreateCombatPath_2(apActor, destination, aParameters);
    return CombatPathUtilities_CreateCombatPath(apActor, destination, aParameters);
}
}   // namespace f4m_1411f7920

// @f4 0x1411f79c0
// CombatPathUtilities::CreatePath   combatpathutilities.cpp:127
namespace f4m_1411f79d0 {
struct PosBlock {
    float x;
    float y;
    float z;
    uint64_t extra;
    float w;
};

struct KindHolder {
    char pad[0x130];
    uint32_t flags;
    void CombatPathUtilities_CreateCombatPath(const PosBlock* v, void* p);
    void CombatPathUtilities_CreateCombatPath_2(const PosBlock* v, void* p);
    void CombatPathUtilities_CreatePath(const PosBlock* in, float w, void* p);
};

static inline bool KindIsSpecial(uint32_t f) {
    uint32_t k = (f >> 14) & 7;
    return k == 0 || k == 5;
}

void KindHolder::CombatPathUtilities_CreatePath(const PosBlock* in, float w, void* p)
{
    PosBlock v;
    v.x = in->x;
    v.y = in->y;
    v.z = in->z;
    v.extra = in->extra;
    v.w = w;
    if (KindIsSpecial(flags)) {
        CombatPathUtilities_CreateCombatPath_2(&v, p);
    } else {
        CombatPathUtilities_CreateCombatPath(&v, p);
    }
}
}   // namespace f4m_1411f79d0

// @f4 0x1411f7a30
// CombatPathUtilities::CreatePath   combatpathutilities.cpp:140
namespace f4m_1411f7a40 {
// Builds a request from the resolved location of a_target and a_value, then passes it to the handler that fits the
// object's current state (states 0 and 5 take CombatPathUtilities_CreateCombatPath_2, the others CombatPathUtilities_CreateCombatPath).

struct ResolvedLocation
{
	float x;         // 00
	float y;         // 04
	float z;         // 08
	uint32_t unk0C;  // 0C
	uint64_t unk10;  // 10
};

void BGSWorldLocation_ctor(ResolvedLocation* a_out, void* a_target);

struct LocationRequest
{
	float x;         // 00
	float y;         // 04
	float z;         // 08
	uint32_t unk0C;  // 0C
	uint64_t unk10;  // 10
	float value;     // 18
};

struct RequestContext
{
	void* data;  // 00
};

struct StateOwner
{
	void CombatPathUtilities_CreateCombatPath(LocationRequest* a_request, RequestContext a_context);
	void CombatPathUtilities_CreateCombatPath_2(LocationRequest* a_request, RequestContext a_context);
	void CombatPathUtilities_CreatePath_2(void* a_target, float a_value, RequestContext a_context);

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint32_t flags;   // 130
};

void StateOwner::CombatPathUtilities_CreatePath_2(void* a_target, float a_value, RequestContext a_context)
{
	ResolvedLocation location;
	BGSWorldLocation_ctor(&location, a_target);
	LocationRequest request;
	request.x = location.x;
	request.y = location.y;
	request.z = location.z;
	request.unk10 = location.unk10;
	request.value = a_value;

	uint32_t state = (flags >> 14) & 7;
	if (state == 0 || state == 5)
		CombatPathUtilities_CreateCombatPath_2(&request, a_context);
	else
		CombatPathUtilities_CreateCombatPath(&request, a_context);
}
}   // namespace f4m_1411f7a40

// @f4 0x1411f7ae0
// CombatPathUtilities::CreatePath   combatpathutilities.cpp:152
namespace f4m_1411f7af0 {
struct MoveRequest {
    uint8_t unk00[0x40];
};

struct MoveTarget {
    void* object;
};

void CombatPathDestinationRef_ctor(MoveRequest* request, void* a, void* b, MoveTarget target);

struct MoveController {
    void CombatPathUtilities_CreatePath_3(void* a, void* b, MoveTarget target);
    void CombatPathUtilities_CreateCombatPath_3(MoveRequest* request, MoveTarget target);
    void CombatPathUtilities_CreateCombatPath_4(MoveRequest* request, MoveTarget target);

    uint8_t unk000[0x130];
    uint32_t flags;
};

// Builds a request and starts it with the handler for the current state.
void MoveController::CombatPathUtilities_CreatePath_3(void* a, void* b, MoveTarget target) {
    MoveRequest request;
    CombatPathDestinationRef_ctor(&request, a, b, target);
    uint32_t state = (flags >> 14) & 7;
    if (state == 0 || state == 5) {
        CombatPathUtilities_CreateCombatPath_4(&request, target);
    } else {
        CombatPathUtilities_CreateCombatPath_3(&request, target);
    }
}
}   // namespace f4m_1411f7af0

// @f4 0x1411f7b50
// CombatPathUtilities::CreatePath   combatpathutilities.cpp:165
namespace f4m_1411f7b60 {
// src: PC_PDB_2019 0x1411f7b60
template <class T> class CombatFlagsT
{
public:
    T iFlags;
};

class ActorState
{
public:
    unsigned int GetFlyState() const { return (uFlags1 >> 14) & 7; }
    void* vtbl;
    unsigned int uFlags1; // 0x08
};

class Actor
{
public:
    bool IsFlying() const
    {
        unsigned int s = state.GetFlyState();
        return s != 0 && s != 5;
    }
    char pad[0x128];
    ActorState state; // 0x128
};

class CombatPath;

class CombatPathDestinationActor
{
public:
    CombatPathDestinationActor(Actor* apActor, float afRadius);
    char data[0x40];
};

class CombatPathRequestStandard;
class CombatPathRequestFlight;

class CombatPathUtilities
{
public:
    static CombatPath* CreatePath(Actor* apActor, Actor* apTarget, float afRadius, CombatFlagsT<__int64> aParameters);
protected:
    template <class REQUEST, class DESTINATION>
    static CombatPath* CreateCombatPath(Actor* apActor, const DESTINATION& arDestination, CombatFlagsT<__int64> aParameters);
};

CombatPath* CombatPathUtilities::CreatePath(Actor* apActor, Actor* apTarget, float afRadius, CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationActor actorDestination(apTarget, afRadius);
    if (apActor->IsFlying())
        return CreateCombatPath<CombatPathRequestFlight>(apActor, actorDestination, aParameters);
    return CreateCombatPath<CombatPathRequestStandard>(apActor, actorDestination, aParameters);
}
}   // namespace f4m_1411f7b60

// @f4 0x1411f7e30
// CombatPathUtilities::CreatePath   combatpathutilities.cpp:212
namespace f4m_1411f7e40 {
class Actor;
class TESForm;
class CombatPath;

extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self) throw();

template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;
};

class BGSWorldLocation {
public:
  BGSWorldLocation() {}
  BGSWorldLocation(const BGSWorldLocation &aRhs) : pSpace(aRhs.pSpace) {
    Point.x = aRhs.Point.x;
    Point.y = aRhs.Point.y;
    Point.z = aRhs.Point.z;
  }
  NiPoint3 Point;
  TESForm *pSpace;
};

template <class T, class Allocator> class BSTArray;
extern void BSTArray_ctor(void *self, const void *apRhs) throw();
template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator,
                                           public BSTArrayBase {
public:
  BSTArray(const BSTArray<T, BSScrapArrayAllocator> &aRhs) throw() {
    BSTArray_ctor(this, &aRhs);
  }
  ~BSTArray() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};
template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator,
                                           public BSTArrayBase {
public:
  const T &operator[](unsigned int i) const { return ((const T *)data)[i]; }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

template <class T> class CombatFlagsT {
public:
  void SetFlag(T aFlag) { Flags |= aFlag; }
  T Flags;
};

class CombatPathDestinationLocation {
public:
  CombatPathDestinationLocation(const BGSWorldLocation &arLocation, float afRadius)
      : Location(arLocation), fRadius(afRadius) {}
  CombatPathDestinationLocation(const BSTTuple<BGSWorldLocation, float> &arEntry) {
    Location.Point.x = arEntry.first.Point.x;
    Location.Point.y = arEntry.first.Point.y;
    Location.Point.z = arEntry.first.Point.z;
    Location.pSpace = arEntry.first.pSpace;
    fRadius = arEntry.second;
  }
  BGSWorldLocation Location;
  float fRadius;
};
class CombatPathDestinationLocations {
public:
  CombatPathDestinationLocations(
      const BSScrapArray<BSTTuple<BGSWorldLocation, float> > &arLocationArray)
      : LocationArray(arLocationArray) {}
  BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>
      LocationArray;
};

class CombatPath {
public:
  virtual ~CombatPath() throw();
  long refCount;
};
class CombatPathRequestFlight;
class CombatPathRequestStandard;
class CombatPathRequestMultiGoal {
public:
  ~CombatPathRequestMultiGoal() throw() {
    CombatPath *p = pPath;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
  CombatPath *pPath;
};
class CombatPathRequestWeightedMultiGoal : public CombatPathRequestMultiGoal {
public:
  CombatPathRequestWeightedMultiGoal(const BSScrapArray<float> &arCostArray) throw();
  BSTArray<float, BSTArrayHeapAllocator> CostArray;
};

class CombatPathUtilities {
public:
  static CombatPath *
  CreatePath(Actor *apActor,
             const BSScrapArray<BSTTuple<BGSWorldLocation, float> > &arLocationArray,
             BSScrapArray<float> &arCostArray,
             CombatFlagsT<__int64> aParameters);

protected:
  static CombatPath *CreatePathToLocation(Actor *apActor, const BSTTuple<BGSWorldLocation, float> &arEntry, CombatFlagsT<__int64> aParameters);
  template <class Request, class Destination>
  static CombatPath *CreateCombatPath(Actor *apActor,
                                      const Destination &arDestination,
                                      CombatFlagsT<__int64> aParameters) throw();
  template <class Request, class Destination>
  static CombatPath *CreateCombatPath(Actor *apActor, const Request &arRequest,
                                      const Destination &arDestination,
                                      CombatFlagsT<__int64> aParameters) throw();
};

class Actor {
public:
  char refData[0x130];
  unsigned moveMode : 14;
  unsigned flyState : 3;
};

__forceinline CombatPath *CombatPathUtilities::CreatePathToLocation(
    Actor *apActor, const BSTTuple<BGSWorldLocation, float> &arEntry,
    CombatFlagsT<__int64> aParameters) {
  aParameters.SetFlag(0x800000);
  CombatPathDestinationLocation Destination(arEntry);
  unsigned eFlyState = apActor->flyState;
  CombatPath *pPath;
  if (eFlyState != 0 && eFlyState != 5)
    pPath = CreateCombatPath<CombatPathRequestFlight>(apActor, Destination,
                                                     aParameters);
  else
    pPath = CreateCombatPath<CombatPathRequestStandard>(apActor, Destination,
                                                       aParameters);
  return pPath;
}

// src: PC_PDB_2019 0x1411f7e40
CombatPath *CombatPathUtilities::CreatePath(
    Actor *apActor,
    const BSScrapArray<BSTTuple<BGSWorldLocation, float> > &arLocationArray,
    BSScrapArray<float> &arCostArray, CombatFlagsT<__int64> aParameters) {
  CombatPath *pPath;
  if (arLocationArray.size == 1) {
    pPath = CreatePathToLocation(apActor, arLocationArray[0], aParameters);
  } else {
    CombatPathDestinationLocations Destination(arLocationArray);
    pPath = CreateCombatPath(apActor,
                             CombatPathRequestWeightedMultiGoal(arCostArray),
                             Destination, aParameters);
  }
  return pPath;
}
}   // namespace f4m_1411f7e40

// @f4 0x1411f7fa0
// CombatPathUtilities::CreatePath   combatpathutilities.cpp:232
namespace f4m_1411f7fb0 {
class Actor;
class TESObjectREFR;
class CombatPath;

extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self) throw();

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;

template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) &
         0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry
    BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

class BSScrapArrayAllocator {
public:
  void *pAllocator;
  void *data;
  unsigned int capacity;
};

template <class T, class Allocator> class BSTArray;
extern void BSTArray_ctor_2(void *self, const void *apRhs) throw();
template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator,
                                           public BSTArrayBase {
public:
  BSTArray(const BSTArray<T, BSScrapArrayAllocator> &aRhs) throw() {
    BSTArray_ctor_2(this, &aRhs);
  }
  ~BSTArray() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};
template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator,
                                           public BSTArrayBase {
public:
  const T &operator[](unsigned int i) const { return ((const T *)data)[i]; }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

template <class T> class CombatFlagsT {
public:
  void SetFlag(T aFlag) { Flags |= aFlag; }
  T Flags;
};

extern const NiPoint3 NiPoint3_ZERO;
extern const float CombatPath_DEFAULT_RADIUS;

struct AITimer {
  AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
  float fStartTime;
  float fTargetTime;
};

class CombatPathLocation {
public:
  CombatPathLocation() : Location(NiPoint3_ZERO), pCell(0), fRadius(CombatPath_DEFAULT_RADIUS) {}
  NiPoint3 Location;
  void *pCell;
  float fRadius;
};

class CombatPathDestinationRef {
public:
  CombatPathDestinationRef() : hRef(0) {}
  CombatPathDestinationRef(TESObjectREFR *apRef, float afRadius) throw();
  virtual void Update() throw();
  CombatPathLocation DestLocation;
  unsigned int hRef;
  AITimer UpdateRefTimer;
};
class CombatPathDestinationRefs : public CombatPathDestinationRef {
public:
  CombatPathDestinationRefs(
      const BSScrapArray<BSTTuple<ObjectRefHandle, float> > &arReferenceArray)
      : ReferenceArray(arReferenceArray) {}
  BSTArray<BSTTuple<ObjectRefHandle, float>, BSTArrayHeapAllocator>
      ReferenceArray;
};

class CombatPath {
public:
  virtual ~CombatPath() throw();
  long refCount;
};
class CombatPathRequestFlight;
class CombatPathRequestStandard;
class CombatPathRequestMultiGoal {
public:
  ~CombatPathRequestMultiGoal() throw() {
    CombatPath *p = pPath;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
  CombatPath *pPath;
};
class CombatPathRequestWeightedMultiGoal : public CombatPathRequestMultiGoal {
public:
  CombatPathRequestWeightedMultiGoal(const BSScrapArray<float> &arCostArray) throw();
  BSTArray<float, BSTArrayHeapAllocator> CostArray;
};

class CombatPathUtilities {
public:
  static CombatPath *
  CreatePath(Actor *apActor,
             const BSScrapArray<BSTTuple<ObjectRefHandle, float> > &arReferenceArray,
             BSScrapArray<float> &arCostArray,
             CombatFlagsT<__int64> aParameters);

protected:
  static CombatPath *CreatePathToRef(Actor *apActor, const BSTTuple<ObjectRefHandle, float> &arEntry, CombatFlagsT<__int64> aParameters);
  template <class Request, class Destination>
  static CombatPath *CreateCombatPath(Actor *apActor,
                                      const Destination &arDestination,
                                      CombatFlagsT<__int64> aParameters) throw();
  template <class Request, class Destination>
  static CombatPath *CreateCombatPath(Actor *apActor, const Request &arRequest,
                                      const Destination &arDestination,
                                      CombatFlagsT<__int64> aParameters) throw();
};

class Actor {
public:
  char refData[0x130];
  unsigned moveMode : 14;
  unsigned flyState : 3;
};

__forceinline CombatPath *
CombatPathUtilities::CreatePathToRef(Actor *apActor, const BSTTuple<ObjectRefHandle, float> &arEntry,
                CombatFlagsT<__int64> aParameters) {
  CombatFlagsT<__int64> &Parameters = aParameters;
  Parameters.SetFlag(0x800000);
  NiPointer<TESObjectREFR> spRef;
  RefManager::GetSmartPointer(arEntry.first, spRef);
  CombatPathDestinationRef Destination(spRef, arEntry.second);
  unsigned eFlyState = apActor->flyState;
  CombatPath *pPath;
  if (eFlyState != 0 && eFlyState != 5)
    pPath = CreateCombatPath<CombatPathRequestFlight>(apActor, Destination,
                                                     Parameters);
  else
    pPath = CreateCombatPath<CombatPathRequestStandard>(apActor, Destination,
                                                       Parameters);
  return pPath;
}

// src: PC_PDB_2019 0x1411f7fb0
CombatPath *CombatPathUtilities::CreatePath(
    Actor *apActor,
    const BSScrapArray<BSTTuple<ObjectRefHandle, float> > &arReferenceArray,
    BSScrapArray<float> &arCostArray, CombatFlagsT<__int64> aParameters) {
  CombatPath *pPath;
  if (arReferenceArray.size == 1) {
    pPath = CreatePathToRef(apActor, arReferenceArray[0], aParameters);
  } else {
    CombatPathDestinationRefs Destination(arReferenceArray);
    pPath = CreateCombatPath(apActor,
                             CombatPathRequestWeightedMultiGoal(arCostArray),
                             Destination, aParameters);
  }
  return pPath;
}
}   // namespace f4m_1411f7fb0

// @f4 0x1411f8490
// CombatPathUtilities::CreateStraightPath   combatpathutilities.cpp:268
namespace f4m_1411f84a0 {
struct Object
{
    float x;
    float y;
    float z;
};

struct Location
{
    float x; // +0x0
    float y; // +0x4
    float z; // +0x8
    void* space; // +0x10
    float radius; // +0x18
};

struct CombatFlags
{
    uint64_t value;
    uint64_t operator|(uint64_t mask) const { return value | mask; }
};

void* TESObjectREFR_GetSpace(void*, void*, float, void*);
void* CombatPathUtilities_CreateCombatPath_5(void*, void*, uint64_t, float);

void* CombatPathUtilities_CreateStraightPath(void* apActor, Object* apDestination, float afRadius, CombatFlags aParameters)
{
    Location location;
    void* space = TESObjectREFR_GetSpace(apActor, apDestination, afRadius, (void*)aParameters.value);
    location.x = apDestination->x;
    location.y = apDestination->y;
    location.z = apDestination->z;
    location.space = space;
    location.radius = afRadius;
    return CombatPathUtilities_CreateCombatPath_5(apActor, &location, aParameters | 0x400400, apDestination->z);
}
}   // namespace f4m_1411f84a0

// @f4 0x1411f8510
// CombatPathUtilities::CreateRotatePath   combatpathutilities.cpp:280
namespace f4m_1411f8520 {
class TESForm;

// A world position and the cell or world it belongs to: NiPoint3 at 0, the form at 0x10, 0x18 bytes.
class BGSWorldLocation
{
public:
    BGSWorldLocation() {}

    NiPoint3 kLocation;
    TESForm* pCellOrWorld;
};

class TESObjectREFR
{
public:
    BGSWorldLocation GetWorldLocation() const;
};

class Actor : public TESObjectREFR {};

template<class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T flags) : Flags(flags) {}

    T Flags;
};

class CombatPathRequestRotatePath;

// A path destination: the world location at 0, the radius at 0x18, 0x20 bytes.
class CombatPathDestinationLocation
{
public:
    CombatPathDestinationLocation() {}

    BGSWorldLocation Location;
    float fRadius;
};

class BSPathingGoal
{
public:
    void SetPointToFace(const NiPoint3&, float);

    NiPoint3 PointToFace;
    float fAngle;
    BSPathingLocation Location;
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    long uiRefCount;
    BSPathingLocation Start;
    float fUnknown40;
    BSPathingGoal Goal;

    void SetGoalPointToFace(const NiPoint3& point, float angle)
    {
        Goal.SetPointToFace(point, angle);
    }
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

class CombatPath
{
public:
    enum SPEED;

    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual unsigned GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer*) const;
    virtual void LoadGame(BGSLoadGameBuffer*);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void* UnknownVirtual40(unsigned);
    virtual bool GetPathDestination(BSPathingLocation&) const;
    virtual bool GetPathDistance(float&) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float, NiPoint3&) const;
    virtual void UnknownVirtual68(float);
    virtual void SetSpeed(SPEED);
    virtual void SetAccelerationDecelerationMult(float, float);
    virtual void* UnknownVirtual80(unsigned);
    virtual BSPathingRequest* GetRequest();
};

extern const float CombatPath_DEFAULT_RADIUS;
extern const float DAT_14371c308;
extern const float DEG_1_f;

class CombatPathUtilities
{
public:
    static CombatPath* CreateRotatePath(
        Actor*, const NiPoint3&, CombatFlagsT<__int64>);

protected:
    template<class Request, class Destination>
    static CombatPath* CreateCombatPath(
        Actor*, const Destination&, CombatFlagsT<__int64>);
};

// src: PC_PDB_2019 0x1411f8520
CombatPath* CombatPathUtilities::CreateRotatePath(
    Actor* apActor, const NiPoint3& arRotatePoint,
    CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationLocation location;
    // The radius is read before the first call and lives in a callee-saved XMM register across it.
    float fRadius = CombatPath_DEFAULT_RADIUS;
    // Q14: the copy is made through __restrict pointers in this function: the back end may then move the loads
    // ahead of the stores (load x, y; store x; load z into the first register again; store y; copy the cell; store z).
    const BGSWorldLocation* __restrict pWorldLocation = &apActor->GetWorldLocation();
    BGSWorldLocation* __restrict pLocation = &location.Location;
    location.fRadius = fRadius;
    pLocation->kLocation.x = pWorldLocation->kLocation.x;
    pLocation->kLocation.y = pWorldLocation->kLocation.y;
    pLocation->kLocation.z = pWorldLocation->kLocation.z;
    pLocation->pCellOrWorld = pWorldLocation->pCellOrWorld;
    CombatPath* path =
        CreateCombatPath<CombatPathRequestRotatePath>(apActor, location, aParameters.Flags | 0x400400);
    path->GetRequest()->Goal.SetPointToFace(arRotatePoint, DEG_1_f * DAT_14371c308);
    return path;
}
}   // namespace f4m_1411f8520

// @f4 0x1411f87f0
// CombatPathUtilities::CreateLandingPath   combatpathutilities.cpp:340
namespace f4m_1411f8800 {
// src: PDB 1.10.155
class TESObjectREFR;
class Actor;
class TESForm;

class BGSWorldLocation
{
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

class CombatPath;

class CombatPathDestination
{
};

// src: PDB 1.10.155
class CombatPathDestinationLocation : public CombatPathDestination
{
public:
    BGSWorldLocation Destination;
    float fRadius;
};

// src: PDB 1.10.155
enum LANDING_TYPE
{
    LANDING_TYPE_DEFAULT = 0,
    LANDING_TYPE_HASTY = 1,
    LANDING_TYPE_CRASH = 2
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

// src: PDB 1.10.155
class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();

    unsigned int refCount;  // 8
};

// src: PDB 1.10.155
class CombatPathRequestLanding
{
public:
    CombatPathRequestLanding(TESObjectREFR* apLandingRef, float afHeading, LANDING_TYPE aeLandingType,
                             float afSearchRadius);

    CombatPathingRequest* spRequest;  // 0
    unsigned int hLandingRef;         // 8
    float fHeading;                   // C
    LANDING_TYPE eLandingType;        // 10
    float fSearchRadius;              // 14
};

class CombatPathUtilities
{
public:
    static CombatPath* CreateLandingPath(Actor* apActor, const BGSWorldLocation& arDestinationWorldLoc,
                                        float afHeading, float afSearchRadius,
                                        LANDING_TYPE aeLandingType, CombatFlagsT<__int64> aParameters);

protected:
    template <class RequestType, class DestinationType>
    static CombatPath* CreateCombatPath(Actor* apActor, const RequestType& arRequest,
                                       const DestinationType& arDestination, CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x1411f8800
CombatPath* CombatPathUtilities::CreateLandingPath(Actor* apActor, const BGSWorldLocation& arDestinationWorldLoc,
                                                  float afHeading, float afSearchRadius,
                                                  LANDING_TYPE aeLandingType, CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationLocation location;
    location.Destination.Point.x = arDestinationWorldLoc.Point.x;
    location.Destination.Point.y = arDestinationWorldLoc.Point.y;
    location.Destination.Point.z = arDestinationWorldLoc.Point.z;
    location.Destination.pSpace = arDestinationWorldLoc.pSpace;
    location.fRadius = -1.0f;

    CombatPathRequestLanding landRequest(nullptr, afHeading, aeLandingType, afSearchRadius);

    CombatFlagsT<__int64> flags = aParameters;
    CombatFlagsT<__int64>& rFlags = flags;
    rFlags.Flags |= 0x400;

    CombatPath* pPath = CreateCombatPath(apActor, landRequest, location, flags);

    CombatPathingRequest* pRequest = landRequest.spRequest;
    if (pRequest && _InterlockedDecrement((long*)&pRequest->refCount) == 0)
        delete pRequest;

    return pPath;
}
}   // namespace f4m_1411f8800

// @f4 0x1411f88a0
// CombatPathUtilities::CreateHoverPath   combatpathutilities.cpp:355
namespace f4m_1411f88b0 {
// src: PC_PDB_2019 0x1411f88b0


class Actor;
class CombatPath;

template<class TFlag>
class CombatFlagsT
{
public:
	__int64 Flags;
};

class BSPathingGoal
{
public:
	void* unk00;
};

class BSScrapArrayAllocator
{
public:
	void* vtbl;
};

template<class TItem, class TAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

template<class TItem>
class BSScrapArray : public BSTArray<TItem, BSScrapArrayAllocator>
{
public:
	void* unk18;
};

class RefCounted
{
public:
	virtual void Release(int iSize);
	volatile long iRefCount;
};

class Array_1407945b0
{
public:
	void* data;
	unsigned int capacity;
	unsigned int size;
};

extern "C" void BSTArray_dtor(Array_1407945b0* pArray);

class CombatPathRequestHover
{
public:
	CombatPathRequestHover(const BSScrapArray<BSPathingGoal>& arDestinationArray);

	RefCounted* m_pRequest;
	Array_1407945b0 m_goals;
};

extern "C" CombatPath* CombatPathUtilities_CreateCombatPath_6(Actor* apActor, const CombatPathRequestHover& arRequest, CombatFlagsT<__int64> aParameters);

class CombatPathUtilities
{
public:
	static CombatPath* CreateHoverPath(Actor* apActor, const BSScrapArray<BSPathingGoal>& arDestinationArray, CombatFlagsT<__int64> aParameters);
};

CombatPath* CombatPathUtilities::CreateHoverPath(Actor* apActor, const BSScrapArray<BSPathingGoal>& arDestinationArray, CombatFlagsT<__int64> aParameters)
{
	CombatPathRequestHover hoverRequest(arDestinationArray);
	CombatFlagsT<__int64> flags[1];
	flags[0].Flags = aParameters.Flags | (1 << 10);
	CombatPath* pPath = CombatPathUtilities_CreateCombatPath_6(apActor, hoverRequest, flags[0]);
	BSTArray_dtor(&hoverRequest.m_goals);
	RefCounted* pObject = hoverRequest.m_pRequest;
	if (pObject != NULL) {
		if (_InterlockedDecrement(&pObject->iRefCount) == 0) {
			pObject->Release(1);
		}
	}
	return pPath;
}
}   // namespace f4m_1411f88b0

// @f4 0x1411f8990
// CombatPathUtilities::BuildStraightPath   combatpathutilities.cpp:383
namespace f4m_1411f89a0 {
struct Localm68;

struct Member30_Localm68
{
	char data[0x8];
};

struct Localm68
{
	char pad00[0x30];
	Member30_Localm68 k30;
	char pad38[0x28];
};

extern unsigned __int64 DAT_1458cd038;
void Pathing_MakePathingLocation(unsigned __int64, void*, unsigned __int64);
void BSPathingLocation_ctor(void*, unsigned __int64, void*);
unsigned __int64 CombatPathUtilities_BuildStraightPath(void*, void*);
void BSPathingLocation_dtor(void*);

unsigned __int64 CombatPathUtilities_BuildStraightPath_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Localm68 kLocalm68;
	Pathing_MakePathingLocation(DAT_1458cd038, &kLocalm68, auiArg0);
	BSPathingLocation_ctor(&kLocalm68.k30, auiArg1, &kLocalm68);
	unsigned __int64 r2 = CombatPathUtilities_BuildStraightPath(&kLocalm68, &kLocalm68.k30);
	BSPathingLocation_dtor(&kLocalm68.k30);
	BSPathingLocation_dtor(&kLocalm68);
	return r2;
}
}   // namespace f4m_1411f89a0

// @f4 0x1411f8a00
// CombatPathUtilities::BuildStraightPath   combatpathutilities.cpp:394
namespace f4m_1411f8a10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x87];
    unsigned char m90; // +0x90
};

struct StackObj20
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSTArray_Add(void*, void*, void*);
void* BSTArray_Add_2(void*, void*, unsigned char);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSPathingLocation_ctor_2(void*, void*);
Object* BSPathingSolution_ctor(void*);
void* BSPathingSolution_SetLoadedVirtualNodeIndices(Object*, int, int);

Object* CombatPathUtilities_BuildStraightPath(void* apArg1, void* apArg2)
{
    unsigned char tmp[48];
    StackObj20 tmp2;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result2 = MemoryManager_Allocate(DAT_1438cc980, 0xb0, 0, 0);
    Object* value5;
    if (result2 != 0)
    {
        Object* result3 = (Object*)BSPathingSolution_ctor(result2);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    void* result4 = BSPathingLocation_ctor_2(tmp, apArg1);
    BSTArray_Add_2(&value5->m8, result4, 3);
    void* result6 = BSPathingLocation_ctor_2(tmp, apArg2);
    BSTArray_Add_2(&value5->m8, result6, 3);
    BSPathingSolution_SetLoadedVirtualNodeIndices(value5, 0, 0 + 1);
    tmp2.m0 = NiPoint3_ZERO;
    tmp2.m4 = DAT_145c08da4;
    tmp2.m8 = DAT_145c08da8;
    void* result9 = BSPathingLocation_ctor_2(tmp, apArg1);
    BSTArray_Add(&value5->m90, result9, &tmp2);
    tmp2.m0 = NiPoint3_ZERO;
    tmp2.m4 = DAT_145c08da4;
    tmp2.m8 = DAT_145c08da8;
    void* result11 = BSPathingLocation_ctor_2(tmp, apArg2);
    BSTArray_Add(&value5->m90, result11, &tmp2);
    return value5;
}
}   // namespace f4m_1411f8a10

// @f4 0x1411f8b60
// CombatPathUtilities::CalculateAlternatePathStartLocations   combatpathutilities.cpp:412
namespace f4m_1411f8b70 {
void BSPathingLocation_ctor_3(uint64_t);
uint64_t CombatCoverActorUtilities_CalculateMantleLocation(uint64_t, uint64_t);
uint64_t BSPathingLocation_ctor_2(uint64_t, uint64_t);
void BSTArray_Add_3(uint64_t, uint64_t);
void BSPathingLocation_dtor(uint64_t);

bool CombatPathUtilities_CalculateAlternatePathStartLocations(uint64_t argument1,int64_t argument2)

{
  int value1;
  uint64_t value2;
  char value3;
  uint8_t value4 [48];
  uint8_t value5 [48];
  
  BSPathingLocation_ctor_3((uint64_t)(value4));
  value3 = (char)(CombatCoverActorUtilities_CalculateMantleLocation((uint64_t)(argument1),(uint64_t)(value4)));
  if (value3 != '\0') {
    value2 = BSPathingLocation_ctor_2((uint64_t)(value5),(uint64_t)(value4));
    BSTArray_Add_3((uint64_t)(argument2),(uint64_t)(value2));
  }
  value1 = *(int *)(argument2 + 0x18);
  BSPathingLocation_dtor((uint64_t)(value4));
  return value1 != 0;
}
}   // namespace f4m_1411f8b70

// @f4 0x1411f8be0
// CombatPathUtilities::StartFollowingPath   combatpathutilities.cpp:425
namespace f4m_1411f8bf0 {
// src: PC_PDB_2019 0x1411f8bf0

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct Element_1411f8bf0 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint8_t unk28;       
    uint8_t unk29;       
    uint8_t unk2a;       
    uint8_t flags;       
    uint32_t unk2c;      
    uint64_t unk30;      
};

struct MatchList_1411f8bf0 {
    uint64_t unk00;      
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
    uint64_t unk68;      
    uint64_t unk70;      
    uint64_t unk78;      
    uint64_t unk80;      
    uint64_t unk88;      
    uint64_t unk90;      
    uint64_t unk98;      
    uint64_t unka0;      
    uint64_t unka8;      
    uint64_t unkb0;      
    uint64_t unkb8;      
    uint64_t unkc0;      
    uint64_t unkc8;      
    uint64_t unkd0;      
    uint64_t unkd8;      
    uint64_t unke0;      
    uint64_t unke8;      
    uint64_t unkf0;      
    uint64_t unkf8;      
    uint64_t unk100;     
    uint64_t unk108;     
    uint64_t unk110;     
    uint64_t unk118;     
    Element_1411f8bf0* elements; 
    uint64_t unk128;     
    uint32_t count;      
};

struct RefObject_1411f8bf0 {
    virtual void unk00();
    virtual void Release();
    long refCount;       
};

struct ResultHolder_1411f8bf0 {
    virtual void unk00();  
    virtual void unk08();  
    virtual void unk10();  
    virtual void unk18();  
    virtual void unk20();  
    virtual void unk28();  
    virtual void unk30();  
    virtual void unk38();  
    virtual void unk40();  
    virtual void unk48();  
    virtual void unk50();  
    virtual void unk58();  
    virtual void unk60();  
    virtual void unk68();  
    virtual void unk70();  
    virtual void unk78();  
    virtual void unk80();  
    virtual MatchList_1411f8bf0* findMatches(); 
};

void* CombatPathUtilities_GetChildPath(void* holder);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void* MemoryManager_Allocate(void* allocator, uint32_t size, uint32_t flags, uint32_t extra);
RefObject_1411f8bf0* CombatCoverActorUtilities_GetCoverLocation(void* context);
bool CombatCoverActorUtilities_StartMantleAnimation(void* context, RefObject_1411f8bf0* object);
void* CombatMantlePathController_ctor(void* memory, RefObject_1411f8bf0* object);
void CombatPath_AddPathController(void* holder, void* created);
void CombatPath_Fail(void* holder);

void CombatPathUtilities_StartFollowingPath(void* context, ResultHolder_1411f8bf0* holder)
{
    if (CombatPathUtilities_GetChildPath(holder) != 0)
        return;

    MatchList_1411f8bf0* list = holder->findMatches();
    if (list == 0)
        return;

    uint32_t count = list->count;
    if (count == 0)
        return;

    void* created = 0;
    for (uint32_t index = 0; index < count; ++index)
    {
        if ((list->elements[index].flags & 4) == 0)
            continue;

        if (index + 1 == 0)
            return;

        RefObject_1411f8bf0* object = CombatCoverActorUtilities_GetCoverLocation(context);
        if (object != 0)
            _InterlockedIncrement(&object->refCount);

        bool bCanMantle = CombatCoverActorUtilities_StartMantleAnimation(context, object);
        if (bCanMantle)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, 0);
            created = memory ? CombatMantlePathController_ctor(memory, object) : 0;
            CombatPath_AddPathController(holder, created);
        }
        else
        {
            CombatPath_Fail(holder);
        }

        if (object != 0) {
            long newRefCount = _InterlockedDecrement(&object->refCount);
            if (newRefCount == 0) object->Release();
        }
        return;
    }
}
}   // namespace f4m_1411f8bf0

// @f4 0x1411f8d20
// CombatPathUtilities::GetStartIndex   combatpathutilities.cpp:442
namespace f4m_1411f8d30 {
struct StandInPathPoint { char pad[0x2b]; uint8_t flags; char pad2[0x38 - 0x2c]; };   // src: reasoned
struct StandInPathSource {
    char pad[0x120];
    StandInPathPoint* points;
    char pad2[8];
    uint32_t numPoints;
};
struct StandInCombatPath {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16();
    virtual StandInPathSource* GetPathSource();   // vtable +0x88
};

// src: PC_PDB_2019 0x1411f8d30
uint32_t CombatPathUtilities_GetStartIndex(StandInCombatPath* apPath) {
    StandInPathSource* src = apPath->GetPathSource();
    if (!src) return 0;
    uint32_t n = src->numPoints;
    uint32_t i = 0;
    if (n == 0) return i;
    for (; i < n; i++) {
        if (src->points[i].flags & 4) return i + 1;
    }
    return 0;
}
}   // namespace f4m_1411f8d30

// @f4 0x1411f8d80
// CombatPathUtilities::GetGoalIndex   combatpathutilities.cpp:469
namespace f4m_1411f8d90 {
extern "C" void BSCRC32_GenerateCRC(void* a, const char* name, int b, int c);
extern "C" uint32_t DAT_145ada65c;
extern "C" uint32_t DAT_145ada658;

struct Cls_1411f8d90 {
    uint8_t unk00[0x198];
    uint32_t unk198;
};

extern "C" uint32_t CombatPathUtilities_GetGoalIndex(Cls_1411f8d90* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* rbx = reinterpret_cast<void*(*)(void*)>(vtbl[0x11])(self);
    if (rbx != nullptr) {
        uint32_t eax = DAT_145ada65c;
        uint32_t edi;
        if ((eax & 1) == 0) {
            eax |= 1;
            uint32_t local = 0;
            DAT_145ada65c = eax;
            BSCRC32_GenerateCRC(&local, "CombatPathingRequestMultiGoal", 0, 0);
            edi = local;
            DAT_145ada658 = edi;
        } else {
            edi = DAT_145ada658;
        }
        void** vtbl2 = *reinterpret_cast<void***>(rbx);
        uint32_t r = reinterpret_cast<uint32_t(*)(void*)>(vtbl2[1])(rbx);
        if (r == edi) {
            return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rbx) + 0x198);
        }
    }
    return 0;
}
}   // namespace f4m_1411f8d90

// @f4 0x1411f8ef0
// CombatPathUtilities::GetCurrentSpeed   combatpathutilities.cpp:493
namespace f4m_1411f8f00 {
struct Source_1411f8f00
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual float GetValue();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual bool IsMax();
};

struct Owner_1411f8f00
{
    char pad[0x128];
    Source_1411f8f00 source;

    int CombatPathUtilities_GetCurrentSpeed();
};

float IMovementState_NormalizeSpeed(Source_1411f8f00* source, float value);
float CombatPath_GetNormalizedSpeed(int level);

int Owner_1411f8f00::CombatPathUtilities_GetCurrentSpeed()
{
    if (source.IsMax())
        return 7;

    float value = IMovementState_NormalizeSpeed(&source, source.GetValue());
    int result = 0;
    for (int level = 5; level >= 1; --level)
    {
        if (value >= CombatPath_GetNormalizedSpeed(level))
        {
            result = level;
            break;
        }
    }
    return result;
}
}   // namespace f4m_1411f8f00

// @f4 0x1411f8f80
// CombatPathUtilities::GetDesiredSpeed   combatpathutilities.cpp:503
namespace f4m_1411f8f90 {
extern "C" bool Actor_GetWantSprinting(void* self);
extern "C" bool Actor_IsPathing(void* self);
extern "C" bool Actor_GetCurrentPathingRequest(void* self, void** out);
extern "C" int CombatPathUtilities_GetSpeed();

struct RefCounted_1411f8f90 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int CombatPathUtilities_GetDesiredSpeed(void* self)
{
    int result = 0;
    if (Actor_GetWantSprinting(self)) {
        return 7;
    }
    void* ptr = nullptr;
    if (Actor_IsPathing(self)) {
        if (Actor_GetCurrentPathingRequest(self, &ptr)) {
            void* inner = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 0x100);
            void** vtbl = *reinterpret_cast<void***>(inner);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(inner);
            result = CombatPathUtilities_GetSpeed();
        }
    }
    if (ptr != nullptr) {
        RefCounted_1411f8f90* rc = reinterpret_cast<RefCounted_1411f8f90*>(ptr);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    return result;
}
}   // namespace f4m_1411f8f90

// @f4 0x1411f9010
// CombatPathUtilities::GetSpeed   combatpathutilities.cpp:526
namespace f4m_1411f9020 {
extern "C" float CombatPath_GetNormalizedSpeed(int a);

int CombatPathUtilities_GetSpeed(float a) {
    for (int i = 5; i >= 1; --i) {
        if (a >= CombatPath_GetNormalizedSpeed(i))
            return i;
    }
    return 0;
}
}   // namespace f4m_1411f9020

// @f4 0x1411f9060
// CombatPathUtilities::CreateActorAvoidNode   combatpathutilities.cpp:549
namespace f4m_1411f9070 {
extern float DAT_1438aa420;
extern float DAT_1438aa408;

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class ActorState {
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
    virtual float GetBoundRadius() const;
    uint8_t pad[16];
};

class Actor {
public:
    bool IsQuadruped() const;

    uint8_t pad0[0xd0];
    NiPoint3 location;
    uint8_t pad1[0x128 - 0xdc];
    ActorState actorState;
    uint8_t pad2[1168 - 0x128 - sizeof(ActorState)];
};

namespace ActorUtils {
    float GetActorBoundLocation(const Actor& arActor, NiPoint3& arOut);
}

class BSPathingAvoidNode {
public:
    enum AVOID_NODE_TYPE {
        TYPE_2 = 2
    };

    BSPathingAvoidNode(const NiPoint3& p1, float radius, float cost, AVOID_NODE_TYPE type)
        : Point1(p1), fRadius(radius), fCost(cost), eType(type) {}

    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;
};

class CombatPathUtilities {
public:
    static BSPathingAvoidNode CreateActorAvoidNode(const Actor& arActor, float afAvoidNodeCost);
};

// src: PC_PDB_2019 0x1411f9070
BSPathingAvoidNode CombatPathUtilities::CreateActorAvoidNode(const Actor& arActor, float afAvoidNodeCost) {
    NiPoint3 actorLocation = arActor.location;
    float fRadius = arActor.IsQuadruped()
        ? ActorUtils::GetActorBoundLocation(arActor, actorLocation)
        : arActor.actorState.GetBoundRadius();

    float cost = (afAvoidNodeCost >= 0.0f) ? afAvoidNodeCost : DAT_1438aa420;
    return BSPathingAvoidNode(actorLocation, DAT_1438aa408 + fRadius, cost, BSPathingAvoidNode::TYPE_2);
}
}   // namespace f4m_1411f9070

// @f4 0x1411f9140
// CombatPathUtilities::CalculateFollowDistance   combatpathutilities.cpp:561
namespace f4m_1411f9150 {
float Actor_GetRadius(void* object);

float CombatPathUtilities_CalculateFollowDistance(void* first, void* second, float offset)
{
    float firstValue = Actor_GetRadius(first);
    float total = firstValue + offset;
    float secondValue = Actor_GetRadius(second);
    return secondValue + total;
}
}   // namespace f4m_1411f9150

// @f4 0x1411f9190
// CombatPathUtilities::GetCurrentPath   combatpathutilities.cpp:571
namespace f4m_1411f91a0 {
struct MemoryManager;

extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern "C" uint8_t IMovementQueryPathFollowing_TypeString;

struct Request_1411f91a0 {
    long refCount;                  
};

extern "C" void BSPathingSolution_dtor(Request_1411f91a0* request);
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
extern "C" void MemoryManager_Deallocate(uint64_t* heap, Request_1411f91a0* object, int mode);

static inline void ReleaseRequest_1411f91a0(Request_1411f91a0* request)
{
    if (request && _InterlockedDecrement(reinterpret_cast<long*>(&request->refCount)) == 0) {
        BSPathingSolution_dtor(request);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<MemoryManager*>(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), reinterpret_cast<int32_t*>(&DAT_1438cce00));
        MemoryManager_Deallocate(reinterpret_cast<uint64_t*>(&DAT_1438cc980), request, 0);
    }
}

struct Item_1411f91a0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual float unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual bool unk38(Request_1411f91a0** out) = 0;
};

struct Inner_1411f91a0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual Item_1411f91a0* unk18(void* key) = 0;
};

struct Wrapper_1411f91a0 {
    Inner_1411f91a0* inner;         
};

struct Dest_1411f91a0 {
    void* unk00;                    
    float value;                    
};

struct StoredValue_1411f91a0 {
    Request_1411f91a0* request;     
    float value;                    
};

extern "C" Wrapper_1411f91a0* Actor_QMovementControllerNPC(void* provider, Dest_1411f91a0* dest);
extern "C" void BSTSmartPointer_op_assign(Dest_1411f91a0* dest, const StoredValue_1411f91a0* value);

bool CombatPathUtilities_GetCurrentPath(void* provider, Dest_1411f91a0* dest)
{
    bool changed = false;
    Request_1411f91a0* request = 0;
    Wrapper_1411f91a0* wrapper = Actor_QMovementControllerNPC(provider, dest);
    Item_1411f91a0* item = wrapper->inner->unk18(&IMovementQueryPathFollowing_TypeString);
    if (item != 0 && item->unk38(&request))
    {
        float value = item->unk18();
        StoredValue_1411f91a0 stored;
        stored.request = request;
        if (stored.request)
            _InterlockedIncrement(reinterpret_cast<long*>(&stored.request->refCount));
        Request_1411f91a0* held = stored.request;
        stored.value = value;
        BSTSmartPointer_op_assign(dest, &stored);
        dest->value = value;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            Request_1411f91a0* toRelease = stored.request;
            BSPathingSolution_dtor(toRelease);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(reinterpret_cast<MemoryManager*>(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), reinterpret_cast<int32_t*>(&DAT_1438cce00));
            MemoryManager_Deallocate(reinterpret_cast<uint64_t*>(&DAT_1438cc980), toRelease, 0);
        }
        changed = true;
    }
    ReleaseRequest_1411f91a0(request);
    return changed;
}
}   // namespace f4m_1411f91a0

// @f4 0x1411f96e0
// CombatPathUtilities::CheckUseSharedPath   combatpathutilities.cpp:670
namespace f4m_1411f96f0 {
// Counter block reached through the owner's data.
struct CountBlock
{
    uint8_t pad00[0x30];
    uint32_t count;  // 0x30
};

// Data with a counter block at 0x40.
struct OwnerData
{
    uint8_t pad00[0x40];
    CountBlock* counts;  // 0x40
};

// Packed flag word handed to the query.
struct QueryFlags
{
    uint64_t bits;

    bool IsRequested() const { return (bits >> 15) & 1; }
    bool IsForced() const { return (bits >> 34) & 1; }
};

struct QueryOwner
{
    uint8_t pad000[0x328];
    OwnerData* data;  // 0x328

    bool CombatPathUtilities_CheckUseSharedPath(QueryFlags flags);
};

bool TESObjectREFR_IsCellAttached(QueryOwner* owner);

// True when requested and either forced or the owner has more than one entry and passes its own check.
bool QueryOwner::CombatPathUtilities_CheckUseSharedPath(QueryFlags flags)
{
    if (flags.IsRequested() && (flags.IsForced() || (data && data->counts->count > 1 && TESObjectREFR_IsCellAttached(this))))
        return true;
    return false;
}
}   // namespace f4m_1411f96f0

// @f4 0x1411f9730
// CombatPathingSolution::CalculateLocation   combatpathutilities.cpp:683
namespace f4m_1411f9740 {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0xa0];
	unsigned int ua0;
};

unsigned char BSPathingSolution_ComputeLocationFromParameter(Type1_0*);

unsigned char CombatPathingSolution_CalculateLocation(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (v0)
	{
	if (v0->ua0 >= 2)
	{
	unsigned char r0 = BSPathingSolution_ComputeLocationFromParameter(v0);
	unsigned __int64 v1 = r0;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1411f9740

// @f4 0x1411f9bd0
// CombatPathingSolution::SaveGame   combatpathutilities.cpp:730
namespace f4m_1411f9be0 {
extern "C" void PathingStreamSaveGame_ctor(void* self);
extern "C" void PathingStreamSaveGame_dtor(void* self);

struct VTable_1411f9be0 {
    void* unk00;
    void (*unk08)(void* self, float value);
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
    void* unk60;
    void (*unk68)(void* self, void* arg);
};

struct Obj_1411f9be0 {
    uint32_t unk00;
    uint32_t unk04;
    float unk08;
};

extern "C" void CombatPathingSolution_SaveGame(Obj_1411f9be0* self)
{
    uint64_t local[2];
    PathingStreamSaveGame_ctor(local);
    VTable_1411f9be0* vt = *reinterpret_cast<VTable_1411f9be0**>(local);
    vt->unk68(local, self);
    vt = *reinterpret_cast<VTable_1411f9be0**>(local);
    vt->unk08(local, self->unk08);
    PathingStreamSaveGame_dtor(local);
}
}   // namespace f4m_1411f9be0

// @f4 0x1411f9c20
// CombatPathingSolution::LoadGame   combatpathutilities.cpp:739
namespace f4m_1411f9c30 {
extern "C" void PathingStreamLoadGame_ctor(void* self);
extern "C" void PathingStreamLoadGame_dtor(void* self);

struct FUN_1411f9c30_Struct {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" void CombatPathingSolution_LoadGame(FUN_1411f9c30_Struct* self)
{
    uint64_t obj[2];
    PathingStreamLoadGame_ctor(&obj);
    void** vtable = *reinterpret_cast<void***>(&obj);
    reinterpret_cast<void(*)(void*, FUN_1411f9c30_Struct*)>(vtable[0x70 / 8])(&obj, self);
    vtable = *reinterpret_cast<void***>(&obj);
    reinterpret_cast<void(*)(void*, uint64_t*)>(vtable[1])(&obj, &self->unk08);
    PathingStreamLoadGame_dtor(&obj);
}
}   // namespace f4m_1411f9c30

// @f4 0x1411fa230
// CombatApproachTargetPathController::LoadGame   combatpathutilities.cpp:881
namespace f4m_1411fa240 {
void CombatPathController_LoadGame(void* self, void* stream) throw();
void BGSLoadGameBuffer_LoadFormID(void* stream, void* p) throw();
void* BGSLoadGameBuffer_LoadDataEndian(void* stream, void* buf, uint32_t size, uint32_t align) throw();
void CombatFlagsT_LoadGame(void* p, void* stream) throw();
void AITimer_LoadGame(void* p, void* stream) throw();

struct CombatApproachTargetPathController
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void CombatApproachTargetPathController_LoadGame(void* stream);

    char pad8[0x10];
    char f18[4];
    char f1c[4];
    char f20[4];
    char f24[4];
    char f28[4];
    char f2c[4];
    char pad30[4];
    char f34[4];
};

void CombatApproachTargetPathController::CombatApproachTargetPathController_LoadGame(void* stream)
{
    CombatPathController_LoadGame(this, stream);
    BGSLoadGameBuffer_LoadFormID(stream, f18);
    BGSLoadGameBuffer_LoadDataEndian(stream, f1c, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, f20, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, f24, 4, 4);
    CombatFlagsT_LoadGame(f34, stream);
    BGSLoadGameBuffer_LoadDataEndian(stream, f28, 4, 4);
    AITimer_LoadGame(f2c, stream);
}
}   // namespace f4m_1411fa240

// @f4 0x1411fa2d0
// CombatApproachTargetPathController::GetObjectType   combatpathutilities.cpp:861
namespace f4m_1411fa2e0 {
extern uint32_t DAT_145ad9024, DAT_145ad9020;
extern const char DAT_142d69ad0[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatApproachTargetPathController; caches the registered type ID.
uint32_t CombatApproachTargetPathController_GetObjectType() {
    if (!(DAT_145ad9024 & 1)) {
        DAT_145ad9024 |= 1;
        return DAT_145ad9020 = CombatObjectBase_GenerateClassType(DAT_142d69ad0);
    }
    return DAT_145ad9020;
}
}   // namespace f4m_1411fa2e0

// @f4 0x1411fa360
// CombatFollowTargetPathController::CombatFollowTargetPathController   combatpathutilities.cpp:907
namespace f4m_1411fa370 {
extern long NiRefObject_ms_uiObjects;

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;   // 0x08
};

template <unsigned A, unsigned B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() throw() : handle(0) {}
    uint32_t handle;
};

class Actor;

template <class T, class U>
class BSPointerHandle : public U
{
public:
    BSPointerHandle() throw() {}
    BSPointerHandle(const BSPointerHandle& other) throw() : U(other) {}
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

class CombatPathController : public NiRefObject
{
public:
    CombatPathController() : pad10(0) {}
    virtual ~CombatPathController() throw();

    void* pad10;            // 0x10
};

class CombatAimController;

struct NiPointer_CombatAimController
{
    NiPointer_CombatAimController() throw() : p(0) {}
    CombatAimController* p;
};

struct AITimer
{
    AITimer() throw() : a(-FLT_MAX), b(-FLT_MAX) {}
    float a;
    float b;
};

class CombatFollowTargetPathController : public CombatPathController
{
public:
    CombatFollowTargetPathController(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTarget, float afDistance, CombatFlagsT<int> aFlags);
    virtual ~CombatFollowTargetPathController() throw();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;   // 0x18
    float fDistance;                                                  // 0x1c
    AITimer UpdateTimer;                                              // 0x20
    NiPointer_CombatAimController spAimController;                             // 0x28
    CombatFlagsT<int> Flags;                                          // 0x30
};

// src: PC_PDB_2019 0x1411fa370
CombatFollowTargetPathController::CombatFollowTargetPathController(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTarget, float afDistance, CombatFlagsT<int> aFlags)
    : hTarget(ahTarget), fDistance(afDistance), Flags(aFlags)
{
}
}   // namespace f4m_1411fa370

// @f4 0x1411fa9a0
// CombatFollowTargetPathController::Shutdown   combatpathutilities.cpp:979
namespace f4m_1411fa9b0 {
extern void CombatPath_ResetSpeed(void* value);

void CombatFollowTargetPathController_Shutdown(void*, void* value)
{
    CombatPath_ResetSpeed(value);
}
}   // namespace f4m_1411fa9b0

// @f4 0x1411faa90
// CombatFollowTargetPathController::LoadGame   combatpathutilities.cpp:1013
namespace f4m_1411faaa0 {
// Reference-counted base object.  src: reasoned (lock inc/dec at +8, DeleteThis via vtable slot 1)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;
};

// Reference-counting smart pointer.  src: reasoned
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* previous = _ptr;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

struct SaveGameBuffer;

// A record that is read back from a save buffer.  src: reasoned
struct LoadedRecordData {
    void CombatFollowTargetPathController_LoadGame(SaveGameBuffer* buffer);

    char base[0x18];
    uint32_t id;
    uint32_t flags;
    char block20[8];
    NiPointer<NiRefObject> object;
    char block30[8];
};

void CombatPathController_LoadGame(LoadedRecordData* record, SaveGameBuffer* buffer);
void BGSLoadGameBuffer_LoadFormID(SaveGameBuffer* buffer, uint32_t* value);
void BGSLoadGameBuffer_LoadDataEndian(SaveGameBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);
void AITimer_LoadGame(void* block, SaveGameBuffer* buffer);
NiRefObject* CombatObjectT_Load(SaveGameBuffer* buffer);
void CombatFlagsT_LoadGame(void* block, SaveGameBuffer* buffer);

// Reads the record's fields back from the save buffer.
void LoadedRecordData::CombatFollowTargetPathController_LoadGame(SaveGameBuffer* buffer)
{
    CombatPathController_LoadGame(this, buffer);
    BGSLoadGameBuffer_LoadFormID(buffer, &id);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &flags, 4, 4);
    AITimer_LoadGame(block20, buffer);
    object = CombatObjectT_Load(buffer);
    CombatFlagsT_LoadGame(block30, buffer);
}
}   // namespace f4m_1411faaa0

// @f4 0x1411fab20
// CombatFollowTargetPathController::GetObjectType   combatpathutilities.cpp:994
namespace f4m_1411fab30 {
extern int32_t DAT_145a59530;
extern int32_t DAT_145a5952c;

int32_t CombatObjectBase_GenerateClassType(const char* name);

int32_t CombatFollowTargetPathController_GetObjectType()
{
    int32_t flag = DAT_145a59530;
    if ((flag & 1) == 0) {
        flag |= 1;
        const char* name = "CombatFollowTargetPathController";
        DAT_145a59530 = flag;
        int32_t result = CombatObjectBase_GenerateClassType(name);
        DAT_145a5952c = result;
        return result;
    }
    return DAT_145a5952c;
}
}   // namespace f4m_1411fab30

// @f4 0x1411fab60
// CombatPathingGoalPolicyRetreat::IsGoal   combatpathutilities.cpp:1035
namespace f4m_1411fab70 {
__forceinline void accumulate(float& innerSum, float& sqB, float& sqC, float& total, float& sqA, float& thresholdBase, __int64& a0, float& thresholdSq)
{
    innerSum = (float)(sqB + sqC);
    total = (float)(innerSum + sqA);
    thresholdBase = (float)(*(float*)((char*)((__int64)(a0)) + 20));
    thresholdSq = (float)(thresholdBase * thresholdBase);
}

unsigned char CombatPathingGoalPolicyRetreat_IsGoal(__int64 a0, __int64 a1)
{
    float baseC;
    float baseA;
    float diffB;
    float diffA;
    float diffC;
    float sqA;
    float sqB;
    float sqC;
    float innerSum;
    float total;
    float thresholdBase;
    float thresholdSq;
    unsigned char result;

    baseC = (float)(*(float*)((char*)((__int64)(a0)) + 12));
    baseA = (float)(*(float*)((char*)((__int64)(a0)) + 16));
    {
        float baseB;
        baseB = (float)(*(float*)((char*)((__int64)(a0)) + 8));
        diffB = (float)(baseB - (float)*(float*)((char*)((__int64)(a1)) + 0x10));
    }
    diffA = (float)(baseA - (float)*(float*)((char*)((__int64)(a1)) + 24));
    sqA = (float)(diffA * diffA);
    diffC = (float)(baseC - (float)*(float*)((char*)((__int64)(a1)) + 0x14));
    sqB = (float)(diffB * diffB);
    sqC = (float)(diffC * diffC);
    {
        float& innerSumRef = innerSum;
        float& sqBRef = sqB;
        float& sqCRef = sqC;
        float& totalRef = total;
        float& sqARef = sqA;
        float& thresholdBaseRef = thresholdBase;
        __int64& a0Ref = a0;
        float& thresholdSqRef = thresholdSq;
        innerSumRef = (float)(sqBRef + sqCRef);
        totalRef = (float)(innerSumRef + sqARef);
        thresholdBaseRef = (float)(*(float*)((char*)((__int64)(a0Ref)) + 20));
        thresholdSqRef = (float)(thresholdBaseRef * thresholdBaseRef);
    }
    result = (bool)(total >= thresholdSq);
    return (unsigned char)(result);
}
}   // namespace f4m_1411fab70

// @f4 0x1411fac10
// CombatPathingGoalPolicyRetreat::SaveGame   combatpathutilities.cpp:1057
namespace f4m_1411fac20 {
// Growable byte stream: data pointer, capacity and write position.
struct ByteStream
{
    void*    vtable;    // 00
    char*    data;      // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(ByteStream* stream, uint32_t required);

struct Point3
{
    float x, y, z;

    Point3(const Point3& other) : x(other.x), y(other.y), z(other.z) {}
};

// A point and a radius, written to a byte stream as four floats.
struct PointRadius
{
    void*  vtable;    // 00
    Point3 position;  // 08
    float  radius;    // 14

    void CombatPathingGoalPolicyRetreat_SaveGame(ByteStream* stream) const;
};

void PointRadius::CombatPathingGoalPolicyRetreat_SaveGame(ByteStream* stream) const
{
    Point3 pos = position;
    uint32_t end = stream->size + sizeof(Point3);
    if (end > stream->capacity)
        BGSSaveGameBuffer_ExpandBuffer(stream, end);
    Point3* dst = (Point3*)(stream->data + stream->size);
    dst->x = pos.x;
    dst->y = pos.y;
    dst->z = pos.z;
    stream->size = end;

    float r = radius;
    end = stream->size + sizeof(float);
    if (end > stream->capacity)
        BGSSaveGameBuffer_ExpandBuffer(stream, end);
    *(float*)(stream->data + stream->size) = r;
    stream->size = end;
}
}   // namespace f4m_1411fac20

// @f4 0x1411facc0
// CombatPathingGoalPolicyRetreat::LoadGame   combatpathutilities.cpp:1067
namespace f4m_1411facd0 {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* out, uint32_t size, uint32_t count);

extern "C" void CombatPathingGoalPolicyRetreat_LoadGame(void* self, void* reader)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BGSLoadGameBuffer_LoadDataEndian(reader, p + 8, 0xC, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, p + 0x14, 4, 4);
}
}   // namespace f4m_1411facd0

// @f4 0x1411fad10
// CombatPathingGoalPolicyFollow::CombatPathingGoalPolicyFollow   combatpathutilities.cpp:1085
namespace f4m_1411fad20 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    unsigned char m28;
    uint8_t pad29[0x3];
    int m2c;
    float m30;
    float m34;
    unsigned char m38;
    uint8_t pad39[0xf];
    unsigned char m48;
    uint8_t pad49[0x7];
    __int64 m50;
    void* m58;
    int m60;
};

float Actor_GetPathingRadius(void*);
void Actor_GetActorHandle(void*, void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

Object* CombatPathingGoalPolicyFollow_ctor(Object* apArg1, void* apArg2, float apArg3)
{
    apArg1->m0 = 0;
    Actor_GetActorHandle(apArg2, &apArg1->m28);
    apArg1->m2c = 0;
    float result2 = Actor_GetPathingRadius(apArg2);
    apArg1->m34 = apArg3;
    apArg1->m30 = result2;
    BSTArrayHeapAllocator_ctor(&apArg1->m38);
    BSTArrayBase_ctor(&apArg1->m48);
    (&apArg1->m50)[0] = -1;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    return apArg1;
}
}   // namespace f4m_1411fad20

// @f4 0x1411fada0
// CombatPathingGoalPolicyFollow::operator=   combatpathutilities.cpp:1092
namespace f4m_1411fadb0 {
extern "C" void BSTSmartPointer_op_assign(void* dst, void* src);

struct Cls_1411fadb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12[6];
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint8_t unk24[4];
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint8_t unk38[0x20];
    uint64_t unk58;
    uint32_t unk60;
};

extern "C" void CombatPathingGoalPolicyFollow_op_assign(Cls_1411fadb0* self, Cls_1411fadb0* other)
{
    uint64_t* src58 = &other->unk58;
    uint64_t* dst58 = &self->unk58;
    self->unk00 = other->unk00;
    self->unk08 = other->unk08;
    self->unk10 = other->unk10;
    self->unk18 = other->unk18;
    self->unk1c = other->unk1c;
    self->unk20 = other->unk20;
    self->unk28 = other->unk28;
    self->unk30 = other->unk30;
    self->unk2c = other->unk2c;
    self->unk34 = other->unk34;
    BSTSmartPointer_op_assign(dst58, src58);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(dst58) + 8) =
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src58) + 8);
}
}   // namespace f4m_1411fadb0

// @f4 0x1411fae20
// CombatPathingGoalPolicyFollow::Update   combatpathutilities.cpp:1105
namespace f4m_1411fae30 {
// Resolves the form id to its object and swaps the object into the intrusive-pointer
// slot at `object`.  src: reasoned name
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* key, void** object);

// Reads the object's measured value.  src: reasoned name
extern "C" float Actor_GetAimHeading(void* object);

// Copies the object's current state into the slot; false when there is none.  src: reasoned name
extern "C" bool CombatPathUtilities_GetCurrentPath(void* object, void* slot);

// Drops whatever the slot holds.  src: reasoned name
extern "C" void CombatPathingSolution_Clear(void* slot);

// The value used when the object is missing.  src: reasoned name
extern "C" const float DAT_142c48d68;

struct RefObject;

// The virtual table of the ref-counted payload.  src: reasoned name
struct RefObjectVtbl {
    void (*unknown0)(RefObject*);  // +0x00
    void (*release)(RefObject*);   // +0x08
};

// The ref-counted payload embedded in the object at +0x20.  src: reasoned name
struct RefObject {
    RefObjectVtbl* vtbl;     // +0x00
    volatile long refCount;  // +0x08
};

// The intrusive-pointer slot the form lookup fills; the resolved object is in the
// first word, the lookup's outgoing pointer in the second.  src: reasoned name
struct ObjectSlot {
    void* object;    // +0x00
    void* previous;  // +0x08
};

// The holder: the current form id, a cached value and a managed slot.  src: reasoned name
struct ValueHolder {
    char pad28[0x28];
    uint32_t formId;      // +0x28
    float value;          // +0x2c
    char pad30[0x58 - 0x30];
    void* slot;           // +0x58
};

// Refreshes the cached value from the object the form id resolves to.
void CombatPathingGoalPolicyFollow_Update(ValueHolder* self)
{
    uint32_t key = self->formId;
    ObjectSlot found;
    found.object = NULL;
    BSPointerHandleManagerInterface_GetSmartPointer(&key, &found.object);
    void* object = found.object;

    self->value = object != NULL ? Actor_GetAimHeading(object) : DAT_142c48d68;

    if (object == NULL || !CombatPathUtilities_GetCurrentPath(object, &self->slot))
        CombatPathingSolution_Clear(&self->slot);

    if (object != NULL) {
        RefObject* ref = reinterpret_cast<RefObject*>(static_cast<char*>(object) + 0x20);
        long count = _InterlockedDecrement(&ref->refCount);
        if ((count & 0x3ff) == 0)
            ref->vtbl->release(ref);
    }
}
}   // namespace f4m_1411fae30

// @f4 0x1411fbac0
// CombatPathingGoalPolicyFollow::IsGoal   combatpathutilities.cpp:1247
namespace f4m_1411fbad0 {
class CombatUtilities {
public:
    template <class A, class B, class C>
    static bool CheckDistanceCloser(const A& a, const B& b, const C& c);
};

struct BSFastNavmeshTriLocationOwner {
    virtual void unused0();
    virtual unsigned int GetNavmeshID();
};

struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriLocationOwner* pNavmesh;
    unsigned int uiPad08;
    unsigned int uiPad0C;
};

class CombatPathingGoalPolicy {
public:
    enum RESULT {
        RESULT_None = 0,
        RESULT_Unchanged = 1,
        RESULT_Changed = 2,
    };
};

class CombatNavmeshSearchNode {
public:
    BSFastNavmeshTriLocationOwner* pNavmesh;
    unsigned short usTriangle;
};

struct GoalLocation {
    unsigned int uiKey;
    float fValue;
    NiPoint3 kPoint;
};

struct GoalLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    GoalLocation& operator[](unsigned int i) { return static_cast<GoalLocation*>(data)[i]; }
};

class CombatPathingGoalPolicyFollow {
public:
    char unused00[40];
    unsigned int hTarget;
    float fTargetAimHeading;
    float fTargetRadius;
    float fDistance;
    GoalLocationArray kGoalLocations;
    unsigned int uiDesiredGoalIndex;
    unsigned int uiCurrentGoalIndex;

    static int CompareKeys(unsigned int a, unsigned int b) {
        return a > b ? 1 : (a < b ? -1 : 0);
    }
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode);
};

CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyFollow::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    int result = 0;
    unsigned int key = (arNode.pNavmesh->GetNavmeshID() << 16) | arNode.usTriangle;
    int found = -1;
    bool hit = false;
    if (kGoalLocations.size == 0) {
        found = 0;
    } else {
        int hi = kGoalLocations.size - 1;
        int lo = 0;
        while (lo <= hi && found == -1) {
            unsigned int k = kGoalLocations[lo + ((hi - lo) >> 1)].uiKey;
            int mid = lo + ((hi - lo) >> 1);
            int compare = CompareKeys(key, k);
            if (compare > 0) {
                lo = mid + 1;
            } else if (compare < 0) {
                hi = mid - 1;
            } else {
                found = mid;
                hit = true;
            }
        }
        if (found == -1)
            found = lo;
    }
    unsigned int index = hit ? found : 0xFFFFFFFFu;
    if (index != 0xFFFFFFFFu) {
        unsigned int desired = uiDesiredGoalIndex;
        if (index == desired
            || uiCurrentGoalIndex == 0xFFFFFFFF
            || CombatUtilities::CheckDistanceCloser(kGoalLocations[index].kPoint, kGoalLocations[uiCurrentGoalIndex].kPoint, kGoalLocations[desired].kPoint)) {
            uiCurrentGoalIndex = index;
            result = (index != desired) + 1;
        }
    }
    return (CombatPathingGoalPolicy::RESULT)result;
}
}   // namespace f4m_1411fbad0

// @f4 0x1411fbde0
// CombatPathingTweener::CombatPathingTweener   combatpathutilities.cpp:1298
namespace f4m_1411fbdf0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    float m20; // +0x20
    float m24; // +0x24
    float m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
};

struct StackObj48
{
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d7ad48[];
Object3* Actor_GetActorHandle(void*, void*, Object2*);

void* CombatPathingTweener_ctor(Object* apArg1, void* apArg2, Object2* apArg3, float apArg4, float apArg5, float apArg6)
{
    StackObj48 tmp;
    apArg1->m0 = DAT_142c4cc38;
    apArg1->m8 = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m0 = DAT_142d7ad48;
    (&apArg1->m10)[0] = 0;
    apArg1->m14 = apArg3->m0;
    apArg1->m18 = apArg3->m4;
    (&apArg1->m1c)[0] = apArg3->m8;
    apArg1->m2c = 0;
    apArg1->m20 = apArg4;
    apArg1->m24 = apArg5;
    apArg1->m28 = apArg6;
    apArg1->m10 = (Actor_GetActorHandle(apArg2, &tmp, apArg3))->m0;
    return apArg1;
}
}   // namespace f4m_1411fbdf0

// @f4 0x1411fc040
// CombatPathingTweener::SaveGame   combatpathutilities.cpp:1338
namespace f4m_1411fc050 {
// src: PC_PDB_2019 0x1411fc050

class Actor;
class TESForm;
class HandleManager;
class CombatObject;
class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(unsigned int h) : m_handle(h) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSUntypedPointerHandle<21, 5> ActorHandle;

template <class T, class Handle = ActorHandle>
class BSPointerHandle {
public:
    Handle m_handle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) {}
    ~NiPointer() throw() {}
    NiPointer& operator=(const NiPointer& o) { m_pObject = o.m_pObject; return *this; }
    operator T*() const { return m_pObject; }
};

struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
struct ActorLayout { char m_pad00[0x20]; BSHandleRefObject m_refObject; };
static inline void releaseRefr(Actor* p) throw() {
    BSHandleRefObject* rc = &((ActorLayout*)p)->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle& handle, NiPointer<Actor>& out) throw();
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3() : x(0), y(0), z(0) {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    char* Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

    void SaveFormID(const TESForm* apForm, unsigned int auiUnk) throw();
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiAlignment, unsigned int auiUnk) throw();

    template <class T>
    void SaveData(const T* apData, unsigned int auiSize, unsigned int auiUnk = 1) {
        if (auiSize == sizeof(T)) {
            T val = *apData;
            unsigned int newPos = iBufferPosition + auiSize;
            if (newPos > iBufferSize)
                ExpandBuffer(newPos);
            *(T*)(Buffer + iBufferPosition) = val;
            iBufferPosition = newPos;
        } else {
            SaveDataEndian(apData, auiSize, sizeof(T), auiUnk);
        }
    }

protected:
    void ExpandBuffer(unsigned int auiSize);
    friend class CombatPathingTweener;
};

template <class T1, class T2, class T3, class T4>
class CombatObjectT {
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

class CombatPathingTweener : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    char m_pad00[8];
    ActorPtrHandle hActor;
    NiPoint3 TargetLocation;
    float fTargetAngle;
    float fStartTime;
    float fEndTime;
    float fCurrentTime;

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1411fc050
void CombatPathingTweener::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);

    {
        ActorPtrHandle hc = hActor;
        NiPointer<Actor> sp;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hc, sp);
        struct ActorRef { Actor* p; };
        ActorRef ar = { sp };
        apSaveGameBuffer->SaveFormID((const TESForm*)ar.p, 0);
        if (ar.p)
            releaseRefr(ar.p);
    }

    apSaveGameBuffer->SaveData(&TargetLocation, 12);
    apSaveGameBuffer->SaveData(&fTargetAngle, 4);
    apSaveGameBuffer->SaveData(&fStartTime, 4);
    apSaveGameBuffer->SaveData(&fEndTime, 4);
    apSaveGameBuffer->SaveData(&fCurrentTime, 4);
}
}   // namespace f4m_1411fc050

// @f4 0x1411fc1c0
// CombatPathingTweener::LoadGame   combatpathutilities.cpp:1352
namespace f4m_1411fc1d0 {
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::LoadGame
void CombatObjectT_LoadGame(void* apThis, void* apLoadGameBuffer);

// BGSLoadGameBuffer::LoadFormID<Actor,BSUntypedPointerHandle<21,5>>
void BGSLoadGameBuffer_LoadFormID(void* apLoadGameBuffer, unsigned int* apHandle);

// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(void* apLoadGameBuffer, void* apData, unsigned int auiDataSize, unsigned int auiElementSize);

struct CombatPathingTweener  // src: PDB 1.10.155
{
    unsigned char base[0x10];
    unsigned int hActor;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >  // src: PDB 1.10.155
    struct
    {
        float x;
        float y;
        float z;
    } TargetLocation;  // src: PDB 1.10.155
    float fTargetAngle;   // src: PDB 1.10.155
    float fStartTime;     // src: PDB 1.10.155
    float fEndTime;       // src: PDB 1.10.155
    float fCurrentTime;   // src: PDB 1.10.155
};

// CombatPathingTweener::LoadGame  // src: PDB 1.10.155
// Restores the tweener's state from a save-game buffer.
void CombatPathingTweener_LoadGame(CombatPathingTweener* apThis, void* apLoadGameBuffer)
{
    CombatObjectT_LoadGame(apThis, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &apThis->hActor);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->TargetLocation, sizeof(apThis->TargetLocation), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fTargetAngle, sizeof(apThis->fTargetAngle), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fStartTime, sizeof(apThis->fStartTime), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fEndTime, sizeof(apThis->fEndTime), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fCurrentTime, sizeof(apThis->fCurrentTime), sizeof(float));
}
}   // namespace f4m_1411fc1d0

// @f4 0x1411fc260
// CombatPathingTweener::GetObjectType   combatpathutilities.cpp:1333
namespace f4m_1411fc270 {
extern uint32_t DAT_145ada9b4, DAT_145ada9b0;
extern const char DAT_142d7ad70[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathingTweener; caches the registered type ID.
uint32_t CombatPathingTweener_GetObjectType() {
    if (!(DAT_145ada9b4 & 1)) {
        DAT_145ada9b4 |= 1;
        return DAT_145ada9b0 = CombatObjectBase_GenerateClassType(DAT_142d7ad70);
    }
    return DAT_145ada9b0;
}
}   // namespace f4m_1411fc270

// @f4 0x1411fc2a0
// CombatPathMovementMessage::Write   combatpathutilities.cpp:1381
namespace f4m_1411fc2b0 {
class CombatPathMovementMessage;

void CombatPathMovementMessage_Write(CombatPathMovementMessage*)
{
}
}   // namespace f4m_1411fc2b0

// @f4 0x1411fc2b0
// CombatPathMovementMessage::Read   combatpathutilities.cpp:1387
namespace f4m_1411fc2c0 {
class CombatPathMovementMessage;

void CombatPathMovementMessage_Read(CombatPathMovementMessage*)
{
}
}   // namespace f4m_1411fc2c0

// @f4 0x1411fc2c0
// CombatPathMovementMessage::GetMessageType   combatpathutilities.cpp:1367
namespace f4m_1411fc2d0 {
extern uint32_t DAT_145ac67f4, DAT_145ac67f0;
extern const char DAT_142d40198[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathMovementMessage; caches the registered type ID.
uint32_t CombatPathMovementMessage_GetMessageType() {
    if (!(DAT_145ac67f4 & 1)) {
        DAT_145ac67f4 |= 1;
        return DAT_145ac67f0 = CombatObjectBase_GenerateClassType(DAT_142d40198);
    }
    return DAT_145ac67f0;
}
}   // namespace f4m_1411fc2d0

// @f4 0x1411fc300
// CombatPathMovementMessage::GetType   combatpathutilities.cpp:1374
namespace f4m_1411fc310 {
extern uint32_t DAT_145ac67f4, DAT_145ac67f0;
extern const char DAT_142d40198[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathMovementMessage; caches the registered type ID.
uint32_t CombatPathMovementMessage_GetType() {
    if (!(DAT_145ac67f4 & 1)) {
        DAT_145ac67f4 |= 1;
        return DAT_145ac67f0 = CombatObjectBase_GenerateClassType(DAT_142d40198);
    }
    return DAT_145ac67f0;
}
}   // namespace f4m_1411fc310

// @f4 0x1411fc610
// CalculateRelativeSpeed   combatpathutilities.cpp:754
namespace f4m_1411fc620 {
// src: PDB parameter type of Actor::GetLinearVelocity
class NiPoint3
{
public:
    __m128 xyz;
};

// src: PC_PDB_2019, owner of GetLinearVelocity
class Actor
{
public:
    virtual void GetLinearVelocity(NiPoint3& velocity) const;

    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknownA0;
    uintptr_t unknownA8;
    uintptr_t unknownB0;
    uintptr_t unknownB8;
    uintptr_t unknownC0;
    uintptr_t unknownC8;
    NiPoint3 position; // src: reasoned from the displacement calculation
};

extern const __m128 DirectX_g_XMInfinity;

// src: reasoned from the order of the three components
static inline __m128 SumXYZ(__m128 value)
{
    __m128 shuffled = _mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 1, 2, 1));
    value = _mm_add_ss(value, shuffled);
    shuffled = _mm_shuffle_ps(shuffled, shuffled, _MM_SHUFFLE(1, 1, 1, 1));
    value = _mm_add_ss(value, shuffled);
    return _mm_shuffle_ps(value, value, 0);
}

static inline __m128 SumXZY(__m128 value)
{
    __m128 shuffled = _mm_shuffle_ps(value, value, _MM_SHUFFLE(1, 2, 1, 2));
    value = _mm_add_ss(value, shuffled);
    shuffled = _mm_shuffle_ps(shuffled, shuffled, _MM_SHUFFLE(1, 1, 1, 1));
    value = _mm_add_ss(value, shuffled);
    return _mm_shuffle_ps(value, value, 0);
}

// src: reasoned from the square root and comparison mask
static inline __m128 MaskedSqrt(__m128 squaredLength)
{
    const __m128 length = _mm_sqrt_ps(squaredLength);
    return _mm_and_ps(_mm_cmpneq_ps(_mm_load_ps(DirectX_g_XMInfinity.m128_f32), length), length);
}

// src: PC_PDB_2019 0x1411fc620
float CalculateRelativeSpeed(const Actor& arActor, const Actor& arTarget)
{
    NiPoint3 velocity;
    arTarget.Actor::GetLinearVelocity(velocity);

    const __m128 targetPosition = arTarget.position.xyz;
    const __m128 nextPosition = _mm_add_ps(velocity.xyz, targetPosition);
    const __m128 displacement = _mm_sub_ps(nextPosition, arActor.position.xyz);
    const __m128 targetDisplacement = _mm_sub_ps(nextPosition, targetPosition);
    __m128 dotProduct = _mm_mul_ps(targetDisplacement, displacement);
    __m128 lengthSquared = _mm_mul_ps(displacement, displacement);

    dotProduct = SumXYZ(dotProduct);
    lengthSquared = SumXZY(lengthSquared);
    return _mm_cvtss_f32(dotProduct) / _mm_cvtss_f32(MaskedSqrt(lengthSquared));
}
}   // namespace f4m_1411fc620

// @f4 0x1411fc800
// <lambda_f43ef186db982c793f13adebdd68b4e3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411fc810 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f43ef186_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411fc810

// @f4 0x1411fc910
// <lambda_f46a559341b418df4d941f9771ed7500>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411fc920 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f46a5593_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1411fc920

// @f4 0x1411fc930
// <lambda_f46a559341b418df4d941f9771ed7500>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1411fc940 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_f46a5593(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1411fc940

// @f4 0x1411fca40
// <lambda_2d288505ab7d1ede9ff9b5a04c8105ec>::operator()   combatsharedpath.inl:260
namespace f4m_1411fca50 {
struct Object_1411fca50 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1411fca50 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1411fca50 handleRef;
};

struct PathSource_1411fca50 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1411fca50 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_1411fca50* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_1411fca50 {
    Params_1411fca50* params;
};

struct __declspec(align(16)) ReferenceHolder_1411fca50 {
    Reference_1411fca50* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, Reference_1411fca50** reference);
float CombatUtilities_CalculateDistanceSquared(Reference_1411fca50* reference, const void* points);

static inline const void* PointsOrNull_1411fca50(const PathSource_1411fca50* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1411fca50(const Filter_1411fca50* self, Reference_1411fca50* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared(reference, PointsOrNull_1411fca50(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1411fca50
int lambda_2d288505_op_call(Filter_1411fca50* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1411fca50 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, &sppartner.pointer);

    Reference_1411fca50* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1411fca50(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1411fca50

// @f4 0x1411fcb10
// <lambda_b995c300d2fcde1f996830a09f6e3dc0>::operator()   combatsharedpath.inl:260
namespace f4m_1411fcb20 {
struct Reference_1411fca50;
struct Reference_140853bf0;

struct Object_1411fcb20 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1411fcb20 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1411fcb20 handleRef;
};

struct PathSource_1411fcb20 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1411fcb20 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_1411fcb20* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_1411fcb20 {
    Params_1411fcb20* params;
};

struct __declspec(align(16)) ReferenceHolder_1411fcb20 {
    Reference_1411fcb20* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t*,Reference_1411fca50**);
float CombatUtilities_CalculateDistanceSquared(Reference_1411fca50*,const void*);

static inline const void* PointsOrNull_1411fcb20(const PathSource_1411fcb20* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1411fcb20(const Filter_1411fcb20* self, Reference_1411fcb20* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_1411fca50*)((Reference_140853bf0*)reference), PointsOrNull_1411fcb20(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1411fcb20
int lambda_b995c300_op_call(Filter_1411fcb20* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1411fcb20 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, (Reference_1411fca50**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_1411fcb20* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1411fcb20(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1411fcb20

// @f4 0x1411fcf50
// BSTArray<BSPathingStart,BSScrapArrayAllocator>::Add<BSPathingLocation>   bstarray.inl:629
namespace f4m_1411fcf60 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object2
{
    uint8_t pad0[0x2b];
    unsigned char m2b;
    uint8_t pad2c[0x4];
    int m30;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c496c8;
extern unsigned char DAT_142c49db8[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void* BSPathingLocation_ctor_2(void*, void*);
void BSPathingLocation_dtor(void*);

unsigned int BSTArray_Add_3(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    unsigned char tmp2[40];
    unsigned int value = apArg1->m10;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    unsigned int result = BSTArrayBase_AddUninitialized(&apArg1->m18, &tmp, value, 0x38);
    tmp.m0 = &DAT_142c496c8;
    if (result != -1)
    {
        void* result2 = BSPathingLocation_ctor_2(tmp2, apArg2);
        void* value6 = (uint8_t*)apArg1->m8 + ((__int64)result * 0x38);
        if (value6 != 0)
        {
            Object2* value4 = (Object2*)value6;
            BSPathingLocation_ctor_2(value6, result2);
            value4->m30 = 0x7f7fffff;
            (&value4->m2b)[0] &= -4;
        }
        BSPathingLocation_dtor(result2);
    }
    BSPathingLocation_dtor(apArg2);
    return result;
}
}   // namespace f4m_1411fcf60

// @f4 0x1411fd190
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_2d288505ab7d1ede9ff9b5a04c8105ec> >   bstarray.h:614
namespace f4m_1411fd1a0 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove(HandleList &list, const ProximityVisitor<0x40> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_1411fd1a0

// @f4 0x1411fd3a0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_b995c300d2fcde1f996830a09f6e3dc0> >   bstarray.h:614
namespace f4m_1411fd3b0 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_2(HandleList &list, const ProximityVisitor<0x78> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_1411fd3b0

// @f4 0x1411fdb20
// BSTArray<BSPathingStart,BSScrapArrayAllocator>::ConstructItems<BSPathingLocation>   bstarray.inl:1352
namespace f4m_1411fdb30 {
class BSNavmeshInfo;
class BSPathingCell;

class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& rhs) throw();
    ~BSPathingLocation() throw();

    NiPoint3 Location;                 // 0x00
    const BSNavmeshInfo* pNavMesh;     // 0x10
    const void* pNavMeshes;            // 0x18
    BSPathingCell* spCell;             // 0x20
    unsigned short usTriangle;         // 0x28
    unsigned char uiFlags;             // 0x2a
    unsigned char uiClientData;        // 0x2b
};

class BSPathingStart : public BSPathingLocation
{
public:
    BSPathingStart(const BSPathingLocation& rLocation) : BSPathingLocation(rLocation)
    {
        uiClientData &= ~3;
    }

    // Path cost to this start; starts out unreached (FLT_MAX).
    struct Cost
    {
        Cost() : fValue(3.402823466e+38f) {}
        float fValue;
    };
    Cost kCost;                        // 0x30
};

class BSScrapArrayAllocator
{
public:
    void* pAllocator;                  // 0x00
    void* pBuffer;                     // 0x08
    uint32_t uiBufferSize;             // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    template <class U>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, U aP0);
};

// src: PC_PDB_2019 0x1411fdb30
template <>
template <>
void BSTArray<BSPathingStart, BSScrapArrayAllocator>::ConstructItems<BSPathingLocation>(unsigned int aiStartIndex, unsigned int aiCount, BSPathingLocation aP0)
{
    BSPathingStart* pItem = (BSPathingStart*)pBuffer + aiStartIndex;
    if (aiCount)
    {
        uint64_t i = aiCount;
        do
        {
            new (pItem) BSPathingStart(aP0);
            ++pItem;
        } while (--i);
    }
}
}   // namespace f4m_1411fdb30

// @f4 0x1411fdd00
// CombatPathUtilities::CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicyFollow,CombatPathingSearchPolicyStandard>,CombatPathDestinationFollowActor>   combatpathutilities.inl:69
namespace f4m_1411fdd10 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411fdd10;

struct Flags_FUN_1411fdd10
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411fdd10
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411fdd10* self, Flags_FUN_1411fdd10 flags); // 0xA8
};

struct Made_FUN_1411fdd10
{
	MadeVtbl_FUN_1411fdd10* vtbl;
};

struct Counted_FUN_1411fdd10
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411fdd10
{
	uint8_t pad00[0x40];
	Counted_FUN_1411fdd10* counted; // 0x40
};

struct Source_FUN_1411fdd10
{
	uint8_t pad00[0x328];
	Holder_FUN_1411fdd10* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_FUN_1411fdd10* source, Flags_FUN_1411fdd10 flags);
bool TESObjectREFR_IsCellAttached(Source_FUN_1411fdd10* source);
Made_FUN_1411fdd10* CombatPathT_ctor(void* memory, Source_FUN_1411fdd10* source, void* target, void* extra, Flags_FUN_1411fdd10 flags);
Made_FUN_1411fdd10* CombatPathT_ctor_2(void* memory, Source_FUN_1411fdd10* source, void* target, void* extra, Flags_FUN_1411fdd10 flags);
Made_FUN_1411fdd10* CombatPathT_ctor_3(void* memory, Source_FUN_1411fdd10* source, void* target, void* extra, Flags_FUN_1411fdd10 flags);
Made_FUN_1411fdd10* CombatPathT_ctor_4(void* memory, Source_FUN_1411fdd10* source, void* target, void* extra, Flags_FUN_1411fdd10 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411fdd10* CombatPathUtilities_CreateCombatPath_7(Source_FUN_1411fdd10* source, void* target, void* extra, Flags_FUN_1411fdd10 flags)
{
	Made_FUN_1411fdd10* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0x1A0);
			made = memory ? CombatPathT_ctor(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x148);
			made = memory ? CombatPathT_ctor_2(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0x168);
			made = memory ? CombatPathT_ctor_3(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x110);
			made = memory ? CombatPathT_ctor_4(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411fdd10

// @f4 0x1411fdf40
// CombatPathUtilities::CreateCombatPath<CombatPathRequestFlight,CombatPathDestinationActor>   combatpathutilities.inl:55
namespace f4m_1411fdf50 {
// CombatPathUtilities_CreateCombatPath_8: picks one of four object kinds from the owner and flags,
// allocates and constructs it, then passes the flags to its virtual setup call.

struct CreateFlags;
class CreatedObject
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
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Setup(CreateFlags flags); // A8
};

struct OwnerCountHolder
{
    uint8_t pad00[0x30];
    uint32_t count;     // 30
};

struct OwnerExtra
{
    uint8_t pad00[0x40];
    OwnerCountHolder* holder; // 40
};

struct Owner
{
    uint8_t pad000[0x328];
    OwnerExtra* extra;  // 328
};

struct CreateFlags
{
    uint64_t bits;
};

extern void* DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
bool CombatPathUtilities_CheckUseCoveredPath(Owner* owner, CreateFlags flags);
bool TESObjectREFR_IsCellAttached(Owner* owner);
CreatedObject* CombatPathT_ctor_5(void* memory, Owner* owner, void* source, CreateFlags flags);
CreatedObject* CombatPathT_ctor_6(void* memory, Owner* owner, void* source, CreateFlags flags);
CreatedObject* CombatPathT_ctor_7(void* memory, Owner* owner, void* source, CreateFlags flags);
CreatedObject* CombatPathT_ctor_8(void* memory, Owner* owner, void* source, CreateFlags flags);

inline void* Allocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

inline bool UseLargeKind(Owner* owner, CreateFlags flags)
{
    if (!(bool)((flags.bits >> 15) & 1))
        return false;
    if ((bool)((flags.bits >> 34) & 1))
        return true;
    OwnerExtra* extra = owner->extra;
    return extra && extra->holder->count > 1 && TESObjectREFR_IsCellAttached(owner);
}

CreatedObject* CombatPathUtilities_CreateCombatPath_8(Owner* owner, void* source, CreateFlags flags)
{
    CreatedObject* result;
    if (CombatPathUtilities_CheckUseCoveredPath(owner, flags))
    {
        if (UseLargeKind(owner, flags))
        {
            void* memory = Allocate(0x118);
            result = memory ? CombatPathT_ctor_5(memory, owner, source, flags) : 0;
        }
        else
        {
            void* memory = Allocate(0xc0);
            result = memory ? CombatPathT_ctor_6(memory, owner, source, flags) : 0;
        }
    }
    else
    {
        if (UseLargeKind(owner, flags))
        {
            void* memory = Allocate(0xe0);
            result = memory ? CombatPathT_ctor_7(memory, owner, source, flags) : 0;
        }
        else
        {
            void* memory = Allocate(0x88);
            result = memory ? CombatPathT_ctor_8(memory, owner, source, flags) : 0;
        }
    }
    result->Setup(flags);
    return result;
}
}   // namespace f4m_1411fdf50

// @f4 0x1411fe150
// CombatPathUtilities::CreateCombatPath<CombatPathRequestFlight,CombatPathDestinationLocation>   combatpathutilities.inl:55
namespace f4m_1411fe160 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The creation flags handed to every node type.
struct NodeFlags
{
    uint64_t bits;

    bool IsSet(uint32_t bit) const { return ((bits >> bit) & 1) != 0; }
};

// A node built by the factory.
struct FactoryNode
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Initialize(NodeFlags flags);  // 0xa8
};

struct OwnerCounts
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t count;  // 0x30
};

struct OwnerData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    OwnerCounts* counts;  // 0x40
};

// The object the nodes are created for.
struct NodeOwner
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    OwnerData* data;  // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(NodeOwner* owner, NodeFlags flags);
bool TESObjectREFR_IsCellAttached(NodeOwner* owner);
FactoryNode* CombatPathT_ctor_9(void* memory, NodeOwner* owner, void* source, NodeFlags flags);
FactoryNode* CombatPathT_ctor_10(void* memory, NodeOwner* owner, void* source, NodeFlags flags);
FactoryNode* CombatPathT_ctor_11(void* memory, NodeOwner* owner, void* source, NodeFlags flags);
FactoryNode* CombatPathT_ctor_12(void* memory, NodeOwner* owner, void* source, NodeFlags flags);

static inline bool UsesSharedNode(NodeOwner* owner, NodeFlags flags)
{
    if (!flags.IsSet(15))
        return false;
    if (flags.IsSet(34))
        return true;
    return owner->data && owner->data->counts->count > 1 && TESObjectREFR_IsCellAttached(owner);
}

static inline void* AllocateNode(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Creates the node type the owner and flags call for, and initialises it with the flags.
FactoryNode* CombatPathUtilities_CreateCombatPath(NodeOwner* owner, void* source, NodeFlags flags)
{
    FactoryNode* node;
    if (CombatPathUtilities_CheckUseCoveredPath(owner, flags))
    {
        if (UsesSharedNode(owner, flags))
        {
            void* memory = AllocateNode(0xf8);
            node = memory ? CombatPathT_ctor_9(memory, owner, source, flags) : 0;
        }
        else
        {
            void* memory = AllocateNode(0xa0);
            node = memory ? CombatPathT_ctor_10(memory, owner, source, flags) : 0;
        }
    }
    else
    {
        if (UsesSharedNode(owner, flags))
        {
            void* memory = AllocateNode(0xc0);
            node = memory ? CombatPathT_ctor_11(memory, owner, source, flags) : 0;
        }
        else
        {
            void* memory = AllocateNode(0x68);
            node = memory ? CombatPathT_ctor_12(memory, owner, source, flags) : 0;
        }
    }
    node->Initialize(flags);
    return node;
}
}   // namespace f4m_1411fe160

// @f4 0x1411fe360
// CombatPathUtilities::CreateCombatPath<CombatPathRequestFlight,CombatPathDestinationRef>   combatpathutilities.inl:55
namespace f4m_1411fe370 {
struct CreatedObject;

struct CreateFlags
{
	uint64_t bits;
};

struct CreatedObjectVtbl
{
	char unk000[0xA8];
	void (*Init)(CreatedObject* self, CreateFlags flags);
};

struct CreatedObject
{
	CreatedObjectVtbl* vtbl;
};

struct ModelCounts
{
	char unk00[0x30];
	uint32_t count;
};

struct ModelData
{
	char unk00[0x40];
	ModelCounts* counts;
};

struct CreatorOwner
{
	char unk000[0x328];
	ModelData* model;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
bool CombatPathUtilities_CheckUseCoveredPath(CreatorOwner* owner, CreateFlags flags);
bool TESObjectREFR_IsCellAttached(CreatorOwner* owner);
CreatedObject* CombatPathT_ctor_13(void* memory, CreatorOwner* owner, void* source, CreateFlags flags);
CreatedObject* CombatPathT_ctor_14(void* memory, CreatorOwner* owner, void* source, CreateFlags flags);
CreatedObject* CombatPathT_ctor_15(void* memory, CreatorOwner* owner, void* source, CreateFlags flags);
CreatedObject* CombatPathT_ctor_16(void* memory, CreatorOwner* owner, void* source, CreateFlags flags);

static void* AllocateObject(size_t size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

CreatedObject* CombatPathUtilities_CreateCombatPath_3(CreatorOwner* owner, void* source, CreateFlags flags)
{
	CreatedObject* object;
	if (CombatPathUtilities_CheckUseCoveredPath(owner, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (owner->model && owner->model->counts->count > 1 && TESObjectREFR_IsCellAttached(owner))))
		{
			void* memory = AllocateObject(0x110);
			object = memory ? CombatPathT_ctor_13(memory, owner, source, flags) : 0;
		}
		else
		{
			void* memory = AllocateObject(0xB8);
			object = memory ? CombatPathT_ctor_14(memory, owner, source, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (owner->model && owner->model->counts->count > 1 && TESObjectREFR_IsCellAttached(owner))))
		{
			void* memory = AllocateObject(0xD8);
			object = memory ? CombatPathT_ctor_15(memory, owner, source, flags) : 0;
		}
		else
		{
			void* memory = AllocateObject(0x80);
			object = memory ? CombatPathT_ctor_16(memory, owner, source, flags) : 0;
		}
	}
	object->vtbl->Init(object, flags);
	return object;
}
}   // namespace f4m_1411fe370

// @f4 0x1411fe570
// CombatPathUtilities::CreateCombatPath<CombatPathRequestFlyingAttack,CombatPathDestinationNone>   combatpathutilities.inl:42
namespace f4m_1411fe580 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411fe580;

struct Flags_FUN_1411fe580
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411fe580
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411fe580* self, Flags_FUN_1411fe580 flags); // 0xA8
};

struct Made_FUN_1411fe580
{
	MadeVtbl_FUN_1411fe580* vtbl;
};

struct Counted_FUN_1411fe580
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411fe580
{
	uint8_t pad00[0x40];
	Counted_FUN_1411fe580* counted; // 0x40
};

struct Source_FUN_1411fe580
{
	uint8_t pad00[0x328];
	Holder_FUN_1411fe580* holder; // 0x328
};

// vtable of CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>
extern char DAT_142d81cd8;

struct Ref_FUN_1411fe580
{
	void* vtbl;
	long refCount; // 0x08
};

struct Target_FUN_1411fe580
{
	Ref_FUN_1411fe580* ref; // 0x00
	uint32_t value;         // 0x08
};

struct Path_FUN_1411fe580
{
	void* vtbl;
	uint8_t pad08[0x38];
	Ref_FUN_1411fe580* ref; // 0x40
	uint32_t value;         // 0x48
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_FUN_1411fe580* source, Flags_FUN_1411fe580 flags);
bool TESObjectREFR_IsCellAttached(Source_FUN_1411fe580* source);
Made_FUN_1411fe580* CombatPathT_ctor_17(void* memory, Source_FUN_1411fe580* source, Target_FUN_1411fe580* target, Flags_FUN_1411fe580 flags);
Made_FUN_1411fe580* CombatPathT_ctor_18(void* memory, Source_FUN_1411fe580* source, Target_FUN_1411fe580* target, Flags_FUN_1411fe580 flags);
Made_FUN_1411fe580* CombatPathT_ctor_19(void* memory, Source_FUN_1411fe580* source, Target_FUN_1411fe580* target, Flags_FUN_1411fe580 flags);
void CombatPath_ctor(void* memory, Source_FUN_1411fe580* source, Flags_FUN_1411fe580 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

static Made_FUN_1411fe580* ConstructPath(Path_FUN_1411fe580* path, Source_FUN_1411fe580* source, Target_FUN_1411fe580* target, Flags_FUN_1411fe580 flags)
{
	CombatPath_ctor(path, source, flags);
	path->ref = target->ref;
	if (target->ref)
		_InterlockedIncrement(&target->ref->refCount);
	path->value = target->value;
	path->vtbl = &DAT_142d81cd8;
	return (Made_FUN_1411fe580*)path;
}

Made_FUN_1411fe580* CombatPathUtilities_CreateCombatPath_9(Source_FUN_1411fe580* source, Target_FUN_1411fe580* target, Flags_FUN_1411fe580 flags)
{
	Made_FUN_1411fe580* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xE0);
			made = memory ? CombatPathT_ctor_17(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x88);
			made = memory ? CombatPathT_ctor_18(memory, source, target, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xA8);
			made = memory ? CombatPathT_ctor_19(memory, source, target, flags) : 0;
		}
		else
		{
			Path_FUN_1411fe580* path = (Path_FUN_1411fe580*)HeapAllocate(0x50);
			made = path ? ConstructPath(path, source, target, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411fe580

// @f4 0x1411fe7b0
// CombatPathUtilities::CreateCombatPath<CombatPathRequestHover,CombatPathDestinationNone>   combatpathutilities.inl:42
namespace f4m_1411fe7c0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411fe7c0;

struct Flags_FUN_1411fe7c0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411fe7c0
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411fe7c0* self, Flags_FUN_1411fe7c0 flags); // 0xA8
};

struct Made_FUN_1411fe7c0
{
	MadeVtbl_FUN_1411fe7c0* vtbl;
};

struct Counted_FUN_1411fe7c0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411fe7c0
{
	uint8_t pad00[0x40];
	Counted_FUN_1411fe7c0* counted; // 0x40
};

struct Source_FUN_1411fe7c0
{
	uint8_t pad00[0x328];
	Holder_FUN_1411fe7c0* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_FUN_1411fe7c0* source, Flags_FUN_1411fe7c0 flags);
bool TESObjectREFR_IsCellAttached(Source_FUN_1411fe7c0* source);
Made_FUN_1411fe7c0* CombatPathT_ctor_20(void* memory, Source_FUN_1411fe7c0* source, void* target, Flags_FUN_1411fe7c0 flags);
Made_FUN_1411fe7c0* CombatPathT_ctor_21(void* memory, Source_FUN_1411fe7c0* source, void* target, Flags_FUN_1411fe7c0 flags);
Made_FUN_1411fe7c0* CombatPathT_ctor_22(void* memory, Source_FUN_1411fe7c0* source, void* target, Flags_FUN_1411fe7c0 flags);
Made_FUN_1411fe7c0* CombatPathT_ctor_23(void* memory, Source_FUN_1411fe7c0* source, void* target, Flags_FUN_1411fe7c0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411fe7c0* CombatPathUtilities_CreateCombatPath_6(Source_FUN_1411fe7c0* source, void* target, Flags_FUN_1411fe7c0 flags)
{
	Made_FUN_1411fe7c0* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xF0);
			made = memory ? CombatPathT_ctor_20(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x98);
			made = memory ? CombatPathT_ctor_21(memory, source, target, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xB8);
			made = memory ? CombatPathT_ctor_22(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x60);
			made = memory ? CombatPathT_ctor_23(memory, source, target, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411fe7c0

// @f4 0x1411fe9c0
// CombatPathUtilities::CreateCombatPath<CombatPathRequestLanding,CombatPathDestinationLocation>   combatpathutilities.inl:69
namespace f4m_1411fe9d0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411fe9d0;

struct Flags_FUN_1411fe9d0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411fe9d0
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411fe9d0* self, Flags_FUN_1411fe9d0 flags); // 0xA8
};

struct Made_FUN_1411fe9d0
{
	MadeVtbl_FUN_1411fe9d0* vtbl;
};

struct Counted_FUN_1411fe9d0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411fe9d0
{
	uint8_t pad00[0x40];
	Counted_FUN_1411fe9d0* counted; // 0x40
};

struct Source_FUN_1411fe9d0
{
	uint8_t pad00[0x328];
	Holder_FUN_1411fe9d0* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_FUN_1411fe9d0* source, Flags_FUN_1411fe9d0 flags);
bool TESObjectREFR_IsCellAttached(Source_FUN_1411fe9d0* source);
Made_FUN_1411fe9d0* CombatPathT_ctor_24(void* memory, Source_FUN_1411fe9d0* source, void* target, void* extra, Flags_FUN_1411fe9d0 flags);
Made_FUN_1411fe9d0* CombatPathT_ctor_25(void* memory, Source_FUN_1411fe9d0* source, void* target, void* extra, Flags_FUN_1411fe9d0 flags);
Made_FUN_1411fe9d0* CombatPathT_ctor_26(void* memory, Source_FUN_1411fe9d0* source, void* target, void* extra, Flags_FUN_1411fe9d0 flags);
Made_FUN_1411fe9d0* CombatPathT_ctor_27(void* memory, Source_FUN_1411fe9d0* source, void* target, void* extra, Flags_FUN_1411fe9d0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411fe9d0* CombatPathUtilities_CreateCombatPath_10(Source_FUN_1411fe9d0* source, void* target, void* extra, Flags_FUN_1411fe9d0 flags)
{
	Made_FUN_1411fe9d0* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? CombatPathT_ctor_24(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? CombatPathT_ctor_25(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xD0);
			made = memory ? CombatPathT_ctor_26(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x78);
			made = memory ? CombatPathT_ctor_27(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411fe9d0

// @f4 0x1411fec00
// CombatPathUtilities::CreateCombatPath<CombatPathRequestMultiGoal,CombatPathDestinationLocations>   combatpathutilities.inl:55
namespace f4m_1411fec10 {
// Factory for the multi-goal combat paths with location destinations: picks one of
// four path kinds from a type test and two flag bits, allocates it on the default
// heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// CombatPathT<..., CombatPathRequestMultiGoal, CombatPathDestinationLocations> vtables
extern char DAT_142d7ebd8; // CombatPath
extern char DAT_142d7ecd8; // CombatCoveredPath
extern char DAT_142d7edd8; // CombatSharedPathT<CombatPath>
extern char DAT_142d7eed8; // CombatSharedPathT<CombatCoveredPath>

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Flags_FUN_1411fec10
{
	uint64_t bits;
};

struct Made_FUN_1411fec10;

struct MadeVtbl_FUN_1411fec10
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411fec10* self, Flags_FUN_1411fec10 flags); // 0xA8
};

struct Made_FUN_1411fec10
{
	MadeVtbl_FUN_1411fec10* vtbl;
};

struct Counted_FUN_1411fec10
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411fec10
{
	uint8_t pad00[0x40];
	Counted_FUN_1411fec10* counted; // 0x40
};

struct Source_FUN_1411fec10
{
	uint8_t pad00[0x328];
	Holder_FUN_1411fec10* holder; // 0x328
};

// Destination part: a cleared pointer followed by the copied location list.
struct Destination_FUN_1411fec10
{
	void* current;
	uint8_t locations[0x18];
};

template <unsigned int DestOffset>
struct Path_FUN_1411fec10
{
	void* vtbl;
	uint8_t pad08[DestOffset - 8];
	Destination_FUN_1411fec10 destination;
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_FUN_1411fec10* source, Flags_FUN_1411fec10 flags);
bool TESObjectREFR_IsCellAttached(Source_FUN_1411fec10* source);
void CombatSharedPathT_ctor(void* memory, Source_FUN_1411fec10* source, Flags_FUN_1411fec10 flags);
void CombatCoveredPath_ctor(void* memory, Source_FUN_1411fec10* source, Flags_FUN_1411fec10 flags);
void CombatSharedPathT_ctor_2(void* memory, Source_FUN_1411fec10* source, Flags_FUN_1411fec10 flags);
void CombatPath_ctor(void* memory, Source_FUN_1411fec10* source, Flags_FUN_1411fec10 flags);
void BSTArray_ctor_3(void* locations, const void* source);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

template <unsigned int DestOffset>
static Made_FUN_1411fec10* FinishPath(Path_FUN_1411fec10<DestOffset>* path, const void* target, void* vtbl)
{
	path->destination.current = 0;
	BSTArray_ctor_3(path->destination.locations, target);
	path->vtbl = vtbl;
	return (Made_FUN_1411fec10*)path;
}

Made_FUN_1411fec10* CombatPathUtilities_CreateCombatPath_11(Source_FUN_1411fec10* source, const void* target, Flags_FUN_1411fec10 flags)
{
	Made_FUN_1411fec10* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			Path_FUN_1411fec10<0xD0>* path = (Path_FUN_1411fec10<0xD0>*)HeapAllocate(0xF0);
			if (path)
			{
				CombatSharedPathT_ctor(path, source, flags);
				made = FinishPath(path, target, &DAT_142d7eed8);
			}
			else
				made = 0;
		}
		else
		{
			Path_FUN_1411fec10<0x78>* path = (Path_FUN_1411fec10<0x78>*)HeapAllocate(0x98);
			if (path)
			{
				CombatCoveredPath_ctor(path, source, flags);
				made = FinishPath(path, target, &DAT_142d7ecd8);
			}
			else
				made = 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			Path_FUN_1411fec10<0x98>* path = (Path_FUN_1411fec10<0x98>*)HeapAllocate(0xB8);
			if (path)
			{
				CombatSharedPathT_ctor_2(path, source, flags);
				made = FinishPath(path, target, &DAT_142d7edd8);
			}
			else
				made = 0;
		}
		else
		{
			Path_FUN_1411fec10<0x40>* path = (Path_FUN_1411fec10<0x40>*)HeapAllocate(0x60);
			if (path)
			{
				CombatPath_ctor(path, source, flags);
				made = FinishPath(path, target, &DAT_142d7ebd8);
			}
			else
				made = 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411fec10

// @f4 0x1411feeb0
// CombatPathUtilities::CreateCombatPath<CombatPathRequestMultiGoal,CombatPathDestinationRefs>   combatpathutilities.inl:55
namespace f4m_1411feec0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411feec0;

struct Flags_FUN_1411feec0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411feec0
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411feec0* self, Flags_FUN_1411feec0 flags); // 0xA8
};

struct Made_FUN_1411feec0
{
	MadeVtbl_FUN_1411feec0* vtbl;
};

struct Counted_FUN_1411feec0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411feec0
{
	uint8_t pad00[0x40];
	Counted_FUN_1411feec0* counted; // 0x40
};

struct Source_FUN_1411feec0
{
	uint8_t pad00[0x328];
	Holder_FUN_1411feec0* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_FUN_1411feec0* source, Flags_FUN_1411feec0 flags);
bool TESObjectREFR_IsCellAttached(Source_FUN_1411feec0* source);
Made_FUN_1411feec0* CombatPathT_ctor_28(void* memory, Source_FUN_1411feec0* source, void* target, Flags_FUN_1411feec0 flags);
Made_FUN_1411feec0* CombatPathT_ctor_29(void* memory, Source_FUN_1411feec0* source, void* target, Flags_FUN_1411feec0 flags);
Made_FUN_1411feec0* CombatPathT_ctor_30(void* memory, Source_FUN_1411feec0* source, void* target, Flags_FUN_1411feec0 flags);
Made_FUN_1411feec0* CombatPathT_ctor_31(void* memory, Source_FUN_1411feec0* source, void* target, Flags_FUN_1411feec0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411feec0* CombatPathUtilities_CreateCombatPath_12(Source_FUN_1411feec0* source, void* target, Flags_FUN_1411feec0 flags)
{
	Made_FUN_1411feec0* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0x128);
			made = memory ? CombatPathT_ctor_28(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xD0);
			made = memory ? CombatPathT_ctor_29(memory, source, target, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xF0);
			made = memory ? CombatPathT_ctor_30(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x98);
			made = memory ? CombatPathT_ctor_31(memory, source, target, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411feec0

// @f4 0x1411ff0c0
// CombatPathUtilities::CreateCombatPath<CombatPathRequestOrbit,CombatPathDestinationLocation>   combatpathutilities.inl:69
namespace f4m_1411ff0d0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411ff0d0;

struct Flags_FUN_1411ff0d0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411ff0d0
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411ff0d0* self, Flags_FUN_1411ff0d0 flags); // 0xA8
};

struct Made_FUN_1411ff0d0
{
	MadeVtbl_FUN_1411ff0d0* vtbl;
};

struct Counted_FUN_1411ff0d0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411ff0d0
{
	uint8_t pad00[0x40];
	Counted_FUN_1411ff0d0* counted; // 0x40
};

struct Source_FUN_1411ff0d0
{
	uint8_t pad00[0x328];
	Holder_FUN_1411ff0d0* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_FUN_1411ff0d0* source, Flags_FUN_1411ff0d0 flags);
bool TESObjectREFR_IsCellAttached(Source_FUN_1411ff0d0* source);
Made_FUN_1411ff0d0* CombatPathT_ctor_32(void* memory, Source_FUN_1411ff0d0* source, void* target, void* extra, Flags_FUN_1411ff0d0 flags);
Made_FUN_1411ff0d0* CombatPathT_ctor_33(void* memory, Source_FUN_1411ff0d0* source, void* target, void* extra, Flags_FUN_1411ff0d0 flags);
Made_FUN_1411ff0d0* CombatPathT_ctor_34(void* memory, Source_FUN_1411ff0d0* source, void* target, void* extra, Flags_FUN_1411ff0d0 flags);
Made_FUN_1411ff0d0* CombatPathT_ctor_35(void* memory, Source_FUN_1411ff0d0* source, void* target, void* extra, Flags_FUN_1411ff0d0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411ff0d0* CombatPathUtilities_CreateCombatPath_13(Source_FUN_1411ff0d0* source, void* target, void* extra, Flags_FUN_1411ff0d0 flags)
{
	Made_FUN_1411ff0d0* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0x100);
			made = memory ? CombatPathT_ctor_32(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xA8);
			made = memory ? CombatPathT_ctor_33(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xC8);
			made = memory ? CombatPathT_ctor_34(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x70);
			made = memory ? CombatPathT_ctor_35(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411ff0d0

// @f4 0x1411ff300
// CombatPathUtilities::CreateCombatPath<CombatPathRequestRotatePath,CombatPathDestinationLocation>   combatpathutilities.inl:55
namespace f4m_1411ff310 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

struct CombatFlags {
    unsigned __int64 Flags;
};

struct CombatGroup {
    char _pad0[0x30];
    unsigned int iSize;
};

struct CombatController {
    char _pad0[0x40];
    CombatGroup* pCombatGroup;
};

struct Actor {
    char _pad0[0x328];
    CombatController* pCombatController;
};

struct CombatPathDestinationLocation {
};

struct CombatPathVTable {
    char _pad0[0xa8];
    void (*BuildRequest)(void*, unsigned __int64);
};

struct CombatPath {
    CombatPathVTable* vtbl;
};

char TESObjectREFR_IsCellAttached(Actor*);
char CombatPathUtilities_CheckUseCoveredPath(Actor*, unsigned __int64);
void* CombatPathT_ctor_36(void*, Actor*, const CombatPathDestinationLocation*, unsigned __int64);
void* CombatPathT_ctor_37(void*, Actor*, const CombatPathDestinationLocation*, unsigned __int64);
void* CombatPathT_ctor_38(void*, Actor*, const CombatPathDestinationLocation*, unsigned __int64);
void* CombatPathT_ctor_39(void*, Actor*, const CombatPathDestinationLocation*, unsigned __int64);
void* MemoryManager_Allocate(void*, unsigned __int64, int, int);
void MemoryManager_UpdateInitState(unsigned char*, unsigned*);

// CreateCombatPath<CombatPathRequestRotatePath, CombatPathDestinationLocation>  // src: PDB 1.10.155
CombatPath* CombatPathUtilities_CreateCombatPath_14(Actor* apActor, const CombatPathDestinationLocation* arDestination, CombatFlags aParameters)
{
    CombatPath* path;

    if (CombatPathUtilities_CheckUseCoveredPath(apActor, aParameters.Flags) != 0)
    {
        if (((unsigned char)(aParameters.Flags >> 15) & 1) &&
            (((unsigned char)(aParameters.Flags >> 34) & 1) ||
             (apActor->pCombatController != nullptr &&
              apActor->pCombatController->pCombatGroup->iSize > 1 &&
              TESObjectREFR_IsCellAttached(apActor) != 0)))
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            void* mem = MemoryManager_Allocate(DAT_1438cc980, 0xf8, 0, 0);
            if (mem)
            {
                path = (CombatPath*)CombatPathT_ctor_36(mem, apActor, arDestination, aParameters.Flags);
                goto done;
            }
        }
        else
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            void* mem = MemoryManager_Allocate(DAT_1438cc980, 0xa0, 0, 0);
            if (mem)
            {
                path = (CombatPath*)CombatPathT_ctor_38(mem, apActor, arDestination, aParameters.Flags);
                goto done;
            }
        }
    }
    else
    {
        if (((unsigned char)(aParameters.Flags >> 15) & 1) &&
            (((unsigned char)(aParameters.Flags >> 34) & 1) ||
             (apActor->pCombatController != nullptr &&
              apActor->pCombatController->pCombatGroup->iSize > 1 &&
              TESObjectREFR_IsCellAttached(apActor) != 0)))
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            void* mem = MemoryManager_Allocate(DAT_1438cc980, 0xc0, 0, 0);
            if (mem)
            {
                path = (CombatPath*)CombatPathT_ctor_37(mem, apActor, arDestination, aParameters.Flags);
                goto done;
            }
        }
        else
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            void* mem = MemoryManager_Allocate(DAT_1438cc980, 0x68, 0, 0);
            if (mem)
            {
                path = (CombatPath*)CombatPathT_ctor_39(mem, apActor, arDestination, aParameters.Flags);
                goto done;
            }
        }
    }

    path = nullptr;

done:
    path->vtbl->BuildRequest(path, aParameters.Flags);
    return path;
}
}   // namespace f4m_1411ff310

// @f4 0x1411ff510
// CombatPathUtilities::CreateCombatPath<CombatPathRequestStandard,CombatPathDestinationActor>   combatpathutilities.inl:55
namespace f4m_1411ff520 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411ff520;

struct Flags_FUN_1411ff520
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411ff520
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411ff520* self, Flags_FUN_1411ff520 flags); // 0xA8
};

struct Made_FUN_1411ff520
{
	MadeVtbl_FUN_1411ff520* vtbl;
};

struct Counted_FUN_1411ff520
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411ff520
{
	uint8_t pad00[0x40];
	Counted_FUN_1411ff520* counted; // 0x40
};

struct Source_FUN_1411ff520
{
	uint8_t pad00[0x328];
	Holder_FUN_1411ff520* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_FUN_1411ff520* source, Flags_FUN_1411ff520 flags);
bool TESObjectREFR_IsCellAttached(Source_FUN_1411ff520* source);
Made_FUN_1411ff520* CombatPathT_ctor_40(void* memory, Source_FUN_1411ff520* source, void* target, Flags_FUN_1411ff520 flags);
Made_FUN_1411ff520* CombatPathT_ctor_41(void* memory, Source_FUN_1411ff520* source, void* target, Flags_FUN_1411ff520 flags);
Made_FUN_1411ff520* CombatPathT_ctor_42(void* memory, Source_FUN_1411ff520* source, void* target, Flags_FUN_1411ff520 flags);
Made_FUN_1411ff520* CombatPathT_ctor_43(void* memory, Source_FUN_1411ff520* source, void* target, Flags_FUN_1411ff520 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411ff520* CombatPathUtilities_CreateCombatPath_15(Source_FUN_1411ff520* source, void* target, Flags_FUN_1411ff520 flags)
{
	Made_FUN_1411ff520* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0x118);
			made = memory ? CombatPathT_ctor_40(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xC0);
			made = memory ? CombatPathT_ctor_41(memory, source, target, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xE0);
			made = memory ? CombatPathT_ctor_42(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x88);
			made = memory ? CombatPathT_ctor_43(memory, source, target, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411ff520

// @f4 0x1411ff720
// CombatPathUtilities::CreateCombatPath<CombatPathRequestStandard,CombatPathDestinationLocation>   combatpathutilities.inl:55
namespace f4m_1411ff730 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411ff730;

struct Flags_FUN_1411ff730
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411ff730
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411ff730* self, Flags_FUN_1411ff730 flags); // 0xA8
};

struct Made_FUN_1411ff730
{
	MadeVtbl_FUN_1411ff730* vtbl;
};

struct Counted_FUN_1411ff730
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411ff730
{
	uint8_t pad00[0x40];
	Counted_FUN_1411ff730* counted; // 0x40
};

struct Source_FUN_1411ff730
{
	uint8_t pad00[0x328];
	Holder_FUN_1411ff730* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_FUN_1411ff730* source, Flags_FUN_1411ff730 flags);
bool TESObjectREFR_IsCellAttached(Source_FUN_1411ff730* source);
Made_FUN_1411ff730* CombatPathT_ctor_44(void* memory, Source_FUN_1411ff730* source, void* target, Flags_FUN_1411ff730 flags);
Made_FUN_1411ff730* CombatPathT_ctor_45(void* memory, Source_FUN_1411ff730* source, void* target, Flags_FUN_1411ff730 flags);
Made_FUN_1411ff730* CombatPathT_ctor_46(void* memory, Source_FUN_1411ff730* source, void* target, Flags_FUN_1411ff730 flags);
Made_FUN_1411ff730* CombatPathT_ctor_47(void* memory, Source_FUN_1411ff730* source, void* target, Flags_FUN_1411ff730 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411ff730* CombatPathUtilities_CreateCombatPath_2(Source_FUN_1411ff730* source, void* target, Flags_FUN_1411ff730 flags)
{
	Made_FUN_1411ff730* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xF8);
			made = memory ? CombatPathT_ctor_44(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xA0);
			made = memory ? CombatPathT_ctor_45(memory, source, target, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xC0);
			made = memory ? CombatPathT_ctor_46(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x68);
			made = memory ? CombatPathT_ctor_47(memory, source, target, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411ff730

// @f4 0x1411ff930
// CombatPathUtilities::CreateCombatPath<CombatPathRequestStandard,CombatPathDestinationRef>   combatpathutilities.inl:55
namespace f4m_1411ff940 {
// Picks one of four handler types from two checks, allocates and builds it,
// then hands the flags to the new handler.

struct HandlerFlags
{
    uint64_t bits;
};

struct HandlerCount
{
    uint64_t unk00[6];
    uint32_t count;              // +0x30
};

struct HandlerInfo
{
    uint64_t      unk00[8];
    HandlerCount* counts;        // +0x40
};

class Handler
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20();
    virtual void SetFlags(HandlerFlags flags);   // +0xa8
};

class HandlerOwner
{
public:
    Handler* CombatPathUtilities_CreateCombatPath_4(void* data, HandlerFlags flags);
    bool UseFullHandler(HandlerFlags flags);

    uint64_t     unk00[101];
    HandlerInfo* info;           // +0x328
};

bool     CombatPathUtilities_CheckUseCoveredPath(HandlerOwner* owner, HandlerFlags flags);
bool     TESObjectREFR_IsCellAttached(HandlerOwner* owner);
void     MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void*    MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, bool aligned);
Handler* CombatPathT_ctor_48(void* mem, HandlerOwner* owner, void* data, HandlerFlags flags);
Handler* CombatPathT_ctor_49(void* mem, HandlerOwner* owner, void* data, HandlerFlags flags);
Handler* CombatPathT_ctor_50(void* mem, HandlerOwner* owner, void* data, HandlerFlags flags);
Handler* CombatPathT_ctor_51(void* mem, HandlerOwner* owner, void* data, HandlerFlags flags);
extern uint8_t  DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void* HandlerAlloc(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

inline bool HandlerOwner::UseFullHandler(HandlerFlags flags)
{
    if ((bool)((flags.bits >> 15) & 1)) {
        if ((bool)((flags.bits >> 34) & 1))
            return true;
        if (info && info->counts->count > 1 && TESObjectREFR_IsCellAttached(this))
            return true;
    }
    return false;
}

Handler* HandlerOwner::CombatPathUtilities_CreateCombatPath_4(void* data, HandlerFlags flags)
{
    Handler* handler;
    if (CombatPathUtilities_CheckUseCoveredPath(this, flags)) {
        if (UseFullHandler(flags)) {
            void* mem = HandlerAlloc(0x110);
            handler = mem ? CombatPathT_ctor_48(mem, this, data, flags) : 0;
        } else {
            void* mem = HandlerAlloc(0xb8);
            handler = mem ? CombatPathT_ctor_49(mem, this, data, flags) : 0;
        }
    } else {
        if (UseFullHandler(flags)) {
            void* mem = HandlerAlloc(0xd8);
            handler = mem ? CombatPathT_ctor_50(mem, this, data, flags) : 0;
        } else {
            void* mem = HandlerAlloc(0x80);
            handler = mem ? CombatPathT_ctor_51(mem, this, data, flags) : 0;
        }
    }
    handler->SetFlags(flags);
    return handler;
}
}   // namespace f4m_1411ff940

// @f4 0x1411ffb40
// CombatPathUtilities::CreateCombatPath<CombatPathRequestStraightPath,CombatPathDestinationLocation>   combatpathutilities.inl:55
namespace f4m_1411ffb50 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411ffb50;

struct Flags_FUN_1411ffb50
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411ffb50
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411ffb50* self, Flags_FUN_1411ffb50 flags); // 0xA8
};

struct Made_FUN_1411ffb50
{
	MadeVtbl_FUN_1411ffb50* vtbl;
};

struct Counted_FUN_1411ffb50
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411ffb50
{
	uint8_t pad00[0x40];
	Counted_FUN_1411ffb50* counted; // 0x40
};

struct Source_FUN_1411ffb50
{
	uint8_t pad00[0x328];
	Holder_FUN_1411ffb50* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_FUN_1411ffb50* source, Flags_FUN_1411ffb50 flags);
bool TESObjectREFR_IsCellAttached(Source_FUN_1411ffb50* source);
Made_FUN_1411ffb50* CombatPathT_ctor_52(void* memory, Source_FUN_1411ffb50* source, void* target, Flags_FUN_1411ffb50 flags);
Made_FUN_1411ffb50* CombatPathT_ctor_53(void* memory, Source_FUN_1411ffb50* source, void* target, Flags_FUN_1411ffb50 flags);
Made_FUN_1411ffb50* CombatPathT_ctor_54(void* memory, Source_FUN_1411ffb50* source, void* target, Flags_FUN_1411ffb50 flags);
Made_FUN_1411ffb50* CombatPathT_ctor_55(void* memory, Source_FUN_1411ffb50* source, void* target, Flags_FUN_1411ffb50 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411ffb50* CombatPathUtilities_CreateCombatPath_5(Source_FUN_1411ffb50* source, void* target, Flags_FUN_1411ffb50 flags)
{
	Made_FUN_1411ffb50* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xF8);
			made = memory ? CombatPathT_ctor_52(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xA0);
			made = memory ? CombatPathT_ctor_53(memory, source, target, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xC0);
			made = memory ? CombatPathT_ctor_54(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x68);
			made = memory ? CombatPathT_ctor_55(memory, source, target, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411ffb50

// @f4 0x1411ffd50
// CombatPathUtilities::CreateCombatPath<CombatPathRequestWeightedMultiGoal,CombatPathDestinationLocations>   combatpathutilities.inl:69
namespace f4m_1411ffd60 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411ffd60;

struct Flags_FUN_1411ffd60
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411ffd60
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411ffd60* self, Flags_FUN_1411ffd60 flags); // 0xA8
};

struct Made_FUN_1411ffd60
{
	MadeVtbl_FUN_1411ffd60* vtbl;
};

struct Counted_FUN_1411ffd60
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411ffd60
{
	uint8_t pad00[0x40];
	Counted_FUN_1411ffd60* counted; // 0x40
};

struct Source_FUN_1411ffd60
{
	uint8_t pad00[0x328];
	Holder_FUN_1411ffd60* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_FUN_1411ffd60* source, Flags_FUN_1411ffd60 flags);
bool TESObjectREFR_IsCellAttached(Source_FUN_1411ffd60* source);
Made_FUN_1411ffd60* CombatPathT_ctor_56(void* memory, Source_FUN_1411ffd60* source, void* target, void* extra, Flags_FUN_1411ffd60 flags);
Made_FUN_1411ffd60* CombatPathT_ctor_57(void* memory, Source_FUN_1411ffd60* source, void* target, void* extra, Flags_FUN_1411ffd60 flags);
Made_FUN_1411ffd60* CombatPathT_ctor_58(void* memory, Source_FUN_1411ffd60* source, void* target, void* extra, Flags_FUN_1411ffd60 flags);
Made_FUN_1411ffd60* CombatPathT_ctor_59(void* memory, Source_FUN_1411ffd60* source, void* target, void* extra, Flags_FUN_1411ffd60 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411ffd60* CombatPathUtilities_CreateCombatPath_16(Source_FUN_1411ffd60* source, void* target, void* extra, Flags_FUN_1411ffd60 flags)
{
	Made_FUN_1411ffd60* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? CombatPathT_ctor_56(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? CombatPathT_ctor_57(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0xD0);
			made = memory ? CombatPathT_ctor_58(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x78);
			made = memory ? CombatPathT_ctor_59(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411ffd60

// @f4 0x1411fff90
// CombatPathUtilities::CreateCombatPath<CombatPathRequestWeightedMultiGoal,CombatPathDestinationRefs>   combatpathutilities.inl:69
namespace f4m_1411fffa0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411fffa0;

struct Flags_FUN_1411fffa0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411fffa0
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411fffa0* self, Flags_FUN_1411fffa0 flags); // 0xA8
};

struct Made_FUN_1411fffa0
{
	MadeVtbl_FUN_1411fffa0* vtbl;
};

struct Counted_FUN_1411fffa0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411fffa0
{
	uint8_t pad00[0x40];
	Counted_FUN_1411fffa0* counted; // 0x40
};

struct Source_FUN_1411fffa0
{
	uint8_t pad00[0x328];
	Holder_FUN_1411fffa0* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_FUN_1411fffa0* source, Flags_FUN_1411fffa0 flags);
bool TESObjectREFR_IsCellAttached(Source_FUN_1411fffa0* source);
Made_FUN_1411fffa0* CombatPathT_ctor_60(void* memory, Source_FUN_1411fffa0* source, void* target, void* extra, Flags_FUN_1411fffa0 flags);
Made_FUN_1411fffa0* CombatPathT_ctor_61(void* memory, Source_FUN_1411fffa0* source, void* target, void* extra, Flags_FUN_1411fffa0 flags);
Made_FUN_1411fffa0* CombatPathT_ctor_62(void* memory, Source_FUN_1411fffa0* source, void* target, void* extra, Flags_FUN_1411fffa0 flags);
Made_FUN_1411fffa0* CombatPathT_ctor_63(void* memory, Source_FUN_1411fffa0* source, void* target, void* extra, Flags_FUN_1411fffa0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411fffa0* CombatPathUtilities_CreateCombatPath_17(Source_FUN_1411fffa0* source, void* target, void* extra, Flags_FUN_1411fffa0 flags)
{
	Made_FUN_1411fffa0* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0x140);
			made = memory ? CombatPathT_ctor_60(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xE8);
			made = memory ? CombatPathT_ctor_61(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && TESObjectREFR_IsCellAttached(source))))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? CombatPathT_ctor_62(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? CombatPathT_ctor_63(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411fffa0

// @f4 0x141200370
// FindFirstGreaterEqualSorted<BSTTuple3<unsigned int,float,NiPoint3>,<lambda_0e6d97101794a3d044c9f7780901af2e>,BSTArrayHeapAllocator,BSTTuple3<unsigned int,float,NiPoint3> >   bstarrayalg.inl:262
namespace f4m_141200380 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) {
            return iFound;
        }
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x141200380
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor)
{
    bool arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class NiPoint3 { public: float x, y, z; };
template<class A, class B, class C>
struct BSTTuple3 { A First; B Second; C Third; };
typedef BSTTuple3<unsigned, float, NiPoint3> SearchKey;
struct ComparePathSamplesByIndex_0e6d9710 {
    int operator()(const SearchKey& lhs, const SearchKey& rhs) const {
        if (lhs.First > rhs.First) return 1;
        return lhs.First < rhs.First ? -1 : 0;
    }
};
template <> unsigned int FindFirstGreaterEqualSorted<SearchKey, ComparePathSamplesByIndex_0e6d9710, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const SearchKey& key, const ComparePathSamplesByIndex_0e6d9710& cmp) {
    bool found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace f4m_141200380

// @f4 0x141200400
// FindFirstGreaterEqualSorted<BSTTuple3<unsigned int,float,NiPoint3>,<lambda_0e6d97101794a3d044c9f7780901af2e>,BSTArrayHeapAllocator,BSTTuple3<unsigned int,float,NiPoint3> >   bstarrayalg.inl:210
namespace f4m_141200410 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x141200410
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class NiPoint3 { public: float x, y, z; };
template<class A, class B, class C>
struct BSTTuple3 { A First; B Second; C Third; };
typedef BSTTuple3<unsigned, float, NiPoint3> SearchKey;
struct ComparePathSamplesByIndex {
    int operator()(const SearchKey& lhs, const SearchKey& rhs) const {
        if (lhs.First > rhs.First) return 1;
        return lhs.First < rhs.First ? -1 : 0;
    }
};
template <> unsigned int FindFirstGreaterEqualSorted<SearchKey, ComparePathSamplesByIndex, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const SearchKey& key, const ComparePathSamplesByIndex& cmp, bool& found) {
    found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace f4m_141200410

// @f4 0x1412004a0
// FindFirstGreaterEqualSorted<BSTTuple3<unsigned int,float,NiPoint3>,<lambda_46dea275f282ce43bca873529ff1b674>,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.inl:210
namespace f4m_1412004b0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x1412004b0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class NiPoint3 { public: float x, y, z; };
template<class A, class B, class C>
struct BSTTuple3 { A First; B Second; C Third; };
typedef BSTTuple3<unsigned, float, NiPoint3> SearchKey;
struct CompareIndexToPathSample {
    int operator()(const unsigned& lhs, const SearchKey& rhs) const {
        if (lhs > rhs.First) return 1;
        return lhs < rhs.First ? -1 : 0;
    }
};
template <> unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareIndexToPathSample, BSTArrayHeapAllocator, unsigned>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const unsigned& key, const CompareIndexToPathSample& cmp, bool& found) {
    found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace f4m_1412004b0

// @f4 0x141200540
// FindFirstGreaterEqualSorted<BSTTuple3<unsigned int,float,NiPoint3>,<lambda_a795d787fbeb5761a998fa2376edb95b>,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.inl:210
namespace f4m_141200550 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x141200550
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class NiPoint3 { public: float x, y, z; };
template<class A, class B, class C>
struct BSTTuple3 { A First; B Second; C Third; };
typedef BSTTuple3<unsigned, float, NiPoint3> SearchKey;
struct CompareIndexToPathSample_a795d787 {
    int operator()(const unsigned& lhs, const SearchKey& rhs) const {
        if (lhs > rhs.First) return 1;
        return lhs < rhs.First ? -1 : 0;
    }
};
template <> unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareIndexToPathSample_a795d787, BSTArrayHeapAllocator, unsigned>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const unsigned& key, const CompareIndexToPathSample_a795d787& cmp, bool& found) {
    found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace f4m_141200550

// @f4 0x1412005e0
// FindFirstGreaterEqualSorted<BSTTuple3<unsigned int,float,NiPoint3>,<lambda_ca754c722aeb324fd5eea26f9b5132d7>,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.inl:210
namespace f4m_1412005f0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x1412005f0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class NiPoint3 { public: float x, y, z; };
template<class A, class B, class C>
struct BSTTuple3 { A First; B Second; C Third; };
typedef BSTTuple3<unsigned, float, NiPoint3> SearchKey;
struct CompareIndexToPathSample_ca754c72 {
    int operator()(const unsigned& lhs, const SearchKey& rhs) const {
        if (lhs > rhs.First) return 1;
        return lhs < rhs.First ? -1 : 0;
    }
};
template <> unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareIndexToPathSample_ca754c72, BSTArrayHeapAllocator, unsigned>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const unsigned& key, const CompareIndexToPathSample_ca754c72& cmp, bool& found) {
    found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace f4m_1412005f0

// @f4 0x141200c10
// SortedFind<BSTTuple3<unsigned int,float,NiPoint3>,<lambda_46dea275f282ce43bca873529ff1b674>,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.inl:372
namespace f4m_141200c20 {
template <class A, class B, class C> struct BSTTuple3 { A first; B second; C third; };
typedef BSTTuple3<unsigned int, float, NiPoint3> Tuple_141200c20;

template <class T> struct BSTArray_141200c20
{
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    const T& operator[](unsigned int auiIndex) const { return pData[auiIndex]; }
};

struct Lambda_141200c20
{
    int operator()(const unsigned int& arValue, const Tuple_141200c20& arItem) const
    {
        if (arValue > arItem.first)
            return 1;
        return (arValue < arItem.first) ? -1 : 0;
    }
};

unsigned int SortedFind_f(const BSTArray_141200c20<Tuple_141200c20>& arArray, const unsigned int& arValue, const Lambda_141200c20& arFunctor)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    bool bFound = false;
    int iLow = 0;
    if (arArray.uiSize == 0)
    {
        uiIndex = 0;
    }
    else
    {
        int iHigh = arArray.uiSize - 1;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iResult = arFunctor(arValue, arArray[iMid]);
            if (iResult > 0)
                iLow = iMid + 1;
            else if (iResult < 0)
                iHigh = iMid - 1;
            else
            {
                uiIndex = iMid;
                bFound = true;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = iLow;
    }
    return bFound ? uiIndex : 0xFFFFFFFF;
}
}   // namespace f4m_141200c20

// @f4 0x141200cb0
// SortedFind<BSTTuple3<unsigned int,float,NiPoint3>,<lambda_a795d787fbeb5761a998fa2376edb95b>,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.inl:372
namespace f4m_141200cc0 {
template <class A, class B, class C> struct BSTTuple3 { A first; B second; C third; };
typedef BSTTuple3<unsigned int, float, NiPoint3> Tuple_141200cc0;

template <class T> struct BSTArray_141200cc0
{
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    const T& operator[](unsigned int auiIndex) const { return pData[auiIndex]; }
};

struct Lambda_141200cc0
{
    int operator()(const unsigned int& arValue, const Tuple_141200cc0& arItem) const
    {
        if (arValue > arItem.first)
            return 1;
        return (arValue < arItem.first) ? -1 : 0;
    }
};

unsigned int SortedFind_2(const BSTArray_141200cc0<Tuple_141200cc0>& arArray, const unsigned int& arValue, const Lambda_141200cc0& arFunctor)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    bool bFound = false;
    int iLow = 0;
    if (arArray.uiSize == 0)
    {
        uiIndex = 0;
    }
    else
    {
        int iHigh = arArray.uiSize - 1;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iResult = arFunctor(arValue, arArray[iMid]);
            if (iResult > 0)
                iLow = iMid + 1;
            else if (iResult < 0)
                iHigh = iMid - 1;
            else
            {
                uiIndex = iMid;
                bFound = true;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = iLow;
    }
    return bFound ? uiIndex : 0xFFFFFFFF;
}
}   // namespace f4m_141200cc0

// @f4 0x141200d50
// SortedFind<BSTTuple3<unsigned int,float,NiPoint3>,<lambda_ca754c722aeb324fd5eea26f9b5132d7>,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.inl:372
namespace f4m_141200d60 {
struct Tuple3Item
{
    uint32_t key;
    float weight;
    float x;
    float y;
    float z;
};

struct Tuple3Array
{
    Tuple3Item* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
    uint32_t pad14;
};

struct CompareFunctor
{
    int32_t operator()(const uint32_t& a, const Tuple3Item& b) const
    {
        return (a > b.key) ? 1 : ((a < b.key) ? -1 : 0);
    }
};

uint32_t SortedFind_3(const Tuple3Array& arArray, const uint32_t& arValue, const CompareFunctor& arFunctor)
{
    bool found = false;
    uint32_t index = 0xFFFFFFFF;
    int32_t low = 0;

    if (arArray.size == 0)
    {
        index = 0;
    }
    else
    {
        int32_t high = static_cast<int32_t>(arArray.size) - 1;
        while (low <= high && index == 0xFFFFFFFF)
        {
            int32_t mid = low + ((high - low) >> 1);
            int32_t cmp = arFunctor(arValue, arArray.data[static_cast<uint32_t>(mid)]);
            if (cmp > 0)
            {
                low = mid + 1;
            }
            else if (cmp < 0)
            {
                high = mid - 1;
            }
            else
            {
                index = static_cast<uint32_t>(mid);
                found = true;
            }
        }
        if (index == 0xFFFFFFFF)
        {
            index = static_cast<uint32_t>(low);
        }
    }

    return found ? index : 0xFFFFFFFF;
}
}   // namespace f4m_141200d60

// @f4 0x141200df0
// SortedInsert<BSTTuple3<unsigned int,float,NiPoint3>,<lambda_0e6d97101794a3d044c9f7780901af2e>,BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_141200e00 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_f(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_Insert(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_f(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_141200e00

// @f4 0x141204750
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestFlight,CombatPathDestinationActor>::AutoRegisterCombatPath<CombatPathRequestFlight,CombatPathDestinationActor>
namespace f4m_141204760 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7cb30;
extern char DAT_142d7cb50;
extern char DAT_142d7cb70;
extern char DAT_142d7cb90;

void AutoRegisterCombatObject_ctor_57(Part* part);
void AutoRegisterCombatObject_ctor_39(Part* part);
void AutoRegisterCombatObject_ctor_21(Part* part);
void AutoRegisterCombatObject_ctor_3(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor(Request* object)
{
    AutoRegisterCombatObject_ctor_57(&object->part_00);
    AutoRegisterCombatObject_ctor_39(&object->part_08);
    AutoRegisterCombatObject_ctor_21(&object->part_10);
    AutoRegisterCombatObject_ctor_3(&object->part_18);
    object->part_00.vtable = &DAT_142d7cb30;
    object->part_08.vtable = &DAT_142d7cb50;
    object->part_10.vtable = &DAT_142d7cb70;
    object->part_18.vtable = &DAT_142d7cb90;
    return object;
}
}   // namespace f4m_141204760

// @f4 0x1412047d0
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestFlight,CombatPathDestinationLocation>::AutoRegisterCombatPath<CombatPathRequestFlight,CombatPathDestinationLocation>
namespace f4m_1412047e0 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7c630;
extern char DAT_142d7c650;
extern char DAT_142d7c670;
extern char DAT_142d7c690;

void AutoRegisterCombatObject_ctor_58(Part* part);
void AutoRegisterCombatObject_ctor_40(Part* part);
void AutoRegisterCombatObject_ctor_22(Part* part);
void AutoRegisterCombatObject_ctor_4(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_2(Request* object)
{
    AutoRegisterCombatObject_ctor_58(&object->part_00);
    AutoRegisterCombatObject_ctor_40(&object->part_08);
    AutoRegisterCombatObject_ctor_22(&object->part_10);
    AutoRegisterCombatObject_ctor_4(&object->part_18);
    object->part_00.vtable = &DAT_142d7c630;
    object->part_08.vtable = &DAT_142d7c650;
    object->part_10.vtable = &DAT_142d7c670;
    object->part_18.vtable = &DAT_142d7c690;
    return object;
}
}   // namespace f4m_1412047e0

// @f4 0x141204850
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestFlight,CombatPathDestinationRef>::AutoRegisterCombatPath<CombatPathRequestFlight,CombatPathDestinationRef>
namespace f4m_141204860 {
struct FlightReferenceRegistration;
void AutoRegisterCombatObject_ctor_59(FlightReferenceRegistration* registration);

struct FlightReferenceRegistration
{
    const void* dispatch;
    FlightReferenceRegistration() { AutoRegisterCombatObject_ctor_59(this); }
};

struct FlightPathRegistration;
void AutoRegisterCombatObject_ctor_41(FlightPathRegistration* registration);

struct FlightPathRegistration
{
    const void* dispatch;
    FlightPathRegistration() { AutoRegisterCombatObject_ctor_41(this); }
};

struct FlightDestinationRegistration;
void AutoRegisterCombatObject_ctor_23(FlightDestinationRegistration* registration);

struct FlightDestinationRegistration
{
    const void* dispatch;
    FlightDestinationRegistration() { AutoRegisterCombatObject_ctor_23(this); }
};

struct FlightRequestRegistration;
void AutoRegisterCombatObject_ctor_5(FlightRequestRegistration* registration);

struct FlightRequestRegistration
{
    const void* dispatch;
    FlightRequestRegistration() { AutoRegisterCombatObject_ctor_5(this); }
};

extern const void* DAT_142d7c8b0[];
extern const void* DAT_142d7c8d0[];
extern const void* DAT_142d7c8f0[];
extern const void* DAT_142d7c910[];

struct CombatFlightRegistration : FlightReferenceRegistration, FlightPathRegistration, FlightDestinationRegistration, FlightRequestRegistration
{
    CombatFlightRegistration();
    CombatFlightRegistration* AutoRegisterCombatPath_ctor_3();
};

__forceinline CombatFlightRegistration::CombatFlightRegistration()
{
    FlightReferenceRegistration::dispatch = DAT_142d7c8b0;
    FlightPathRegistration::dispatch = DAT_142d7c8d0;
    FlightDestinationRegistration::dispatch = DAT_142d7c8f0;
    FlightRequestRegistration::dispatch = DAT_142d7c910;
}

CombatFlightRegistration* CombatFlightRegistration::AutoRegisterCombatPath_ctor_3()
{
    this->CombatFlightRegistration::CombatFlightRegistration();
    return this;
}
}   // namespace f4m_141204860

// @f4 0x1412048d0
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestFlyingAttack,CombatPathDestinationNone>::AutoRegisterCombatPath<CombatPathRequestFlyingAttack,CombatPathDestinationNone>
namespace f4m_1412048e0 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7d530;
extern char DAT_142d7d550;
extern char DAT_142d7d570;
extern char DAT_142d7d590;

void AutoRegisterCombatObject_ctor_60(Part* part);
void AutoRegisterCombatObject_ctor_42(Part* part);
void AutoRegisterCombatObject_ctor_24(Part* part);
void AutoRegisterCombatObject_ctor_6(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_4(Request* object)
{
    AutoRegisterCombatObject_ctor_60(&object->part_00);
    AutoRegisterCombatObject_ctor_42(&object->part_08);
    AutoRegisterCombatObject_ctor_24(&object->part_10);
    AutoRegisterCombatObject_ctor_6(&object->part_18);
    object->part_00.vtable = &DAT_142d7d530;
    object->part_08.vtable = &DAT_142d7d550;
    object->part_10.vtable = &DAT_142d7d570;
    object->part_18.vtable = &DAT_142d7d590;
    return object;
}
}   // namespace f4m_1412048e0

// @f4 0x141204950
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestHover,CombatPathDestinationNone>::AutoRegisterCombatPath<CombatPathRequestHover,CombatPathDestinationNone>
namespace f4m_141204960 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7d2b0;
extern char DAT_142d7d2d0;
extern char DAT_142d7d2f0;
extern char DAT_142d7d310;

void AutoRegisterCombatObject_ctor_61(Part* part);
void AutoRegisterCombatObject_ctor_43(Part* part);
void AutoRegisterCombatObject_ctor_25(Part* part);
void AutoRegisterCombatObject_ctor_7(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_5(Request* object)
{
    AutoRegisterCombatObject_ctor_61(&object->part_00);
    AutoRegisterCombatObject_ctor_43(&object->part_08);
    AutoRegisterCombatObject_ctor_25(&object->part_10);
    AutoRegisterCombatObject_ctor_7(&object->part_18);
    object->part_00.vtable = &DAT_142d7d2b0;
    object->part_08.vtable = &DAT_142d7d2d0;
    object->part_10.vtable = &DAT_142d7d2f0;
    object->part_18.vtable = &DAT_142d7d310;
    return object;
}
}   // namespace f4m_141204960

// @f4 0x1412049d0
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestLanding,CombatPathDestinationLocation>::AutoRegisterCombatPath<CombatPathRequestLanding,CombatPathDestinationLocation>
namespace f4m_1412049e0 {
extern "C" void AutoRegisterCombatObject_ctor_62(void* object);
extern "C" void AutoRegisterCombatObject_ctor_44(void* object);
extern "C" void AutoRegisterCombatObject_ctor_26(void* object);
extern "C" void AutoRegisterCombatObject_ctor_8(void* object);

extern "C" uint8_t DAT_142d7d030[];
extern "C" uint8_t DAT_142d7d050[];
extern "C" uint8_t DAT_142d7d070[];
extern "C" uint8_t DAT_142d7d090[];

// One base subobject: only its vtable pointer is modelled.
// src: RTTI (class keys ??_7?$AutoRegisterCombatPath@VCombatPathRequestLanding@@
// VCombatPathDestinationLocation@@@?A0x080ae965@@6B@ and its secondary bases)
struct BaseSlot
{
    void* m_pVtable;
};

// The landing-path object: four polymorphic bases laid out at 0, 8, 0x10, 0x18.
// src: RTTI (class keys above)
struct CombatPathLanding
{
    BaseSlot m_kBase0;  // 0x00
    BaseSlot m_kBase1;  // 0x08
    BaseSlot m_kBase2;  // 0x10
    BaseSlot m_kBase3;  // 0x18
};

// src: reasoned name — constructs the four bases and installs their vtables.
CombatPathLanding* CombatPathLanding_Ctor(CombatPathLanding* self)
{
    AutoRegisterCombatObject_ctor_62(&self->m_kBase0);
    AutoRegisterCombatObject_ctor_44(&self->m_kBase1);
    AutoRegisterCombatObject_ctor_26(&self->m_kBase2);
    AutoRegisterCombatObject_ctor_8(&self->m_kBase3);

    self->m_kBase0.m_pVtable = DAT_142d7d030;
    self->m_kBase1.m_pVtable = DAT_142d7d050;
    self->m_kBase2.m_pVtable = DAT_142d7d070;
    self->m_kBase3.m_pVtable = DAT_142d7d090;

    return self;
}
}   // namespace f4m_1412049e0

// @f4 0x141204a50
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestMultiGoal,CombatPathDestinationLocations>::AutoRegisterCombatPath<CombatPathRequestMultiGoal,CombatPathDestinationLocations>
namespace f4m_141204a60 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7b730;
extern char DAT_142d7b750;
extern char DAT_142d7b770;
extern char DAT_142d7b790;

void AutoRegisterCombatObject_ctor_63(Part* part);
void AutoRegisterCombatObject_ctor_45(Part* part);
void AutoRegisterCombatObject_ctor_27(Part* part);
void AutoRegisterCombatObject_ctor_9(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_6(Request* object)
{
    AutoRegisterCombatObject_ctor_63(&object->part_00);
    AutoRegisterCombatObject_ctor_45(&object->part_08);
    AutoRegisterCombatObject_ctor_27(&object->part_10);
    AutoRegisterCombatObject_ctor_9(&object->part_18);
    object->part_00.vtable = &DAT_142d7b730;
    object->part_08.vtable = &DAT_142d7b750;
    object->part_10.vtable = &DAT_142d7b770;
    object->part_18.vtable = &DAT_142d7b790;
    return object;
}
}   // namespace f4m_141204a60

// @f4 0x141204ad0
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestMultiGoal,CombatPathDestinationRefs>::AutoRegisterCombatPath<CombatPathRequestMultiGoal,CombatPathDestinationRefs>
namespace f4m_141204ae0 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7b9b0;
extern char DAT_142d7b9d0;
extern char DAT_142d7b9f0;
extern char DAT_142d7ba10;

void AutoRegisterCombatObject_ctor_64(Part* part);
void AutoRegisterCombatObject_ctor_46(Part* part);
void AutoRegisterCombatObject_ctor_28(Part* part);
void AutoRegisterCombatObject_ctor_10(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_7(Request* object)
{
    AutoRegisterCombatObject_ctor_64(&object->part_00);
    AutoRegisterCombatObject_ctor_46(&object->part_08);
    AutoRegisterCombatObject_ctor_28(&object->part_10);
    AutoRegisterCombatObject_ctor_10(&object->part_18);
    object->part_00.vtable = &DAT_142d7b9b0;
    object->part_08.vtable = &DAT_142d7b9d0;
    object->part_10.vtable = &DAT_142d7b9f0;
    object->part_18.vtable = &DAT_142d7ba10;
    return object;
}
}   // namespace f4m_141204ae0

// @f4 0x141204b50
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestOrbit,CombatPathDestinationLocation>::AutoRegisterCombatPath<CombatPathRequestOrbit,CombatPathDestinationLocation>
namespace f4m_141204b60 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7cdb0;
extern char DAT_142d7cdd0;
extern char DAT_142d7cdf0;
extern char DAT_142d7ce10;

void AutoRegisterCombatObject_ctor_74(Part* part);
void AutoRegisterCombatObject_ctor_47(Part* part);
void AutoRegisterCombatObject_ctor_29(Part* part);
void AutoRegisterCombatObject_ctor_11(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_8(Request* object)
{
    AutoRegisterCombatObject_ctor_74(&object->part_00);
    AutoRegisterCombatObject_ctor_47(&object->part_08);
    AutoRegisterCombatObject_ctor_29(&object->part_10);
    AutoRegisterCombatObject_ctor_11(&object->part_18);
    object->part_00.vtable = &DAT_142d7cdb0;
    object->part_08.vtable = &DAT_142d7cdd0;
    object->part_10.vtable = &DAT_142d7cdf0;
    object->part_18.vtable = &DAT_142d7ce10;
    return object;
}
}   // namespace f4m_141204b60

// @f4 0x141204bd0
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestRotatePath,CombatPathDestinationLocation>::AutoRegisterCombatPath<CombatPathRequestRotatePath,CombatPathDestinationLocation>
namespace f4m_141204be0 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7c3b0;
extern char DAT_142d7c3d0;
extern char DAT_142d7c3f0;
extern char DAT_142d7c410;

void AutoRegisterCombatObject_ctor_65(Part* part);
void AutoRegisterCombatObject_ctor_48(Part* part);
void AutoRegisterCombatObject_ctor_30(Part* part);
void AutoRegisterCombatObject_ctor_12(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_9(Request* object)
{
    AutoRegisterCombatObject_ctor_65(&object->part_00);
    AutoRegisterCombatObject_ctor_48(&object->part_08);
    AutoRegisterCombatObject_ctor_30(&object->part_10);
    AutoRegisterCombatObject_ctor_12(&object->part_18);
    object->part_00.vtable = &DAT_142d7c3b0;
    object->part_08.vtable = &DAT_142d7c3d0;
    object->part_10.vtable = &DAT_142d7c3f0;
    object->part_18.vtable = &DAT_142d7c410;
    return object;
}
}   // namespace f4m_141204be0

// @f4 0x141204c50
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestStandard,CombatPathDestinationActor>::AutoRegisterCombatPath<CombatPathRequestStandard,CombatPathDestinationActor>
namespace f4m_141204c60 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7b4b0;
extern char DAT_142d7b4d0;
extern char DAT_142d7b4f0;
extern char DAT_142d7b510;

void AutoRegisterCombatObject_ctor_66(Part* part);
void AutoRegisterCombatObject_ctor_49(Part* part);
void AutoRegisterCombatObject_ctor_31(Part* part);
void AutoRegisterCombatObject_ctor_13(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_10(Request* object)
{
    AutoRegisterCombatObject_ctor_66(&object->part_00);
    AutoRegisterCombatObject_ctor_49(&object->part_08);
    AutoRegisterCombatObject_ctor_31(&object->part_10);
    AutoRegisterCombatObject_ctor_13(&object->part_18);
    object->part_00.vtable = &DAT_142d7b4b0;
    object->part_08.vtable = &DAT_142d7b4d0;
    object->part_10.vtable = &DAT_142d7b4f0;
    object->part_18.vtable = &DAT_142d7b510;
    return object;
}
}   // namespace f4m_141204c60

// @f4 0x141204cd0
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestStandard,CombatPathDestinationLocation>::AutoRegisterCombatPath<CombatPathRequestStandard,CombatPathDestinationLocation>
namespace f4m_141204ce0 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7afb0;
extern char DAT_142d7afd0;
extern char DAT_142d7aff0;
extern char DAT_142d7b010;

void AutoRegisterCombatObject_ctor_67(Part* part);
void AutoRegisterCombatObject_ctor_50(Part* part);
void AutoRegisterCombatObject_ctor_32(Part* part);
void AutoRegisterCombatObject_ctor_14(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_11(Request* object)
{
    AutoRegisterCombatObject_ctor_67(&object->part_00);
    AutoRegisterCombatObject_ctor_50(&object->part_08);
    AutoRegisterCombatObject_ctor_32(&object->part_10);
    AutoRegisterCombatObject_ctor_14(&object->part_18);
    object->part_00.vtable = &DAT_142d7afb0;
    object->part_08.vtable = &DAT_142d7afd0;
    object->part_10.vtable = &DAT_142d7aff0;
    object->part_18.vtable = &DAT_142d7b010;
    return object;
}
}   // namespace f4m_141204ce0

// @f4 0x141204d50
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestStandard,CombatPathDestinationRef>::AutoRegisterCombatPath<CombatPathRequestStandard,CombatPathDestinationRef>
namespace f4m_141204d60 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7b230;
extern char DAT_142d7b250;
extern char DAT_142d7b270;
extern char DAT_142d7b290;

void AutoRegisterCombatObject_ctor_68(Part* part);
void AutoRegisterCombatObject_ctor_51(Part* part);
void AutoRegisterCombatObject_ctor_33(Part* part);
void AutoRegisterCombatObject_ctor_15(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_12(Request* object)
{
    AutoRegisterCombatObject_ctor_68(&object->part_00);
    AutoRegisterCombatObject_ctor_51(&object->part_08);
    AutoRegisterCombatObject_ctor_33(&object->part_10);
    AutoRegisterCombatObject_ctor_15(&object->part_18);
    object->part_00.vtable = &DAT_142d7b230;
    object->part_08.vtable = &DAT_142d7b250;
    object->part_10.vtable = &DAT_142d7b270;
    object->part_18.vtable = &DAT_142d7b290;
    return object;
}
}   // namespace f4m_141204d60

// @f4 0x141204dd0
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestStraightPath,CombatPathDestinationLocation>::AutoRegisterCombatPath<CombatPathRequestStraightPath,CombatPathDestinationLocation>
namespace f4m_141204de0 {
struct PathFactoryRegistration
{
    const void* dispatch;
};

struct StraightPathRegistration
{
    PathFactoryRegistration location;
    PathFactoryRegistration target;
    PathFactoryRegistration cover;
    PathFactoryRegistration fallback;

    StraightPathRegistration* AutoRegisterCombatPath_ctor_13();
};

void AutoRegisterCombatObject_ctor_69(PathFactoryRegistration* registration) throw();
void AutoRegisterCombatObject_ctor_52(PathFactoryRegistration* registration) throw();
void AutoRegisterCombatObject_ctor_34(PathFactoryRegistration* registration) throw();
void AutoRegisterCombatObject_ctor_16(PathFactoryRegistration* registration) throw();

extern const void* const DAT_142d7c130[];
extern const void* const DAT_142d7c150[];
extern const void* const DAT_142d7c170[];
extern const void* const DAT_142d7c190[];

StraightPathRegistration* StraightPathRegistration::AutoRegisterCombatPath_ctor_13()
{
    AutoRegisterCombatObject_ctor_69(&location);
    AutoRegisterCombatObject_ctor_52(&target);
    AutoRegisterCombatObject_ctor_34(&cover);
    AutoRegisterCombatObject_ctor_16(&fallback);
    location.dispatch = DAT_142d7c130;
    target.dispatch = DAT_142d7c150;
    cover.dispatch = DAT_142d7c170;
    fallback.dispatch = DAT_142d7c190;
    return this;
}
}   // namespace f4m_141204de0

// @f4 0x141204e50
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestWeightedMultiGoal,CombatPathDestinationLocations>::AutoRegisterCombatPath<CombatPathRequestWeightedMultiGoal,CombatPathDestinationLocatio
namespace f4m_141204e60 {
void AutoRegisterCombatObject_ctor_17(char*);
void AutoRegisterCombatObject_ctor_35(char*);
void AutoRegisterCombatObject_ctor_53(char*);
void AutoRegisterCombatObject_ctor_70(char*);
extern char DAT_142d7bc30[];
extern char DAT_142d7bc50[];
extern char DAT_142d7bc70[];
extern char DAT_142d7bc90[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* AutoRegisterCombatPath_ctor_14(char* p0)
{
    AutoRegisterCombatObject_ctor_70(p0);
    AutoRegisterCombatObject_ctor_53((p0 + 0x8));
    AutoRegisterCombatObject_ctor_35((p0 + 0x10));
    AutoRegisterCombatObject_ctor_17((p0 + 0x18));
    *reinterpret_cast<char**>(p0) = DAT_142d7bc30;
    *reinterpret_cast<char**>((p0 + 0x8)) = DAT_142d7bc50;
    *reinterpret_cast<char**>((p0 + 0x10)) = DAT_142d7bc70;
    *reinterpret_cast<char**>((p0 + 0x18)) = DAT_142d7bc90;
    return p0;
}
}   // namespace f4m_141204e60

// @f4 0x141204ed0
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestWeightedMultiGoal,CombatPathDestinationRefs>::AutoRegisterCombatPath<CombatPathRequestWeightedMultiGoal,CombatPathDestinationRefs>
namespace f4m_141204ee0 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7beb0;
extern char DAT_142d7bed0;
extern char DAT_142d7bef0;
extern char DAT_142d7bf10;

void AutoRegisterCombatObject_ctor_71(Part* part);
void AutoRegisterCombatObject_ctor_54(Part* part);
void AutoRegisterCombatObject_ctor_36(Part* part);
void AutoRegisterCombatObject_ctor_18(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPath_ctor_15(Request* object)
{
    AutoRegisterCombatObject_ctor_71(&object->part_00);
    AutoRegisterCombatObject_ctor_54(&object->part_08);
    AutoRegisterCombatObject_ctor_36(&object->part_10);
    AutoRegisterCombatObject_ctor_18(&object->part_18);
    object->part_00.vtable = &DAT_142d7beb0;
    object->part_08.vtable = &DAT_142d7bed0;
    object->part_10.vtable = &DAT_142d7bef0;
    object->part_18.vtable = &DAT_142d7bf10;
    return object;
}
}   // namespace f4m_141204ee0

// @f4 0x14120dc90
// BSPathingStart::BSPathingStart   bspathingstart.h:50
namespace f4m_14120dca0 {
extern "C" void BSPathingLocation_ctor_2(void* self);

extern "C" void* BSPathingStart_ctor(void* self, void* unused, uint32_t flags, float value)
{
    BSPathingLocation_ctor_2(self);
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<float*>(p + 0x30) = value;
    p[0x2B] = static_cast<uint8_t>((p[0x2B] & 0xFC) | (flags & 0xFF));
    return self;
}
}   // namespace f4m_14120dca0

// @f4 0x141213730
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestFlight,CombatPathDestinationActor>::`scalar deleting destructor'
namespace f4m_141213740 {
extern const void* const DAT_142d096b8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestFlight; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestFlight(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = DAT_142d096b8;
    vtables[2] = DAT_142d096b8;
    vtables[1] = DAT_142d096b8;
    vtables[0] = DAT_142d096b8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141213740

// @f4 0x141213790
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestFlight,CombatPathDestinationLocation>::`scalar deleting destructor'
namespace f4m_1412137a0 {
extern const void* const DAT_142d096b8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestFlight; REASONED destroys the object and conditionally releases its storage.
void* AutoRegisterCombatPath_scalar_deleting_destructor(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = DAT_142d096b8;
    vtables[2] = DAT_142d096b8;
    vtables[1] = DAT_142d096b8;
    vtables[0] = DAT_142d096b8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1412137a0

// @f4 0x1412137f0
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestFlight,CombatPathDestinationRef>::`scalar deleting destructor'
namespace f4m_141213800 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct MultiBaseObject {
    void* baseVtable0;
    void* baseVtable1;
    void* baseVtable2;
    void* baseVtable3;
};

// Resets the vtable pointers of the four bases to the base vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatPath_scalar_deleting_destructor_2(MultiBaseObject* object, uint32_t flags)
{
    object->baseVtable3 = &DAT_142d096b8;
    object->baseVtable2 = &DAT_142d096b8;
    object->baseVtable1 = &DAT_142d096b8;
    object->baseVtable0 = &DAT_142d096b8;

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
}   // namespace f4m_141213800

// @f4 0x141213850
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestFlyingAttack,CombatPathDestinationNone>::`scalar deleting destructor'
namespace f4m_141213860 {
extern const void* const DAT_142d096b8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestFlyingAttack; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestFlyingAttack(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = DAT_142d096b8;
    vtables[2] = DAT_142d096b8;
    vtables[1] = DAT_142d096b8;
    vtables[0] = DAT_142d096b8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141213860

// @f4 0x1412138b0
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestHover,CombatPathDestinationNone>::`scalar deleting destructor'
namespace f4m_1412138c0 {
extern const void* const DAT_142d096b8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestHover; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestHover(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = DAT_142d096b8;
    vtables[2] = DAT_142d096b8;
    vtables[1] = DAT_142d096b8;
    vtables[0] = DAT_142d096b8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1412138c0

// @f4 0x141213910
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestLanding,CombatPathDestinationLocation>::`scalar deleting destructor'
namespace f4m_141213920 {
extern const void* const DAT_142d096b8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestLanding; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestLanding(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = DAT_142d096b8;
    vtables[2] = DAT_142d096b8;
    vtables[1] = DAT_142d096b8;
    vtables[0] = DAT_142d096b8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141213920

// @f4 0x141213970
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestMultiGoal,CombatPathDestinationLocations>::`scalar deleting destructor'
namespace f4m_141213980 {
extern const void* const DAT_142d096b8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestMultiGoal; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestMultiGoal(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = DAT_142d096b8;
    vtables[2] = DAT_142d096b8;
    vtables[1] = DAT_142d096b8;
    vtables[0] = DAT_142d096b8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141213980

// @f4 0x1412139d0
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestMultiGoal,CombatPathDestinationRefs>::`scalar deleting destructor'
namespace f4m_1412139e0 {
extern const void* const DAT_142d096b8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestMultiGoal; REASONED destroys the object and conditionally releases its storage.
void* AutoRegisterCombatPath_scalar_deleting_destructor_3(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = DAT_142d096b8;
    vtables[2] = DAT_142d096b8;
    vtables[1] = DAT_142d096b8;
    vtables[0] = DAT_142d096b8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1412139e0

// @f4 0x141213a30
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestOrbit,CombatPathDestinationLocation>::`scalar deleting destructor'
namespace f4m_141213a40 {
extern const void* const DAT_142d096b8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestOrbit; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestOrbit(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = DAT_142d096b8;
    vtables[2] = DAT_142d096b8;
    vtables[1] = DAT_142d096b8;
    vtables[0] = DAT_142d096b8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141213a40

// @f4 0x141213a90
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestRotatePath,CombatPathDestinationLocation>::`scalar deleting destructor'
namespace f4m_141213aa0 {
extern const void* const DAT_142d096b8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestRotatePath; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestRotatePath(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = DAT_142d096b8;
    vtables[2] = DAT_142d096b8;
    vtables[1] = DAT_142d096b8;
    vtables[0] = DAT_142d096b8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141213aa0

// @f4 0x141213af0
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestStandard,CombatPathDestinationActor>::`scalar deleting destructor'
namespace f4m_141213b00 {
extern const void* const DAT_142d096b8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestStandard; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestStandard(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = DAT_142d096b8;
    vtables[2] = DAT_142d096b8;
    vtables[1] = DAT_142d096b8;
    vtables[0] = DAT_142d096b8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141213b00

// @f4 0x141213b50
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestStandard,CombatPathDestinationLocation>::`scalar deleting destructor'
namespace f4m_141213b60 {
extern const void* const DAT_142d096b8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestStandard; REASONED destroys the object and conditionally releases its storage.
void* AutoRegisterCombatPath_scalar_deleting_destructor_4(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = DAT_142d096b8;
    vtables[2] = DAT_142d096b8;
    vtables[1] = DAT_142d096b8;
    vtables[0] = DAT_142d096b8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141213b60

// @f4 0x141213bb0
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestStandard,CombatPathDestinationRef>::`scalar deleting destructor'
namespace f4m_141213bc0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

class CombatObjectBase;

// src: RTTI
template <class T>
struct IBSTCreator {
    virtual ~IBSTCreator() {}
    virtual T* Create() const;
};

// Four combat-object creators kept side by side.
struct CombatCreatorSet141213bc0 {
    IBSTCreator<CombatObjectBase> first;
    IBSTCreator<CombatObjectBase> second;
    IBSTCreator<CombatObjectBase> third;
    IBSTCreator<CombatObjectBase> fourth;
};

// Deleting destructor: destroys the four creators and frees the set when asked to.
CombatCreatorSet141213bc0* AutoRegisterCombatPath_scalar_deleting_destructor_5(CombatCreatorSet141213bc0* set, uint32_t flags)
{
    set->~CombatCreatorSet141213bc0();
    if (flags & 1)
        MemoryManager_Deallocate(GetMemoryManager(), set, false);
    return set;
}
}   // namespace f4m_141213bc0

// @f4 0x141213c10
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestStraightPath,CombatPathDestinationLocation>::`scalar deleting destructor'
namespace f4m_141213c20 {
extern const void* const DAT_142d096b8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestStraightPath; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestStraightPath(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = DAT_142d096b8;
    vtables[2] = DAT_142d096b8;
    vtables[1] = DAT_142d096b8;
    vtables[0] = DAT_142d096b8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141213c20

// @f4 0x141213c70
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestWeightedMultiGoal,CombatPathDestinationLocations>::`scalar deleting destructor'
namespace f4m_141213c80 {
extern const void* const DAT_142d096b8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestWeightedMultiGoal; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathOfCombatPathRequestWeightedMultiGoal(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = DAT_142d096b8;
    vtables[2] = DAT_142d096b8;
    vtables[1] = DAT_142d096b8;
    vtables[0] = DAT_142d096b8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141213c80

// @f4 0x141213cd0
// `anonymous namespace'::AutoRegisterCombatPath<CombatPathRequestWeightedMultiGoal,CombatPathDestinationRefs>::`scalar deleting destructor'
namespace f4m_141213ce0 {
extern const void* const DAT_142d096b8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathOfCombatPathRequestWeightedMultiGoal; REASONED destroys the object and conditionally releases its storage.
void* AutoRegisterCombatPath_scalar_deleting_destructor_6(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = DAT_142d096b8;
    vtables[2] = DAT_142d096b8;
    vtables[1] = DAT_142d096b8;
    vtables[0] = DAT_142d096b8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141213ce0

// @f4 0x14121b070
// CombatFollowTargetPathController::`scalar deleting destructor'
namespace f4m_14121b080 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
    uint8_t pad18[0x10];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* CombatObjectBase_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* CombatFollowTargetPathController_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m28 != 0)
    {
        Object2* value = apArg1->m28;
        long count0 = _InterlockedDecrement((long*)&apArg1->m28->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m10 != 0)
    {
        Object3* value3 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value3->vf1();
        }
    }
    CombatObjectBase_dtor(apArg1);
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
}   // namespace f4m_14121b080

// @f4 0x14121beb0
// BSPathingSolution::AddVirtualPathingNode   bspathingsolution.h:396
namespace f4m_14121bec0 {
extern "C" void* BSPathingLocation_ctor_2(void* self);
extern "C" void BSTArray_Add_2(void* self, void* a, uint8_t b);

extern "C" void BSPathingSolution_AddVirtualPathingNode(void* self, void* a, uint8_t b)
{
    uint8_t buf[0x30];
    void* r = BSPathingLocation_ctor_2(buf);
    BSTArray_Add_2(reinterpret_cast<uint8_t*>(self) + 8, r, b);
}
}   // namespace f4m_14121bec0

// @f4 0x14121f910
// BSTDerivedCreator<CombatFollowTargetPathController,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_14121f920 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;


extern long NiRefObject_ms_uiObjects;
void MemoryManager_UpdateInitState(void* manager, int* state);

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;   // 0x08
};

// src: RTTI
class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase() : v10(0) {}
    void* v10;
    virtual ~CombatObjectBase() throw();
};

struct Follow_14121f920
{
    Follow_14121f920() throw() : v18(0), minA(-3.402823466e+38f), minB(-3.402823466e+38f), v28(0), v30(0) {}
    uint32_t v18;
    uint32_t pad1c;
    float minA;
    float minB;
    void* v28;
    uint32_t v30;
};

// src: RTTI (vtable ??_7CombatFollowTargetPathController@@6B@)
class CombatFollowTargetPathController : public CombatObjectBase
{
public:
    CombatFollowTargetPathController() {}
    virtual ~CombatFollowTargetPathController() throw();

    Follow_14121f920 f;
};

template <class Derived, class Base>
class BSTDerivedCreator
{
public:
    virtual Base* BSTDerivedCreator_Create_20();
};

template <>
CombatObjectBase* BSTDerivedCreator<CombatFollowTargetPathController, CombatObjectBase>::BSTDerivedCreator_Create_20()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x38, 0, false);
    return memory ? new (memory) CombatFollowTargetPathController() : 0;
}
}   // namespace f4m_14121f920

// @f4 0x1412203f0
// CombatPathRequestAdapter<PathingRequestFly>::CreateRequest   combatpath.h:317
namespace f4m_141220400 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAlloc(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Reference-counted object; the last reference deletes it.
struct NiRefObject
{
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }

    long refCount;  // 0x08
};

struct InnerObject;
struct OuterObject : NiRefObject
{
};

InnerObject* PathingRequestFly_ctor(void* memory);
OuterObject* CombatPathingRequestAdapter_ctor(void* memory, InnerObject* inner);

// Creates an inner object on the game heap.
inline InnerObject* CreateInner()
{
    void* memory = GameHeapAlloc(0x160);
    return memory ? PathingRequestFly_ctor(memory) : 0;
}

// Smart pointer to an outer object.
struct OuterObjectPtr
{
    OuterObject* object;

    OuterObjectPtr& operator=(OuterObject* other)
    {
        OuterObject* old = object;
        if (other != old)
        {
            if (other)
                other->IncRefCount();
            object = other;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    OuterObject* CombatPathRequestAdapter_CreateRequest();
};

// Creates a new outer object around a new inner object, stores it here and returns it.
OuterObject* OuterObjectPtr::CombatPathRequestAdapter_CreateRequest()
{
    void* memory = GameHeapAlloc(0x170);
    *this = memory ? CombatPathingRequestAdapter_ctor(memory, CreateInner()) : 0;
    return object;
}
}   // namespace f4m_141220400

// @f4 0x1412204e0
// CombatPathRequestAdapter<PathingRequestFlyAction>::CreateRequest   combatpath.h:317
namespace f4m_1412204f0 {
struct Object;
struct Object3;

struct Object
{
    Object3* m0;
};

struct Object3
{
    virtual void* vf0(int);
    int m8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* PathingRequestFlyAction_ctor(void*);
void* CombatPathingRequestAdapter_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

static inline void* alloc_fly_action()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* request = MemoryManager_Allocate(DAT_1438cc980, 0x198, 0, 0);
    if (request != 0)
    {
        return PathingRequestFlyAction_ctor(request);
    }
    return request;
}

void* CombatPathRequestAdapter_CreateRequest_2(Object* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* adapter = MemoryManager_Allocate(DAT_1438cc980, 0x170, 0, 0);
    void* result;
    if (adapter != 0)
    {
        result = CombatPathingRequestAdapter_ctor(adapter, alloc_fly_action());
    }
    else
    {
        result = adapter;
    }
    Object3* oldPtr = apArg1->m0;
    if (result != oldPtr)
    {
        if (result != 0)
        {
            _InterlockedIncrement((long*)&((Object3*)result)->m8);
        }
        apArg1->m0 = (Object3*)result;
        if (oldPtr != 0)
        {
            if (_InterlockedDecrement((long*)&oldPtr->m8) == 0)
            {
                oldPtr->vf0(1);
            }
            return apArg1->m0;
        }
        return result;
    }
    return oldPtr;
}
}   // namespace f4m_1412204f0

// @f4 0x1412205d0
// CombatPathRequestAdapter<PathingRequestFlyHover>::CreateRequest   combatpath.h:317
namespace f4m_1412205e0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class Object_1412205e0
{
public:
    virtual ~Object_1412205e0();

    volatile long refCount;     // 0x08
};

struct Inner_1412205e0;

Inner_1412205e0* PathingRequestFlyHover_ctor(void* memory) throw();
Object_1412205e0* CombatPathingRequestAdapter_ctor(void* memory, Inner_1412205e0* inner) throw();

inline Inner_1412205e0* NewInner_1412205e0()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* innerMemory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x188, 0, false);
    return innerMemory ? PathingRequestFlyHover_ctor(innerMemory) : 0;
}

Object_1412205e0* CombatPathRequestAdapter_CreateRequest_3(Object_1412205e0** slot)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x170, 0, false);
    Object_1412205e0* object = memory ? CombatPathingRequestAdapter_ctor(memory, NewInner_1412205e0()) : 0;
    Object_1412205e0* old = *slot;
    if (object != old)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        *slot = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *slot;
}
}   // namespace f4m_1412205e0

// @f4 0x1412207b0
// CombatPathRequestAdapter<PathingRequestFlyOrbit>::CreateRequest   combatpath.h:317
namespace f4m_1412207c0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

static inline void* Allocate_1412207c0(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
}

class Payload_1412207c0;

class Node_1412207c0
{
public:
    virtual void* Delete(uint32_t flags);   // 0x00
    volatile long refCount;                 // 0x08
};

Payload_1412207c0* PathingRequestFlyOrbit_ctor(void* memory) throw();
Node_1412207c0* CombatPathingRequestAdapter_ctor(void* memory, Payload_1412207c0* payload) throw();

static inline Node_1412207c0* Create_1412207c0(void* memory)
{
    void* payloadMemory = Allocate_1412207c0(0x168);
    Payload_1412207c0* payload = payloadMemory ? PathingRequestFlyOrbit_ctor(payloadMemory) : 0;
    return CombatPathingRequestAdapter_ctor(memory, payload);
}

Node_1412207c0* CombatPathRequestAdapter_CreateRequest_4(Node_1412207c0** slot)
{
    void* memory = Allocate_1412207c0(0x170);
    Node_1412207c0* node = memory ? Create_1412207c0(memory) : 0;
    Node_1412207c0* old = *slot;
    if (node != old)
    {
        if (node)
            _InterlockedIncrement(&node->refCount);
        *slot = node;
        if (!old)
            return node;
        if (_InterlockedDecrement(&old->refCount) == 0)
            old->Delete(1);
        return *slot;
    }
    return old;
}
}   // namespace f4m_1412207c0

// @f4 0x14122ae80
// GetPtr   bstsmartpointer.h:74
namespace f4m_14122ae90 {
__int64 GetPtr_f(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14122ae90

// @f4 0x14122ae90
// GetPtr   bstsmartpointer.h:74
namespace f4m_14122aea0 {
__int64 GetPtr_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14122aea0

// @f4 0x14122aea0
// GetPtr   bstsmartpointer.h:74
namespace f4m_14122aeb0 {
__int64 GetPtr_3(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14122aeb0

// @f4 0x14122aeb0
// GetPtr   bstsmartpointer.h:74
namespace f4m_14122aec0 {
__int64 GetPtr_4(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14122aec0

// @f4 0x14122aec0
// GetPtr   bstsmartpointer.h:74
namespace f4m_14122aed0 {
__int64 GetPtr_5(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14122aed0

// @f4 0x1412385e0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFollow,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_1412385f0 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct FollowGoalEntry {
    uint32_t unk00;
    uint32_t unk04;
    NiPoint3 Location; // +0x08, sizeof == 20
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFollow {
public:
    uint8_t unk00[0x38];
    FollowGoalEntry* pGoals;
    uint8_t unk40[0x14];
    uint32_t uiBestGoal;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1412385f0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pGoals[this->uiBestGoal].Location;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1412385f0

// @f4 0x1412388a0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFollow,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_1412388b0 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct FollowGoalEntry {
    uint32_t unk00;
    uint32_t unk04;
    NiPoint3 Location; // +0x08, sizeof == 20
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFollow {
public:
    uint8_t unk00[0x38];
    FollowGoalEntry* pGoals;
    uint8_t unk40[0x14];
    uint32_t uiBestGoal;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1412388b0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pGoals[this->uiBestGoal].Location;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1412388b0

// @f4 0x142ac0b80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac0b90 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac0b90

// @f4 0x142ac0c20
// `anonymous namespace'::`dynamic initializer for 'autoRegisterCombatPathMovementMessageTeleportEvent''   combatpathutilities.cpp:105
namespace f4m_142ac0c30 {
uint32_t CombatPathMovementMessageEvent_GetClassType();
void AutoRegisterPathing_ctor(void* object, uint32_t value);
int atexit_f(void (*handler)());
void destroy_autoRegisterCombatPathMovementMessageTeleportEvent();

extern char DAT_145ada8a8;

// Static initializer: constructs the global object from the current value and registers its exit-time destructor.
void init_autoRegisterCombatPathMovementMessageTeleportEvent()
{
    AutoRegisterPathing_ctor(&DAT_145ada8a8, CombatPathMovementMessageEvent_GetClassType());
    atexit_f(destroy_autoRegisterCombatPathMovementMessageTeleportEvent);
}
}   // namespace f4m_142ac0c30

// @f4 0x142ac0c50
// `dynamic initializer for 'autoRegisterCombatPathingRequestFollowActor''   combatpathutilities.cpp:1079
namespace f4m_142ac0c60 {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType();
void AutoRegisterSmartPtrDerivedPathingType_ctor(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor(StaticSlot* slot);
int atexit_f(void (*callback)());
void destroy_autoRegisterCombatPathingRequestFollowActor();

extern StaticSlot autoRegisterCombatPathingRequestFollowActor_f;
extern StaticSlot DAT_145ada8e8;
extern StaticSlot DAT_145ada8f0;
extern StaticSlot DAT_145ada8f8;
extern StaticSlot DAT_145ada900;
extern StaticSlot DAT_145ada908;
extern char DAT_142d7de98;
extern char DAT_142d7deb8;
extern char DAT_142d7ded0;
extern char DAT_142d7def0;
extern char DAT_142d7df10;
extern char DAT_142d7df30;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestFollowActor() {
    AutoRegisterSmartPtrDerivedPathingType_ctor(&autoRegisterCombatPathingRequestFollowActor_f, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterPathBuilderFactory_ctor(&DAT_145ada8e8, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterCombatPathingRequestGenericPath_ctor(&DAT_145ada8f0);
    autoRegisterCombatPathingRequestFollowActor_f.vtable = &DAT_142d7de98;
    DAT_145ada8e8.vtable = &DAT_142d7deb8;
    DAT_145ada8f0.vtable = &DAT_142d7ded0;
    DAT_145ada8f8.vtable = &DAT_142d7def0;
    DAT_145ada900.vtable = &DAT_142d7df10;
    DAT_145ada908.vtable = &DAT_142d7df30;
    atexit_f(destroy_autoRegisterCombatPathingRequestFollowActor);
}
}   // namespace f4m_142ac0c60

// @f4 0x142ac0cf0
// `dynamic initializer for 'autoRegisterCombatPathingRequestRetreat''   combatpathutilities.cpp:1029
namespace f4m_142ac0d00 {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_2();
void AutoRegisterSmartPtrDerivedPathingType_ctor_2(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_2(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_2(StaticSlot* slot);
int atexit_f(void (*callback)());
void destroy_autoRegisterCombatPathingRequestRetreat();

extern StaticSlot autoRegisterCombatPathingRequestRetreat_f;
extern StaticSlot DAT_145ada8b8;
extern StaticSlot DAT_145ada8c0;
extern StaticSlot DAT_145ada8c8;
extern StaticSlot DAT_145ada8d0;
extern StaticSlot DAT_145ada8d8;
extern char DAT_142d7dac8;
extern char DAT_142d7dae8;
extern char DAT_142d7db00;
extern char DAT_142d7db20;
extern char DAT_142d7db40;
extern char DAT_142d7db60;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestRetreat() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_2(&autoRegisterCombatPathingRequestRetreat_f, CombatPathingRequestGeneric_GetClassType_2());
    AutoRegisterPathBuilderFactory_ctor_2(&DAT_145ada8b8, CombatPathingRequestGeneric_GetClassType_2());
    AutoRegisterCombatPathingRequestGenericPath_ctor_2(&DAT_145ada8c0);
    autoRegisterCombatPathingRequestRetreat_f.vtable = &DAT_142d7dac8;
    DAT_145ada8b8.vtable = &DAT_142d7dae8;
    DAT_145ada8c0.vtable = &DAT_142d7db00;
    DAT_145ada8c8.vtable = &DAT_142d7db20;
    DAT_145ada8d0.vtable = &DAT_142d7db40;
    DAT_145ada8d8.vtable = &DAT_142d7db60;
    atexit_f(destroy_autoRegisterCombatPathingRequestRetreat);
}
}   // namespace f4m_142ac0d00

// @f4 0x142ac0df0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac0e00 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac0e00

// @f4 0x142ac0e70
// `anonymous namespace'::`dynamic initializer for 'registerCombatApproachTargetPathController''   combatpathutilities.cpp:101
namespace f4m_142ac0e80 {
extern unsigned char DAT_145ada890[];
void AutoRegisterCombatObject_ctor_72(void*);
void atexit_f(void (*)());
void destroy_registerCombatApproachTargetPathController();

void init_registerCombatApproachTargetPathController()
{
    AutoRegisterCombatObject_ctor_72(DAT_145ada890);
    atexit_f(destroy_registerCombatApproachTargetPathController);
}
}   // namespace f4m_142ac0e80

// @f4 0x142ac0e90
// `anonymous namespace'::`dynamic initializer for 'registerCombatFollowTargetPathController''   combatpathutilities.cpp:102
namespace f4m_142ac0ea0 {
extern unsigned char DAT_145ada898[];
void AutoRegisterCombatObject_ctor_73(void*);
void atexit_f(void (*)());
void destroy_registerCombatFollowTargetPathController();

void init_registerCombatFollowTargetPathController()
{
    AutoRegisterCombatObject_ctor_73(DAT_145ada898);
    atexit_f(destroy_registerCombatFollowTargetPathController);
}
}   // namespace f4m_142ac0ea0

// @f4 0x142ac0eb0
// `anonymous namespace'::`dynamic initializer for 'registerCombatPath_Flight_Actor''   combatpathutilities.cpp:95
namespace f4m_142ac0ec0 {
struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada7f0;
extern StaticObject DAT_145ada7f8;
extern StaticObject DAT_145ada800;
extern StaticObject DAT_145ada808;
extern char DAT_142d7cb30;
extern char DAT_142d7cb50;
extern char DAT_142d7cb70;
extern char DAT_142d7cb90;

void destroy_registerCombatPath_Flight_Actor();

void AutoRegisterCombatObject_ctor_57(StaticObject* object);
void AutoRegisterCombatObject_ctor_39(StaticObject* object);
void AutoRegisterCombatObject_ctor_21(StaticObject* object);
void AutoRegisterCombatObject_ctor_3(StaticObject* object);
int atexit_f(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Flight_Actor()
{
    AutoRegisterCombatObject_ctor_57(&DAT_145ada7f0);
    AutoRegisterCombatObject_ctor_39(&DAT_145ada7f8);
    AutoRegisterCombatObject_ctor_21(&DAT_145ada800);
    AutoRegisterCombatObject_ctor_3(&DAT_145ada808);
    DAT_145ada7f0.vtable = &DAT_142d7cb30;
    DAT_145ada7f8.vtable = &DAT_142d7cb50;
    DAT_145ada800.vtable = &DAT_142d7cb70;
    DAT_145ada808.vtable = &DAT_142d7cb90;
    return atexit_f(destroy_registerCombatPath_Flight_Actor);
}
}   // namespace f4m_142ac0ec0

// @f4 0x142ac0f30
// `anonymous namespace'::`dynamic initializer for 'registerCombatPath_Flight_Location''   combatpathutilities.cpp:93
namespace f4m_142ac0f40 {
struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada7b0;
extern StaticObject DAT_145ada7b8;
extern StaticObject DAT_145ada7c0;
extern StaticObject DAT_145ada7c8;
extern char DAT_142d7c630;
extern char DAT_142d7c650;
extern char DAT_142d7c670;
extern char DAT_142d7c690;

void destroy_registerCombatPath_Flight_Location();

void AutoRegisterCombatObject_ctor_58(StaticObject* object);
void AutoRegisterCombatObject_ctor_40(StaticObject* object);
void AutoRegisterCombatObject_ctor_22(StaticObject* object);
void AutoRegisterCombatObject_ctor_4(StaticObject* object);
int atexit_f(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Flight_Location()
{
    AutoRegisterCombatObject_ctor_58(&DAT_145ada7b0);
    AutoRegisterCombatObject_ctor_40(&DAT_145ada7b8);
    AutoRegisterCombatObject_ctor_22(&DAT_145ada7c0);
    AutoRegisterCombatObject_ctor_4(&DAT_145ada7c8);
    DAT_145ada7b0.vtable = &DAT_142d7c630;
    DAT_145ada7b8.vtable = &DAT_142d7c650;
    DAT_145ada7c0.vtable = &DAT_142d7c670;
    DAT_145ada7c8.vtable = &DAT_142d7c690;
    return atexit_f(destroy_registerCombatPath_Flight_Location);
}
}   // namespace f4m_142ac0f40

// @f4 0x142ac0fb0
// `anonymous namespace'::`dynamic initializer for 'registerCombatPath_Flight_Ref''   combatpathutilities.cpp:94
namespace f4m_142ac0fc0 {
struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada7d0;
extern StaticObject DAT_145ada7d8;
extern StaticObject DAT_145ada7e0;
extern StaticObject DAT_145ada7e8;
extern char DAT_142d7c8b0;
extern char DAT_142d7c8d0;
extern char DAT_142d7c8f0;
extern char DAT_142d7c910;

void destroy_registerCombatPath_Flight_Ref();

void AutoRegisterCombatObject_ctor_59(StaticObject* object);
void AutoRegisterCombatObject_ctor_41(StaticObject* object);
void AutoRegisterCombatObject_ctor_23(StaticObject* object);
void AutoRegisterCombatObject_ctor_5(StaticObject* object);
int atexit_f(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Flight_Ref()
{
    AutoRegisterCombatObject_ctor_59(&DAT_145ada7d0);
    AutoRegisterCombatObject_ctor_41(&DAT_145ada7d8);
    AutoRegisterCombatObject_ctor_23(&DAT_145ada7e0);
    AutoRegisterCombatObject_ctor_5(&DAT_145ada7e8);
    DAT_145ada7d0.vtable = &DAT_142d7c8b0;
    DAT_145ada7d8.vtable = &DAT_142d7c8d0;
    DAT_145ada7e0.vtable = &DAT_142d7c8f0;
    DAT_145ada7e8.vtable = &DAT_142d7c910;
    return atexit_f(destroy_registerCombatPath_Flight_Ref);
}
}   // namespace f4m_142ac0fc0

// @f4 0x142ac1030
// `anonymous namespace'::`dynamic initializer for 'registerCombatPath_FlyingAttack_None''   combatpathutilities.cpp:99
namespace f4m_142ac1040 {
struct CombatPathRegistration
{
    const void* const* dispatch;
};

extern CombatPathRegistration DAT_145ada870;
extern CombatPathRegistration DAT_145ada878;
extern CombatPathRegistration DAT_145ada880;
extern CombatPathRegistration DAT_145ada888;
extern const void* const DAT_142d7d530[];
extern const void* const DAT_142d7d550[];
extern const void* const DAT_142d7d570[];
extern const void* const DAT_142d7d590[];

void AutoRegisterCombatObject_ctor_60(CombatPathRegistration* registration);
void AutoRegisterCombatObject_ctor_42(CombatPathRegistration* registration);
void AutoRegisterCombatObject_ctor_24(CombatPathRegistration* registration);
void AutoRegisterCombatObject_ctor_6(CombatPathRegistration* registration);
void destroy_registerCombatPath_FlyingAttack_None();
int atexit_f(void (*cleanup)());

int init_registerCombatPath_FlyingAttack_None()
{
    AutoRegisterCombatObject_ctor_60(&DAT_145ada870);
    AutoRegisterCombatObject_ctor_42(&DAT_145ada878);
    AutoRegisterCombatObject_ctor_24(&DAT_145ada880);
    AutoRegisterCombatObject_ctor_6(&DAT_145ada888);

    DAT_145ada870.dispatch = DAT_142d7d530;
    DAT_145ada878.dispatch = DAT_142d7d550;
    DAT_145ada880.dispatch = DAT_142d7d570;
    DAT_145ada888.dispatch = DAT_142d7d590;
    return atexit_f(destroy_registerCombatPath_FlyingAttack_None);
}
}   // namespace f4m_142ac1040

// @f4 0x142ac10b0
// `anonymous namespace'::`dynamic initializer for 'registerCombatPath_Hover_None''   combatpathutilities.cpp:98
namespace f4m_142ac10c0 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada850;
extern StaticObject DAT_145ada858;
extern StaticObject DAT_145ada860;
extern StaticObject DAT_145ada868;
extern char DAT_142d7d2b0;
extern char DAT_142d7d2d0;
extern char DAT_142d7d2f0;
extern char DAT_142d7d310;

void destroy_registerCombatPath_Hover_None();

void AutoRegisterCombatObject_ctor_61(StaticObject* object);
void AutoRegisterCombatObject_ctor_43(StaticObject* object);
void AutoRegisterCombatObject_ctor_25(StaticObject* object);
void AutoRegisterCombatObject_ctor_7(StaticObject* object);
int atexit_f(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Hover_None()
{
    AutoRegisterCombatObject_ctor_61(&DAT_145ada850);
    AutoRegisterCombatObject_ctor_43(&DAT_145ada858);
    AutoRegisterCombatObject_ctor_25(&DAT_145ada860);
    AutoRegisterCombatObject_ctor_7(&DAT_145ada868);
    DAT_145ada850.vtable = &DAT_142d7d2b0;
    DAT_145ada858.vtable = &DAT_142d7d2d0;
    DAT_145ada860.vtable = &DAT_142d7d2f0;
    DAT_145ada868.vtable = &DAT_142d7d310;
    return atexit_f(destroy_registerCombatPath_Hover_None);
}
}   // namespace f4m_142ac10c0

// @f4 0x142ac1130
// `anonymous namespace'::`dynamic initializer for 'registerCombatPath_Landing_Location''   combatpathutilities.cpp:97
namespace f4m_142ac1140 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada830;
extern StaticObject DAT_145ada838;
extern StaticObject DAT_145ada840;
extern StaticObject DAT_145ada848;
extern char DAT_142d7d030;
extern char DAT_142d7d050;
extern char DAT_142d7d070;
extern char DAT_142d7d090;

void destroy_registerCombatPath_Landing_Location();

void AutoRegisterCombatObject_ctor_62(StaticObject* object);
void AutoRegisterCombatObject_ctor_44(StaticObject* object);
void AutoRegisterCombatObject_ctor_26(StaticObject* object);
void AutoRegisterCombatObject_ctor_8(StaticObject* object);
int atexit_f(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Landing_Location()
{
    AutoRegisterCombatObject_ctor_62(&DAT_145ada830);
    AutoRegisterCombatObject_ctor_44(&DAT_145ada838);
    AutoRegisterCombatObject_ctor_26(&DAT_145ada840);
    AutoRegisterCombatObject_ctor_8(&DAT_145ada848);
    DAT_145ada830.vtable = &DAT_142d7d030;
    DAT_145ada838.vtable = &DAT_142d7d050;
    DAT_145ada840.vtable = &DAT_142d7d070;
    DAT_145ada848.vtable = &DAT_142d7d090;
    return atexit_f(destroy_registerCombatPath_Landing_Location);
}
}   // namespace f4m_142ac1140

// @f4 0x142ac11b0
// `anonymous namespace'::`dynamic initializer for 'registerCombatPath_Multi_Locations''   combatpathutilities.cpp:86
namespace f4m_142ac11c0 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada6f0;
extern StaticObject DAT_145ada6f8;
extern StaticObject DAT_145ada700;
extern StaticObject DAT_145ada708;
extern char DAT_142d7b730;
extern char DAT_142d7b750;
extern char DAT_142d7b770;
extern char DAT_142d7b790;

void destroy_registerCombatPath_Multi_Locations();

void AutoRegisterCombatObject_ctor_63(StaticObject* object);
void AutoRegisterCombatObject_ctor_45(StaticObject* object);
void AutoRegisterCombatObject_ctor_27(StaticObject* object);
void AutoRegisterCombatObject_ctor_9(StaticObject* object);
int atexit_f(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Multi_Locations()
{
    AutoRegisterCombatObject_ctor_63(&DAT_145ada6f0);
    AutoRegisterCombatObject_ctor_45(&DAT_145ada6f8);
    AutoRegisterCombatObject_ctor_27(&DAT_145ada700);
    AutoRegisterCombatObject_ctor_9(&DAT_145ada708);
    DAT_145ada6f0.vtable = &DAT_142d7b730;
    DAT_145ada6f8.vtable = &DAT_142d7b750;
    DAT_145ada700.vtable = &DAT_142d7b770;
    DAT_145ada708.vtable = &DAT_142d7b790;
    return atexit_f(destroy_registerCombatPath_Multi_Locations);
}
}   // namespace f4m_142ac11c0

// @f4 0x142ac1230
// `anonymous namespace'::`dynamic initializer for 'registerCombatPath_Multi_Refs''   combatpathutilities.cpp:87
namespace f4m_142ac1240 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada710;
extern StaticObject DAT_145ada718;
extern StaticObject DAT_145ada720;
extern StaticObject DAT_145ada728;
extern char DAT_142d7b9b0;
extern char DAT_142d7b9d0;
extern char DAT_142d7b9f0;
extern char DAT_142d7ba10;

void destroy_registerCombatPath_Multi_Refs();

void AutoRegisterCombatObject_ctor_64(StaticObject* object);
void AutoRegisterCombatObject_ctor_46(StaticObject* object);
void AutoRegisterCombatObject_ctor_28(StaticObject* object);
void AutoRegisterCombatObject_ctor_10(StaticObject* object);
int atexit_f(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Multi_Refs()
{
    AutoRegisterCombatObject_ctor_64(&DAT_145ada710);
    AutoRegisterCombatObject_ctor_46(&DAT_145ada718);
    AutoRegisterCombatObject_ctor_28(&DAT_145ada720);
    AutoRegisterCombatObject_ctor_10(&DAT_145ada728);
    DAT_145ada710.vtable = &DAT_142d7b9b0;
    DAT_145ada718.vtable = &DAT_142d7b9d0;
    DAT_145ada720.vtable = &DAT_142d7b9f0;
    DAT_145ada728.vtable = &DAT_142d7ba10;
    return atexit_f(destroy_registerCombatPath_Multi_Refs);
}
}   // namespace f4m_142ac1240

// @f4 0x142ac12b0
// `anonymous namespace'::`dynamic initializer for 'registerCombatPath_Orbit_Location''   combatpathutilities.cpp:96
namespace f4m_142ac12c0 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada810;
extern StaticObject DAT_145ada818;
extern StaticObject DAT_145ada820;
extern StaticObject DAT_145ada828;
extern char DAT_142d7cdb0;
extern char DAT_142d7cdd0;
extern char DAT_142d7cdf0;
extern char DAT_142d7ce10;

void destroy_registerCombatPath_Orbit_Location();

void AutoRegisterCombatObject_ctor_74(StaticObject* object);
void AutoRegisterCombatObject_ctor_47(StaticObject* object);
void AutoRegisterCombatObject_ctor_29(StaticObject* object);
void AutoRegisterCombatObject_ctor_11(StaticObject* object);
int atexit_f(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Orbit_Location()
{
    AutoRegisterCombatObject_ctor_74(&DAT_145ada810);
    AutoRegisterCombatObject_ctor_47(&DAT_145ada818);
    AutoRegisterCombatObject_ctor_29(&DAT_145ada820);
    AutoRegisterCombatObject_ctor_11(&DAT_145ada828);
    DAT_145ada810.vtable = &DAT_142d7cdb0;
    DAT_145ada818.vtable = &DAT_142d7cdd0;
    DAT_145ada820.vtable = &DAT_142d7cdf0;
    DAT_145ada828.vtable = &DAT_142d7ce10;
    return atexit_f(destroy_registerCombatPath_Orbit_Location);
}
}   // namespace f4m_142ac12c0

// @f4 0x142ac1330
// `anonymous namespace'::`dynamic initializer for 'registerCombatPath_Rotate_Location''   combatpathutilities.cpp:91
namespace f4m_142ac1340 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada790;
extern StaticObject DAT_145ada798;
extern StaticObject DAT_145ada7a0;
extern StaticObject DAT_145ada7a8;
extern char DAT_142d7c3b0;
extern char DAT_142d7c3d0;
extern char DAT_142d7c3f0;
extern char DAT_142d7c410;

void destroy_registerCombatPath_Rotate_Location();

void AutoRegisterCombatObject_ctor_65(StaticObject* object);
void AutoRegisterCombatObject_ctor_48(StaticObject* object);
void AutoRegisterCombatObject_ctor_30(StaticObject* object);
void AutoRegisterCombatObject_ctor_12(StaticObject* object);
int atexit_f(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Rotate_Location()
{
    AutoRegisterCombatObject_ctor_65(&DAT_145ada790);
    AutoRegisterCombatObject_ctor_48(&DAT_145ada798);
    AutoRegisterCombatObject_ctor_30(&DAT_145ada7a0);
    AutoRegisterCombatObject_ctor_12(&DAT_145ada7a8);
    DAT_145ada790.vtable = &DAT_142d7c3b0;
    DAT_145ada798.vtable = &DAT_142d7c3d0;
    DAT_145ada7a0.vtable = &DAT_142d7c3f0;
    DAT_145ada7a8.vtable = &DAT_142d7c410;
    return atexit_f(destroy_registerCombatPath_Rotate_Location);
}
}   // namespace f4m_142ac1340

// @f4 0x142ac13b0
// `anonymous namespace'::`dynamic initializer for 'registerCombatPath_Standard_Actor''   combatpathutilities.cpp:85
namespace f4m_142ac13c0 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada6d0;
extern StaticObject DAT_145ada6d8;
extern StaticObject DAT_145ada6e0;
extern StaticObject DAT_145ada6e8;
extern char DAT_142d7b4b0;
extern char DAT_142d7b4d0;
extern char DAT_142d7b4f0;
extern char DAT_142d7b510;

void destroy_registerCombatPath_Standard_Actor();

void AutoRegisterCombatObject_ctor_66(StaticObject* object);
void AutoRegisterCombatObject_ctor_49(StaticObject* object);
void AutoRegisterCombatObject_ctor_31(StaticObject* object);
void AutoRegisterCombatObject_ctor_13(StaticObject* object);
int atexit_f(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Standard_Actor()
{
    AutoRegisterCombatObject_ctor_66(&DAT_145ada6d0);
    AutoRegisterCombatObject_ctor_49(&DAT_145ada6d8);
    AutoRegisterCombatObject_ctor_31(&DAT_145ada6e0);
    AutoRegisterCombatObject_ctor_13(&DAT_145ada6e8);
    DAT_145ada6d0.vtable = &DAT_142d7b4b0;
    DAT_145ada6d8.vtable = &DAT_142d7b4d0;
    DAT_145ada6e0.vtable = &DAT_142d7b4f0;
    DAT_145ada6e8.vtable = &DAT_142d7b510;
    return atexit_f(destroy_registerCombatPath_Standard_Actor);
}
}   // namespace f4m_142ac13c0

// @f4 0x142ac1430
// `anonymous namespace'::`dynamic initializer for 'registerCombatPath_Standard_Location''   combatpathutilities.cpp:83
namespace f4m_142ac1440 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada690;
extern StaticObject DAT_145ada698;
extern StaticObject DAT_145ada6a0;
extern StaticObject DAT_145ada6a8;
extern char DAT_142d7afb0;
extern char DAT_142d7afd0;
extern char DAT_142d7aff0;
extern char DAT_142d7b010;

void destroy_registerCombatPath_Standard_Location();

void AutoRegisterCombatObject_ctor_67(StaticObject* object);
void AutoRegisterCombatObject_ctor_50(StaticObject* object);
void AutoRegisterCombatObject_ctor_32(StaticObject* object);
void AutoRegisterCombatObject_ctor_14(StaticObject* object);
int atexit_f(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Standard_Location()
{
    AutoRegisterCombatObject_ctor_67(&DAT_145ada690);
    AutoRegisterCombatObject_ctor_50(&DAT_145ada698);
    AutoRegisterCombatObject_ctor_32(&DAT_145ada6a0);
    AutoRegisterCombatObject_ctor_14(&DAT_145ada6a8);
    DAT_145ada690.vtable = &DAT_142d7afb0;
    DAT_145ada698.vtable = &DAT_142d7afd0;
    DAT_145ada6a0.vtable = &DAT_142d7aff0;
    DAT_145ada6a8.vtable = &DAT_142d7b010;
    return atexit_f(destroy_registerCombatPath_Standard_Location);
}
}   // namespace f4m_142ac1440

// @f4 0x142ac14b0
// `anonymous namespace'::`dynamic initializer for 'registerCombatPath_Standard_Ref''   combatpathutilities.cpp:84
namespace f4m_142ac14c0 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada6b0;
extern StaticObject DAT_145ada6b8;
extern StaticObject DAT_145ada6c0;
extern StaticObject DAT_145ada6c8;
extern char DAT_142d7b230;
extern char DAT_142d7b250;
extern char DAT_142d7b270;
extern char DAT_142d7b290;

void destroy_registerCombatPath_Standard_Ref();

void AutoRegisterCombatObject_ctor_68(StaticObject* object);
void AutoRegisterCombatObject_ctor_51(StaticObject* object);
void AutoRegisterCombatObject_ctor_33(StaticObject* object);
void AutoRegisterCombatObject_ctor_15(StaticObject* object);
int atexit_f(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Standard_Ref()
{
    AutoRegisterCombatObject_ctor_68(&DAT_145ada6b0);
    AutoRegisterCombatObject_ctor_51(&DAT_145ada6b8);
    AutoRegisterCombatObject_ctor_33(&DAT_145ada6c0);
    AutoRegisterCombatObject_ctor_15(&DAT_145ada6c8);
    DAT_145ada6b0.vtable = &DAT_142d7b230;
    DAT_145ada6b8.vtable = &DAT_142d7b250;
    DAT_145ada6c0.vtable = &DAT_142d7b270;
    DAT_145ada6c8.vtable = &DAT_142d7b290;
    return atexit_f(destroy_registerCombatPath_Standard_Ref);
}
}   // namespace f4m_142ac14c0

// @f4 0x142ac1530
// `anonymous namespace'::`dynamic initializer for 'registerCombatPath_Straight_Location''   combatpathutilities.cpp:90
namespace f4m_142ac1540 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada770;
extern StaticObject DAT_145ada778;
extern StaticObject DAT_145ada780;
extern StaticObject DAT_145ada788;
extern char DAT_142d7c130;
extern char DAT_142d7c150;
extern char DAT_142d7c170;
extern char DAT_142d7c190;

void destroy_registerCombatPath_Straight_Location();

void AutoRegisterCombatObject_ctor_69(StaticObject* object);
void AutoRegisterCombatObject_ctor_52(StaticObject* object);
void AutoRegisterCombatObject_ctor_34(StaticObject* object);
void AutoRegisterCombatObject_ctor_16(StaticObject* object);
int atexit_f(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Straight_Location()
{
    AutoRegisterCombatObject_ctor_69(&DAT_145ada770);
    AutoRegisterCombatObject_ctor_52(&DAT_145ada778);
    AutoRegisterCombatObject_ctor_34(&DAT_145ada780);
    AutoRegisterCombatObject_ctor_16(&DAT_145ada788);
    DAT_145ada770.vtable = &DAT_142d7c130;
    DAT_145ada778.vtable = &DAT_142d7c150;
    DAT_145ada780.vtable = &DAT_142d7c170;
    DAT_145ada788.vtable = &DAT_142d7c190;
    return atexit_f(destroy_registerCombatPath_Straight_Location);
}
}   // namespace f4m_142ac1540

// @f4 0x142ac15b0
// `anonymous namespace'::`dynamic initializer for 'registerCombatPath_WeightedMulti_Locations''   combatpathutilities.cpp:88
namespace f4m_142ac15c0 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada730;
extern StaticObject DAT_145ada738;
extern StaticObject DAT_145ada740;
extern StaticObject DAT_145ada748;
extern char DAT_142d7bc30;
extern char DAT_142d7bc50;
extern char DAT_142d7bc70;
extern char DAT_142d7bc90;

void destroy_registerCombatPath_WeightedMulti_Locations();

void AutoRegisterCombatObject_ctor_70(StaticObject* object);
void AutoRegisterCombatObject_ctor_53(StaticObject* object);
void AutoRegisterCombatObject_ctor_35(StaticObject* object);
void AutoRegisterCombatObject_ctor_17(StaticObject* object);
int atexit_f(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_WeightedMulti_Locations()
{
    AutoRegisterCombatObject_ctor_70(&DAT_145ada730);
    AutoRegisterCombatObject_ctor_53(&DAT_145ada738);
    AutoRegisterCombatObject_ctor_35(&DAT_145ada740);
    AutoRegisterCombatObject_ctor_17(&DAT_145ada748);
    DAT_145ada730.vtable = &DAT_142d7bc30;
    DAT_145ada738.vtable = &DAT_142d7bc50;
    DAT_145ada740.vtable = &DAT_142d7bc70;
    DAT_145ada748.vtable = &DAT_142d7bc90;
    return atexit_f(destroy_registerCombatPath_WeightedMulti_Locations);
}
}   // namespace f4m_142ac15c0

// @f4 0x142ac1630
// `anonymous namespace'::`dynamic initializer for 'registerCombatPath_WeightedMulti_Refs''   combatpathutilities.cpp:89
namespace f4m_142ac1640 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada750;
extern StaticObject DAT_145ada758;
extern StaticObject DAT_145ada760;
extern StaticObject DAT_145ada768;
extern char DAT_142d7beb0;
extern char DAT_142d7bed0;
extern char DAT_142d7bef0;
extern char DAT_142d7bf10;

void destroy_registerCombatPath_WeightedMulti_Refs();

void AutoRegisterCombatObject_ctor_71(StaticObject* object);
void AutoRegisterCombatObject_ctor_54(StaticObject* object);
void AutoRegisterCombatObject_ctor_36(StaticObject* object);
void AutoRegisterCombatObject_ctor_18(StaticObject* object);
int atexit_f(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_WeightedMulti_Refs()
{
    AutoRegisterCombatObject_ctor_71(&DAT_145ada750);
    AutoRegisterCombatObject_ctor_54(&DAT_145ada758);
    AutoRegisterCombatObject_ctor_36(&DAT_145ada760);
    AutoRegisterCombatObject_ctor_18(&DAT_145ada768);
    DAT_145ada750.vtable = &DAT_142d7beb0;
    DAT_145ada758.vtable = &DAT_142d7bed0;
    DAT_145ada760.vtable = &DAT_142d7bef0;
    DAT_145ada768.vtable = &DAT_142d7bf10;
    return atexit_f(destroy_registerCombatPath_WeightedMulti_Refs);
}
}   // namespace f4m_142ac1640

// @f4 0x142ac16b0
// `anonymous namespace'::`dynamic initializer for 'registerCombatPathingTweener''   combatpathutilities.cpp:103
namespace f4m_142ac16c0 {
extern unsigned char DAT_145ada8a0[];
void AutoRegisterCombatObject_ctor_75(void*);
void atexit_f(void (*)());
void destroy_registerCombatPathingTweener();

void init_registerCombatPathingTweener()
{
    AutoRegisterCombatObject_ctor_75(DAT_145ada8a0);
    atexit_f(destroy_registerCombatPathingTweener);
}
}   // namespace f4m_142ac16c0

// @f4 0x142ac16d0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac16e0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ada934;
extern float DAT_145ada938;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ada934 = fBS2HkScaleSC_f;
	DAT_145ada938 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac16e0

// @f4 0x142ac1700
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac1710 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ada924;
extern float DAT_145ada928;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ada924 = fHk2BSScaleSC;
	DAT_145ada928 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac1710

// @f4 0x142bedb10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bedb20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bedb20

// @f4 0x142bedb20
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterCombatPathMovementMessageTeleportEvent''
namespace f4m_142bedb30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_145ada8a8;

void destroy_autoRegisterCombatPathMovementMessageTeleportEvent()
{
    DAT_145ada8a8 = &DAT_142d484d8;
}
}   // namespace f4m_142bedb30

// @f4 0x142bedb30
// `dynamic atexit destructor for 'autoRegisterCombatPathingRequestFollowActor''
namespace f4m_142bedb40 {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingRequestFollowActor_f;

// Exit-time destructor of the registrations: the last one is destroyed first.
void destroy_autoRegisterCombatPathingRequestFollowActor()
{
    autoRegisterCombatPathingRequestFollowActor_f.~CreatorRegistrations();
}
}   // namespace f4m_142bedb40

// @f4 0x142bedb70
// `dynamic atexit destructor for 'autoRegisterCombatPathingRequestRetreat''
namespace f4m_142bedb80 {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingRequestRetreat_f;

// Exit-time destructor of the registrations: the last one is destroyed first.
void destroy_autoRegisterCombatPathingRequestRetreat()
{
    autoRegisterCombatPathingRequestRetreat_f.~CreatorRegistrations();
}
}   // namespace f4m_142bedb80

// @f4 0x142bedbf0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatApproachTargetPathController''
namespace f4m_142bedc00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ada890;

void destroy_registerCombatApproachTargetPathController()
{
    DAT_145ada890 = &DAT_142d096b8;
}
}   // namespace f4m_142bedc00

// @f4 0x142bedc00
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatFollowTargetPathController''
namespace f4m_142bedc10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ada898;

void destroy_registerCombatFollowTargetPathController()
{
    DAT_145ada898 = &DAT_142d096b8;
}
}   // namespace f4m_142bedc10

// @f4 0x142bedc10
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPath_Flight_Actor''
namespace f4m_142bedc20 {
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<CombatObjectBase> creator0;
    IBSTCreator<CombatObjectBase> creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
};
extern CreatorRegistrations DAT_145ada7f0;

// Exit-time destructor of the registrations: the last one is destroyed first.
void destroy_registerCombatPath_Flight_Actor_2()
{
    DAT_145ada7f0.~CreatorRegistrations();
}
}   // namespace f4m_142bedc20

// @f4 0x142bedc40
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPath_Flight_Location''
namespace f4m_142bedc50 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada7b0;
extern void* DAT_145ada7b8;
extern void* DAT_145ada7c0;
extern void* DAT_145ada7c8;

void* destroy_registerCombatPath_Flight_Location_2()
{
    DAT_145ada7c8 = DAT_142d096b8;
    DAT_145ada7c0 = DAT_142d096b8;
    DAT_145ada7b8 = DAT_142d096b8;
    DAT_145ada7b0 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedc50

// @f4 0x142bedc70
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPath_Flight_Ref''
namespace f4m_142bedc80 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada7d0;
extern void* DAT_145ada7d8;
extern void* DAT_145ada7e0;
extern void* DAT_145ada7e8;

void* destroy_registerCombatPath_Flight_Ref_2()
{
    DAT_145ada7e8 = DAT_142d096b8;
    DAT_145ada7e0 = DAT_142d096b8;
    DAT_145ada7d8 = DAT_142d096b8;
    DAT_145ada7d0 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedc80

// @f4 0x142bedca0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPath_FlyingAttack_None''
namespace f4m_142bedcb0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada870;
extern void* DAT_145ada878;
extern void* DAT_145ada880;
extern void* DAT_145ada888;

void* destroy_registerCombatPath_FlyingAttack_None_2()
{
    DAT_145ada888 = DAT_142d096b8;
    DAT_145ada880 = DAT_142d096b8;
    DAT_145ada878 = DAT_142d096b8;
    DAT_145ada870 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedcb0

// @f4 0x142bedcd0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPath_Hover_None''
namespace f4m_142bedce0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada850;
extern void* DAT_145ada858;
extern void* DAT_145ada860;
extern void* DAT_145ada868;

void* destroy_registerCombatPath_Hover_None_2()
{
    DAT_145ada868 = DAT_142d096b8;
    DAT_145ada860 = DAT_142d096b8;
    DAT_145ada858 = DAT_142d096b8;
    DAT_145ada850 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedce0

// @f4 0x142bedd00
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPath_Landing_Location''
namespace f4m_142bedd10 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada830;
extern void* DAT_145ada838;
extern void* DAT_145ada840;
extern void* DAT_145ada848;

void* destroy_registerCombatPath_Landing_Location_2()
{
    DAT_145ada848 = DAT_142d096b8;
    DAT_145ada840 = DAT_142d096b8;
    DAT_145ada838 = DAT_142d096b8;
    DAT_145ada830 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedd10

// @f4 0x142bedd30
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPath_Multi_Locations''
namespace f4m_142bedd40 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada6f0;
extern void* DAT_145ada6f8;
extern void* DAT_145ada700;
extern void* DAT_145ada708;

void* destroy_registerCombatPath_Multi_Locations_2()
{
    DAT_145ada708 = DAT_142d096b8;
    DAT_145ada700 = DAT_142d096b8;
    DAT_145ada6f8 = DAT_142d096b8;
    DAT_145ada6f0 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedd40

// @f4 0x142bedd60
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPath_Multi_Refs''
namespace f4m_142bedd70 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada710;
extern void* DAT_145ada718;
extern void* DAT_145ada720;
extern void* DAT_145ada728;

void* destroy_registerCombatPath_Multi_Refs_2()
{
    DAT_145ada728 = DAT_142d096b8;
    DAT_145ada720 = DAT_142d096b8;
    DAT_145ada718 = DAT_142d096b8;
    DAT_145ada710 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedd70

// @f4 0x142bedd90
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPath_Orbit_Location''
namespace f4m_142bedda0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada810;
extern void* DAT_145ada818;
extern void* DAT_145ada820;
extern void* DAT_145ada828;

void* destroy_registerCombatPath_Orbit_Location_2()
{
    DAT_145ada828 = DAT_142d096b8;
    DAT_145ada820 = DAT_142d096b8;
    DAT_145ada818 = DAT_142d096b8;
    DAT_145ada810 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedda0

// @f4 0x142beddc0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPath_Rotate_Location''
namespace f4m_142beddd0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada790;
extern void* DAT_145ada798;
extern void* DAT_145ada7a0;
extern void* DAT_145ada7a8;

void* destroy_registerCombatPath_Rotate_Location_2()
{
    DAT_145ada7a8 = DAT_142d096b8;
    DAT_145ada7a0 = DAT_142d096b8;
    DAT_145ada798 = DAT_142d096b8;
    DAT_145ada790 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142beddd0

// @f4 0x142beddf0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPath_Standard_Actor''
namespace f4m_142bede00 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada6d0;
extern void* DAT_145ada6d8;
extern void* DAT_145ada6e0;
extern void* DAT_145ada6e8;

void* destroy_registerCombatPath_Standard_Actor_2()
{
    DAT_145ada6e8 = DAT_142d096b8;
    DAT_145ada6e0 = DAT_142d096b8;
    DAT_145ada6d8 = DAT_142d096b8;
    DAT_145ada6d0 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bede00

// @f4 0x142bede20
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPath_Standard_Location''
namespace f4m_142bede30 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada690;
extern void* DAT_145ada698;
extern void* DAT_145ada6a0;
extern void* DAT_145ada6a8;

void* destroy_registerCombatPath_Standard_Location_2()
{
    DAT_145ada6a8 = DAT_142d096b8;
    DAT_145ada6a0 = DAT_142d096b8;
    DAT_145ada698 = DAT_142d096b8;
    DAT_145ada690 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bede30

// @f4 0x142bede50
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPath_Standard_Ref''
namespace f4m_142bede60 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada6b0;
extern void* DAT_145ada6b8;
extern void* DAT_145ada6c0;
extern void* DAT_145ada6c8;

void* destroy_registerCombatPath_Standard_Ref_2()
{
    DAT_145ada6c8 = DAT_142d096b8;
    DAT_145ada6c0 = DAT_142d096b8;
    DAT_145ada6b8 = DAT_142d096b8;
    DAT_145ada6b0 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bede60

// @f4 0x142bede80
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPath_Straight_Location''
namespace f4m_142bede90 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada770;
extern void* DAT_145ada778;
extern void* DAT_145ada780;
extern void* DAT_145ada788;

void* destroy_registerCombatPath_Straight_Location_2()
{
    DAT_145ada788 = DAT_142d096b8;
    DAT_145ada780 = DAT_142d096b8;
    DAT_145ada778 = DAT_142d096b8;
    DAT_145ada770 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bede90

// @f4 0x142bedeb0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPath_WeightedMulti_Locations''
namespace f4m_142bedec0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada730;
extern void* DAT_145ada738;
extern void* DAT_145ada740;
extern void* DAT_145ada748;

void* destroy_registerCombatPath_WeightedMulti_Locations_2()
{
    DAT_145ada748 = DAT_142d096b8;
    DAT_145ada740 = DAT_142d096b8;
    DAT_145ada738 = DAT_142d096b8;
    DAT_145ada730 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedec0

// @f4 0x142bedee0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPath_WeightedMulti_Refs''
namespace f4m_142bedef0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada750;
extern void* DAT_145ada758;
extern void* DAT_145ada760;
extern void* DAT_145ada768;

void* destroy_registerCombatPath_WeightedMulti_Refs_2()
{
    DAT_145ada768 = DAT_142d096b8;
    DAT_145ada760 = DAT_142d096b8;
    DAT_145ada758 = DAT_142d096b8;
    DAT_145ada750 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedef0

// @f4 0x142bedf10
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPathingTweener''
namespace f4m_142bedf20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ada8a0;

void destroy_registerCombatPathingTweener()
{
    DAT_145ada8a0 = &DAT_142d096b8;
}
}   // namespace f4m_142bedf20
