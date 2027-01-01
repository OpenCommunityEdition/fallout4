#pragma once
#include "havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h"
#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"
#include "havok/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"

struct hkGeometry;
struct hknpCompressedMeshShapeTreeDataRun;
template <class LOCAL_TYPE, class SHARED_TYPE, int LOCAL_BITS, int SHARED_BITS> struct hkcdStaticMeshTreeCommonConfig;

namespace {

struct InternalEdgeSortingStruct {
    bool operator<(const InternalEdgeSortingStruct &) const;
    unsigned int m_key;
    float m_cost;
};

struct CustomGeometryConverter : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::CustomGeometryConverter {
    CustomGeometryConverter(hknpShape::ConvexRadiusDisplayMode, float);
    virtual void appendCustomPrimitiveToGeometry(const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Decoder &, int, hkGeometry &) const;
protected:
    hknpShape::ConvexRadiusDisplayMode m_radiusMode;
    float m_defaultConvexRadius;
};

}  // namespace
