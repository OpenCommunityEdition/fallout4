#include "f4_common.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include <math.h>
#include "NiPoint3.h"

// @f4 0x14248f450
// BSPathing::CheckCastSphere   bspathfind.cpp:1716
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14248f460 {

#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern const NiPoint3 NiPoint3_UNIT_Z, NiPoint3_ZERO;
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x47; }
  ~MemoryContext() { etMemContextS = previous; }
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavmesh, *pNavmeshes, *pCell;
  unsigned short usTriangle;
  unsigned char flags, clientData;
  BSPathingLocation() throw();
  BSPathingLocation(const BSPathingLocation &) throw();
  BSPathingLocation(const NiPoint3 &, const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
class BSPathing {
public:
  struct CheckLineOfSightFilter;
  bool CheckLineOfSight(BSPathingLocation &, const NiPoint3 &,
                        BSPathingLocation *, CheckLineOfSightFilter *) throw();
  bool Check(BSPathingLocation &start, BSPathingLocation &goal,
             BSPathingLocation *out, CheckLineOfSightFilter *filter) {
    MemoryContext scope;
    return CheckLineOfSight(start, goal.Location, out, filter);
  }
  bool CheckCastSphere(BSPathingLocation &, float, unsigned char, const NiPoint3 &);
};
extern const char DAT_14302e0a8[];
extern bool GatherOpenEdges(void *, unsigned short, int, const void *, unsigned char);
struct CheckSphereVisitor {
  const void *vtable;
  NiPoint3 center;
  float radius;
  bool clear;
  CheckSphereVisitor(const NiPoint3 &p, float r) : vtable(DAT_14302e0a8), center(p), radius(r), clear(true) {}
};
extern void ForEachEdgeWithinRadius(decltype(GatherOpenEdges) &, BSPathingLocation &, float, unsigned char, CheckSphereVisitor &) throw();
static inline bool CheckSphere(BSPathingLocation &location, float radius, unsigned char flags) {
  CheckSphereVisitor visitor(location.Location, radius);
  ForEachEdgeWithinRadius(GatherOpenEdges, location, radius, flags, visitor);
  return visitor.clear;
}
// src: PC_PDB_2019 0x14248f460
bool BSPathing::CheckCastSphere(BSPathingLocation &aSphereCenter, float afRadius, unsigned char aucActorTraversalFlags, const NiPoint3 &aCastVector) {
  MemoryContext scope;
  BSPathingLocation goalLocation(aSphereCenter.Location + aCastVector, aSphereCenter);
  if (!CheckSphere(aSphereCenter, afRadius, aucActorTraversalFlags) || !Check(aSphereCenter, goalLocation, 0, 0))
    return false;
  NiPoint3 offset = (goalLocation.Location - aSphereCenter.Location).UnitCross(NiPoint3_UNIT_Z) * afRadius;
  BSPathingLocation startLeft(aSphereCenter.Location - offset, aSphereCenter);
  BSPathingLocation goalLeft(goalLocation.Location - offset, goalLocation);
  if (!Check(startLeft, goalLeft, 0, 0))
    return false;
  BSPathingLocation startRight(offset + aSphereCenter.Location, aSphereCenter);
  BSPathingLocation goalRight(NiPoint3(offset.x + goalLocation.Location.x, offset.y + goalLocation.Location.y, offset.z + goalLocation.Location.z), goalLocation);
  return Check(startRight, goalRight, 0, 0) && CheckSphere(goalLocation, afRadius, aucActorTraversalFlags);
}
}   // namespace f4m_14248f460
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
