#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/modifier/bsragdollcontactlistener/bsragdollcontactlistenermodifier.h"

extern hkClass BSRagdollContactListenerModifierClass;

const hkClass &BSRagdollContactListenerModifier::staticClass() {
    return BSRagdollContactListenerModifierClass;
}
