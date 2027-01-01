#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/event/hkbeventpayload.h"

extern hkClass hkbEventPayloadClass;
extern hkClass hkbRealEventPayloadClass;
extern hkClass hkbIntEventPayloadClass;

const hkClass &hkbEventPayload::staticClass() {
    return hkbEventPayloadClass;
}

const hkClass &hkbIntEventPayload::staticClass() {
    return hkbIntEventPayloadClass;
}

const hkClass &hkbRealEventPayload::staticClass() {
    return hkbRealEventPayloadClass;
}
