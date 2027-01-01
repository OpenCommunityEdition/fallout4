#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkrefptr.h"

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
    bhkCollisionQueryResultHandle();
    unsigned __int64 GetHandleID() const;
    bool IsValid() const;
    bhkCollisionQueryType GetQueryType() const;
    void Invalidate();
    static unsigned __int64 QInvalidHandle();
private:
    static const unsigned __int64 ullInvalidHandleSC;
    static const unsigned __int64 ullQueryTypeMaskSC;
    static const unsigned int uiQueryTypeShiftSC;
    unsigned __int64 ullData;  // 0x0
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *);
    bhkCollisionQueryRequest(const hkVector4f & arCapsuleVertex1, const hkVector4f & arCapsuleVertex2, float afRadius, unsigned int auiFilter, unsigned char aucResultCount);
    bhkCollisionQueryRequest(const hkVector4f & arTranslWS, float afRadius, unsigned int auiFilter, unsigned char aucResultCount);
    bhkCollisionQueryRequest(const hknpClosestPointsQuery & arQuery, const hkTransformf & arShapeRotation, unsigned char aucResultCount);
    bhkCollisionQueryRequest(const hknpShapeCastQuery & arQuery, const hkRotationf & arShapeRotation, unsigned char aucResultCount);
    bhkCollisionQueryRequest(const hknpRayCastQuery & arQuery, unsigned char aucResultCount);
    bhkCollisionQueryRequest();
    ~bhkCollisionQueryRequest();
    bhkCollisionQueryType GetQueryType() const;
    bool GetAllowMultipleHitPerCollidable() const;
    void SetAllowMultipleHitPerCollidable(bool);
    bool GetStopOnFirstHit() const;
    void SetStopOnFirstHit(bool abStopOnFirstHit);
    unsigned int GetResultCount() const;
    void SetResultCount(unsigned char aucResultCount);
    unsigned __int64 QCustomCollideLayers() const;
    void SetCustomCollideLayers(unsigned __int64 aCustomCollideLayers);
    bool UsesCustomCollideLayers() const;
    void Cancel();
    const hkVector4f & QFrom() const;
    const hkVector4f & QTo() const;
    unsigned int QFilter() const;
private:
    bool InitializeCommand(hknpClosestPointsQuery & arQuery, hkTransformf & arQueryShapeTransform, hkLocalArray<const hknpShape *> & arLocalQueryObjectA) const;
    bool InitializeCommand(hknpShapeCastQuery & arQuery, hkRotationf & arQueryShapeOrientation) const;
    bool InitializeCommand(hknpRayCastQuery & arQuery) const;
    unsigned int QResultIndex() const;
    void SetResultIndex(unsigned int auiIndex);
    void SetQueryType(bhkCollisionQueryType aeQueryType);
    void SetCollectorType(bhkCollisionQueryRequest::CollectorType);
    bool GetUseLocalQueryObject() const;
    void SetUseLocalQueryObject(bool abLocalQuery);
    static const unsigned int uiCollectorMaskSC;
    static const unsigned int uiQueryMaskSC;
    static const unsigned int uiStopOnFirstHitSC;
    static const unsigned int uiMultipleHitPerCollidableSC;
    static const unsigned int uiResultCountMaskSC;
    static const unsigned int uiLocalWorldObjectMaskSC;
    static const unsigned int uiResultShiftSC;
    static const unsigned int uiCollectorShiftSC;
    hkVector4f From;  // 0x0
    hkVector4f To;  // 0x10
    hkVector4f Vec;  // 0x20
    unsigned __int64 CustomCollideLayers;  // 0x30
    hkRefPtr<const hknpShape> spShape;  // 0x38
    unsigned int uiFilter;  // 0x40
    unsigned int uiFlags;  // 0x44
    unsigned int uiResultIdx;  // 0x48
};

struct bhkCollisionQueryResult {
    bhkCollisionQueryResult();
    bool HasHit() const;
    unsigned int GetHitCount() const;
    bool FillCollector(hknpClosestHitCollector & arHitCollector) const;
    bool FillCollector(hknpAllHitsCollector & arHitCollector) const;
    const hknpCollisionResult * pCollisionResultA;  // 0x0
    unsigned int uiResultSize;  // 0x8
    bhkCollisionQueryType eQueryType;  // 0xc
};
