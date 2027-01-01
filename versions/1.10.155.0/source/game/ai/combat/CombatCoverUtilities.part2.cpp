#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <float.h>
#include <math.h>
#include "Setting.h"
#include <cmath>
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <new>
#include <cstdint>

// @f4 0x141008870
// CombatCoverEdge::GetCoverHeight   combatcoverutilities.cpp:305
namespace f4m_141008880 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0x40];
    float fLength;
    uint8_t pad4c[0x4];
    unsigned short usCoverEdgeIndexArray0;
    unsigned short usCoverEdgeIndexArray1;
};

struct Object2
{
    uint8_t pad0[0x4];
    unsigned char flags;
};

struct Object3
{
    virtual void* vf0(int);
    int m8;
};

struct Object4
{
    void* m0;
};

extern unsigned char BSNavmeshCoverEdgeBase_HEIGHT_MASK;

unsigned short BSNavmesh_QCoverEdgeCount(void*);
Object2* BSNavmesh_QCoverEdge(void*, unsigned short);
float BSNavmeshCoverUtilities_GetVertexPosition(Object2*, unsigned int);
unsigned char BSNavmeshInfo_GetNavMesh(void*, void*);

unsigned char CombatCoverEdge_GetCoverHeight(Object* apArg1, float afOffset)
{
    Object4 spnavmesh;
    spnavmesh.m0 = 0;
    unsigned char result = 0;
    void* navmeshInfo = apArg1->m0;
    if (navmeshInfo != 0)
    {
        if (BSNavmeshInfo_GetNavMesh(navmeshInfo, &spnavmesh) != 0)
        {
            if (afOffset >= 0.0f && afOffset <= apArg1->fLength)
            {
                unsigned short endIndex = apArg1->usCoverEdgeIndexArray1;
                unsigned short count = BSNavmesh_QCoverEdgeCount(spnavmesh.m0);
                if (endIndex < count)
                {
                    unsigned short index = apArg1->usCoverEdgeIndexArray0;
                    if (index == endIndex)
                    {
                        Object2* edge = BSNavmesh_QCoverEdge(spnavmesh.m0, index);
                        result = edge->flags & BSNavmeshCoverEdgeBase_HEIGHT_MASK;
                    }
                    else
                    {
                        float ratio = afOffset / apArg1->fLength;
                        if (index <= endIndex && result == 0)
                        {
                            do
                            {
                                if (result != 0)
                                {
                                    break;
                                }
                                Object2* edge = BSNavmesh_QCoverEdge(spnavmesh.m0, index);
                                float v1 = BSNavmeshCoverUtilities_GetVertexPosition(edge, 1);
                                if (v1 >= ratio)
                                {
                                    float v0 = BSNavmeshCoverUtilities_GetVertexPosition(edge, 0);
                                    if (v0 <= ratio)
                                    {
                                        result = edge->flags & BSNavmeshCoverEdgeBase_HEIGHT_MASK;
                                    }
                                }
                                index++;
                            } while (index <= apArg1->usCoverEdgeIndexArray1);
                        }
                    }
                }
            }
        }
    }
    Object3* smartPtr = (Object3*)spnavmesh.m0;
    if (smartPtr != 0)
    {
        if ((_InterlockedDecrement((long*)&smartPtr->m8)) == 0)
        {
            smartPtr->vf0(1);
        }
    }
    return result;
}
}   // namespace f4m_141008880

// @f4 0x1410089a0
// CombatCoverEdge::GetCoverHeight   combatcoverutilities.cpp:339
namespace f4m_1410089b0 {
class BSNavmeshCoverEdge {
public:
  unsigned short usVertexIndexArray[2];
  unsigned char ucFlags;
};
class BSNavmesh {
public:
  virtual ~BSNavmesh();
  void DeleteThis() throw() { delete this; }
  unsigned short QCoverEdgeCount() const throw();
  const BSNavmeshCoverEdge &QCoverEdge(unsigned short ausCoverEdgeIndex) const throw();
  volatile long iRefCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() throw() {
    T *pTemp = pObject;
    if (pTemp && _InterlockedDecrement(&pTemp->iRefCount) == 0)
      pTemp->DeleteThis();
  }
  T *operator->() const { return pObject; }
  T *pObject;
};
class BSNavmeshInfo {
public:
  bool GetNavMesh(BSTSmartPointer<BSNavmesh> &aReturnNavMeshPtr) const throw();
};
struct BSNavmeshEdgeHandle {
  BSNavmeshInfo *pNavmeshInfo;
  char Data[0x10];
};
namespace BSNavmeshCoverUtilities {
float GetVertexPosition(const BSNavmeshCoverEdge &arCoverEdge, unsigned int auiDirection) throw();
}
extern unsigned char BSNavmeshCoverEdgeBase_HEIGHT_MAX;
extern unsigned char BSNavmeshCoverEdgeBase_HEIGHT_MASK;
template <class T> inline T Min(T a, T b) { return a < b ? a : b; }
template <class T> inline T Max(T a, T b) { return a > b ? a : b; }

class CombatCoverEdge {
public:
  bool GetCoverHeight(float afStartOffset, float afEndOffset, unsigned char &arucMinCoverHeight, unsigned char &arucMaxCoverHeight) const;

  BSNavmeshEdgeHandle hEdge;
  NiPoint3 VertexArray[2];
  NiPoint3 Normal;
  NiPoint3 EdgeVector;
  float fLength;
  unsigned int uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};

// src: PC_PDB_2019 0x1410089b0
bool CombatCoverEdge::GetCoverHeight(float afStartOffset, float afEndOffset, unsigned char &arucMinCoverHeight, unsigned char &arucMaxCoverHeight) const {
  BSTSmartPointer<BSNavmesh> spnavmesh;
  bool bResult = false;
  if (hEdge.pNavmeshInfo && hEdge.pNavmeshInfo->GetNavMesh(spnavmesh) &&
      usCoverEdgeIndexArray[1] < spnavmesh->QCoverEdgeCount()) {
    arucMinCoverHeight = afStartOffset < 0.0f || afEndOffset > fLength ? 0 : BSNavmeshCoverEdgeBase_HEIGHT_MAX;
    bResult = true;
    arucMaxCoverHeight = 0;
    unsigned short usIndex = usCoverEdgeIndexArray[0];
    if (usIndex == usCoverEdgeIndexArray[1]) {
      const BSNavmeshCoverEdge &rEdge = spnavmesh->QCoverEdge(usIndex);
      arucMinCoverHeight = Min<unsigned char>(arucMinCoverHeight, rEdge.ucFlags & BSNavmeshCoverEdgeBase_HEIGHT_MASK);
      arucMaxCoverHeight = rEdge.ucFlags & BSNavmeshCoverEdgeBase_HEIGHT_MASK;
    } else {
      float fInvLength = 1.0f / fLength;
      float fStart = fInvLength * afStartOffset;
      float fEnd = fInvLength * afEndOffset;
      for (; usIndex <= usCoverEdgeIndexArray[1]; ++usIndex) {
        const BSNavmeshCoverEdge &rEdge = spnavmesh->QCoverEdge(usIndex);
        if (BSNavmeshCoverUtilities::GetVertexPosition(rEdge, 1) < fStart ||
            BSNavmeshCoverUtilities::GetVertexPosition(rEdge, 0) > fEnd)
          continue;
        arucMinCoverHeight = Min<unsigned char>(arucMinCoverHeight, rEdge.ucFlags & BSNavmeshCoverEdgeBase_HEIGHT_MASK);
        arucMaxCoverHeight = Max<unsigned char>(arucMaxCoverHeight, rEdge.ucFlags & BSNavmeshCoverEdgeBase_HEIGHT_MASK);
      }
    }
  }
  return bResult;
}
}   // namespace f4m_1410089b0

// @f4 0x141009cd0
// CombatCoverSearchData::GetEdgeOffset   combatcoverutilities.cpp:680
namespace f4m_141009ce0 {
// src: PC_PDB_2019 0x141009ce0

class CombatCoverEdgeSegment {
public:
    int type;                      // +0x00
    short pad4;                    // +0x04
    short flags;                   // +0x06
    float fOffsetArray[2];         // +0x08
    float fLOSOffsetArray[2];      // +0x10
};

struct CombatFlagsT_int {
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
};

class CombatCoverSearchData {
public:
    char pad0[4];                      // +0x00
    CombatFlagsT_int Flags;            // +0x04
    char pad8[16];                     // +0x08
    float fActorRadius;                // +0x18
    float fActorHighAttackOffset;      // +0x1c
    float fActorLowAttackOffset;       // +0x20
    char pad36[84];                    // +0x24
    float GetEdgeOffset(const CombatCoverEdgeSegment& seg, unsigned int dir) const;
};

extern "C" {
    extern const float DAT_142c48d68;   // FLT_MAX
    extern const float DAT_1437201b0;   // 24.0f
    extern const float DAT_142c4b1a0;   // 0.5f
    extern const float DAT_142c4caf0;   // 1e-4f
}

float CombatCoverSearchData::GetEdgeOffset(const CombatCoverEdgeSegment& seg, unsigned int dir) const
{
    float maxv = DAT_142c48d68;
    float offset = seg.fLOSOffsetArray[dir];
    if (offset >= maxv)
        return maxv;

    float height;
    if (Flags.b2 & 1) {
        if (seg.type == 6)
            height = fActorHighAttackOffset;
        else
            height = fActorLowAttackOffset;
    } else {
        height = DAT_1437201b0 + fActorRadius;
    }

    if (!(Flags.b2 & 1))
        offset = seg.fOffsetArray[dir];

    float radius = fActorRadius;
    if ((unsigned char)((unsigned int)(short)seg.flags >> 2) & 1) {
        offset = (seg.fOffsetArray[1] + seg.fOffsetArray[0]) * DAT_142c4b1a0;
    } else {
        float lim;
        if (dir == 0) {
            lim = seg.fOffsetArray[1] - radius - DAT_142c4caf0;
            offset += height;
            if (offset >= lim)
                offset = lim;
        } else {
            lim = radius + seg.fOffsetArray[0] + DAT_142c4caf0;
            offset -= height;
            if (offset <= lim)
                offset = lim;
        }
    }

    if (!((unsigned char)((unsigned int)(short)seg.flags >> 2) & 1)) {
        float check;
        if (dir == 0)
            check = offset;
        else
            check = seg.fOffsetArray[1] - offset;
        if (check < radius)
            return maxv;
    }
    return offset;
}
}   // namespace f4m_141009ce0

// @f4 0x141009db0
// CombatCoverSearchData::GetCoverOffset   combatcoverutilities.cpp:709
namespace f4m_141009dc0 {
// src: PC_PDB_2019 0x141009dc0
// CombatCoverSearchData::GetCoverOffset (Game/AI/Combat/CombatCoverUtilities.cpp): where along a cover edge
// segment an actor should stand: the middle of a single-position segment, otherwise the wanted offset clamped
// so the actor's radius stays inside the segment end it moves toward.

// src: PC_PDB_2019 (CombatCoverData, reduced)
class CombatCoverData
{
public:
    enum { FLAG_SINGLE_POSITION = 1 << 2 };

    bool QSinglePosition() const { return ((unsigned int)sFlags >> 2) & 1; }

    char unk00[6];
    short sFlags;    // 06
};

// src: PC_PDB_2019 (CombatCoverEdgeSegment)
class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float fOffsetArray[2];       // 08
    float fLOSOffsetArray[2];    // 10
};

extern const float DAT_142c4b1a0;    // 0.5
extern const float DAT_142c4caf0;    // 0.0001

class CombatCoverSearchData
{
public:
    static float GetCoverOffset(const CombatCoverEdgeSegment& arCoverEdgeSegment, unsigned int auiDirection, float afEdgeOffset, float afActorOffset, float afActorRadius);
};

float CombatCoverSearchData::GetCoverOffset(const CombatCoverEdgeSegment& arCoverEdgeSegment, unsigned int auiDirection, float afEdgeOffset, float afActorOffset, float afActorRadius)
{
    if (arCoverEdgeSegment.QSinglePosition())
        return (arCoverEdgeSegment.fOffsetArray[1] + arCoverEdgeSegment.fOffsetArray[0]) * DAT_142c4b1a0;

    if (auiDirection == 0)
    {
        float fMaxOffset = arCoverEdgeSegment.fOffsetArray[1] - afActorRadius - DAT_142c4caf0;
        float fOffset = afEdgeOffset + afActorOffset;
        return fOffset >= fMaxOffset ? fMaxOffset : fOffset;
    }
    else
    {
        float fMinOffset = afActorRadius + arCoverEdgeSegment.fOffsetArray[0] + DAT_142c4caf0;
        float fOffset = afEdgeOffset - afActorOffset;
        return fOffset <= fMinOffset ? fMinOffset : fOffset;
    }
}
}   // namespace f4m_141009dc0

// @f4 0x141009e20
// CombatCoverSearchData::GetAttackOffset   combatcoverutilities.cpp:719
namespace f4m_141009e30 {
struct UnkObject_141009e30
{
    int32_t unk00;
    uint32_t unk04;
};

struct SampleKey_141009e30
{
    uint8_t kind;
    uint8_t form;
    uint8_t negative;

    void Reset(uint8_t newKind)
    {
        kind = newKind;
        form = 1;
        negative = 0;
    }
};

struct ScanKey_141009e30
{
    uint8_t kind;
    uint8_t form;
    uint8_t negative;
};

struct Vec3_141009e30
{
    float x;
    float y;
    float z;
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_142c4b1f0;

extern "C" float Actor_GetFireLocationHorizontalOffset(void* object, int index, SampleKey_141009e30* key);
extern "C" float Actor_GetFireLocationVerticalOffset(void* object, int index, ScanKey_141009e30* key);
extern "C" bool Actor_GetStanceLocationOffset(void* object, int index, SampleKey_141009e30* key, Vec3_141009e30* out);

float CombatCoverSearchData_GetAttackOffset(UnkObject_141009e30* self, void* object, int kind, int* index)
{
    SampleKey_141009e30 key;
    float value;
    if (kind >= 4)
    {
        key.Reset((uint8_t)kind);
        value = Actor_GetFireLocationHorizontalOffset(object, *index, &key);
    }
    else
    {
        ScanKey_141009e30 scanKey = { (uint8_t)kind, 1, 0 };
        value = Actor_GetFireLocationVerticalOffset(object, *index, &scanKey);
    }

    Vec3_141009e30 found = { NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8 };
    if (value <= 0.0f)
    {
        const uint8_t shifted = (uint8_t)(self->unk04 >> 2);
        if (shifted & 1)
        {
            key.Reset((uint8_t)kind);
            if (Actor_GetStanceLocationOffset(object, 0, &key, &found))
                value = (kind >= 4) ? found.x : found.z;
        }
    }
    if (value > 0.0f)
        return value;
    else
        return DAT_142c4b1f0;
}
}   // namespace f4m_141009e30

// @f4 0x141009ff0
// CombatCoverSearchData::CheckRange   combatcoverutilities.cpp:790
namespace f4m_14100a000 {
// Three-component point.
struct NiPoint3 {
    float x;
    float y;
    float z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

// Ring around a centre: inner radius at +0x10, outer radius at +0x14, centre at +0x3c.
struct Ring14100a000 {
    void* unk00;
    void* unk08;
    float innerRadius;
    float outerRadius;
    uint8_t unk18[0x24];
    NiPoint3 center;

    bool CombatCoverSearchData_CheckRange(const NiPoint3& point, float margin) const;
};

// True when the point lies between the inner radius and the outer radius plus the margin.
bool Ring14100a000::CombatCoverSearchData_CheckRange(const NiPoint3& point, float margin) const
{
    float distanceSquared = (point - center).SqrLength();
    float outer = margin + outerRadius;
    return distanceSquared >= innerRadius * innerRadius && distanceSquared <= outer * outer;
}
}   // namespace f4m_14100a000

// @f4 0x14100af60
// CombatCoverSearch::AddCoverEdgeLocation   combatcoverutilities.cpp:946
namespace f4m_14100af70 {
// addr: 0x14100af70
// src: reasoned from the cover search layout and callee signatures

struct CoverEdge_14100af70
{
    char pad00[0x4c];
    uint32_t uiCoverKey;    // 0x4c
    char pad50[8];
};

struct CoverEdgeSegment_14100af70
{
    uint32_t uiKey;             // 0x00
    uint32_t pad04;
    float fOffsetArray[2];      // 0x08
    float fLOSOffsetArray[2];   // 0x10

    bool operator==(const CoverEdgeSegment_14100af70& arRHS) const { return uiKey == arRHS.uiKey && fOffsetArray[0] == arRHS.fOffsetArray[0] && fOffsetArray[1] == arRHS.fOffsetArray[1]; }
};

struct CoverEdgeLocation_14100af70
{
    unsigned short usCoverEdgeIndex;
    unsigned short usCoverEdgeSegmentIndex;
    float fCoverOffset;
};

struct CoverEdgeArray_14100af70
{
    CoverEdge_14100af70* data;  // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10
    uint32_t pad14;

    CoverEdge_14100af70& back() { return data[size - 1]; }
    uint32_t BSTArray_Add(const CoverEdge_14100af70& arItem);
};

struct CoverEdgeSegmentArray_14100af70
{
    CoverEdgeSegment_14100af70* data;   // 0x00
    uint32_t capacity;                  // 0x08
    uint32_t pad0c;
    uint32_t size;                      // 0x10
    uint32_t pad14;

    CoverEdgeSegment_14100af70& back() { return data[size - 1]; }
    uint32_t BSTArray_Add_2(const CoverEdgeSegment_14100af70& arItem);
};

struct CoverEdgeLocationArray_14100af70
{
    CoverEdgeLocation_14100af70* data;  // 0x00
    uint32_t capacity;                  // 0x08
    uint32_t pad0c;
    uint32_t size;                      // 0x10
    uint32_t pad14;

    CoverEdgeLocation_14100af70& back() { return data[size - 1]; }
    uint32_t BSTArray_Add_3(uint32_t auiEdgeIndex, uint32_t auiSegmentIndex, float afCoverOffset);
};

// CombatCoverSearch
struct CoverSearch_14100af70
{
    char pad00[0x88];
    CoverEdgeArray_14100af70 CoverEdgeArray;                    // 0x88
    CoverEdgeSegmentArray_14100af70 CoverEdgeSegmentArray;      // 0xa0
    CoverEdgeLocationArray_14100af70 CoverEdgeLocationArray;    // 0xb8

    const CoverEdgeLocation_14100af70& CombatCoverSearch_AddCoverEdgeLocation(const CoverEdge_14100af70& arCoverEdge, const CoverEdgeSegment_14100af70& arCoverEdgeSegment, float afCoverOffset);
};

// CombatCoverSearch::AddCoverEdgeLocation
const CoverEdgeLocation_14100af70& CoverSearch_14100af70::CombatCoverSearch_AddCoverEdgeLocation(const CoverEdge_14100af70& arCoverEdge, const CoverEdgeSegment_14100af70& arCoverEdgeSegment, float afCoverOffset)
{
    uint32_t edgeIndex;
    uint32_t segmentIndex;
    bool bAddSegment = true;
    if (CoverEdgeArray.size != 0 && arCoverEdge.uiCoverKey == CoverEdgeArray.back().uiCoverKey)
    {
        edgeIndex = CoverEdgeArray.size - 1;
        if (arCoverEdgeSegment == CoverEdgeSegmentArray.back())
            bAddSegment = false;
    }
    else
    {
        edgeIndex = CoverEdgeArray.BSTArray_Add(arCoverEdge);
    }
    if (bAddSegment)
        segmentIndex = CoverEdgeSegmentArray.BSTArray_Add_2(arCoverEdgeSegment);
    else
        segmentIndex = CoverEdgeSegmentArray.size - 1;
    CoverEdgeLocationArray.BSTArray_Add_3(edgeIndex, segmentIndex, afCoverOffset);
    return CoverEdgeLocationArray.back();
}
}   // namespace f4m_14100af70

// @f4 0x14100bb90
// CombatCoverLocation::Initialize   combatcoverutilities.cpp:1186
namespace f4m_14100bba0 {
class NiPoint3 {
public:
  float x, y, z;
  bool operator==(const NiPoint3 &pt) const {
    return x == pt.x && y == pt.y && z == pt.z;
  }
};

enum ACTOR_STANCE { ACTOR_STANCE_COUNT = 5 };

template <class T> class CombatFlagsT {
public:
  T Flags;
  bool IsFlagSet(int iBit) const {
    return ((static_cast<unsigned int>(Flags) >> iBit) & 1) != 0;
  }
  void SetFlag(T mask, bool bSet) {
    if (bSet)
      Flags |= mask;
    else
      Flags &= ~mask;
  }
};

class CombatCoverSearchData {
public:
  unsigned int hActor;
  CombatFlagsT<int> Flags;
  float OptimalRange[2];
  float MaximumRange[2];
  float fActorRadius;
  float fActorHighAttackOffset;
  float fActorLowAttackOffset;
};

class CombatCoverEdge {
public:
  char pad[88];
};

class CombatCoverEdgeSegment {
public:
  int eType;
  short sIndex;
  short sFlags;
  float fStart[2];
  float fMinOffset;
  float fMaxOffset;
  bool IsFlagSet(int iBit) const {
    return ((static_cast<unsigned int>(sFlags) >> iBit) & 1) != 0;
  }
  bool IsBlocked(bool bLeft) const {
    return bLeft ? IsFlagSet(4) : IsFlagSet(3);
  }
};

extern unsigned int DAT_145ad750c, uioffset;

static inline bool IsOffsetFlagSet(float fOffset) {
  unsigned int uiIndex;
  if (!(DAT_145ad750c & 1)) {
    DAT_145ad750c |= 1;
    uiIndex = uioffset = 0;
  } else
    uiIndex = uioffset;
  return (reinterpret_cast<unsigned char *>(&fOffset)[uiIndex] & 2) != 0;
}

class CombatObject {
public:
  virtual ~CombatObject();
  unsigned int uiRefCount;
};

class CombatCoverLocation : public CombatObject {
public:
  CombatCoverEdge CoverEdge;
  CombatCoverEdgeSegment CoverEdgeSegment;
  NiPoint3 CoverLocation;
  NiPoint3 AttackLocation;
  NiPoint3 ThreatLocation;
  unsigned int hActor;
  ACTOR_STANCE eActorStance;
  CombatFlagsT<int> Flags;
  float fCoverOffset;
  float fAttackOffset;
  unsigned char ucMinHeight;
  unsigned char ucMaxHeight;
  void Initialize(const CombatCoverSearchData &arSearchData,
                  const NiPoint3 &arCoverLocation,
                  const NiPoint3 &arAttackLocation, float afAttackOffset,
                  ACTOR_STANCE aeActorStance);
};

// src: PC_PDB_2019 0x14100bba0
void CombatCoverLocation::Initialize(const CombatCoverSearchData &arSearchData,
                                     const NiPoint3 &arCoverLocation,
                                     const NiPoint3 &arAttackLocation,
                                     float afAttackOffset,
                                     ACTOR_STANCE aeActorStance) {
  CoverLocation = arCoverLocation;
  AttackLocation = arAttackLocation;
  eActorStance = aeActorStance;
  fAttackOffset = afAttackOffset > -FLT_MAX ? afAttackOffset : fCoverOffset;

  int eType = CoverEdgeSegment.eType;
  bool bCanAttack =
      eType == 2 ||
      (CoverEdgeSegment.IsFlagSet(2) &&
       !CoverEdgeSegment.IsBlocked(Flags.IsFlagSet(3))) ||
      (eType == 1 && CoverLocation == AttackLocation);
  Flags.SetFlag(0x400, bCanAttack);

  float fOffset = fCoverOffset;
  bool bInRange =
      IsOffsetFlagSet(fOffset) ||
      (Flags.IsFlagSet(3)
           ? CoverEdgeSegment.IsFlagSet(0) &&
                 !(fOffset - arSearchData.fActorLowAttackOffset >
                   CoverEdgeSegment.fMinOffset)
           : CoverEdgeSegment.IsFlagSet(1) &&
                 fOffset + arSearchData.fActorLowAttackOffset >=
                     CoverEdgeSegment.fMaxOffset);
  Flags.SetFlag(0x10, bInRange);

  bool bCanPeek;
  if (bInRange || eType <= 4)
    bCanPeek = true;
  else
    bCanPeek = (Flags.Flags & 0x60) && eActorStance != 4;
  Flags.SetFlag(0x800, bCanPeek);

  bool bCanStand = false;
  switch (eType) {
  case 3:
  case 4:
    bCanStand = bInRange;
    break;
  case 5:
    bCanStand = (Flags.Flags & 0xe0) != 0;
    break;
  case 6:
    bCanStand = true;
    break;
  }
  Flags.SetFlag(0x100, bCanStand);
}
}   // namespace f4m_14100bba0

// @f4 0x14100c2e0
// CombatCoverUtilities::CheckCover   combatcoverutilities.cpp:1316
namespace f4m_14100c2f0 {
// addr: 0x14100c2f0
// src: reasoned from PC_PDB_2019 0x14100c2f0 names

struct NavmeshTri_14100c2f0 { char pad[0x10]; uint32_t flags; char pad14[4]; };
struct NavmeshInfo_14100c2f0 { char pad[0x28]; NavmeshTri_14100c2f0* triangles; };

struct CombatNavmeshSearchNode_14100c2f0 {
    NavmeshInfo_14100c2f0* pNavmesh;
    uint16_t usTriangle;
    char pad0a[6];
    float x, y, z;
    float fDistance;
};

struct CombatCoverSearch_14100c2f0 {
    char pad00[0x20];
    float fMinDistance;
    float fMaxDistanceOffset;
    char pad28[0x4c - 0x28];
    float x, y, z;
};

struct Vec3_14100c2f0 {
    float x, y, z;
    float SqrLength() const { return x * x + y * y + z * z; }
    Vec3_14100c2f0 operator-(const Vec3_14100c2f0& o) const { Vec3_14100c2f0 r = { x - o.x, y - o.y, z - o.z }; return r; }
};

extern const unsigned NAVMESH_COVER_HAS_COVER_MASK; // cover mask
extern const float DAT_143720318;

class CombatCoverUtilities_14100c2f0 {
public:
    static bool CombatCoverUtilities_CheckCover(const CombatNavmeshSearchNode_14100c2f0& arNode, CombatCoverSearch_14100c2f0* apCoverSearch);
};

// CombatCoverUtilities::CheckCover
bool CombatCoverUtilities_14100c2f0::CombatCoverUtilities_CheckCover(const CombatNavmeshSearchNode_14100c2f0& arNode, CombatCoverSearch_14100c2f0* apCoverSearch)
{
    if ((NAVMESH_COVER_HAS_COVER_MASK & arNode.pNavmesh->triangles[arNode.usTriangle].flags) > 0) {
        Vec3_14100c2f0 d = *(const Vec3_14100c2f0*)&arNode.x - *(const Vec3_14100c2f0*)&apCoverSearch->x;
        float distSq = d.SqrLength();
        float minDist = apCoverSearch->fMinDistance;
        float maxDist = DAT_143720318 + apCoverSearch->fMaxDistanceOffset;
        if (distSq >= minDist * minDist && distSq <= maxDist * maxDist)
            return true;
    }
    return false;
}
}   // namespace f4m_14100c2f0

// @f4 0x14100d3c0
// CombatCoverUtilities::CalculateCoverAttackOffset   combatcoverutilities.cpp:2139
namespace f4m_14100d3d0 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    NiPoint3 operator+(const NiPoint3& arPt) const { return NiPoint3(x + arPt.x, y + arPt.y, z + arPt.z); }
    NiPoint3 operator-(const NiPoint3& arPt) const { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator*(float afScalar) const { return NiPoint3(x * afScalar, y * afScalar, z * afScalar); }

    float GetZAngleFromVector() const;
};

class CombatCoverEdge
{
public:
    char hEdge[0x30];       // BSNavmeshEdgeHandle hEdge + NiPoint3 VertexArray[2]
    NiPoint3 Normal;        // 0x30
    NiPoint3 EdgeVector;    // 0x3c
};

class CombatCoverData
{
public:
    char cCoverData[6];
    short sFlags;           // 0x06

    bool IsFlagSet(short asFlag) const { return (sFlags & asFlag) != 0; }
};

class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float fOffsetArray[2];      // 0x08
    float fLOSOffsetArray[2];   // 0x10
};

class CombatCoverUtilities
{
public:
    static float CalculateCoverAttackOffset(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment, const NiPoint3& arCoverLocation, float afCoverOffset, unsigned int auiDirection, float afActorAttackOffset, float afActorRadius, const NiPoint3& arTargetLocation);
};

float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);

extern const float TWOPI_f;  // TWOPI
extern const float DEG_1_f;  // DEG_1
extern float DAT_143720258;
extern float DAT_143720270;

// src: PC_PDB_2019 0x14100d3d0
float CombatCoverUtilities::CalculateCoverAttackOffset(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment, const NiPoint3& arCoverLocation, float afCoverOffset, unsigned int auiDirection, float afActorAttackOffset, float afActorRadius, const NiPoint3& arTargetLocation)
{
    float fResult;
    if (afActorAttackOffset != FLT_MAX)
    {
        if (auiDirection == 0)
            afActorAttackOffset = -afActorAttackOffset;

        if (arCoverEdgeSegment.IsFlagSet(4))
            afCoverOffset = arCoverEdgeSegment.fLOSOffsetArray[auiDirection] - afActorAttackOffset;

        NiPoint3 targetAttackVec = arTargetLocation - (arCoverLocation + arCoverEdge.EdgeVector * afActorAttackOffset);
        float fNormalAngle = (-arCoverEdge.Normal).GetZAngleFromVector();
        float fAngle = targetAttackVec.GetZAngleFromVector() - fNormalAngle;

        float fSign = 0.0f;
        if (fAngle != 0.0f)
        {
            fSign = 1.0f;
            if (fAngle < 0.0f)
            {
                if (fAngle > -3.1415927f)
                {
                    fAngle = -fAngle;
                    fSign = -1.0f;
                }
                else
                {
                    fAngle += TWOPI_f;
                }
            }
            else if (fAngle > 3.1415927f)
            {
                fAngle = TWOPI_f - fAngle;
                fSign = -1.0f;
            }
        }
        fAngle = fabsf(fAngle);

        float fMaxAngle = ((fSign > 0.0f) != (auiDirection == 0)) ? DAT_143720258 : DAT_143720270;
        fResult = afCoverOffset - MapRangeClamped(fAngle, 0.0f, DEG_1_f * fMaxAngle, 0.0f, afActorRadius) * fSign;
    }
    else
    {
        fResult = arCoverEdgeSegment.fLOSOffsetArray[auiDirection];
    }
    return fResult;
}
}   // namespace f4m_14100d3d0

// @f4 0x14100d5c0
// CombatCoverUtilities::GetCoverIndex   combatcoverutilities.cpp:2038
namespace f4m_14100d5d0 {
// addr: 0x14100d5d0
// src: reasoned name, PC_PDB_2019 0x14100d5d0 CombatCoverUtilities::GetCoverIndex

extern float DAT_142c48d60;     // upper bound of the normalized offset
extern float BSNavmeshCoverEdgeBase_VERTEX_POSITION_MULT;     // 1 / 65535 position scale
extern uint32_t DAT_1438a55e8;  // cover edge flag mask

class BSNavmeshCoverEdge_14100d5d0
{
public:
    uint16_t usVertexArray[2];  // 0
    uint32_t uiData;            // 4
};

class BSNavmesh_14100d5d0
{
public:
    virtual void DeleteThis(unsigned int aFlags);
    void DecRefCount() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }

    long refCount;     // 0x08
};

struct BSTSmartPointerIntrusiveRefCount_14100d5d0 {};

template <class T, class R>
class BSTSmartPointer_14100d5d0
{
public:
    BSTSmartPointer_14100d5d0() : pPtr(0) {}
    ~BSTSmartPointer_14100d5d0() throw()
    {
        T* p = pPtr;
        if (p)
        {
            if (_InterlockedDecrement(&p->refCount) == 0)
                p->DeleteThis(1);
        }
    }
    T* pPtr;
};

class BSNavmeshInfo_14100d5d0
{
public:
    bool GetNavMesh(BSTSmartPointer_14100d5d0<BSNavmesh_14100d5d0, BSTSmartPointerIntrusiveRefCount_14100d5d0>& arNavmesh) const throw();
};

struct BSNavmeshEdgeHandle_14100d5d0
{
    BSNavmeshInfo_14100d5d0* pInfo;
    char pad08[0x18 - 8];
};

struct NiPoint3_14100d5d0
{
    float x, y, z;
};

extern "C" const BSNavmeshCoverEdge_14100d5d0& BSNavmesh_QCoverEdge(const BSNavmesh_14100d5d0* apNavmesh, uint16_t ausIndex) throw();
extern "C" bool BSNavmeshInfo_GetNavMesh(const BSNavmeshInfo_14100d5d0* apInfo, BSTSmartPointer_14100d5d0<BSNavmesh_14100d5d0, BSTSmartPointerIntrusiveRefCount_14100d5d0>& arNavmesh) throw();

class CombatCoverEdge_14100d5d0
{
public:
    BSNavmeshEdgeHandle_14100d5d0 hEdge;          // 0x00
    NiPoint3_14100d5d0 VertexArray[2];            // 0x18
    NiPoint3_14100d5d0 Normal;                    // 0x30
    NiPoint3_14100d5d0 EdgeVector;                // 0x3c
    float fLength;                      // 0x48
    uint32_t uiCoverKey;                // 0x4c
    uint16_t usCoverEdgeIndexArray[4];  // 0x50
};

class CombatCoverUtilities_14100d5d0
{
public:
    static unsigned short GetCoverIndex(const CombatCoverEdge_14100d5d0& arCoverEdge, float afOffset);
};

unsigned short CombatCoverUtilities_14100d5d0::GetCoverIndex(const CombatCoverEdge_14100d5d0& arCoverEdge, float afOffset)
{
    unsigned short usIndex = 0xFFFF;
    float fFraction = afOffset / arCoverEdge.fLength;
    if (fFraction >= 0.0f && fFraction <= DAT_142c48d60)
    {
        BSTSmartPointer_14100d5d0<BSNavmesh_14100d5d0, BSTSmartPointerIntrusiveRefCount_14100d5d0> spnavmesh;
        BSNavmeshInfo_14100d5d0* pInfo = arCoverEdge.hEdge.pInfo;
        if (pInfo && BSNavmeshInfo_GetNavMesh(pInfo, spnavmesh))
        {
            usIndex = arCoverEdge.usCoverEdgeIndexArray[0];
            while (BSNavmesh_QCoverEdge(spnavmesh.pPtr, usIndex).uiData & DAT_1438a55e8)
            {
                if ((float)BSNavmesh_QCoverEdge(spnavmesh.pPtr, usIndex).usVertexArray[1] * BSNavmeshCoverEdgeBase_VERTEX_POSITION_MULT >= fFraction)
                    break;
                ++usIndex;
            }
        }
    }
    return usIndex;
}
}   // namespace f4m_14100d5d0

// @f4 0x14100db30
// CombatCoverUtilities::CheckCover   combatcoverutilities.cpp:2174
namespace f4m_14100db40 {
extern SettingT<GameSettingCollection> fCombatCoverCheckExtendEdgeDistance;
extern SettingT<GameSettingCollection> fCombatCoverCheckCoverHeightMin;
extern SettingT<GameSettingCollection> fCombatCoverCheckCoverHeightOffset;

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& arPoint) const { return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z); }
    float Dot(const NiPoint3& arPoint) const { return x * arPoint.x + y * arPoint.y + z * arPoint.z; }

    float x;
    float y;
    float z;
};

class BSNavmeshEdgeHandle
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class CombatCoverEdge
{
public:
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

template <class T>
class CombatFlagsT
{
public:
    bool IsSet(int aiBit) const { return (((unsigned int)Flags >> aiBit) & 1) != 0; }

    T Flags;
};

// Field names of CombatCoverData are guesses: only the offsets and widths are known.
class CombatCoverData
{
public:
    uint32_t uiUnknown00;   // meaning unknown
    uint8_t ucHeight;       // guess: cover height
    uint8_t ucUnknown05;    // meaning unknown
    CombatFlagsT<short> Flags;   // guess
};

class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};

class BSNavmeshMath
{
public:
    static bool LineSegmentToLine2DIntersection(const NiPoint3& arStart, const NiPoint3& arEnd,
                                                const NiPoint3& arLineStart, const NiPoint3& arLineEnd,
                                                NiPoint3* apIntersection);
};

class CombatCoverUtilities
{
public:
    static bool CheckCover(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment,
                           const NiPoint3& arCoverLocation, unsigned int auiDirection,
                           const NiPoint3& arThreatLocation);
};

// src: PC_PDB_2019 0x14100db40
bool CombatCoverUtilities::CheckCover(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment,
                                      const NiPoint3& arCoverLocation, unsigned int auiDirection,
                                      const NiPoint3& arThreatLocation)
{
    bool bResult = false;
    NiPoint3 intersection;
    if (BSNavmeshMath::LineSegmentToLine2DIntersection(arCoverLocation, arThreatLocation, arCoverEdge.VertexArray[0],
                                                       arCoverEdge.VertexArray[1], &intersection))
    {
        // Distance of the intersection along the edge.
        float fOffset = (intersection - arCoverEdge.VertexArray[0]).Dot(arCoverEdge.EdgeVector);

        // Open segment ends may be extended past their offsets.
        float afOffset[2];
        afOffset[0] = (auiDirection == 1 && arCoverEdgeSegment.Flags.IsSet(3))
                          ? arCoverEdgeSegment.fOffsetArray[0] - fCombatCoverCheckExtendEdgeDistance.uValue.f
                          : arCoverEdgeSegment.fOffsetArray[0];
        afOffset[1] = (auiDirection == 0 && arCoverEdgeSegment.Flags.IsSet(4))
                          ? arCoverEdgeSegment.fOffsetArray[1] + fCombatCoverCheckExtendEdgeDistance.uValue.f
                          : arCoverEdgeSegment.fOffsetArray[1];

        if (fOffset >= afOffset[0] && fOffset <= afOffset[1])
        {
            float fHeight = (float)arCoverEdgeSegment.ucHeight;
            float fHeightMin = fCombatCoverCheckCoverHeightMin.uValue.f;
            fHeight = fHeight > fHeightMin ? fHeight : fHeightMin;
            if (arCoverLocation.z + fHeight > intersection.z + fCombatCoverCheckCoverHeightOffset.uValue.f)
                bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_14100db40

// @f4 0x14100de40
// CombatCoverUtilities::CalculateLedgeCoverDistance   combatcoverutilities.cpp:2282
namespace f4m_14100de50 {
class CombatCoverEdge {
public:
    char unknown00[0x18];
    NiPoint3 start;
    NiPoint3 end;
    char unknown30[0xC];
    NiPoint3 direction;
};

class CombatCoverUtilities {
public:
    static float CalculateLedgeCoverDistance(const CombatCoverEdge& edge, float edgePosition, const NiPoint3& location, float height);
};

template <class T>
inline T Min(T a, T b) {
    return a < b ? a : b;
}

// src: PC_PDB_2019 0x14100de50
float CombatCoverUtilities::CalculateLedgeCoverDistance(const CombatCoverEdge& edge, float edgePosition, const NiPoint3& location, float height)
{
    float ledgeZ = Min(edge.start.z, edge.end.z);
    if (location.z < ledgeZ + height) {
        float dx = edge.start.x + edge.direction.x * edgePosition - location.x;
        float dy = edge.start.y + edge.direction.y * edgePosition - location.y;
        float distance = sqrtf(dy * dy + dx * dx);
        return distance * height / (ledgeZ - location.z);
    }
    return FLT_MAX;
}
}   // namespace f4m_14100de50

// @f4 0x14100e1c0
// CombatCoverUtilities::CalculateCoverLocations   combatcoverutilities.cpp:2528
namespace f4m_14100e1d0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
  NiPoint3 &operator=(const NiPoint3 &pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
  NiPoint3 operator+(const NiPoint3 &pt) const {
    return NiPoint3(x + pt.x, y + pt.y, z + pt.z);
  }
  NiPoint3 operator*(float fScalar) const {
    return NiPoint3(x * fScalar, y * fScalar, z * fScalar);
  }
};

class ActorStance {
public:
  unsigned char ucStance, ucStanceModifier;
  bool bMirrored;
};

class BGSEquipIndex {
public:
  unsigned int uiIndex;
  BGSEquipIndex() : uiIndex(0) {}
};

class Actor {
public:
  BGSEquipIndex GetRangedWeaponEquipIndex() const;
  float GetFireLocationHorizontalOffset(BGSEquipIndex aEquipIndex,
                                        const ActorStance &arStance) const;
};
extern float Actor_GetForwardLength(const Actor *self);
extern float Actor_GetWidth(const Actor *self);

class CombatCoverEdge {
public:
  void *pNavmeshInfo;
  char Data[0x10];
  NiPoint3 VertexArray[2];
  NiPoint3 Normal;
  NiPoint3 EdgeVector;
  float fLength;
  unsigned int uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};

class CombatCoverEdgeSegment {
public:
  int eType;
  short sIndex;
  short sFlags;
  float fStart;
  float fEnd;
  float fOffsetArray[2];
  bool IsFlagSet(int iBit) const {
    return ((static_cast<unsigned int>(sFlags) >> iBit) & 1) != 0;
  }
};

class CombatObject {
public:
  virtual ~CombatObject();
  unsigned int uiRefCount;
};

class CombatCoverLocation : public CombatObject {
public:
  CombatCoverEdge CoverEdge;
  CombatCoverEdgeSegment CoverEdgeSegment;
  NiPoint3 CoverLocation;
  NiPoint3 AttackLocation;
  NiPoint3 ThreatLocation;
  unsigned int hActor;
  int eActorStance;
  int Flags;
  float fCoverOffset;
  float fAttackOffset;
  void GetLocation(float afOffset, NiPoint3 &arLocation) const {
    arLocation = CoverEdge.EdgeVector * (afOffset - fCoverOffset) + CoverLocation;
  }
};

class CombatCoverUtilities {
public:
  static float CalculateCoverAttackOffset(
      const CombatCoverEdge &arCoverEdge,
      const CombatCoverEdgeSegment &arCoverEdgeSegment,
      const NiPoint3 &arCoverLocation, float afCoverOffset,
      unsigned int auiDirection, float afActorAttackOffset,
      float afActorRadius, const NiPoint3 &arTargetLocation);
  static void CalculateCoverLocations(
      Actor &arActor, const CombatCoverLocation &arCombatCoverLocation,
      const ActorStance &arStance, const NiPoint3 &arThreatLocation,
      float &arfCoverOffset, float &arfAttackOffset, NiPoint3 &arCoverLocation,
      NiPoint3 &arAttackLocation);
};

// src: PC_PDB_2019 0x14100e1d0
void CombatCoverUtilities::CalculateCoverLocations(
    Actor &arActor, const CombatCoverLocation &arCombatCoverLocation,
    const ActorStance &arStance, const NiPoint3 &arThreatLocation,
    float &arfCoverOffset, float &arfAttackOffset, NiPoint3 &arCoverLocation,
    NiPoint3 &arAttackLocation) {
  float fForwardLength = Actor_GetForwardLength(&arActor);
  float fActorRadius = Actor_GetWidth(&arActor) * 0.5f;
  if (!(fActorRadius > fForwardLength))
    fActorRadius = fForwardLength;
  float fAttackOffset = fabsf(arActor.GetFireLocationHorizontalOffset(
      arActor.GetRangedWeaponEquipIndex(), arStance));
  const CombatCoverEdgeSegment &rSegment =
      arCombatCoverLocation.CoverEdgeSegment;
  float fOffset = arCombatCoverLocation.CoverEdgeSegment.fOffsetArray[!arStance.bMirrored];
  if (rSegment.IsFlagSet(2)) {
    fOffset = (rSegment.fEnd + rSegment.fStart) * 0.5f;
  } else if (arStance.bMirrored) {
    fOffset += fAttackOffset;
    float fMax = rSegment.fEnd - fActorRadius - 0.0001f;
    if (!(fOffset < fMax))
      fOffset = fMax;
  } else {
    fOffset -= fAttackOffset;
    float fMin = fActorRadius + rSegment.fStart + 0.0001f;
    if (!(fOffset > fMin))
      fOffset = fMin;
  }
  arfCoverOffset = fOffset;
  arCombatCoverLocation.GetLocation(arfCoverOffset, arCoverLocation);
  arfAttackOffset = CalculateCoverAttackOffset(
      arCombatCoverLocation.CoverEdge, rSegment, arCoverLocation,
      arfCoverOffset, !arStance.bMirrored, fAttackOffset, fActorRadius,
      arThreatLocation);
  arCombatCoverLocation.GetLocation(arfAttackOffset, arAttackLocation);
}
}   // namespace f4m_14100e1d0

// @f4 0x141010ab0
// CombatCoverUtilities::AdjustCoverLocations   combatcoverutilities.cpp:2113
namespace f4m_141010ac0 {
// addr: 0x141010ac0
// src: PC_PDB_2019 0x141010ac0
// src: reasoned from the cover search layout and callee signatures
// CombatCoverUtilities::AdjustCoverLocations

class TESObjectREFR_141010ac0;
class CombatAimController_141010ac0;

struct NiPoint3_141010ac0
{
    NiPoint3_141010ac0() {}
    NiPoint3_141010ac0(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    bool operator==(NiPoint3_141010ac0 const& arOther) const
    {
        return x == arOther.x && y == arOther.y && z == arOther.z;
    }

    float x;
    float y;
    float z;
};

// CombatUtilities::CalculateObstacleLOS
bool CombatUtilities_CalculateObstacleLOS(NiPoint3_141010ac0 const& arStart, NiPoint3_141010ac0 const& arEnd,
                   NiPoint3_141010ac0* apGroundLocation, TESObjectREFR_141010ac0** appObstacle,
                   float* apfFraction);

struct CombatCoverEdgeSegment_141010ac0
{
    int iCoverType;            // 0x00
    int iCoverFlags;           // 0x04
    float fOffsetArray[2];     // 0x08
    float fLOSOffsetArray[2];  // 0x10
};

struct CombatCoverSearchData_141010ac0
{
    uint32_t hActor;                                  // 0x00
    int Flags;                                        // 0x04
    char pad08[0x68];                                 // 0x08
    CombatAimController_141010ac0* spAimController;   // 0x70
};

extern float DAT_143720300;

class CombatCoverUtilities_141010ac0
{
public:
    static void CombatCoverUtilities_AdjustCoverLocations(CombatCoverEdgeSegment_141010ac0 const& arCoverEdgeSegment,
                              CombatCoverSearchData_141010ac0 const& arSearchData,
                              NiPoint3_141010ac0& arCoverLocation,
                              NiPoint3_141010ac0& arAttackLocation);
};

void CombatCoverUtilities_141010ac0::CombatCoverUtilities_AdjustCoverLocations(CombatCoverEdgeSegment_141010ac0 const& arCoverEdgeSegment,
                                                   CombatCoverSearchData_141010ac0 const& arSearchData,
                                                   NiPoint3_141010ac0& arCoverLocation,
                                                   NiPoint3_141010ac0& arAttackLocation)
{
    NiPoint3_141010ac0 groundLocation;

    if (!arSearchData.spAimController && !(arSearchData.Flags & 1))
        return;
    if (arCoverEdgeSegment.iCoverType >= 5)
        return;

    if (CombatUtilities_CalculateObstacleLOS(
            NiPoint3_141010ac0(arAttackLocation.x, arAttackLocation.y, arAttackLocation.z + DAT_143720300),
            NiPoint3_141010ac0(arAttackLocation.x, arAttackLocation.y, arAttackLocation.z - DAT_143720300),
            &groundLocation, nullptr, nullptr))
        return;

    arCoverLocation = (arCoverLocation == arAttackLocation) ? groundLocation : arCoverLocation;
    arAttackLocation.x = groundLocation.x;
    arAttackLocation.y = groundLocation.y;
    arAttackLocation.z = groundLocation.z;
}
}   // namespace f4m_141010ac0

// @f4 0x1410111f0
// CombatCoverActorUtilities::CheckCoverLocation   combatcoverutilities.cpp:2747
namespace f4m_141011200 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  float dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
};
struct CombatRange {
  float fMinRange, fMaxRange;
};
struct CombatCoverEdge {
  char hEdgeAndVertices[0x30];
  NiPoint3 Normal, EdgeVector;
  float fLength;
  unsigned uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};
struct CombatFlags {
  unsigned flags;
  bool Test(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
struct CombatCoverLocation {
  char refData[16];
  CombatCoverEdge CoverEdge;
  char CoverEdgeSegment[0x80 - 16 - sizeof(CombatCoverEdge)];
  NiPoint3 CoverLocation, AttackLocation, ThreatLocation;
  unsigned hActor, eActorStance;
  CombatFlags Flags;
  const NiPoint3 &position() const {
    return eActorStance >= 2 && eActorStance <= 5 ? AttackLocation
                                                  : CoverLocation;
  }
};
struct HandleBase {
  virtual ~HandleBase();
  virtual void DeleteThis();
  long count;
  void Release() {
    long remaining = _InterlockedDecrement(&count);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class Actor;
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned a) : value(a) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
};
extern const ActorHandle BSUntypedPointerHandle_hNull;
struct CombatState {
  char targetState[0x22];
  bool bTargetKnown, bTargetSuspected;
};
struct CombatController {
  char state[0x48];
  CombatState *pCombatState;
  char targets[0x1c];
  ActorHandle hTarget;
  char cache[0x110];
  Actor *spCachedTarget;
};
struct MovementState {
  struct Methods {
    void *entries[16];
    float (*GetEyeHeight)(MovementState *);
  } *methods;
};
class TESObjectREFR {
public:
  char form[0x20];
  HandleBase handle;
};
class Actor : public TESObjectREFR {
public:
  char refState[0x128 - sizeof(TESObjectREFR)];
  MovementState movement;
  char actorState[0x328 - 0x130];
  CombatController *pCombatController;
};
extern bool CombatCoverUtilities_CheckCoverEdge(const CombatCoverEdge &);
extern bool BSPointerHandleManagerInterface_GetSmartPointer(const ActorHandle &, Actor *&);
extern void CombatUtilities_CalculateAnticipatedLocation(TESObjectREFR *, float, NiPoint3 &);
extern const NiPoint3 &CombatState_GetTargetLocation(const CombatState *);
extern bool Actor_IsPointInAimCone(const Actor *, const NiPoint3 &, float);
extern bool CombatCoverActorUtilities_CheckCoverSafe(const Actor *, const CombatCoverLocation *,
                          const NiPoint3 &);
extern float DEG_90;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(const ActorHandle &h, Actor *a)
      : direct(a), handle(a ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  Actor *held, *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle.value) {
      BSPointerHandleManagerInterface_GetSmartPointer(source.handle, held);
      actor = held;
    } else
      actor = source.direct;
  }
};
namespace CombatCoverActorUtilities {
// src: PC_PDB_2019 0x141011200
bool CheckCoverLocation(const Actor *apActor,
                        const CombatCoverLocation *apCoverLocation,
                        const CombatRange &arCoverRange) {
  bool valid = true;
  if (!apCoverLocation->Flags.Test(12) || apCoverLocation->Flags.Test(15) ||
      (apCoverLocation->Flags.Test(9) &&
       !CombatCoverUtilities_CheckCoverEdge(apCoverLocation->CoverEdge)))
    valid = false;
  else {

    CombatController *controller = apActor->pCombatController;
    if (controller && controller->pCombatState->bTargetSuspected) {
      ActorRef sptarget(ActorSource(ActorHandle(controller->hTarget),
                                    controller->spCachedTarget));
      Actor *owned = sptarget.held;
      Actor *target = sptarget.actor;
      if (target) {
        NiPoint3 targetAnticipatedLocation;
        if (apActor->pCombatController->pCombatState->bTargetKnown)
          CombatUtilities_CalculateAnticipatedLocation(target, 0.5f, targetAnticipatedLocation);
        else
          targetAnticipatedLocation =
              CombatState_GetTargetLocation(apActor->pCombatController->pCombatState);
        NiPoint3 delta =
            targetAnticipatedLocation - apCoverLocation->position();
        float distance = delta.dot(delta);
        if (!(distance >= arCoverRange.fMinRange * arCoverRange.fMinRange &&
              distance <= arCoverRange.fMaxRange * arCoverRange.fMaxRange))
          valid = false;
        if (valid && (targetAnticipatedLocation - apCoverLocation->position())
                             .dot(apCoverLocation->CoverEdge.Normal) > 0.0f)
          valid = false;
        if (valid && (!apCoverLocation->Flags.Test(13) ||
                      Actor_IsPointInAimCone(target, apCoverLocation->position(),
                                    DEG_90))) {
          float height =
              target->movement.methods->GetEyeHeight(&target->movement);
          if (!CombatCoverActorUtilities_CheckCoverSafe(apActor, apCoverLocation,
                             targetAnticipatedLocation +
                                 NiPoint3(0, 0, height)))
            valid = false;
        }
      }
      if (owned)
        owned->handle.Release();
    }
  }
  return valid;
}
} // namespace CombatCoverActorUtilities
}   // namespace f4m_141011200

// @f4 0x141012210
// CombatPathingGoalPolicyFindCover::GetHeuristic   combatcoverutilities.cpp:3057
namespace f4m_141012220 {
struct Shape
{
    uint8_t unknown000[0x18];
    float innerRadius;
    float outerRadius;
    uint8_t unknown020[0x2c];
    float centerX;
    float centerY;
    float centerZ;
};

struct Object
{
    uint8_t unknown000[0x8];
    Shape* shape;
};

struct Point
{
    uint8_t unknown000[0x10];
    float x;
    float y;
    float z;
};

float CombatPathingGoalPolicyFindCover_GetHeuristic(Object* object, const Point& point)
{
    Shape* shape = object->shape;
    float dx = point.x - shape->centerX;
    float dy = point.y - shape->centerY;
    float dz = point.z - shape->centerZ;
    float distanceSquared = dx * dx + dy * dy + dz * dz;
    float innerRadius = shape->innerRadius;
    if (distanceSquared < innerRadius * innerRadius)
        return innerRadius - sqrtf(distanceSquared);
    float outerRadius = shape->outerRadius;
    if (distanceSquared > outerRadius * outerRadius)
        return sqrtf(distanceSquared) - outerRadius;
    return 0.0f;
}
}   // namespace f4m_141012220

// @f4 0x141012920
// CombatEnterCoverPathController::Fail   combatcoverutilities.cpp:3204
namespace f4m_141012930 {
typedef int64_t code_t(...);

extern float DAT_142c4b1f4;

uint64_t BSPointerHandleManagerInterface_GetSmartPointer_2(uint64_t, uint64_t);
uint32_t CombatAnimation_Execute(int64_t a1, int32_t a2, uint32_t a3);
void CombatCoverActorUtilities_ExitCoverLocation(int64_t);

void CombatEnterCoverPathController_Fail(int64_t a1,int64_t a2)
{
  uint32_t i2;
  uint32_t h10;
  int64_t l3;
  int64_t s18[2];
  float animValue;

  h10 = *(uint32_t *)(a2 + 0x10);
  s18[0] = 0;
  BSPointerHandleManagerInterface_GetSmartPointer_2((uint64_t)&h10, (uint64_t)s18);
  l3 = s18[0];
  if (s18[0] != 0) {
    if (DAT_142c4b1f4 == *(float *)(a1 + 0x30)) {
      CombatCoverActorUtilities_ExitCoverLocation(l3);
    }
    else if (DAT_142c4b1f4 == *(float *)(a1 + 0x38)) {
      animValue = 0.0f;
      CombatAnimation_Execute(l3, 0x18, *(uint32_t *)&animValue);
    }
    int64_t *sub90 = (int64_t *)(l3 + 0x20);
    i2 = _InterlockedExchangeAdd((long *)(sub90 + 1), -1);
    if ((i2 - 1U & 0x3ff) != 0) {
      return;
    }
    (**(code_t **)(*sub90 + 8))(sub90);
  }
}
}   // namespace f4m_141012930

// @f4 0x1410152f0
// Find<BSTTuple<bhkCollisionQueryResultHandle,float>,<lambda_73ce758b3677680c4d50753735eec22d>,BSTArrayHeapAllocator,float>   bstarrayalg.h:197
namespace f4m_141015300 {
extern "C" float DAT_143720630;

// src: PDB 1.10.155
struct CoverQueryResult {
    uint64_t handle;  // +0
    float value;      // +8
};

// src: PDB 1.10.155
struct CoverQueryArray : BSTArrayHeapAllocator, BSTArrayBase {
};

unsigned int Find_f(const CoverQueryArray* arArray, const float* arValue,
                           unsigned int aiStartIndex, const void* arFunctor)
{
    unsigned int iSize = arArray->size;
    unsigned int result = 0xFFFFFFFFu;
    uint64_t index = aiStartIndex;
    if (aiStartIndex >= iSize)
        goto done;

    float fThreshold = DAT_143720630;

    if ((int)(iSize - aiStartIndex) < 4)
        goto scalar;

    uint64_t byteOffset = 16 * index;

unrolled_top:
    if (result != 0xFFFFFFFFu)
        goto done;
    {
        const char* items = (const char*)arArray->data;
        if (!(*arValue - fThreshold <= *(const float*)(items + byteOffset + 8)))
            goto u2;
        result = aiStartIndex;
        if (aiStartIndex != 0xFFFFFFFFu)
            goto done;
u2:
        if (!(*arValue - fThreshold <= *(const float*)(items + byteOffset + 24)))
            goto u3;
        result = aiStartIndex + 1;
        if (result != 0xFFFFFFFFu)
            goto done;
u3:
        if (!(*arValue - fThreshold <= *(const float*)(items + byteOffset + 40)))
            goto u4;
        result = aiStartIndex + 2;
        if (result != 0xFFFFFFFFu)
            goto done;
u4:
        if (*arValue - fThreshold <= *(const float*)(items + byteOffset + 56))
            result = aiStartIndex + 3;
    }
    index += 4;
    byteOffset += 64;
    aiStartIndex += 4;
    if (aiStartIndex < iSize - 3)
        goto unrolled_top;

scalar:
    if (aiStartIndex >= iSize)
        goto done;
    {
        uint64_t scalarIndex = index;
scalar_top:
        if (result != 0xFFFFFFFFu)
            goto done;
        const CoverQueryResult* items = (const CoverQueryResult*)arArray->data;
        if (*arValue - fThreshold <= items[scalarIndex].value)
            result = aiStartIndex;
        ++aiStartIndex;
        ++scalarIndex;
        if (aiStartIndex < iSize)
            goto scalar_top;
    }

done:
    return result;
}
}   // namespace f4m_141015300

// @f4 0x141015480
// `anonymous namespace'::FindCoverSegments<`anonymous namespace'::BetweenFunctor<unsigned char>,A0x159ac8ed::BetweenFunctor<float> >   combatcoverutilities.cpp:1633
namespace f4m_141015490 {
// src: PC_PDB_2019 0x141015490

struct CoverSearchData_141015490
{
    uint32_t unk00;              
    uint32_t flags;              

};

struct CoverEntry_141015490
{
    uint8_t grade;               
    float weight;                
};

struct CoverData_141015490
{
    uint32_t mode;                          
    CoverEntry_141015490* table;            
    uint8_t unk10[0x1F8];                   
    uint32_t count;                         
    uint8_t unk20C[4];                      
    uint8_t unk210;                         
    uint8_t unk211;                         
};

struct GradeFilter_141015490
{
    uint8_t minGrade;            
    uint8_t maxGrade;            
};

struct FloatRange_141015490
{
    float min;                   
    float max;                   
};

extern "C" uint8_t CombatCoverSearchData_GetCoverHeight(CoverSearchData_141015490* search, int coverType);
extern "C" void BSTArray_Add_4(void* output, uint16_t first, uint16_t last,
                   int coverType, uint8_t minGrade, uint8_t maxGrade);

void FindCoverSegments_f(CoverSearchData_141015490* search, CoverData_141015490* source,
                   int coverType, uint16_t offset,
                   const GradeFilter_141015490* filter,
                   const FloatRange_141015490* range, void* output)
{
    if (CombatCoverSearchData_GetCoverHeight(search, coverType) >= 0xff)
        return;

    uint32_t flags = search->flags;
    uint16_t index = 0;
    uint8_t mode = static_cast<uint8_t>(flags >> 11);

    unsigned int supported = 1u;
    if ((mode & 1) != 0) {
        supported = (unsigned int)(coverType >= 6);
    } else if ((flags & 5) == 0) {
        if (coverType < 3) return;
    }
    if (supported == 0) return;

    if (source->unk210 > filter->maxGrade || source->unk211 < filter->minGrade)
        return;

    float sum = 0.0f;
    uint16_t bestIndex = 0xffff;
    uint8_t minGrade = 0xff;
    uint8_t maxGrade = 0;

    for (; static_cast<uint32_t>(index) < source->count + 1; ++index)
    {
        if (static_cast<uint32_t>(index) < source->count)
        {
            uint32_t indirect = source->mode >> 31;
            CoverEntry_141015490* entries = reinterpret_cast<CoverEntry_141015490*>(&source->table);
            if (!indirect)
                entries = source->table;

            uint8_t grade = entries[index].grade;
            if (grade != 0 && grade >= filter->minGrade && grade <= filter->maxGrade)
            {
                bestIndex = (bestIndex < index) ? bestIndex : index;
                minGrade = (minGrade < grade) ? minGrade : grade;
                maxGrade = (maxGrade > grade) ? maxGrade : grade;

                CoverEntry_141015490* weights = reinterpret_cast<CoverEntry_141015490*>(&source->table);
                if (!indirect)
                    weights = source->table;
                sum += weights[index].weight;
                continue;
            }
        }

        if (bestIndex != 0xffff)
        {
            if (range->min <= sum && sum <= range->max)
            {
                BSTArray_Add_4(output, offset + bestIndex,
                              offset + static_cast<uint16_t>(index - 1),
                              coverType, minGrade, maxGrade);
            }
            bestIndex = 0xffff;
            minGrade = 0xff;
            maxGrade = 0;
            sum = 0.0f;
        }
    }
}
}   // namespace f4m_141015490

// @f4 0x14101bc40
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode   combatpathbuilder.inl:242
namespace f4m_14101bc50 {
// src: PC_PDB_2019 0x14101bc50
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode

extern float DAT_143724110; // largest cost one step may add

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
};

struct BSNavmeshInfoMap
{
    virtual void v0();
    virtual uint32_t GetNavmeshIndex() const; // +0x08
};

struct BSFastNavmeshTriHandle
{
    BSNavmeshInfoMap* pNavmesh;
    uint16_t usTriangle; // +0x08
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int32_t iEdgeIndex; // +0x10

    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& other)
    {
        pNavmesh = other.pNavmesh;
        usTriangle = other.usTriangle;
        iEdgeIndex = other.iEdgeIndex;
        return *this;
    }

    bool IsValid() const { return usTriangle != 0xffff; }
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 kPosition; // +0x10
};

struct CombatNavmeshSearchNode : BSFastNavmeshTriLocation
{
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    uint8_t Flags;

    uint32_t GetKey() const
    {
        return (pNavmesh->GetNavmeshIndex() << 16) | usTriangle;
    }
};

struct AStarNode
{
    float fCost;
    float fHeuristic;
    CombatNavmeshSearchNode NodeData;        // +0x08
    BSFastNavmeshEdgeHandle ParentLink;      // +0x30
    uint64_t iKey;                           // +0x48
    AStarNode* pParentAStarNode;             // +0x50
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

struct CombatPathingSearchPolicyStandard
{
    uint8_t policyData[0x18];
    float fTunnelCost; // +0x18

    float CombatPathingSearchPolicyStandard_CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arLink, float afDistance) const; // CalculateCost
};

struct CombatPathingSearchPolicyTunnel : CombatPathingSearchPolicyStandard
{
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arLink, float afDistance) const
    {
        if (!arLink.IsValid())
            return fTunnelCost;
        return CombatPathingSearchPolicyStandard_CalculateCost(arFrom, arTo, arLink, afDistance);
    }
};

inline float ClampCost(float value, float minimum, float maximum)
{
    if (value > maximum)
        return maximum;
    if (value < minimum)
        return minimum;
    return value;
}

struct CombatCoverSearchArea
{
    uint8_t areaData[0x18];
    float fMinDistance; // +0x18
    float fMaxDistance; // +0x1c
    uint8_t moreAreaData[0x2c];
    NiPoint3 kCenter;   // +0x4c
};

struct CombatNavmeshSearch
{
    void* vtable;
    uint8_t searchData[0x1c8];
    void* goalPolicyData;              // +0x1d0
    CombatCoverSearchArea* pCoverArea; // +0x1d8
    CombatPathingSearchPolicyTunnel searchPolicy; // +0x1e0

    AStarNode* AStarSearch_AddNode(uint64_t aiKey, const CombatNavmeshSearchNode& arNode, float afCost,
                             float afHeuristic); // AStarSearch::AddNode
    AStarNode* CombatNavmeshSearchT_AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                             AStarNode* apParentNode, float afCostMult);

};

AStarNode* CombatNavmeshSearch::CombatNavmeshSearchT_AddNode(const CombatNavmeshSearchNode& arNode,
                                              const BSFastNavmeshEdgeHandle& arLink, AStarNode* apParentNode,
                                              float afCostMult)
{
    const CombatNavmeshSearchNode& parentData = apParentNode->NodeData;
    const NiPoint3 step = parentData.kPosition - arNode.kPosition;
    float cost = searchPolicy.CalculateCost(parentData, arNode, arLink,
                                            sqrtf(step.x * step.x + step.y * step.y + step.z * step.z));
    if (cost > DAT_143724110)
        cost = DAT_143724110;
    else if (cost < 0.0f)
        cost = 0.0f;
    cost = cost * afCostMult + apParentNode->fCost;

    const uint32_t key = arNode.GetKey();
    const CombatCoverSearchArea* area = pCoverArea;
    const NiPoint3 offset = arNode.kPosition - area->kCenter;
    const float distanceSquared = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
    float heuristic;
    const float minDistance = area->fMinDistance;
    if (distanceSquared < minDistance * minDistance)
        heuristic = minDistance - sqrtf(distanceSquared);
    else
    {
        const float maxDistance = area->fMaxDistance;
        if (distanceSquared > maxDistance * maxDistance)
            heuristic = sqrtf(distanceSquared) - maxDistance;
        else
            heuristic = 0.0f;
    }

    AStarNode* node = AStarSearch_AddNode(key, arNode, cost, heuristic);
    if (node)
    {
        node->pParentAStarNode = apParentNode;
        node->ParentLink = arLink;
    }
    return node;
}
}   // namespace f4m_14101bc50

// @f4 0x14101bde0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyStandard>::AddNode   combatpathbuilder.inl:242
namespace f4m_14101bdf0 {
class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetID();
};

struct NavmeshLocation {
    BSNavmesh* navmesh;  // +0x00
    uint16_t triangle;   // +0x08
    uint16_t unk0A;
    uint32_t unk0C;
    NiPoint3 position;   // +0x10
};

struct NavmeshEdge {
    void* navmesh;      // +0x00
    uint16_t triangle;  // +0x08
    uint16_t unk0A;
    uint32_t unk0C;
    uint32_t edge;      // +0x10
};

struct SearchNode {
    float cost;                // +0x00
    uint32_t unk04;            // +0x04
    NavmeshLocation location;  // +0x08
};

struct OpenNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* edgeNavmesh;      // +0x30
    uint16_t edgeTriangle;  // +0x38
    uint16_t unk3A;
    uint32_t unk3C;
    uint32_t edge;          // +0x40
    uint32_t unk44;
    uint64_t unk48;
    SearchNode* parent;     // +0x50
};

struct SearchGoal {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float innerRadius;  // +0x18
    float outerRadius;  // +0x1c
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    NiPoint3 position;  // +0x4c

    float GetHeuristic(const NiPoint3& point) const
    {
        float gx = point.x - position.x;
        float gy = point.y - position.y;
        float gz = point.z - position.z;
        float distanceSquared = gx * gx + gy * gy + gz * gz;
        if (distanceSquared < innerRadius * innerRadius)
            return innerRadius - sqrtf(distanceSquared);
        if (distanceSquared > outerRadius * outerRadius)
            return sqrtf(distanceSquared) - outerRadius;
        return 0.0f;
    }
};

struct GoalPolicy {
    float CombatPathingSearchPolicyStandard_CalculateCost(const NavmeshLocation& from, const NavmeshLocation& location, const NavmeshEdge& edge, float distance);
};

struct CombatNavmeshSearch {
    SearchGoal* GetGoal() const { return *reinterpret_cast<SearchGoal* const*>(reinterpret_cast<const uint8_t*>(this) + 0x1d8); }
    GoalPolicy& GetPolicy() { return *reinterpret_cast<GoalPolicy*>(reinterpret_cast<uint8_t*>(this) + 0x1e0); }

    OpenNode* AStarSearch_AddNode(uint64_t key, const NavmeshLocation& location, float cost, float heuristic);
    void CombatNavmeshSearchT_AddNode_2(const NavmeshLocation& location, const NavmeshEdge& edge, SearchNode* parent, float weight);
};

extern float DAT_143724110;

void CombatNavmeshSearch::CombatNavmeshSearchT_AddNode_2(const NavmeshLocation& location, const NavmeshEdge& edge, SearchNode* parent, float weight)
{
    const NavmeshLocation& from = parent->location;
    float dx = from.position.x - location.position.x;
    float dy = from.position.y - location.position.y;
    float dz = from.position.z - location.position.z;
    float stepCost = GetPolicy().CombatPathingSearchPolicyStandard_CalculateCost(from, location, edge, sqrtf(dx * dx + dy * dy + dz * dz));
    if (stepCost > DAT_143724110)
        stepCost = DAT_143724110;
    else if (stepCost < 0.0f)
        stepCost = 0.0f;
    float cost = stepCost * weight + parent->cost;
    uint32_t key = (location.navmesh->GetID() << 16) | location.triangle;
    float heuristic = GetGoal()->GetHeuristic(location.position);
    OpenNode* node = AStarSearch_AddNode(key, location, cost, heuristic);
    if (node) {
        node->parent = parent;
        node->edgeNavmesh = edge.navmesh;
        node->edgeTriangle = edge.triangle;
        node->edge = edge.edge;
    }
}
}   // namespace f4m_14101bdf0

// @f4 0x14101bf60
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode   combatpathbuilder.inl:219
namespace f4m_14101bf70 {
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
struct CoverGoal {
    uint8_t pad00[0x18];
    float rMin;
    float rMax;
    uint8_t pad20[0x2c];
    NavVec3 center;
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
    CoverGoal* goal;

    // src: PC_PDB_2019 0x14101bf70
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
    uint32_t packed = (hi << 16) | w;
    CoverGoal* g = this->goal;
    float dx = x - g->center.x;
    float rmin = g->rMin;
    float dy = y - g->center.y;
    float dz = z - g->center.z;
    float d2 = dy * dy + dx * dx + dz * dz;
    float dist;
    if (d2 < rmin * rmin) {
        dist = rmin - sqrtf(d2);
    } else {
        float rmax = g->rMax;
        if (d2 > rmax * rmax) {
            dist = sqrtf(d2) - rmax;
        } else {
            dist = 0.0f;
        }
    }
    void* res = AStarSearch_AddNode(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
    return res;
}
}   // namespace f4m_14101bf70

// @f4 0x14101c0e0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyStandard>::AddStartNode   combatpathbuilder.inl:219
namespace f4m_14101c0f0 {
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
struct CoverGoal {
    uint8_t pad00[0x18];
    float rMin;
    float rMax;
    uint8_t pad20[0x2c];
    NavVec3 center;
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
    CoverGoal* goal;

    // src: PC_PDB_2019 0x14101c0f0
    void* CombatNavmeshSearchT_AddStartNode_2(const NavSrc* src, float arg3);
};

void* NavSearchNode::CombatNavmeshSearchT_AddStartNode_2(const NavSrc* src, float arg3) {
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
    uint32_t packed = (hi << 16) | w;
    CoverGoal* g = this->goal;
    float dx = x - g->center.x;
    float rmin = g->rMin;
    float dy = y - g->center.y;
    float dz = z - g->center.z;
    float d2 = dy * dy + dx * dx + dz * dz;
    float dist;
    if (d2 < rmin * rmin) {
        dist = rmin - sqrtf(d2);
    } else {
        float rmax = g->rMax;
        if (d2 > rmax * rmax) {
            dist = sqrtf(d2) - rmax;
        } else {
            dist = 0.0f;
        }
    }
    void* res = AStarSearch_AddNode(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
    return res;
}
}   // namespace f4m_14101c0f0

// @f4 0x14101c7e0
// CombatRange::CalculateDistanceFromRangeSquared   combatdefs.h:123
namespace f4m_14101c7f0 {
struct Data
{
    float unknown000;
    float unknown004;
};

float CombatRange_CalculateDistanceFromRangeSquared(Data* object, float value)
{
    float first = object->unknown000;
    float firstSquared = first * first;
    if (value < firstSquared)
        return first - sqrtf(value);
    float second = object->unknown004;
    float secondSquared = second * second;
    if (value > secondSquared)
        return sqrtf(value) - second;
    return 0.0f;
}
}   // namespace f4m_14101c7f0

// @f4 0x14101d430
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CreateNode   combatpathbuilder.inl:503
namespace f4m_14101d440 {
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
struct TunnelSearchFindCover {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[0x58];
  struct GoalPolicy {
    void *context[2];
  } goal;

  CostPolicy policy;
};
extern float CombatPathingGoalPolicyFindCover_GetHeuristic(TunnelSearchFindCover::GoalPolicy &,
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
SearchNode *CombatNavmeshSearchT_CreateNode(TunnelSearchFindCover *search, SearchNode *source,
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
            node->heuristic = CombatPathingGoalPolicyFindCover_GetHeuristic(search->goal, dest);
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
}   // namespace f4m_14101d440

// @f4 0x14101d7c0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyStandard>::CreateNode   combatpathbuilder.inl:503
namespace f4m_14101d7d0 {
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
struct CostPolicy {};
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct NavmeshSearchFindCoverStandard {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[88];
  struct GoalPolicy {
    void *context[2];
  } goal;

  CostPolicy policy;
};
extern float CombatPathingGoalPolicyFindCover_GetHeuristic(NavmeshSearchFindCoverStandard::GoalPolicy &,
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
// src: RTTI on the calling combat navmesh search.
SearchNode *CombatNavmeshSearchT_CreateNode_2(NavmeshSearchFindCoverStandard *search,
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
            node->heuristic = CombatPathingGoalPolicyFindCover_GetHeuristic(search->goal, dest);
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
}   // namespace f4m_14101d7d0

// @f4 0x14101e8f0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::GetNodeConnections   combatpathbuilder.inl:394
namespace f4m_14101e900 {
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
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
  CombatCoverSearch *pCoverSearch;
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
extern unsigned BSTArray_Add_5(ConnectionArray *, CombatNavmeshSearchNode,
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

// src: PC_PDB_2019 0x14101e900
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyFindCover,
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
      BSTArray_Add_5(&nodeArray,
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
}   // namespace f4m_14101e900

// @f4 0x14101eee0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyStandard>::GetNodeConnections   combatpathbuilder.inl:394
namespace f4m_14101eef0 {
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
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
  CombatCoverSearch *pCoverSearch;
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
extern unsigned BSTArray_Add_5(ConnectionArray *, CombatNavmeshSearchNode,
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

// src: PC_PDB_2019 0x14101eef0
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,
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
      BSTArray_Add_5(&nodeArray,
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
}   // namespace f4m_14101eef0

// @f4 0x14101fba0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::IsGoalNode   combatpathbuilder.inl:465
namespace f4m_14101fbb0 {
// src: PC_PDB_2019 0x14101fbb0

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

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLoc, bool abPreferred)
        : BSFastNavmeshTriLocation(arLoc), fDistance(0.0f), usUserData(0), ucGoalIndex(0) {
        Flags.Flags = abPreferred ? 4 : 0;
    }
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
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover {
public:
    uint64_t aGoalLocation[5];
    float fLOSDistance;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = (arNode.usUserData == 0xFFFF)
                      ? 1536.0f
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
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatFlankingSearchData> spSearchData;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);
};


template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::IsGoalNode(
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode) {
    CombatPathingGoalPolicy::RESULT res = CombatPathingGoalPolicyFindCover::IsGoal(apNode->NodeData);
    if (res == CombatPathingGoalPolicy::RESULT_WAYPOINT) {
        AddWaypoint(apNode);
        BuildPathStart();
    } else if (res == CombatPathingGoalPolicy::RESULT_ALTERNATE) {
        pAlternateGoalNode = apNode;
    } else if (res == CombatPathingGoalPolicy::RESULT_RETRY) {
        StarNode* pLast = pLastSearchedNode;
        if (CombatPathingGoalPolicyFindCover::RetryGoal(pLast->NodeData, pLast->fHeuristic)) {
            SearchQueue.AddNode(pLast);
        }
    }
    return res == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace f4m_14101fbb0

// @f4 0x14101fc60
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyStandard>::IsGoalNode   combatpathbuilder.inl:465
namespace f4m_14101fc70 {
// src: PC_PDB_2019 0x14101fc70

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

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLoc, bool abPreferred)
        : BSFastNavmeshTriLocation(arLoc), fDistance(0.0f), usUserData(0), ucGoalIndex(0) {
        Flags.Flags = abPreferred ? 4 : 0;
    }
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
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover {
public:
    uint64_t aGoalLocation[5];
    float fLOSDistance;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = (arNode.usUserData == 0xFFFF)
                      ? 1536.0f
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
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatFlankingSearchData> spSearchData;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);
};


template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::IsGoalNode(
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode) {
    CombatPathingGoalPolicy::RESULT res = CombatPathingGoalPolicyFindCover::IsGoal(apNode->NodeData);
    if (res == CombatPathingGoalPolicy::RESULT_WAYPOINT) {
        AddWaypoint(apNode);
        BuildPathStart();
    } else if (res == CombatPathingGoalPolicy::RESULT_ALTERNATE) {
        pAlternateGoalNode = apNode;
    } else if (res == CombatPathingGoalPolicy::RESULT_RETRY) {
        StarNode* pLast = pLastSearchedNode;
        if (CombatPathingGoalPolicyFindCover::RetryGoal(pLast->NodeData, pLast->fHeuristic)) {
            SearchQueue.AddNode(pLast);
        }
    }
    return res == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace f4m_14101fc70

// @f4 0x1410208c0
// CombatPathingTweener::QFinished   combatpathutilities.h:249
namespace f4m_1410208d0 {
// Reasoned: whether the value at 0x28 has not passed the limit at 0x2c.
struct FUN_1410208d0_Object
{
    bool CombatPathingTweener_QFinished() const;

    uint8_t unk00[0x28];
    float   value; // 0x28
    float   limit; // 0x2c
};

bool FUN_1410208d0_Object::CombatPathingTweener_QFinished() const
{
    return value <= limit;
}
}   // namespace f4m_1410208d0

// @f4 0x141020920
// CombatCoverLocation::QHasAttackLocation   combatcoverutilities.h:507
namespace f4m_141020930 {
struct NiPoint3 {
    __forceinline bool operator==(const NiPoint3& other) const {
        return x == other.x && y == other.y && z == other.z;
    }

    float x;
    float y;
    float z;
};

struct MovementTracker {
    bool CombatCoverLocation_QHasAttackLocation() const;

    uint8_t unk00[0x80];
    NiPoint3 previous;
    NiPoint3 current;
};

// Returns whether the position changed.
bool MovementTracker::CombatCoverLocation_QHasAttackLocation() const {
    return !(previous == current);
}
}   // namespace f4m_141020930

// @f4 0x141021990
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyStandard>::Search   combattunnelpath.inl:103
namespace f4m_1410219a0 {
extern "C" {
int CombatNavmeshSearchT_Search(void* self);
}

struct _1410219a0_Vec3 {
    float x;
    float y;
    float z;
    _1410219a0_Vec3& operator+=(const _1410219a0_Vec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct _1410219a0_Tri {
    uint16_t idx[3];
    uint16_t pad[9];
};

struct _1410219a0_Mesh {
    uint8_t pad00[0x10];
    _1410219a0_Vec3* verts;
    uint8_t pad18[0x10];
    _1410219a0_Tri* tris;
};

struct _1410219a0_Item40 {
    _1410219a0_Mesh* mesh;
    uint16_t triIdx;
    uint16_t pad0a;
    uint32_t pad0c;
    _1410219a0_Vec3 pos;
    float f1c;
    float f20;
    uint16_t u24;
    uint8_t b26;
    uint8_t b27;
};

struct _1410219a0_Item24 {
    _1410219a0_Mesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t u10;
    uint32_t pad14;
};

template <class T>
struct _1410219a0_Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void BSTArray_Insert(_1410219a0_Array<_1410219a0_Item40>* arr, uint32_t idx, const _1410219a0_Item40* item);
void BSTArray_Insert_2(_1410219a0_Array<_1410219a0_Item24>* arr, uint32_t idx, const _1410219a0_Item24* item);
void BSTArray_Add_6(void* arr1a8, _1410219a0_Item40* item);
}

struct CombatPathingGoalPolicyFindCover {};
struct CombatPathingSearchPolicyStandard {};
template <class T0, class T1>
struct CombatNavmeshSearchTunnel {
    uint8_t pad000[0x178];
    _1410219a0_Array<_1410219a0_Item40> a178;
    _1410219a0_Array<_1410219a0_Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x3c];
    uint8_t flag;
    int UpdateSearchTunnel_1410219a0();
};

static inline uint32_t _1410219a0_Find(_1410219a0_Array<_1410219a0_Item24>* arr, uint16_t val) {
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
int CombatNavmeshSearchTunnel<T0, T1>::UpdateSearchTunnel_1410219a0() {
    int ret = CombatNavmeshSearchT_Search(this);
    if (this->flag) {
        _1410219a0_Array<_1410219a0_Item24>* p190 = &this->a190;
        _1410219a0_Array<_1410219a0_Item40>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = _1410219a0_Find(p190, 0xffff);
        if (idx < (uint32_t)-1) {
            _1410219a0_Item40* arr = p178->data_ptr();
            _1410219a0_Mesh* mesh = arr[idx].mesh;
            const _1410219a0_Tri& tri = mesh->tris[arr[idx].triIdx];
            const _1410219a0_Vec3* verts = mesh->verts;
            _1410219a0_Vec3 s = verts[tri.idx[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.idx[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].pos.x != cx || arr[0].pos.y != cy || arr[0].pos.z != cz)) {
                {
                    _1410219a0_Item40 tmp;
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
                    _1410219a0_Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.u10 = 0xffff;
                    BSTArray_Insert_2(p190, 0, &tmp2);
                }
                BSTArray_Add_6(p1a8, p178->data_ptr());
                idx = 1;
            }
            _1410219a0_Item40* elem = &p178->data_ptr()[idx];
            elem->pos.x = cx;
            elem->pos.y = cy;
            elem->pos.z = cz;
            BSTArray_Add_6(p1a8, elem);
        }
    }
    return ret;
}

template int CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::UpdateSearchTunnel_1410219a0();
}   // namespace f4m_1410219a0
