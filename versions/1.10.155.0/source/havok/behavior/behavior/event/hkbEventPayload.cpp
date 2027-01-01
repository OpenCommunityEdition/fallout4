#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/event/hkbeventpayload.h"

const hkClass *hkbStringEventPayload::getClassType() const {
    return &staticClass();
}
