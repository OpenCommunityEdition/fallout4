#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/havokenums.h"
#include "havok/source/cloth/cloth/action/hclaction.h"

hclAction::hclAction() {}

hclActionSpuDispatchId hclAction::getSpuDispatchId() const {
    return HCL_SPU_ACTION_NOT_IMPLEMENTED;
}

hkBool hclAction::isActive() const {
    return hkBool(true);
}
