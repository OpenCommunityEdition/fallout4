#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"

extern hkClass hclSimClothDataClass;
extern hkClass hclSimClothDataLandscapeCollisionDataClass;
extern hkClass hclSimClothDataOverridableSimulationInfoClass;
extern hkClass hclSimClothDataParticleDataClass;
extern hkClass hclSimClothDataCollidableTransformMapClass;
extern hkClass hclSimClothDataCollidablePinchingDataClass;
extern hkClass hclSimClothDataTransferMotionDataClass;

const hkClass &hclSimClothData::LandscapeCollisionData::staticClass() {
    return hclSimClothDataLandscapeCollisionDataClass;
}

const hkClass &hclSimClothData::OverridableSimulationInfo::staticClass() {
    return hclSimClothDataOverridableSimulationInfoClass;
}

const hkClass &hclSimClothData::ParticleData::staticClass() {
    return hclSimClothDataParticleDataClass;
}

const hkClass &hclSimClothData::CollidableTransformMap::staticClass() {
    return hclSimClothDataCollidableTransformMapClass;
}

const hkClass &hclSimClothData::CollidablePinchingData::staticClass() {
    return hclSimClothDataCollidablePinchingDataClass;
}

const hkClass &hclSimClothData::TransferMotionData::staticClass() {
    return hclSimClothDataTransferMotionDataClass;
}

const hkClass &hclSimClothData::staticClass() {
    return hclSimClothDataClass;
}
