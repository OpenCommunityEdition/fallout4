#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"

extern hkClass hkbTransitionEffectClass;

const hkClass &hkbTransitionEffect::staticClass() {
    return hkbTransitionEffectClass;
}
