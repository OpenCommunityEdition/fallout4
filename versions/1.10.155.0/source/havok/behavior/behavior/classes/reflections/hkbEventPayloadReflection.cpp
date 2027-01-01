#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/event/hkbeventpayload.h"

extern hkClass hkbEventPayloadClass;
extern hkClass hkbRealEventPayloadClass;
extern hkClass hkbIntEventPayloadClass;
extern hkClass hkbStringEventPayloadClass;
extern hkClass hkbNamedEventPayloadClass;
extern hkClass hkbNamedRealEventPayloadClass;
extern hkClass hkbNamedIntEventPayloadClass;
extern hkClass hkbNamedStringEventPayloadClass;
extern hkClass hkbEventPayloadListClass;

const hkClass &hkbEventPayload::staticClass() {
    return hkbEventPayloadClass;
}

const hkClass &hkbEventPayloadList::staticClass() {
    return hkbEventPayloadListClass;
}

const hkClass &hkbIntEventPayload::staticClass() {
    return hkbIntEventPayloadClass;
}

const hkClass &hkbNamedEventPayload::staticClass() {
    return hkbNamedEventPayloadClass;
}

const hkClass &hkbNamedIntEventPayload::staticClass() {
    return hkbNamedIntEventPayloadClass;
}

const hkClass &hkbNamedRealEventPayload::staticClass() {
    return hkbNamedRealEventPayloadClass;
}

const hkClass &hkbNamedStringEventPayload::staticClass() {
    return hkbNamedStringEventPayloadClass;
}

const hkClass &hkbRealEventPayload::staticClass() {
    return hkbRealEventPayloadClass;
}

const hkClass &hkbStringEventPayload::staticClass() {
    return hkbStringEventPayloadClass;
}
