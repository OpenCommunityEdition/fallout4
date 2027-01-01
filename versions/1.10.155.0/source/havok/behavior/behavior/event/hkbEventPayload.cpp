#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/event/hkbeventpayload.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkbEventPayloadList::~hkbEventPayloadList() {
    int numPayloads = m_payloads.getSize();
    for (int i = 0; i < numPayloads; ++i) {
        if (m_payloads[i])
            m_payloads[i]->removeReference();
    }
}

const hkClass *hkbStringEventPayload::getClassType() const {
    return &staticClass();
}
