#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/modifier/bslookat/bslookatmodifierbonedata.h"

extern hkClass BSLookAtModifierBoneDataClass;

const hkClass &BSLookAtModifierBoneData::staticClass() {
    return BSLookAtModifierBoneDataClass;
}
