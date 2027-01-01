#include "bshavok/bhkutilfunctions.local.h"
#include "havok/common/base/config/hkproductfeatures.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"

extern bool (*pfGetMaterialStairCallback)(unsigned int);

void hkProductFeatures::initialize() {}

namespace bhkUtilFunctions {

void SetCallbackIsStairs(bool (*apfFunction)(unsigned int)) {
    pfGetMaterialStairCallback = apfFunction;
}

bool GetMaterialIsStairs(unsigned int aeMat) {
    if (pfGetMaterialStairCallback)
        return pfGetMaterialStairCallback(aeMat);
    return false;
}

}  // namespace bhkUtilFunctions

namespace {

ScaleDynamicMassFunctor::ScaleDynamicMassFunctor(float afScale) : fScale(afScale) {}

MaterialData::MaterialData(const hknpBodyCinfo &arBodyCInfo) : FilterInfo(arBodyCInfo.m_collisionFilterInfo),
                           MaterialCRC(static_cast<unsigned int>(arBodyCInfo.m_shape->m_userData)) {}

}  // namespace
