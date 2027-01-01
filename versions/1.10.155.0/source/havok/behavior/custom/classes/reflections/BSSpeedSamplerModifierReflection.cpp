#include "havok/behavior/custom/modifier/bsspeedsampler/bsspeedsamplermodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass BSSpeedSamplerModifierClass;

const hkClass &BSSpeedSamplerModifier::staticClass() {
    return BSSpeedSamplerModifierClass;
}
