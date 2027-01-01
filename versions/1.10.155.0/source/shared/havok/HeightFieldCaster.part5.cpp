#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <new>
#include "BSTArray.h"
#include <windows.h>
#include <xmmintrin.h>
#include <string.h>
#include <stdint.h>
#include "TESForm.h"

// @f4 0x140060f20
// `anonymous namespace'::notImplementedClosestPoints   hknpcollisionquerydispatcher.inl:151
namespace f4m_140060f20 {
// src: PC_PDB_2019 0x140060f20
extern "C" void notImplementedClosestPoints_f()
{
}
}   // namespace f4m_140060f20

// @f4 0x140060f30
// `anonymous namespace'::nopClosestPoints   hknpcollisionquerydispatcher.inl:162
namespace f4m_140060f30 {
struct hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

void nopClosestPoints_f(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
}
}   // namespace f4m_140060f30

// @f4 0x140060f40
// `anonymous namespace'::notImplementedShapeCast   hknpcollisionquerydispatcher.inl:173
namespace f4m_140060f40 {
struct hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

void notImplementedShapeCast_f(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
}
}   // namespace f4m_140060f40

// @f4 0x140060f50
// `anonymous namespace'::nopShapeCast   hknpcollisionquerydispatcher.inl:184
namespace f4m_140060f50 {
struct hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

void nopShapeCast_f(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
}
}   // namespace f4m_140060f50
