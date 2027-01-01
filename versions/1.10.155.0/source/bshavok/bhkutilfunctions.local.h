#pragma once
#include "bscore/bstscraphashmap.h"
#include "gamebryo/gamebryoenums.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/types/geometry/hkgeometry.h"

class NiAVObject;
class hkTransformf;
class hknpShape;
struct hkContainerHeapAllocator;
struct hknpBodyCinfo;
struct hknpShapeInstance;

namespace {

struct AVLevel {
    NiAVObject *pObj;
    unsigned int uiLevel;
};

class ScaleDynamicMassFunctor {
    ScaleDynamicMassFunctor(const ScaleDynamicMassFunctor &);
public:
    ScaleDynamicMassFunctor(float);
    BSVisit::BSVisitControl operator()(NiAVObject *);
private:
    ScaleDynamicMassFunctor &operator=(const ScaleDynamicMassFunctor &);
    const float fScale;
};

struct MaterialData {
    MaterialData(const hknpBodyCinfo &);
    MaterialData();
    unsigned int FilterInfo;
    unsigned int MaterialCRC;
};

struct CombinedData {
    void AddShape(const hknpShape *, const hkTransformf &, unsigned int, MaterialData);
    unsigned short GetMaterialIndex(const MaterialData &);
    hkGeometry Geometry;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> ConvexShapesA;
    BSTScrapHashMap<MaterialData, unsigned short> MaterialMap;
};

}  // namespace
