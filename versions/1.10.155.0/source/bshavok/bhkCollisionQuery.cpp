#include <xmmintrin.h>
#include "bscore/bsreadwritelock.h"
#include "bshavok/bhkcollisionquery.h"
#include "bsmain/xinisetting.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/geometry/internal/types/hkcdray.h"
#include "havok/source/physics/physics/collide/query/collector/hknpallhitscollector.h"
#include "havok/source/physics/physics/collide/query/collector/hknpclosesthitcollector.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/hknptypes.h"

namespace {

BSReadWriteLock RequestBufferALock;
SettingT<INISettingCollection> bForceToPPU("bForceToPPU:CollisionQuery", true);
SettingT<INISettingCollection> bDrawVDBRaycastResults("bDrawVDBRaycastResults:CollisionQuery", true);
SettingT<INISettingCollection> bDrawVDBContactResults("bDrawVDBContactResults:CollisionQuery", false);
SettingT<INISettingCollection> bDrawVDBClosestResults("bDrawVDBClosestResults:CollisionQuery", false);

}  // namespace

bhkCollisionQueryRequest::bhkCollisionQueryRequest(const hknpShapeCastQuery &arQuery, const hkRotationf &arShapeRotation,
    unsigned char aucResultCount) : From(arQuery.m_ray.m_origin.m_quad), CustomCollideLayers(0), spShape(arQuery.m_shape.val()),
    uiFilter(arQuery.m_filterData.m_collisionFilterInfo.val()), uiFlags(0), uiResultIdx(0xFFFFFFFF) {
    arQuery.m_ray.getEndPoint(To);
    uiFlags = 1;
    uiFlags &= ~0xFF00;
    uiFlags |= aucResultCount << 8;
    hkQuaternionf rot;
    rot.set(arShapeRotation);
    Vec.m_quad = rot.m_vec.m_quad;
}

bool bhkCollisionQueryResult::HasHit() const {
    bool bfoundHit = false;
    if (uiResultSize && pCollisionResultA) {
        for (unsigned int ui = 0; ui < uiResultSize && !bfoundHit; ++ui)
            bfoundHit = pCollisionResultA[ui].m_queryType != 0;
    }
    return bfoundHit;
}

unsigned int bhkCollisionQueryResult::GetHitCount() const {
    unsigned int uihitCount = 0;
    unsigned int count = uiResultSize;
    if (!count)
        return uihitCount;
    const hknpCollisionResult *item = pCollisionResultA;
    if (!item)
        return uihitCount;
    for (unsigned int i = 0; i < count; ++i) {
        if (item->m_queryType)
            ++uihitCount;
        item = &item[1];
    }
    return uihitCount;
}

bool bhkCollisionQueryResult::FillCollector(hknpClosestHitCollector &arHitCollector) const {
    if (pCollisionResultA) {
        unsigned int uihitCount = 0;
        const hknpCollisionResult *pResult = pCollisionResultA;
        unsigned __int64 i = uiResultSize;
        if (uiResultSize) {
            do {
                if (pResult->m_queryType)
                    ++uihitCount;
                ++pResult;
            } while (--i);
        }
        if (uihitCount)
            arHitCollector.addHit(*pCollisionResultA);
        return true;
    }
    return false;
}

bool bhkCollisionQueryResult::FillCollector(hknpAllHitsCollector &arHitCollector) const {
    bool bResult = false;
    if (pCollisionResultA) {
        unsigned int uihitCount = 0;
        if (uiResultSize) {
            for (unsigned int i = 0; i < uiResultSize; ++i) {
                if (pCollisionResultA[i].m_queryType)
                    ++uihitCount;
            }
        }
        for (unsigned int j = 0; j < uihitCount; ++j)
            arHitCollector.addHit(pCollisionResultA[j]);
        bResult = true;
    }
    return bResult;
}
