#include "f4_common.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <float.h>

// @f4 0x140794ab0
// BSTArray<BSPathingGoal,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140794ac0 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;

class BSPathingLocation;
extern void BSPathingLocation_ctor(BSPathingLocation*);
class BSPathingLocation {
    NiPoint3 Location;
    const void* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
public:
    unsigned char uiClientData;
};
class BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
public:
    BSPathingGoal() : TargetPoint(NiPoint3_ZERO), fTargetAngleTolerance(FLT_MAX) {
        BSPathingLocation_ctor(&Location);
        fZDelta = FLT_MAX;
        fGoalRadius = FLT_MAX;
        fNormalizedSpeedAtGoal = 0.0f;
        Location.uiClientData = 0;
    }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned, unsigned);
};
template<>
// src: PC_PDB_2019 0x140794ac0
void BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    BSPathingGoal* next = static_cast<BSPathingGoal*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSPathingGoal;
}
}   // namespace f4m_140794ac0
