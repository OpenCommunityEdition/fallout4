#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/transitioneffect/generator/hkbgeneratortransitioneffect.h"

extern hkClass hkbGeneratorTransitionEffectClass;

const hkClass &hkbGeneratorTransitionEffect::staticClass() {
    return hkbGeneratorTransitionEffectClass;
}
