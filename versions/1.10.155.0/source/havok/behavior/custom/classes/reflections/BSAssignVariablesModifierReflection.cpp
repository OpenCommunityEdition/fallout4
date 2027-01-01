#include "havok/behavior/custom/modifier/bsassignvariables/bsassignvariablesmodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass BSAssignVariablesModifierClass;

const hkClass &BSAssignVariablesModifier::staticClass() {
    return BSAssignVariablesModifierClass;
}
