#include "havok/behavior/custom/modifier/bsmodifyonce/bsmodifyoncemodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"

extern const hkClass BSModifyOnceModifierClass;

const hkClass &BSModifyOnceModifier::staticClass() {
    return BSModifyOnceModifierClass;
}
