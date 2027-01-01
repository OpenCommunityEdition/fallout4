#include "havok/animation/animation/mapper/hkaskeletonmapperutils.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapperdata.h"

void hkaSkeletonMapperUtils::computeMappingTransform(hkaSkeletonMapperData::MappingType aeMappingType,
                                                     const hkQsTransformf *apQsTransformf, short asValue,
                                                     const hkQsTransformf *apQsTransformf2, short asValue2, hkQsTransformf &arQsTransformf,
                                                     float afValue, float afValue2) {
    computeMappingTransform(aeMappingType, apQsTransformf[asValue], apQsTransformf2[asValue2], arQsTransformf, afValue, afValue2);
}
