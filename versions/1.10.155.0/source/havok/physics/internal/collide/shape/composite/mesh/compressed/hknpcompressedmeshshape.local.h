#pragma once
#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

struct hkGeometry;
struct hknpCompressedMeshShapeTreeDataRun;
template <class T, class U, int V, int W> struct hkcdStaticMeshTreeCommonConfig;

namespace `anonymous-namespace' {

struct InternalEdgeSortingStruct {
    bool operator<(const `anonymous-namespace'::InternalEdgeSortingStruct &) const;
    unsigned int m_key;  // 0x0
    float m_cost;  // 0x4
};

struct CustomGeometryConverter : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::CustomGeometryConverter {
    CustomGeometryConverter(hknpShape::ConvexRadiusDisplayMode, float);
    virtual void appendCustomPrimitiveToGeometry(const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Decoder &, int, hkGeometry &) const;
protected:
    hknpShape::ConvexRadiusDisplayMode m_radiusMode;  // 0x8
    float m_defaultConvexRadius;  // 0xc
};

}  // namespace `anonymous-namespace'
