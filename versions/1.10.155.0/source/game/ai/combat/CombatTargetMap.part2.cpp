#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <type_traits>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include <cmath>
#include "Setting.h"

// @f4 0x141092180
// CombatTargetLocation::CheckPoint   combattargetmap.cpp:94
namespace f4m_141092190 {
// addr: 0x141092190
// src: public symbol PC_PDB_2019 0x141092190
// CombatTargetLocation::CheckPoint(arTargetLocation, arPoint, afAngleMult)

class NiPoint3_141092190
{
public:
    float x;
    float y;
    float z;

    NiPoint3_141092190() {}
    NiPoint3_141092190(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3_141092190(const NiPoint3_141092190& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    NiPoint3_141092190& operator=(const NiPoint3_141092190& rhs) { x = rhs.x; y = rhs.y; z = rhs.z; return *this; }

    NiPoint3_141092190 operator-(const NiPoint3_141092190& rhs) const { return NiPoint3_141092190(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

struct CombatTargetLocationAngle_141092190
{
    float unk00[4];
};

class CombatTargetLocation_141092190
{
public:
    // CombatTargetLocation::CheckPoint
    bool CombatTargetLocation_CheckPoint(const NiPoint3_141092190& arTargetLocation, const NiPoint3_141092190& arPoint, float afAngleMult) const;
    // CombatTargetLocation::CheckAngle
    bool CombatTargetLocation_CheckAngle(const NiPoint3_141092190& arTargetLocation, const NiPoint3_141092190& arPoint, float afAngleMult) const;

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned int hTarget;
    unsigned int uiTargetID;
    CombatTargetLocationAngle_141092190 Angle;
    NiPoint3_141092190 LocationOffset;
    unsigned int unk34;
};

bool CombatTargetLocation_141092190::CombatTargetLocation_CheckPoint(const NiPoint3_141092190& arTargetLocation, const NiPoint3_141092190& arPoint, float afAngleMult) const
{
    if ((arPoint - arTargetLocation).SqrLength() <= LocationOffset.SqrLength())
        return CombatTargetLocation_CheckAngle(arTargetLocation, arPoint, afAngleMult);
    return false;
}
}   // namespace f4m_141092190

// @f4 0x141092210
// CombatTargetLocation::CheckAngle   combattargetmap.cpp:110
namespace f4m_141092220 {
// src: PC_PDB_2019 0x141092220
// CombatTargetLocation::CheckAngle

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    float GetZAngleFromVector() const;
};

float GetAngleDelta(float afAngle1, float afAngle2);


class CombatObject {
public:
    virtual ~CombatObject();
    unsigned int unk08;
    unsigned int unk0C;
};

class CombatTargetLocation : public CombatObject {
public:
    unsigned long long unk10;
    float fAngle;
    float fAngleTolerance;

    bool CheckAngle(const NiPoint3& arTargetLocation, const NiPoint3& arPoint, float afAngleMult) const;
};

bool CombatTargetLocation::CheckAngle(const NiPoint3& arTargetLocation, const NiPoint3& arPoint, float afAngleMult) const
{
    bool bResult = false;
    NiPoint3 kDiff;
    kDiff.x = arPoint.x - arTargetLocation.x;
    kDiff.y = arPoint.y - arTargetLocation.y;
    kDiff.z = arPoint.z - arTargetLocation.z;
    float fAngle2;
    if (kDiff.x == 0.0f && kDiff.y == 0.0f)
        fAngle2 = fAngle;
    else
        fAngle2 = kDiff.GetZAngleFromVector();
    float fDelta = GetAngleDelta(fAngle2, fAngle);
    if (fAngleTolerance * 0.5f * afAngleMult > fabsf(fDelta))
        bResult = true;
    return bResult;
}
}   // namespace f4m_141092220

// @f4 0x141093530
// CombatTargetLocationSearch::CalculateActorWidth   combattargetmap.cpp:402
namespace f4m_141093540 {
extern const float DAT_1437200a8; // upper factor
extern const float DAT_143720090; // lower factor
extern float       DEG_1_f; // scale

// The ratio a / b clamped to [lower * scale, upper * scale].
float CombatTargetLocationSearch_CalculateActorWidth(float a, float b)
{
    float ratio = a / b;
    float upper = DEG_1_f * DAT_1437200a8;
    float lower = DEG_1_f * DAT_143720090;
    if (ratio > upper)
    {
        return upper;
    }
    if (ratio < lower)
    {
        return lower;
    }
    return ratio;
}
}   // namespace f4m_141093540

// @f4 0x141093f30
// CombatTargetReservation::FindTargetReservations   combattargetmap.cpp:564
namespace f4m_141093f40 {
class Actor;
template <unsigned int Bits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {
public:
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};

extern const float DEG_360;
extern const float TWOPI;

extern const float DAT_142c49dd8;
static inline float WrapAngle(float angle) {
  float result = fmodf(angle, DEG_360);
  if (result < 0.0f)
    result += DEG_360;
  return result;
}

class CombatTargetLocationAngle {
public:
  float fAngle, fWidth, fStart, fEnd;
  float AngularDistance(float angle, float &direction) const {
    float difference = angle - fAngle;
    direction = 0.0f;
    if (difference != 0.0f) {
      direction = 1.0f;
      if (difference < 0.0f) {
        if (difference > -3.14159265f) {
          direction = -1.0f;
          difference = -difference;
        } else {
          difference += TWOPI;
        }
      } else if (difference > DAT_142c49dd8) {
        direction = -1.0f;
        difference = TWOPI - difference;
      }
    }
    return difference;
  }
};

struct CombatArcReservation {
  CombatTargetLocationAngle angle;
  BSPointerHandle<Actor> actor;
};
class CombatTargetArc : public CombatTargetLocationAngle {
public:
  CombatArcReservation *reservation;
};
class BSScrapArrayAllocator {
public:
  void *pScrapHeap;
  CombatTargetArc *pBuffer;
  unsigned uiAllocSize;
  BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
struct ArcScratchArray : BSScrapArrayAllocator, BSTArrayBase {
  ArcScratchArray() { BSTArrayBase_ctor(this); }
  void Destroy() {
    if (pBuffer) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

struct CombatArcArray : BSTArrayHeapAllocator, BSTArrayBase {};

struct ArrayFunctor {
  const void *vtable;
  BSScrapArrayAllocator *allocator;
};
extern char DAT_142c49db8[], DAT_142c496c8[];
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase &, void *, unsigned, unsigned, unsigned);
extern void BSTArray_ConstructItems(void *, unsigned, unsigned, float, float);
template <class T> class BSScrapArray : public BSScrapArrayAllocator {
public:
  BSTArrayBase contents;
  void Prepare(unsigned count) {
    ArrayFunctor func = {DAT_142c49db8, this};
    BSTArrayBase_SetAllocSize(contents, &func, uiAllocSize, count, sizeof(T));
    if (pBuffer)
      contents.size = 0;
  }
  unsigned AddAngle() {
    ArrayFunctor func = {DAT_142c49db8, this};
    unsigned index = contents.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(func), uiAllocSize,
        sizeof(T));
    func.vtable = DAT_142c496c8;
    return index;
  }
  void Append(float angle, float width) {
    unsigned index = AddAngle();
    if (index != ~0u)
      BSTArray_ConstructItems(this, index, 1, angle, width);
  }
};
class CombatTargetReservation {
public:
  unsigned uiTargetID;
  CombatArcArray ArcArray;
  bool FindTargetReservations(BSPointerHandle<Actor>, unsigned,
                              BSScrapArray<CombatTargetLocationAngle> &) const;
};
extern bool BSTArray_CopyTo(const void *, void *);
extern void CombatTargetReservationUtilities_ClearReservation(void *, unsigned);
inline float CeilAngleIndex(float value) {
  float whole = float(int(value));
  return whole - value < 0.0f ? whole + 1.0f : whole;
}
inline float FloorAngleIndex(float value) {
  float whole = float(int(value));
  return value - whole < 0.0f ? whole - 1.0f : whole;
}
// src: PC_PDB_2019 0x141093f40
bool CombatTargetReservation::FindTargetReservations(
    BSPointerHandle<Actor> ahActor, unsigned auiCount,
    BSScrapArray<CombatTargetLocationAngle> &arAngleArray) const {
  float step = DEG_360 / auiCount;
  arAngleArray.Prepare(auiCount);
  ArcScratchArray tempArray;
  BSTArray_CopyTo(&ArcArray, &tempArray);
  const BSPointerHandle<Actor> actor = ahActor;
  for (unsigned i = 0; i < tempArray.size; ++i) {
    CombatTargetArc &arc = tempArray.pBuffer[static_cast<int>(i)];
    if (arc.reservation && arc.reservation->actor.value == actor.value) {
      CombatTargetReservationUtilities_ClearReservation(&tempArray, i);
      break;
    }
  }
  if (!tempArray.size) {
    for (unsigned i = 0; i < auiCount; ++i)
      arAngleArray.Append(i * step, DEG_360);
  } else {
    for (unsigned i = 0; i < tempArray.size; ++i) {
      const CombatTargetArc &arc = tempArray.pBuffer[i];
      if (arc.reservation)
        continue;
      int start = int(CeilAngleIndex(arc.fStart * auiCount / DEG_360));
      int end = int(FloorAngleIndex(arc.fEnd * auiCount / DEG_360));
      if (arc.fStart >= arc.fEnd)
        start -= auiCount;
      for (int j = start; j <= end; ++j) {
        float angle = WrapAngle(j * step);
        float width = arc.fWidth;
        float direction;
        float distance = arc.AngularDistance(angle, direction);
        unsigned index = arAngleArray.AddAngle();
        if (index != ~0u)
          BSTArray_ConstructItems(&arAngleArray, index, 1, angle,
                        width - 2.0f * fabsf(distance * direction));
      }
    }
  }
  bool result = arAngleArray.contents.size != 0;
  tempArray.Destroy();
  return result;
}
}   // namespace f4m_141093f40

// @f4 0x1410943a0
// CombatTargetReservation::CanReserveTarget   combattargetmap.cpp:612
namespace f4m_1410943b0 {
class Actor;
template <unsigned int Bits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {
public:
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};

extern const float DEG_360;
extern const float TWOPI;

extern const float DAT_142c49dd8;
static inline float WrapAngle(float angle) {
  float result = fmodf(angle, DEG_360);
  if (result < 0.0f)
    result += DEG_360;
  return result;
}

class CombatTargetLocationAngle {
public:
  float fAngle, fWidth, fStart, fEnd;
  CombatTargetLocationAngle(float angle, float width)
      : fAngle(angle), fWidth(width), fStart(WrapAngle(angle - 0.5f * width)),
        fEnd(WrapAngle(0.5f * width + angle)) {}
  float AngularDistance(float angle, float &direction) const {
    float difference = angle - fAngle;
    direction = 0.0f;
    if (difference != 0.0f) {
      direction = 1.0f;
      if (difference < 0.0f) {
        if (difference > -3.14159265f) {
          direction = -1.0f;
          difference = -difference;
        } else {
          difference += TWOPI;
        }
      } else if (difference > DAT_142c49dd8) {
        direction = -1.0f;
        difference = TWOPI - difference;
      }
    }
    return difference;
  }
  bool Contains(float angle) const {
    float direction;
    float difference = AngularDistance(angle, direction);
    return fabsf(difference * direction) < 0.5f * fWidth;
  }
};

struct CombatArcReservation {
  CombatTargetLocationAngle angle;
  BSPointerHandle<Actor> actor;
};
class CombatTargetArc : public CombatTargetLocationAngle {
public:
  CombatArcReservation *reservation;
};
class BSScrapArrayAllocator {
public:
  void *pScrapHeap;
  CombatTargetArc *pBuffer;
  unsigned uiAllocSize;
  BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
struct ArcScratchArray : BSScrapArrayAllocator, BSTArrayBase {
  ArcScratchArray() { BSTArrayBase_ctor(this); }
  void Destroy() {
    if (pBuffer) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

struct CombatArcArray : BSTArrayHeapAllocator, BSTArrayBase {};
class CombatTargetReservation {
public:
  unsigned uiTargetID;
  CombatArcArray ArcArray;
  bool CanReserveTarget(BSPointerHandle<Actor> ahActor, const CombatTargetLocationAngle &arAngle) const;
};
extern bool BSTArray_CopyTo(const void *self, void *arDestArray);
extern void CombatTargetReservationUtilities_ClearReservation(void *arArray, unsigned auiIndex);

// src: PC_PDB_2019 0x1410943b0
bool CombatTargetReservation::CanReserveTarget(
    BSPointerHandle<Actor> ahActor, const CombatTargetLocationAngle &arAngle) const {
  bool canReserve = false;
  ArcScratchArray tempArray;
  BSTArray_CopyTo(&ArcArray, &tempArray);
  const BSPointerHandle<Actor> actor = ahActor;
  for (unsigned i = 0; i < tempArray.size; ++i) {
    const CombatTargetArc &arc = tempArray.pBuffer[static_cast<int>(i)];
    const CombatArcReservation *reservation = arc.reservation;
    if (reservation && reservation->actor.value == actor.value) {
      CombatTargetReservationUtilities_ClearReservation(&tempArray, i);
      break;
    }
  }
  if (!tempArray.size) {
    canReserve = true;
  } else {
    for (unsigned i = 0; i < tempArray.size; ++i) {
      const CombatTargetArc &arc = tempArray.pBuffer[static_cast<int>(i)];
      float direction;
      if (arc.reservation) continue;
      float distance = arc.AngularDistance(arAngle.fAngle, direction);
      if (arc.fWidth - 2.0f * fabsf(distance * direction) > arAngle.fWidth) {
        canReserve = true;
        break;
      }
    }
  }
  tempArray.Destroy();
  return canReserve;
}
}   // namespace f4m_1410943b0

// @f4 0x1410945b0
// CombatTargetReservation::ReserveTarget   combattargetmap.cpp:644
namespace f4m_1410945c0 {
class Actor;
template <unsigned, unsigned> class BSUntypedPointerHandle {};
template <class T, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle(const BSPointerHandle &rhs) : value(rhs.value) {}
  bool operator==(const BSPointerHandle &rhs) const { return value == rhs.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
extern const float DEG_360, TWOPI, DAT_142c49dd8;
class CombatTargetLocationAngle {
public:
  float fAngle, fWidth, fStart, fEnd;
  static float normalize(float angle, float total) {
    float value = fmodf(angle, total);
    return value < 0.0f ? value + total : value;
  }
  CombatTargetLocationAngle(float angle, float width) : fAngle(angle), fWidth(width) {
    fStart = normalize(angle - width * 0.5f, width);
    fEnd = normalize(angle + width * 0.5f, width);
  }

  float AngularDistance(float angle, float &direction) const {
    float difference = angle - fAngle;
    direction = 0.0f;
    if (difference != 0.0f) {
      direction = 1.0f;
      if (difference < 0.0f) {
        if (difference > -3.14159265f) {
          direction = -1.0f;
          difference = -difference;
        } else {
          difference += TWOPI;
        }
      } else if (difference > DAT_142c49dd8) {
        direction = -1.0f;
        difference = TWOPI - difference;
      }
    }
    return difference;
  }
  bool contains(const CombatTargetLocationAngle &other) const {
    float sign;
    float delta = AngularDistance(other.fAngle, sign);
    return fWidth - fabsf(delta * sign) * 2 > other.fWidth;
  }
};
extern long NiRefObject_ms_uiObjects;
class NiRefObject {
public:
  NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
  virtual ~NiRefObject();
  unsigned refCount;
};
class CombatTargetLocation : public NiRefObject {
public:
  ActorHandle hOwner;
  unsigned uiTargetID;
  CombatTargetLocationAngle Angle;
  NiPoint3 LocationOffset;
  virtual ~CombatTargetLocation();
  CombatTargetLocation(ActorHandle owner, unsigned id, const CombatTargetLocationAngle &angle,
                       const NiPoint3 &offset)
      : hOwner(owner), uiTargetID(id), Angle(angle), LocationOffset(offset) {}
};
class CombatTargetArc : public CombatTargetLocationAngle {
public:
  CombatTargetLocation *pTargetLocation;
  CombatTargetArc(float angle, float width)
      : CombatTargetLocationAngle(angle, width), pTargetLocation(0) {}
};
class BSScrapArrayAllocator {
public:
  void *pScrapHeap;
  CombatTargetArc *pBuffer;
  unsigned uiAllocSize;
  BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
};
class MemoryManager;
class CombatTargetReservation {
public:
  unsigned uiTargetID;
  struct ArcStorage : BSTArrayHeapAllocator, BSTArrayBase {
  } ArcArray;
  CombatTargetLocation *ReserveTarget(ActorHandle, const CombatTargetLocationAngle &,
                                      const NiPoint3 &);
};
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern bool BSTArray_CopyTo(void *self, void *arDestArray);
extern void CombatTargetReservationUtilities_ClearReservation(void *arArray, unsigned int auiIndex);
extern bool BSTArray_CopyTo_2(void *self, void *arDestArray);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment,
                           bool abAlignmentRequired);
extern void CombatTargetReservation_ReserveArc(CombatTargetReservation *self,
                          class CombatTargetLocation *apTargetLocation, unsigned int auiArc);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self);
struct ScrapArcs : BSScrapArrayAllocator, BSTArrayBase {
  ScrapArcs() { BSTArrayBase_ctor(this); }
  void Destroy() {
    if (pBuffer) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
static inline void ClearOwner(ScrapArcs &tempArray, ActorHandle owner) {
  const unsigned count = tempArray.size;
  for (unsigned i = 0; i < count; ++i) {
    CombatTargetLocation *location = tempArray.pBuffer[i].pTargetLocation;
    if (location && location->hOwner == owner) {
      CombatTargetReservationUtilities_ClearReservation(&tempArray, i);
      break;
    }
  }
}
// src: PC_PDB_2019 0x1410945c0
CombatTargetLocation *
CombatTargetReservation::ReserveTarget(ActorHandle ahActor,
                                       const CombatTargetLocationAngle &arAngle,
                                       const NiPoint3 &arLocationOffset) {
  ScrapArcs tempArray;
  BSTArray_CopyTo(&ArcArray, &tempArray);
  ClearOwner(tempArray, ahActor);
  if (!tempArray.size) {
    CombatTargetArc arc(arAngle.fAngle, DEG_360);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> alloc(&tempArray);
    unsigned index = tempArray.AddUninitialized(alloc, tempArray.uiAllocSize, sizeof(arc));
    CombatTargetArc *slot = tempArray.pBuffer + index;
    if (slot)
      new (slot) CombatTargetArc(arc);
  }
  CombatTargetLocation *location = 0;
  const CombatTargetArc *next = tempArray.pBuffer;
  for (unsigned i = 0; i < tempArray.size; ++i, ++next) {
    const CombatTargetArc &arc = *next;
    if (!arc.pTargetLocation && arc.contains(arAngle)) {
      BSTArray_CopyTo_2(&tempArray, &ArcArray);
      if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
      void *memory = MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                                   sizeof(CombatTargetLocation), 0, false);
      location = memory ? new (memory)
                              CombatTargetLocation(ahActor, uiTargetID, arAngle, arLocationOffset)
                        : 0;
      CombatTargetReservation_ReserveArc(this, location, i);
      break;
    }
  }
  tempArray.Destroy();
  return location;
}
}   // namespace f4m_1410945c0

// @f4 0x1410949c0
// CombatTargetReservation::ReserveTarget   combattargetmap.cpp:691
namespace f4m_1410949d0 {
extern const float DEG_360, TWOPI, DAT_142c49dd8;
class CombatTargetLocationAngle {
public:
  float fAngle, fWidth, fStart, fEnd;
  static __forceinline float normalize(float angle, float total) {
    float value = fmodf(angle, total);
    if (value < 0.0f) value += total;
    return value;
  }
  __forceinline CombatTargetLocationAngle(float angle, float width) : fAngle(angle), fWidth(width) {
    const float halfWidth = width * 0.5f;
    fStart = normalize(angle - halfWidth, width);
    fEnd = normalize(angle + halfWidth, width);
  }

  __forceinline float AngularDistance(float angle, float &direction) const {
    float difference = angle - fAngle;
    direction = 0.0f;
    if (difference != 0.0f) {
      direction = 1.0f;
      if (difference < 0.0f) {
        if (difference > -3.14159265f) {
          direction = -1.0f;
          difference = -difference;
        } else {
          difference += TWOPI;
        }
      } else if (difference > DAT_142c49dd8) {
        direction = -1.0f;
        difference = TWOPI - difference;
      }
    }
    return difference;
  }
  __forceinline bool contains(const CombatTargetLocationAngle &other) const {
    float sign;
    float delta = AngularDistance(other.fAngle, sign);
    return fWidth - fabsf(delta * sign) * 2 > other.fWidth;
  }
};
class CombatTargetLocation : public NiRefObject {
public:
    unsigned hOwner, uiTargetID;
    CombatTargetLocationAngle Angle;
    NiPoint3 LocationOffset;
};
class CombatTargetArc : public CombatTargetLocationAngle {
public:
  CombatTargetLocation *pTargetLocation;
  CombatTargetArc(float angle, float width)
      : CombatTargetLocationAngle(angle, width), pTargetLocation(0) {}
};

class CombatArcArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    CombatTargetArc* entries() const { return static_cast<CombatTargetArc*>(data); }
    __forceinline void Append(const CombatTargetArc& arc) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        unsigned index = AddUninitialized(allocator, capacity, sizeof(arc));
        new (entries() + index) CombatTargetArc(arc);
    }
};

class CombatTargetReservation {
    unsigned uiTargetID;
    CombatArcArray ArcArray;
protected:
    void ReserveArc(CombatTargetLocation*, unsigned);
public:
    bool ReserveTarget(CombatTargetLocation* apTargetLocation);
};

// src: PC_PDB_2019 0x1410949d0
bool CombatTargetReservation::ReserveTarget(CombatTargetLocation* apTargetLocation) {
    if (!ArcArray.size)
        ArcArray.Append(CombatTargetArc(0.0f, DEG_360));
    unsigned i = 0;
    const unsigned count = ArcArray.size;
    if (count) {
        const CombatTargetArc* arc = ArcArray.entries();
        do {
            if (!arc->pTargetLocation && arc->contains(apTargetLocation->Angle)) {
                ReserveArc(apTargetLocation, i);
                return true;
            }
            ++arc;
        } while (++i < count);
        return false;
    }
    return false;
}
}   // namespace f4m_1410949d0

// @f4 0x141094c40
// CombatTargetReservation::GetUnreservedAngle   combattargetmap.cpp:740
namespace f4m_141094c50 {
class Actor;
template <unsigned int Bits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {
public:
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};

extern const float DEG_360;
extern const float TWOPI;

extern const float DAT_142c49dd8;
static inline float WrapAngle(float angle) {
  float result = fmodf(angle, DEG_360);
  if (result < 0.0f)
    result += DEG_360;
  return result;
}

class CombatTargetLocationAngle {
public:
  float fAngle, fWidth, fStart, fEnd;
  CombatTargetLocationAngle(float angle, float width)
      : fAngle(angle), fWidth(width), fStart(WrapAngle(angle - 0.5f * width)),
        fEnd(WrapAngle(0.5f * width + angle)) {}
  float AngularDistance(float angle, float &direction) const {
    float difference = angle - fAngle;
    direction = 0.0f;
    if (difference != 0.0f) {
      direction = 1.0f;
      if (difference < 0.0f) {
        if (difference > -3.14159265f) {
          direction = -1.0f;
          difference = -difference;
        } else {
          difference += TWOPI;
        }
      } else if (difference > DAT_142c49dd8) {
        direction = -1.0f;
        difference = TWOPI - difference;
      }
    }
    return difference;
  }
  bool Contains(float angle) const {
    float direction;
    float difference = AngularDistance(angle, direction);
    return fabsf(difference * direction) < 0.5f * fWidth;
  }
};

struct CombatArcReservation {
  CombatTargetLocationAngle angle;
  BSPointerHandle<Actor> actor;
};
class CombatTargetArc : public CombatTargetLocationAngle {
public:
  CombatArcReservation *reservation;
};
class BSScrapArrayAllocator {
public:
  void *pScrapHeap;
  CombatTargetArc *pBuffer;
  unsigned uiAllocSize;
  BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
struct ArcScratchArray : BSScrapArrayAllocator, BSTArrayBase {
  ArcScratchArray() { BSTArrayBase_ctor(this); }
  void Destroy() {
    if (pBuffer) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

struct CombatArcArray : BSTArrayHeapAllocator, BSTArrayBase {};
class CombatTargetReservation {
public:
  unsigned uiTargetID;
  CombatArcArray ArcArray;
  bool GetUnreservedAngle(BSPointerHandle<Actor> ahActor, float afAngle,
                          CombatTargetLocationAngle &arAngle) const;
};
extern bool BSTArray_CopyTo(const void *self, void *arDestArray);
extern void CombatTargetReservationUtilities_ClearReservation(void *arArray, unsigned auiIndex);

// src: PC_PDB_2019 0x141094c50
bool CombatTargetReservation::GetUnreservedAngle(
    BSPointerHandle<Actor> ahActor, float afAngle,
    CombatTargetLocationAngle &arAngle) const {
  ArcScratchArray tempArray;
  BSTArray_CopyTo(&ArcArray, &tempArray);
  const BSPointerHandle<Actor> actor = ahActor;
  for (unsigned i = 0; i < tempArray.size; ++i) {
    const CombatTargetArc &arc = tempArray.pBuffer[static_cast<int>(i)];
    const CombatArcReservation *reservation = arc.reservation;
    if (reservation && reservation->actor.value == actor.value) {
      CombatTargetReservationUtilities_ClearReservation(&tempArray, i);
      break;
    }
  }
  if (!tempArray.size) {
    arAngle = CombatTargetLocationAngle(afAngle, DEG_360);
  } else {
    for (unsigned i = 0; i < tempArray.size; ++i) {
      const CombatTargetArc &arc = tempArray.pBuffer[static_cast<int>(i)];
      if (!arc.reservation && arc.Contains(afAngle)) {
        arAngle = CombatTargetLocationAngle(arc);
        break;
      }
    }
  }
  tempArray.Destroy();
  return true;
}
}   // namespace f4m_141094c50

// @f4 0x141095d90
// CombatTargetMapUtilities::ReserveCurrentLocation   combattargetmap.cpp:1084
namespace f4m_141095da0 {
// src: PC_PDB_2019 NiPoint3; Cartesian components.
class NiPoint3
{
public:
    float GetZAngleFromVector() const;

    float Length() const
    {
        return sqrtf(x * x + y * y + z * z);
    }

    float x;
    float y;
    float z;
};

// src: reasoned from the aligned reference position and its SIMD subtraction.
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3 operator-(const NiPoint3A& other) const
    {
        const __m128 difference = _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
        NiPoint3 result = {difference.m128_f32[0], difference.m128_f32[1], difference.m128_f32[2]};
        return result;
    }

private:
    float w;
};

// src: PC_PDB_2019 BSPointerHandle<Actor>; the handle is copied by value.
template <int IndexBits, int VersionBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) throw() : bits(other.bits) {}

private:
    unsigned int bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& other) throw() : Handle(other) {}
};

// src: PC_PDB_2019 TESObjectREFR base of Actor; form ID and aligned position.
class TESForm
{
public:
    std::aligned_storage<0x14, 4>::type formHeader;
    unsigned int formID;
    std::aligned_storage<0x8, 8>::type formMetadata;
};

class TESObjectREFR : public TESForm
{
public:
    std::aligned_storage<0xa0, 8>::type referenceState;
    NiPoint3A rotation;
    NiPoint3A position;
};

// src: PC_PDB_2019 Actor.
class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor> GetActorHandle();
    float GetAimHeading() const;
};

// src: reasoned from the intrusive reference count and virtual deletion.
class CombatTargetLocation
{
public:
    virtual ~CombatTargetLocation();
    virtual void DeleteThis() throw();

    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }

    void DecRefCount() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

// src: PC_PDB_2019 NiPointer<CombatTargetLocation>.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object) throw()
    {
        T* previous = m_pObject;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    operator T*() const throw() { return m_pObject; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 pathing routines and location destructor.
class BSPathingLocation
{
public:
    ~BSPathingLocation() throw();
    bool HasNavMeshData() const throw();

private:
    std::aligned_storage<0x30, 8>::type locationState;
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* actor) throw();
};

class CombatUtilities
{
public:
    static bool CheckNavmeshLineOfSight(BSPathingLocation& location, const NiPoint3& point) throw();
};

extern const float DEG_360;
extern const float DEG_180;

// src: reasoned from wrapping headings to a full turn.
inline float NormalizeAngle(float angle)
{
    float wrapped = fmodf(angle, DEG_360);
    if (wrapped < 0.0f)
        wrapped += DEG_360;
    return wrapped;
}

// src: PC_PDB_2019 CombatTargetLocationAngle; center, width and wrapped bounds.
class CombatTargetLocationAngle
{
public:
    CombatTargetLocationAngle(float angle, float width)
    {
        angularWidth = width;
        center = angle;
        width *= 0.5f;
        minimum = NormalizeAngle(angle - width);
        maximum = NormalizeAngle(width + angle);
    }

private:
    float center;
    float angularWidth;
    float minimum;
    float maximum;
};

// src: PC_PDB_2019 combat reservation routines.
class CombatTargetMap
{
public:
    bool CanReserveTarget(unsigned int targetID, BSPointerHandle<Actor> actor,
                          const CombatTargetLocationAngle& angle) const;
    CombatTargetLocation* ReserveTarget(unsigned int targetID, BSPointerHandle<Actor> actor,
                                        const CombatTargetLocationAngle& angle, const NiPoint3& displacement) throw();
};

class CombatTargetLocationSearch
{
public:
    static float CalculateActorWidth(Actor* actor, float distance);
};

extern Pathing* DAT_1458cd038;
extern CombatTargetMap* DAT_145ad8390;

class CombatTargetMapUtilities
{
public:
    static bool ReserveCurrentLocation(Actor* apActor, Actor* apTarget,
                                       NiPointer<CombatTargetLocation>& arspTargetLocation);
};

// src: PC_PDB_2019 0x141095da0
bool CombatTargetMapUtilities::ReserveCurrentLocation(Actor* apActor, Actor* apTarget,
                                                      NiPointer<CombatTargetLocation>& arspTargetLocation)
{
    bool reserved = false;
    NiPoint3 vec = apActor->position - apTarget->position;
    float width = CombatTargetLocationSearch::CalculateActorWidth(apActor, vec.Length());
    BSPointerHandle<Actor> hactor = apActor->GetActorHandle();

    float heading;
    if (vec.x == 0.0f && vec.y == 0.0f)
        heading = NormalizeAngle(apActor->GetAimHeading() - DEG_180);
    else
        heading = vec.GetZAngleFromVector();

    CombatTargetLocationAngle angle(heading, width);
    if (DAT_145ad8390->CanReserveTarget(apTarget->formID, hactor, angle))
    {
        BSPathingLocation targetPathingLocation = DAT_1458cd038->MakePathingLocation(apTarget);
        if (CombatUtilities::CheckNavmeshLineOfSight(targetPathingLocation, apActor->position))
        {
            arspTargetLocation = DAT_145ad8390->ReserveTarget(apTarget->formID, hactor, angle, vec);
            reserved = arspTargetLocation != 0;
        }
        else if (!targetPathingLocation.HasNavMeshData())
        {
            reserved = true;
        }
    }
    return reserved;
}
}   // namespace f4m_141095da0

// @f4 0x141095fe0
// CombatPathingGoalPolicyFindTargetLocation::Setup   combattargetmap.cpp:1119
namespace f4m_141095ff0 {
class NiPoint3 {
public:
  float x, y, z;
  void operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  float distanceSquared(const NiPoint3 &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
class BSPathingAvoidNode {
public:
  enum AVOID_NODE_TYPE { kAvoidTargetArc = 3 };
  NiPoint3 Point1, Point2;
  float fRadius, fCost;
  AVOID_NODE_TYPE eType;
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh;
  void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
};
class BSPathingGoal {
public:
  void SetPointToFace(const NiPoint3 &, float);
  void switchFlags(unsigned char clear, unsigned char set) {
    Location.uiClientData &= ~clear;
    Location.uiClientData |= set;
  }
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
class BSPathingRequest {
public:
  void RemoveAvoidNodes(BSPathingAvoidNode::AVOID_NODE_TYPE);
  char header[16];
  BSPathingLocation Start;
  char startParameters[8];
  BSPathingGoal Goal;
  char restrictionsAndParameters[40];
  float actorRadius;
};
class CombatPathingRequest : public BSPathingRequest {
public:
  void AddAvoidNode(const BSPathingAvoidNode &);
  BSPathingLocation &start() { return Start; }
  BSPathingLocation &goal() { return Goal.Location; }
};

class BSPathingSolution {
public:
  char pathData[0xad];
  bool bRequestGoalUnused;
};
class CombatPathBuilder {
public:
  void *dispatch;
  CombatPathingRequest *spRequest;
  BSPathingSolution *spSolution;
};
class CombatNavmeshSearch {
public:
  char searchData[0x168];
  CombatPathBuilder *pBuilder;
  CombatPathingRequest *spRequest;
  char nodeAndLinkData[0x50];
  int eState;
};
struct GoalArray : BSTArrayHeapAllocator, BSTArrayBase {
  void clear() {
    if (data)
      size = 0;
  }
};
class CombatTargetLocationSearch {
public:
  bool CalculateGoalLocations(const CombatNavmeshSearch *);
  virtual ~CombatTargetLocationSearch();
  virtual void DeleteThis();
  long refCount;
  void DecRefCount() {
    unsigned newCount = _InterlockedDecrement(&refCount);
    if (!newCount)
      DeleteThis();
  }
  void *pTargetLocationSearchResult;
  GoalArray GoalTriangleKeyArray, GoalLocationArray;
  unsigned hActor, hTarget, uiTargetID;
  NiPoint3 TargetLocation;
  float fDistance, fActorSize;
  int eState;
};
class Pathing {
public:
  bool CheckLocationsConnected(BSPathingLocation &, BSPathingLocation &) const;
};
extern Pathing *DAT_1458cd038;
class CombatTargetMap;
extern CombatTargetMap *DAT_145ad8390;
extern float DAT_143720108, DAT_14371c2f0, DEG_1_f, DAT_143720138;
class CombatPathingGoalPolicyStandard {
public:
  void Setup(CombatNavmeshSearch *);

protected:
  CombatNavmeshSearch *pSearch;
  char goal[32];
};
class CombatPathingGoalPolicyFindTargetLocation
    : public CombatPathingGoalPolicyStandard {
public:
  CombatTargetLocationSearch *spTargetLocationSearch;
  void Setup(CombatNavmeshSearch *apSearch);
};
class CombatTargetArc;
struct VisitTarget {
  CombatPathingRequest *&request;
  CombatPathingGoalPolicyFindTargetLocation *policy;
  VisitTarget(CombatPathingRequest *&request,
              CombatPathingGoalPolicyFindTargetLocation *policy)
      : request(request), policy(policy) {}
  int operator()(const CombatTargetArc &) const;
};
class CombatTargetMap {
public:
  void CombatTargetMap_ForEachTargetArc(unsigned, const VisitTarget &) const;
};

// src: PC_PDB_2019 0x141095ff0
void CombatPathingGoalPolicyFindTargetLocation::Setup(
    CombatNavmeshSearch *apSearch) {
  CombatPathingGoalPolicyStandard::Setup(apSearch);
  CombatPathingRequest *prequest = pSearch->spRequest;
  BSPathingLocation &start = prequest->Start;
  BSPathingLocation &goal = prequest->Goal.Location;
  goal.uiClientData &= ~12;
  prequest->Goal.switchFlags(1, 2);
  CombatTargetLocationSearch *search = spTargetLocationSearch;
  search->GoalTriangleKeyArray.clear();
  search->GoalLocationArray.clear();
  search->eState = 0;
  if (start.Location.distanceSquared(goal.Location) <
          DAT_143720108 * DAT_143720108 &&
      DAT_1458cd038->CheckLocationsConnected(prequest->start(),
                                             prequest->goal())) {
    if (spTargetLocationSearch->CalculateGoalLocations(apSearch)) {
      prequest->Goal.switchFlags(2, 1);
      prequest->Goal.SetPointToFace(goal.Location,
                                    DEG_1_f * DAT_14371c2f0);
      pSearch->pBuilder->spSolution->bRequestGoalUnused = true;
      search = spTargetLocationSearch;
      float reach = search->fDistance;
      if (start.Location.distanceSquared(search->TargetLocation) >
          reach * reach) {
        prequest->RemoveAvoidNodes(BSPathingAvoidNode::kAvoidTargetArc);
        search = spTargetLocationSearch;
        float radius =
            search->fDistance - prequest->actorRadius + DAT_143720138;
        radius = radius > 10.0f ? radius : 10.0f;
        BSPathingAvoidNode node;
        node.Point1 = search->TargetLocation;
        node.fRadius = radius;
        node.fCost = 1.0f;
        node.eType = BSPathingAvoidNode::kAvoidTargetArc;
        prequest->AddAvoidNode(node);
        unsigned targetID = spTargetLocationSearch->uiTargetID;
        DAT_145ad8390->CombatTargetMap_ForEachTargetArc(targetID, VisitTarget(prequest, this));
      }
      return;
    }
    if (spTargetLocationSearch->eState == 2)
      pSearch->eState = 2;
  }
  search = spTargetLocationSearch;
  if (search) {
    spTargetLocationSearch = 0;
    search->DecRefCount();
  }
}
}   // namespace f4m_141095ff0

// @f4 0x1410963e0
// <lambda_cbda6858889cd0928f51bec4f1eceb3a>::operator()   combattargetmap.cpp:1157
namespace f4m_1410963f0 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float Length() const { return sqrtf(x * x + y * y + z * z); }
    NiPoint3 operator+(const NiPoint3& o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
};

struct SoundRequest
{
    NiPoint3 position;
    NiPoint3 unk0C;
    float radius;
    float volume;
    uint32_t type;
};

struct Listener
{
    uint32_t GetID() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x140); }
    void CombatPathingRequest_AddAvoidNode(SoundRequest* request);
};

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t ownerID;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    NiPoint3 offset;
};

struct Anchor
{
    const NiPoint3& GetPosition() const { return *reinterpret_cast<const NiPoint3*>(reinterpret_cast<const uint8_t*>(this) + 0x54); }
};

struct AnchorHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Anchor* anchor;
};

struct SourceEvent
{
    uint32_t unk00;
    float scale;
    uint64_t unk08;
    Source* source;
};

extern const float DAT_142c52e94;
extern const float DAT_142c4b1a0;
extern const float DAT_142c48d60;

struct NoiseVisitor
{
    Listener** listener;
    AnchorHolder* holder;
    int lambda_cbda6858_op_call(SourceEvent& event);
};

int NoiseVisitor::lambda_cbda6858_op_call(SourceEvent& event)
{
    Source* source = event.source;
    if (source && source->ownerID != (*listener)->GetID())
    {
        Listener* target = *listener;
        const NiPoint3& offset = source->offset;
        float length = offset.Length();
        const Anchor* anchor = holder->anchor;
        float x = anchor->GetPosition().x + source->offset.x;
        float y = anchor->GetPosition().y + source->offset.y;
        float z = anchor->GetPosition().z + source->offset.z;
        float radius = length * event.scale * DAT_142c4b1a0;
        if (radius <= DAT_142c52e94)
            radius = DAT_142c52e94;
        SoundRequest request;
        request.position.x = x;
        request.position.y = y;
        request.position.z = z;
        request.radius = radius;
        request.volume = DAT_142c48d60;
        request.type = 3;
        target->CombatPathingRequest_AddAvoidNode(&request);
    }
    return 1;
}
}   // namespace f4m_1410963f0

// @f4 0x141096b20
// CombatTargetReservationUtilities::ClearReservation<BSScrapArray<CombatTargetArc> >   combattargetmap.cpp:524
namespace f4m_141096b30 {
extern const float DEG_360;

static float wrapAngle(float angle);

struct Sector {
    float center, width, start, end;
    void* occupant;
    Sector(float mid, float span)
        : center(mid), width(span), start(wrapAngle(mid - span * 0.5f)),
          end(wrapAngle(span * 0.5f + mid)), occupant(0) {}

};

struct SectorList {
    void* context;
    Sector* sectors;
    unsigned capacity;
    unsigned storage;
    unsigned count;
    void BSTArray_Remove(unsigned first, unsigned amount);
};

static float wrapAngle(float angle) {
    float result = fmodf(angle, DEG_360);
    if (result < 0.0f)
        result += DEG_360;
    return result;
}

void CombatTargetReservationUtilities_ClearReservation(SectorList* list, unsigned index) {
    if (list->count <= 2) {
        if (list->sectors)
            list->count = 0;
        return;
    }
    unsigned previous = index ? index - 1 : list->count - 1;
    unsigned next = index < list->count - 1 ? index + 1 : 0;
    Sector* sectors = list->sectors;
    bool mergePrevious = sectors[previous].occupant == 0;
    bool mergeNext = sectors[next].occupant == 0;
    float start = mergePrevious ? sectors[previous].start : sectors[index].start;
    float end = mergeNext ? sectors[next].end : sectors[index].end;
    float width = wrapAngle(end - start);
    float halfWidth = 0.5f * width;
    float center = wrapAngle(start + halfWidth);
    Sector merged(center, width);
    sectors[index] = merged;
    if (mergePrevious && mergeNext && previous > next) {
        unsigned swap = next;
        next = previous;
        previous = swap;
    }
    if (mergeNext)
        list->BSTArray_Remove(next, 1);
    if (mergePrevious)
        list->BSTArray_Remove(previous, 1);
}
}   // namespace f4m_141096b30

// @f4 0x141096d60
// CombatTargetReservationUtilities::ClearReservation<BSTArray<CombatTargetArc,BSTArrayHeapAllocator> >   combattargetmap.cpp:524
namespace f4m_141096d70 {
extern const float DEG_360;

static float wrapAngle(float angle);

struct Sector {
    float center, width, start, end;
    void* occupant;
    Sector(float mid, float span)
        : center(mid), width(span), start(wrapAngle(mid - span * 0.5f)),
          end(wrapAngle(span * 0.5f + mid)), occupant(0) {}

};

struct SectorArray {
    Sector* sectors;
    unsigned capacity;
    unsigned storage;
    unsigned count;
    void BSTArray_Remove_2(unsigned first, unsigned amount);
};

static float wrapAngle(float angle) {
    float result = fmodf(angle, DEG_360);
    if (result < 0.0f)
        result += DEG_360;
    return result;
}

void CombatTargetReservationUtilities_ClearReservation_2(SectorArray* list, unsigned index) {
    if (list->count <= 2) {
        if (list->sectors)
            list->count = 0;
        return;
    }
    unsigned previous = index ? index - 1 : list->count - 1;
    unsigned next = index < list->count - 1 ? index + 1 : 0;
    Sector* sectors = list->sectors;
    bool mergePrevious = sectors[previous].occupant == 0;
    bool mergeNext = sectors[next].occupant == 0;
    float start = mergePrevious ? sectors[previous].start : sectors[index].start;
    float end = mergeNext ? sectors[next].end : sectors[index].end;
    float width = wrapAngle(end - start);
    float halfWidth = 0.5f * width;
    float center = wrapAngle(start + halfWidth);
    Sector merged(center, width);
    sectors[index] = merged;
    if (mergePrevious && mergeNext && previous > next) {
        unsigned swap = next;
        next = previous;
        previous = swap;
    }
    if (mergeNext)
        list->BSTArray_Remove_2(next, 1);
    if (mergePrevious)
        list->BSTArray_Remove_2(previous, 1);
}
}   // namespace f4m_141096d70

// @f4 0x14109c310
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddGoalNode   combatpathbuilder.inl:266
namespace f4m_14109c320 {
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
SearchNode *CombatNavmeshSearchT_AddGoalNode(FindTargetLocationTunnelSearch *search,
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
}   // namespace f4m_14109c320

// @f4 0x14109c590
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard>::AddGoalNode   combatpathbuilder.inl:266
namespace f4m_14109c5a0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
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
SearchNode *CombatNavmeshSearchT_AddGoalNode_2(SearchWanderStandardSearch *search,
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
}   // namespace f4m_14109c5a0

// @f4 0x14109c810
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode   combatpathbuilder.inl:242
namespace f4m_14109c820 {
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,
// CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>, virtual slot 5:
// scores a neighbour location from the current node and queues it with its parent.

extern float DAT_143724110;

struct NavMesh_FUN_14109c820
{
    virtual void Unk00();
    virtual int GetID();
};

struct Location_FUN_14109c820
{
    NavMesh_FUN_14109c820* navmesh;
    unsigned short triangle;
    char pad0a[6];
    float x, y, z;
};

struct Parent_FUN_14109c820
{
    void* navmesh;
    unsigned short triangle;
    char pad0a[6];
    unsigned int edge;
};

struct Node_FUN_14109c820
{
    float cost;
    Location_FUN_14109c820 location;
};

struct OpenNode_FUN_14109c820
{
    char pad00[0x30];
    void* parentNavmesh;
    unsigned short parentTriangle;
    char pad3a[6];
    unsigned int parentEdge;
    char pad44[0xc];
    Node_FUN_14109c820* parent;
};

struct Search_FUN_14109c820;


struct Policy_FUN_14109c820
{
    char pad00[0x18];
    float defaultCost;
};

float CombatPathingSearchPolicyStandard_CalculateCost(Policy_FUN_14109c820* policy, Location_FUN_14109c820* from, Location_FUN_14109c820* to, Parent_FUN_14109c820* edge, float distance);
OpenNode_FUN_14109c820* AStarSearch_AddNode(Search_FUN_14109c820* search, unsigned int key, Location_FUN_14109c820* location, float cost, float distance);

struct Search_FUN_14109c820
{
    char pad000[0x1e8];
    float goalX, goalY, goalZ;
    char pad1f4[0xc];
    Policy_FUN_14109c820 policy;
};

void CombatNavmeshSearchT_AddNode(Search_FUN_14109c820* self, Location_FUN_14109c820* location, Parent_FUN_14109c820* edge, Node_FUN_14109c820* node, float scale)
{
    Location_FUN_14109c820* target = &node->location;
    float dx = target->x - location->x;
    float dy = target->y - location->y;
    float dz = target->z - location->z;
    Policy_FUN_14109c820* policy = &self->policy;
    float cost;
    if (edge->triangle == 0xffff)
        cost = policy->defaultCost;
    else
        cost = CombatPathingSearchPolicyStandard_CalculateCost(policy, target, location, edge, sqrtf(dx * dx + dy * dy + dz * dz));
    if (cost > DAT_143724110)
        cost = DAT_143724110;
    else if (!(cost >= 0.0f))
        cost = 0.0f;
    float base = node->cost;
    unsigned int id = location->navmesh->GetID();
    unsigned int key = location->triangle | (id << 16);
    float gx = location->x - self->goalX;
    float gy = location->y - self->goalY;
    float gz = location->z - self->goalZ;
    OpenNode_FUN_14109c820* open = AStarSearch_AddNode(self, key, location, base + cost * scale, sqrtf(gx * gx + gy * gy + gz * gz));
    if (open)
    {
        open->parent = node;
        open->parentNavmesh = edge->navmesh;
        open->parentTriangle = edge->triangle;
        open->parentEdge = edge->edge;
    }
}
}   // namespace f4m_14109c820

// @f4 0x14109c970
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard>::AddNode   combatpathbuilder.inl:242
namespace f4m_14109c980 {
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,
// CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>, virtual function:
// scores a neighbour location from the current node and queues it with its parent.

extern float DAT_143724110;

struct NavMesh_FUN_14109c980
{
    virtual void Unk00();
    virtual int GetID();
};

struct Location_FUN_14109c980
{
    NavMesh_FUN_14109c980* navmesh;
    unsigned short triangle;
    char pad0a[6];
    float x, y, z;
};

struct Parent_FUN_14109c980
{
    void* navmesh;
    unsigned short triangle;
    char pad0a[6];
    unsigned int edge;
};

struct Node_FUN_14109c980
{
    float cost;
    Location_FUN_14109c980 location;
};

struct OpenNode_FUN_14109c980
{
    char pad00[0x30];
    void* parentNavmesh;
    unsigned short parentTriangle;
    char pad3a[6];
    unsigned int parentEdge;
    char pad44[0xc];
    Node_FUN_14109c980* parent;
};

struct Search_FUN_14109c980;


struct Policy_FUN_14109c980
{
    char pad00[0x18];
    float defaultCost;
};

float CombatPathingSearchPolicyStandard_CalculateCost(Policy_FUN_14109c980* policy, Location_FUN_14109c980* from, Location_FUN_14109c980* to, Parent_FUN_14109c980* edge, float distance);
OpenNode_FUN_14109c980* AStarSearch_AddNode(Search_FUN_14109c980* search, unsigned int key, Location_FUN_14109c980* location, float cost, float distance);

struct Search_FUN_14109c980
{
    char pad000[0x1e8];
    float goalX, goalY, goalZ;
    char pad1f4[0xc];
    Policy_FUN_14109c980 policy;
};

void CombatNavmeshSearchT_AddNode_2(Search_FUN_14109c980* self, Location_FUN_14109c980* location, Parent_FUN_14109c980* edge, Node_FUN_14109c980* node, float scale)
{
    Location_FUN_14109c980* target = &node->location;
    float dx = target->x - location->x;
    float dy = target->y - location->y;
    float dz = target->z - location->z;
    Policy_FUN_14109c980* policy = &self->policy;
    float cost = CombatPathingSearchPolicyStandard_CalculateCost(policy, target, location, edge, sqrtf(dx * dx + dy * dy + dz * dz));
    if (cost > DAT_143724110)
        cost = DAT_143724110;
    else if (!(cost >= 0.0f))
        cost = 0.0f;
    float base = node->cost;
    unsigned int id = location->navmesh->GetID();
    unsigned int key = location->triangle | (id << 16);
    float gx = location->x - self->goalX;
    float gy = location->y - self->goalY;
    float gz = location->z - self->goalZ;
    OpenNode_FUN_14109c980* open = AStarSearch_AddNode(self, key, location, base + cost * scale, sqrtf(gx * gx + gy * gy + gz * gz));
    if (open)
    {
        open->parent = node;
        open->parentNavmesh = edge->navmesh;
        open->parentTriangle = edge->triangle;
        open->parentEdge = edge->edge;
    }
}
}   // namespace f4m_14109c980

// @f4 0x14109cac0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode   combatpathbuilder.inl:219
namespace f4m_14109cad0 {
struct _14109cad0_Vec3 { float x, y, z; };
struct _14109cad0_Vt { void* f0; uint32_t (*GetType)(void*); };
struct _14109cad0_Obj { _14109cad0_Vt* vtbl; };
struct _14109cad0_Src { _14109cad0_Obj* q00; uint16_t w08; uint8_t pad0a[6]; _14109cad0_Vec3 pos; };
struct _14109cad0_State {
    _14109cad0_Obj* q00; uint16_t w08, pad0a; uint32_t pad0c;
    _14109cad0_Vec3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct _14109cad0_Sub {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};
struct CombatNavmeshSearchT_14109cad0 {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    _14109cad0_Sub* p170;
    uint8_t pad178[0x70];
    _14109cad0_Vec3 target;
    void InitStartNode_14109cad0(_14109cad0_Src* src, float arg3);
};

extern "C" {
bool CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* AStarSearch_AddNode(CombatNavmeshSearchT_14109cad0* self, uint32_t packed, _14109cad0_State* st, float farg, float dist);
}

// Initializes a navmesh search start node and records it when the slot is empty.
// src: RTTI
void CombatNavmeshSearchT_14109cad0::InitStartNode_14109cad0(_14109cad0_Src* src, float arg3)
{
    _14109cad0_Sub* sub = this->p170;
    uint32_t hit = (sub->p158 && CombatPathingSearchArea_CheckPreferredLocation(sub->p158, &src->pos, sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    _14109cad0_Obj* obj = src->q00;
    uint16_t w = src->w08;
    _14109cad0_State st;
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
}   // namespace f4m_14109cad0

// @f4 0x14109cc10
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard>::AddStartNode   combatpathbuilder.inl:219
namespace f4m_14109cc20 {
struct _14109cc20_Vec3 { float x, y, z; };
struct _14109cc20_Vt { void* f0; uint32_t (*GetType)(void*); };
struct _14109cc20_Obj { _14109cc20_Vt* vtbl; };
struct _14109cc20_Src { _14109cc20_Obj* q00; uint16_t w08; uint8_t pad0a[6]; _14109cc20_Vec3 pos; };
struct _14109cc20_State {
    _14109cc20_Obj* q00; uint16_t w08, pad0a; uint32_t pad0c;
    _14109cc20_Vec3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct _14109cc20_Sub {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};
struct CombatNavmeshSearchT_14109cc20 {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    _14109cc20_Sub* p170;
    uint8_t pad178[0x70];
    _14109cc20_Vec3 target;
    void InitStartNode_14109cc20(_14109cc20_Src* src, float arg3);
};

extern "C" {
bool CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* AStarSearch_AddNode(CombatNavmeshSearchT_14109cc20* self, uint32_t packed, _14109cc20_State* st, float farg, float dist);
}

// Initializes a navmesh search start node and records it when the slot is empty.
// src: RTTI
void CombatNavmeshSearchT_14109cc20::InitStartNode_14109cc20(_14109cc20_Src* src, float arg3)
{
    _14109cc20_Sub* sub = this->p170;
    uint32_t hit = (sub->p158 && CombatPathingSearchArea_CheckPreferredLocation(sub->p158, &src->pos, sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    _14109cc20_Obj* obj = src->q00;
    uint16_t w = src->w08;
    _14109cc20_State st;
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
}   // namespace f4m_14109cc20

// @f4 0x14109d220
// CombatTargetLocationSearch::CalculateActorWidth   combattargetmap.h:128
namespace f4m_14109d230 {
// src: PC_PDB_2019 0x14109d230

extern SettingT<GameSettingCollection> fCombatTargetLocationRadiusSizeMult; // radius multiplier (1.25)
extern SettingT<GameSettingCollection> fCombatTargetLocationWidthSizeMult; // width multiplier (2.0)
extern SettingT<GameSettingCollection> fCombatTargetLocationWidthMin; // min angle, degrees (10)
extern SettingT<GameSettingCollection> fCombatTargetLocationWidthMax; // max angle, degrees (180)
extern const float DEG_1_f; // DEG_1

class Actor
{
public:
    float GetRadius() const;
    float Actor_GetWidth() const; // GetActorWidthOrRefDiameter
};

class CombatTargetLocationSearch
{
public:
    static float CalculateActorWidth(Actor* apActor, float afDistance);
};

float CombatTargetLocationSearch::CalculateActorWidth(Actor* apActor, float afDistance)
{
    const float fRadiusMult = fCombatTargetLocationRadiusSizeMult.uValue.f;
    float fWidth = apActor->GetRadius() * 2.0f * fRadiusMult;
    const float fWidthMult = fCombatTargetLocationWidthSizeMult.uValue.f;
    float fDiameter = apActor->Actor_GetWidth() * fWidthMult;
    if (!(fWidth > fDiameter))
        fWidth = fDiameter;
    float fAngle = fWidth / afDistance;
    float fMax = fCombatTargetLocationWidthMax.uValue.f * DEG_1_f;
    float fMin = fCombatTargetLocationWidthMin.uValue.f * DEG_1_f;
    if (fAngle > fMax)
        return fMax;
    if (fAngle < fMin)
        return fMin;
    return fAngle;
}
}   // namespace f4m_14109d230

// @f4 0x14109daf0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CreateNode   combatpathbuilder.inl:503
namespace f4m_14109db00 {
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
struct TunnelSearchFindTargetLocation {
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
SearchNode *CombatNavmeshSearchT_CreateNode(TunnelSearchFindTargetLocation *search,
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
}   // namespace f4m_14109db00

// @f4 0x14109deb0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard>::CreateNode   combatpathbuilder.inl:503
namespace f4m_14109dec0 {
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
struct CombatNavmeshSearchFindTargetLocation {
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
SearchNode *CombatNavmeshSearchT_CreateNode_2(CombatNavmeshSearchFindTargetLocation *search,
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
}   // namespace f4m_14109dec0

// @f4 0x14109ee00
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::GetNodeConnections   combatpathbuilder.inl:394
namespace f4m_14109ee10 {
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
class CombatObject;
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
  CombatObject *pTarget;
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

// src: PC_PDB_2019 0x14109ee10
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyFindTargetLocation,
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
}   // namespace f4m_14109ee10

// @f4 0x14109f3f0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard>::GetNodeConnections   combatpathbuilder.inl:394
namespace f4m_14109f400 {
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
  SearchProgress *pLastSearchedNode;
  char searchData[0x48];
  BlockedEdges *pBuilder;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>);
};
class CombatPathingGoalPolicyFindTargetLocation {
  char policy[48];
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const;
};
extern bool BSNavmesh_GetMatchingEdge(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &);
extern bool BSNavmesh_GetEdgeVertices(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *);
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
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned);
extern void *DAT_142c49db8[], *DAT_142c6ca70[], *DAT_142c496c8[];
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  BSScrapArray() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) {
    ArrayFunctor f = {DAT_142c49db8, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  void ClearStorage() {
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
                              BSFastNavmeshEdgeHandle);
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) {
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
extern SearchNode *CombatNavmeshSearchT_CreateNode_2(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &);
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x14109f400
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,
                          CombatPathingSearchPolicyStandard>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const CombatNavmeshSearchNode &location = apNode->location;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->flags & 1)) {
    const PathTriangle &parent = apNode->parent
                                     ? apNode->parent->location.surface
                                     : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->pBuilder->list.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 delta = edgeVertexArray[1] - edgeVertexArray[0];
      float lengthSq = delta.dot(delta);
      float projection = (location.position - edgeVertexArray[0]).dot(delta) /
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
        CombatNavmeshSearchT_CreateNode_2(this, apNode, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->flags |= 1;
  nodeArray.ClearStorage();
  return true;
}
}   // namespace f4m_14109f400

// @f4 0x1410a1d50
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard>::Search   combattunnelpath.inl:103
namespace f4m_1410a1d60 {
extern "C" {
int CombatNavmeshSearchT_Search(void* self);
}

struct _1410a1d60_Vec3 {
    float x;
    float y;
    float z;
    _1410a1d60_Vec3& operator+=(const _1410a1d60_Vec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct _1410a1d60_Tri {
    uint16_t idx[3];
    uint16_t pad[9];
};

struct _1410a1d60_Mesh {
    uint8_t pad00[0x10];
    _1410a1d60_Vec3* verts;
    uint8_t pad18[0x10];
    _1410a1d60_Tri* tris;
};

struct _1410a1d60_Item40 {
    _1410a1d60_Mesh* mesh;
    uint16_t triIdx;
    uint16_t pad0a;
    uint32_t pad0c;
    _1410a1d60_Vec3 pos;
    float f1c;
    float f20;
    uint16_t u24;
    uint8_t b26;
    uint8_t b27;
};

struct _1410a1d60_Item24 {
    _1410a1d60_Mesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t u10;
    uint32_t pad14;
};

template <class T>
struct _1410a1d60_Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void BSTArray_Insert(_1410a1d60_Array<_1410a1d60_Item40>* arr, uint32_t idx, const _1410a1d60_Item40* item);
void BSTArray_Insert_2(_1410a1d60_Array<_1410a1d60_Item24>* arr, uint32_t idx, const _1410a1d60_Item24* item);
void BSTArray_Add_2(void* arr1a8, _1410a1d60_Item40* item);
}

struct CombatPathingGoalPolicyFindTargetLocation {};
struct CombatPathingSearchPolicyStandard {};
template <class T0, class T1>
struct CombatNavmeshSearchTunnel {
    uint8_t pad000[0x178];
    _1410a1d60_Array<_1410a1d60_Item40> a178;
    _1410a1d60_Array<_1410a1d60_Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x5c];
    uint8_t flag;
    int UpdateSearchTunnel_1410a1d60();
};

static inline uint32_t _1410a1d60_Find(_1410a1d60_Array<_1410a1d60_Item24>* arr, uint16_t val) {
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
int CombatNavmeshSearchTunnel<T0, T1>::UpdateSearchTunnel_1410a1d60() {
    int ret = CombatNavmeshSearchT_Search(this);
    if (this->flag) {
        _1410a1d60_Array<_1410a1d60_Item24>* p190 = &this->a190;
        _1410a1d60_Array<_1410a1d60_Item40>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = _1410a1d60_Find(p190, 0xffff);
        if (idx < (uint32_t)-1) {
            _1410a1d60_Item40* arr = p178->data_ptr();
            _1410a1d60_Mesh* mesh = arr[idx].mesh;
            const _1410a1d60_Tri& tri = mesh->tris[arr[idx].triIdx];
            const _1410a1d60_Vec3* verts = mesh->verts;
            _1410a1d60_Vec3 s = verts[tri.idx[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.idx[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].pos.x != cx || arr[0].pos.y != cy || arr[0].pos.z != cz)) {
                {
                    _1410a1d60_Item40 tmp;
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
                    _1410a1d60_Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.u10 = 0xffff;
                    BSTArray_Insert_2(p190, 0, &tmp2);
                }
                BSTArray_Add_2(p1a8, p178->data_ptr());
                idx = 1;
            }
            _1410a1d60_Item40* elem = &p178->data_ptr()[idx];
            elem->pos.x = cx;
            elem->pos.y = cy;
            elem->pos.z = cz;
            BSTArray_Add_2(p1a8, elem);
        }
    }
    return ret;
}

template int CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::UpdateSearchTunnel_1410a1d60();
}   // namespace f4m_1410a1d60
