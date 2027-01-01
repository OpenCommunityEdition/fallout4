#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <type_traits>

// @f4 0x1418ebaf0
// hknpShapeTagCodec::overrideInitialFilterData   hknpshapetagcodec.cpp:21
namespace f4m_1418ebb00 {
// src: PC_PDB_2019 0x1418ebb00

// hknpCollisionQueryType carries the collision query type enum used by
// Havok tag codecs.
class hknpCollisionQueryType
{
public:
    enum Enum
    {
        QI_QUERY = 0,
        QI_RAY,
        QI_SPHERE,
        QI_CAP,
        QI_BOX,
        QI_CONVEX,
        QI_TRIANGLE,
        QI_TRIANGLE_MESHER,
        QI_TRIANGLE_SOFTWARE,
        QI_TRIANGLE_HARDWARE,
        QI_NUM
    };
};

// Minimal stand-ins for the Havok types named in the signature.
class hknpBody;
class hknpShape;
struct hknpQueryFilterData;

class hknpShapeTagCodec
{
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType,
                                           const hknpBody* body,
                                           const hknpShape* rootShape,
                                           hknpQueryFilterData* filterDataOut) const;
};

// The body is empty: this codec does not override the initial filter data.
void hknpShapeTagCodec::overrideInitialFilterData(hknpCollisionQueryType::Enum queryType,
                                                  const hknpBody* body,
                                                  const hknpShape* rootShape,
                                                  hknpQueryFilterData* filterDataOut) const
{
}
}   // namespace f4m_1418ebb00
