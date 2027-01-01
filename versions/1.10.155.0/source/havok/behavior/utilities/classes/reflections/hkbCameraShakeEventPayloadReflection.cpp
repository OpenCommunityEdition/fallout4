#include "havok/behavior/utilities/payload/camerashake/hkbcamerashakeeventpayload.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbCameraShakeEventPayloadClass;

const hkClass &hkbCameraShakeEventPayload::staticClass() {
    return hkbCameraShakeEventPayloadClass;
}
