#pragma once
#include "bshavok/bhkallocator.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"

class hkRotationf;
class hkTransformf;
class hknpAllHitsCollector;
class hknpClosestHitCollector;
class hknpShape;
struct hknpClosestPointsQuery;
struct hknpCollisionResult;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
template <class T> class hkLocalArray;

enum bhkCollisionQueryType {
    QT_RAYCAST,
    QT_SHAPECAST,
    QT_CLOSEST_POINTS,
    QT_INVALID = 7,
    QT_MAX = 7,
};

struct bhkCollisionQueryResultHandle {
    bhkCollisionQueryResultHandle(unsigned __int64 aullData, bhkCollisionQueryType aeType);
    bhkCollisionQueryResultHandle() : ullData(0xFFFFFFFFFFFFFFFF) {}
    unsigned __int64 GetHandleID() const { return ullData & 0x1FFFFFFFFFFFFFFF; }
    bool IsValid() const { return ullData != 0xFFFFFFFFFFFFFFFF; }
    bhkCollisionQueryType GetQueryType() const { return static_cast<bhkCollisionQueryType>(ullData >> 61); }
    void Invalidate() { ullData = 0xFFFFFFFFFFFFFFFF; }
    static unsigned __int64 QInvalidHandle() { return 0xFFFFFFFFFFFFFFFF; }
private:
    static const unsigned __int64 ullInvalidHandleSC;
    static const unsigned __int64 ullQueryTypeMaskSC;
    static const unsigned int uiQueryTypeShiftSC;
    unsigned __int64 ullData;
};

namespace bhkCollisionQuery {

enum ResultsState {
    RS_INVALID,
    RS_READY,
    RS_PENDING,
    RS_EXPIRED,
};

}  // namespace bhkCollisionQuery

class bhkCollisionQueryRequest {
public:
    enum CollectorType {
        CT_NONE,
        CT_ALL,
        CT_CLOSEST,
        CT_INVALID = 7,
        CT_MAX = 7,
    };
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    bhkCollisionQueryRequest(const hkVector4f &arCapsuleVertex1, const hkVector4f &arCapsuleVertex2, float afRadius, unsigned int auiFilter, unsigned char aucResultCount);
    bhkCollisionQueryRequest(const hkVector4f &arTranslWS, float afRadius, unsigned int auiFilter, unsigned char aucResultCount);
    bhkCollisionQueryRequest(const hknpClosestPointsQuery &arQuery, const hkTransformf &arShapeRotation, unsigned char aucResultCount);
    bhkCollisionQueryRequest(const hknpShapeCastQuery &arQuery, const hkRotationf &arShapeRotation, unsigned char aucResultCount);
    bhkCollisionQueryRequest(const hknpRayCastQuery &arQuery, unsigned char aucResultCount);
    bhkCollisionQueryRequest();
    ~bhkCollisionQueryRequest() {}
    bhkCollisionQueryType GetQueryType() const { return static_cast<bhkCollisionQueryType>(uiFlags & 7); }
    bool GetAllowMultipleHitPerCollidable() const;
    void SetAllowMultipleHitPerCollidable(bool);
    bool GetStopOnFirstHit() const;
    void SetStopOnFirstHit(bool abStopOnFirstHit) {
        uiFlags &= ~0x80;
        if (abStopOnFirstHit)
            uiFlags |= 0x80;
    }
    unsigned int GetResultCount() const;
    void SetResultCount(unsigned char aucResultCount) {
        uiFlags &= ~0xFF00;
        uiFlags |= aucResultCount << 8;
    }
    unsigned __int64 QCustomCollideLayers() const { return CustomCollideLayers; }
    void SetCustomCollideLayers(unsigned __int64 aCustomCollideLayers) { CustomCollideLayers = aCustomCollideLayers; }
    bool UsesCustomCollideLayers() const { return CustomCollideLayers != 0; }
    void Cancel();
    const hkVector4f &QFrom() const { return From; }
    const hkVector4f &QTo() const { return To; }
    unsigned int QFilter() const { return uiFilter; }
private:
    bool InitializeCommand(hknpClosestPointsQuery &arQuery, hkTransformf &arQueryShapeTransform, hkLocalArray<const hknpShape *> &arLocalQueryObjectA) const;
    bool InitializeCommand(hknpShapeCastQuery &arQuery, hkRotationf &arQueryShapeOrientation) const;
    bool InitializeCommand(hknpRayCastQuery &arQuery) const;
    unsigned int QResultIndex() const { return uiResultIdx; }
    void SetResultIndex(unsigned int auiIndex) { uiResultIdx = auiIndex; }
    void SetQueryType(bhkCollisionQueryType aeQueryType) {
        uiFlags &= ~0x7;
        uiFlags |= aeQueryType;
    }
    void SetCollectorType(CollectorType);
    bool GetUseLocalQueryObject() const { return (uiFlags & 0x10000) != 0; }
    void SetUseLocalQueryObject(bool abLocalQuery) {
        uiFlags &= ~0x10000;
        if (abLocalQuery)
            uiFlags |= 0x10000;
    }
    static const unsigned int uiCollectorMaskSC;
    static const unsigned int uiQueryMaskSC;
    static const unsigned int uiStopOnFirstHitSC;
    static const unsigned int uiMultipleHitPerCollidableSC;
    static const unsigned int uiResultCountMaskSC;
    static const unsigned int uiLocalWorldObjectMaskSC;
    static const unsigned int uiResultShiftSC;
    static const unsigned int uiCollectorShiftSC;
    hkVector4f From;
    hkVector4f To;
    hkVector4f Vec;
    unsigned __int64 CustomCollideLayers;
    hkRefPtr<const hknpShape> spShape;
    unsigned int uiFilter;
    unsigned int uiFlags;
    unsigned int uiResultIdx;
};

struct bhkCollisionQueryResult {
    bhkCollisionQueryResult() : pCollisionResultA(0), uiResultSize(0), eQueryType(QT_INVALID) {}
    bool HasHit() const;
    unsigned int GetHitCount() const;
    bool FillCollector(hknpClosestHitCollector &arHitCollector) const;
    bool FillCollector(hknpAllHitsCollector &arHitCollector) const;
    const hknpCollisionResult *pCollisionResultA;
    unsigned int uiResultSize;
    bhkCollisionQueryType eQueryType;
};
