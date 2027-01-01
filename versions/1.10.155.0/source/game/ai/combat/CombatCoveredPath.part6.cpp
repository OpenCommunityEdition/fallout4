#include "f4_common.h"
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>

// @f4 0x1408ac410
// CombatCoveredPath::UpdateQueuedPath   combatcoveredpath.cpp:208
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1408ac420 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
struct BSPathingNode {
  NiPoint3 Position;
  char locationData[0x24];
  void *spActionAtNode;
  NiPoint3 Tangent;
};
struct BSPathingSolution {
  ~BSPathingSolution();
  static void operator delete(void *mem) {
    MemoryManager::Instance().Deallocate(mem, false);
  }
  long refCount;
  char virtualNodes[0x8c];
  BSTArrayHeapAllocator storage;
  BSTArrayBase CurrentPathingNodes;
  BSPathingNode *Nodes() { return static_cast<BSPathingNode *>(storage.data); }
  BSPathingNode *Begin() {
    if (CurrentPathingNodes.size == 0)
      return 0;
    return Nodes();
  }
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefPolicy> struct BSTSmartPointer {
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
};
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>
    PathPointer;
struct CombatCoverLocation {
  char CoverEdgeData[0x80];
  NiPoint3 CoverLocation;
};
struct CombatPath : NiRefObject {
  unsigned hActor, eState, eLastState, eSpeed;
  float RetryTimer[2], WaitTimer[2];
  void *spPathController;
  unsigned Flags;
};
class CombatCoveredPath : public CombatPath {
  unsigned eInternalState;
  CombatPath *spCoveredPath;
  CombatCoverLocation *spCoverLocation;

protected:
  void UpdateQueuedPath();
  void RetryPath();
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType, CombatMathUtilities_ShapeT_uiShapeType_2;
namespace CombatMathUtilities {
struct Shape {
  unsigned short usID;
  unsigned char ucType, Flags;
  Shape(unsigned char type) : usID(0), ucType(type), Flags(0) {}
};
struct Point : Shape {
  NiPoint3 Position;
  Point(const NiPoint3 &pos) : Shape(CombatMathUtilities_ShapeT_uiShapeType_2) {
    Position.x = pos.x;
    Position.y = pos.y;
    Position.z = pos.z;
  }
};
struct Cone : Shape {
  NiPoint3 Start, Axis;
  float lengthSquared, startRadius, endRadius;
  Cone(const NiPoint3 &start, const NiPoint3 &end, float radius)
      : Shape(CombatMathUtilities_ShapeT_uiShapeType) {
    Start.x = start.x;
    Start.y = start.y;
    Start.z = start.z;
    float dx = end.x - start.x;
    float dz = end.z - start.z;
    float dy = end.y - start.y;
    Axis.x = dx;
    Axis.y = dy;
    Axis.z = dz;
    lengthSquared = Axis.x * Axis.x + Axis.y * Axis.y + Axis.z * Axis.z;
    startRadius = radius;
    endRadius = radius;
  }
};
} // namespace CombatMathUtilities
class CombatPathManager;
extern CombatPathManager *DAT_145a5c770;
extern float DAT_143721770, DAT_143721530, DAT_143721788;
extern int CombatPathManager_UpdatePath(CombatPathManager *, const CombatPath *);
extern bool CombatPathManager_GetPath(CombatPathManager *, const CombatPath *,
                          PathPointer &);
extern float CombatPath_GetPathDistance(const CombatPath *);
extern bool CombatMathUtilities_CheckIntersection(const CombatMathUtilities::Cone &,
                          const CombatMathUtilities::Point &);
extern void CombatPath_Fail(CombatPath *);
extern void CombatPath_SetState(CombatPath *, unsigned);
extern bool CombatCoveredPath_CreateCoveredPath(CombatCoveredPath *, PathPointer &);
extern void CombatCoveredPath_BeginPath(CombatCoveredPath *);
extern void BSPathingSolution_dtor(BSPathingSolution *);
inline BSPathingSolution::~BSPathingSolution() { BSPathingSolution_dtor(this); }
inline float LengthSquared(const NiPoint3 &delta) {
  return delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
}

// src: PC_PDB_2019 0x1408ac420
void CombatCoveredPath::UpdateQueuedPath() {
  int state = eInternalState == 9 ? 6 : CombatPathManager_UpdatePath(DAT_145a5c770, this);
  if (state == 8) {
    PathPointer sppath;
    CombatPathManager_GetPath(DAT_145a5c770, this, sppath);
    unsigned segment = 0;
    if (spCoveredPath) {
      float distanceLimit;
      if (sppath && sppath->CurrentPathingNodes.size > 1 && spCoverLocation &&
          (distanceLimit = DAT_143721770,
           !(CombatPath_GetPathDistance(spCoveredPath) >= distanceLimit))) {
        for (unsigned i = 0;
             i < sppath->CurrentPathingNodes.size - 1 && !segment; ++i) {
          unsigned next = i + 1;
          CombatMathUtilities::Cone pathSegmentCylinder(
              sppath->Nodes()[i].Position, sppath->Nodes()[next].Position,
              DAT_143721530);
          segment = CombatMathUtilities_CheckIntersection(pathSegmentCylinder,
                                  CombatMathUtilities::Point(
                                      spCoverLocation->CoverLocation))
                        ? next
                        : 0;
        }
        if (segment)
          goto updateState;
        const NiPoint3 &cover = spCoverLocation->CoverLocation;
        if (LengthSquared(sppath->Begin()->Position - cover) <
            DAT_143721788 * DAT_143721788)
          goto updateState;
      }
      CombatPath_Fail(spCoveredPath);
      CombatPath *oldPath = spCoveredPath;
      if (oldPath) {
        spCoveredPath = 0;
        oldPath->DecRefCount();
      }
    }
  updateState:
    CombatPath *covered = spCoveredPath;
    RetryTimer[0] = -FLT_MAX;
    CombatPath_SetState(this, covered ? 2 : eState);
    eInternalState = covered ? 2 : 8;
    if (!sppath || (!spCoveredPath && !CombatCoveredPath_CreateCoveredPath(this, sppath)))
      CombatCoveredPath_BeginPath(this);
    BSPathingSolution *released = sppath;
    if (released && !_InterlockedDecrement(&released->refCount)) {
      delete released;
    }
  } else if (state == 6)
    RetryPath();
}
}   // namespace f4m_1408ac420
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
