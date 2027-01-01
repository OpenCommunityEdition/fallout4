#include "shared/havok/teshavokutilities.local.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"

namespace TESHavokUtilities {

float GetMaterialBuoyancy(unsigned int aeMaterial) {
    BGSMaterialType *pMaterialFromID = BGSMaterialType::GetMaterialFromID(aeMaterial);
    if (pMaterialFromID)
        return pMaterialFromID->QBuoyancy();
    return 0.0f;
}

}  // namespace TESHavokUtilities

MotionTypeCounts::MotionTypeCounts() : uiDynamic(0), uiKeyframed(0), uiFixed(0) {}
