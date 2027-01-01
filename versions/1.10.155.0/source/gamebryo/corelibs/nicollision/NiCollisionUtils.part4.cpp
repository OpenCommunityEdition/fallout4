#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"

// @f4 0x141be1350
// NiCollisionUtils::BoundingVolumeFindIntersect   nicollisionutils.cpp:84
namespace f4m_141be1360 {
struct NiBound {
    NiPoint3 center;
    float radius;
};
struct NiBoundingVolume;
struct NiCollisionData {
    char collisionState[0x24];
    NiPoint3 worldVelocity;
    char boundsState[8];
    NiBoundingVolume* modelVolume;
    NiBoundingVolume* worldVolume;
};
struct NiAVObject {
    char transformState[0xb0];
    NiBound worldBound;
    char sceneState[0x40];
    NiCollisionData* collision;
};

extern NiBoundingVolume* NiBoundingVolume_ConvertToSphereBV_Fast(const NiBound&);
extern bool NiBoundingVolume_FindIntersect(float, const NiBoundingVolume&, const NiPoint3&,
                          const NiBoundingVolume&, const NiPoint3&, float&, NiPoint3&,
                          bool, NiPoint3&, NiPoint3&);
extern bool NiBound_FindIntersect(float, const NiBound&, const NiPoint3&,
                          const NiBound&, const NiPoint3&, float&, NiPoint3&,
                          bool, NiPoint3&, NiPoint3&);

bool NiCollisionUtils_BoundingVolumeFindIntersect(float maxTime, NiAVObject* first, NiAVObject* second,
                   float& contactTime, NiPoint3& point, bool wantNormals,
                   NiPoint3& firstNormal, NiPoint3& secondNormal) {
    NiCollisionData* a = first->collision;
    NiCollisionData* b = second->collision;
    if (!a || !b)
        return false;
    if (a->modelVolume) {
        if (b->modelVolume) {
            const NiBoundingVolume* volumeA = a->worldVolume;
            const NiBoundingVolume* volumeB = b->worldVolume;
            return NiBoundingVolume_FindIntersect(maxTime, *volumeA, a->worldVelocity, *volumeB, b->worldVelocity,
                                contactTime, point, wantNormals, firstNormal, secondNormal);
        }
        const NiBoundingVolume* volumeA = a->worldVolume;
        return NiBoundingVolume_FindIntersect(maxTime, *volumeA, a->worldVelocity, *NiBoundingVolume_ConvertToSphereBV_Fast(second->worldBound), b->worldVelocity,
                                contactTime, point, wantNormals, firstNormal, secondNormal);
    }
    if (b->modelVolume) {
        const NiBoundingVolume* volumeB = b->worldVolume;
        return NiBoundingVolume_FindIntersect(maxTime, *NiBoundingVolume_ConvertToSphereBV_Fast(first->worldBound), a->worldVelocity, *volumeB, b->worldVelocity,
                                contactTime, point, wantNormals, firstNormal, secondNormal);
    }
    return NiBound_FindIntersect(maxTime, first->worldBound, a->worldVelocity,
                        second->worldBound, b->worldVelocity,
                        contactTime, point, wantNormals, firstNormal, secondNormal);
}
}   // namespace f4m_141be1360
