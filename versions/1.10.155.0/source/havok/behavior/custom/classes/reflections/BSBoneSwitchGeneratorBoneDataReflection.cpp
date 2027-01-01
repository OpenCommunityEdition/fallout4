#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/generator/bsboneswitch/bsboneswitchgeneratorbonedata.h"

extern hkClass BSBoneSwitchGeneratorBoneDataClass;

const hkClass &BSBoneSwitchGeneratorBoneData::staticClass() {
    return BSBoneSwitchGeneratorBoneDataClass;
}
