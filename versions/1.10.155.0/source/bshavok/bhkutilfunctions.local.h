#pragma once
#include "bscore/bstscraphashmap.h"
#include "gamebryo/gamebryoenums.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/source/common/base/container/array/hkarray.h"

class NiAVObject;
class hkTransformf;
class hknpShape;
struct hkContainerHeapAllocator;
struct hknpBodyCinfo;
struct hknpShapeInstance;

namespace `anonymous-namespace' {

struct AVLevel {
    NiAVObject * pObj;  // 0x0
    unsigned int uiLevel;  // 0x8
};

class ScaleDynamicMassFunctor {
    ScaleDynamicMassFunctor(const `anonymous-namespace'::ScaleDynamicMassFunctor &);
public:
    ScaleDynamicMassFunctor(float);
    BSVisit::BSVisitControl operator()(NiAVObject *);
private:
    `anonymous-namespace'::ScaleDynamicMassFunctor & operator=(const `anonymous-namespace'::ScaleDynamicMassFunctor &);
    const float fScale;  // 0x0
};

struct MaterialData {
    MaterialData(const hknpBodyCinfo &);
    MaterialData();
    unsigned int FilterInfo;  // 0x0
    unsigned int MaterialCRC;  // 0x4
};

struct CombinedData {
    void AddShape(const hknpShape *, const hkTransformf &, unsigned int, `anonymous-namespace'::MaterialData);
    unsigned short GetMaterialIndex(const `anonymous-namespace'::MaterialData &);
    hkGeometry Geometry;  // 0x0
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> ConvexShapesA;  // 0x30
    BSTScrapHashMap<MaterialData, unsigned short> MaterialMap;  // 0x40
};

}  // namespace `anonymous-namespace'
