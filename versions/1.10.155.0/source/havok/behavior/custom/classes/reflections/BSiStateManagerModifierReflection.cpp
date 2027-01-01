#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/modifier/bsistatemanager/bsistatemanagermodifier.h"

extern hkClass BSIStateManagerModifierClass;
extern hkClass BSIStateManagerModifierBSiStateDataClass;
extern hkClass BSIStateManagerModifierBSIStateManagerStateListenerClass;

const hkClass &BSIStateManagerModifier::BSiStateData::staticClass() {
    return BSIStateManagerModifierBSiStateDataClass;
}

const hkClass &BSIStateManagerModifier::BSIStateManagerStateListener::staticClass() {
    return BSIStateManagerModifierBSIStateManagerStateListenerClass;
}

const hkClass &BSIStateManagerModifier::staticClass() {
    return BSIStateManagerModifierClass;
}
