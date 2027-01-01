#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/bstevent.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

extern DEFAULT_OBJECT_DATA pDefaultObjectData[394];
namespace DefaultObjectsReadyEvent { namespace { BSTEventSource<Event> &QEventSource(); } }

namespace DefaultObjectsReadyEvent {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace DefaultObjectsReadyEvent

BGSDefaultObjectManager::~BGSDefaultObjectManager() {}

void BGSDefaultObjectManager::ClearAllData() {
    memset(pObjectArray, 0, 3152);
    memset(pObjectInitArray, 0, 394);
}

DEFAULT_OBJECT BGSDefaultObjectManager::GetDefaultObjectForUniqueID(unsigned int auiUniqueID) {
    unsigned int uiobject = 394;
    for (unsigned int i = 0; i < 394 && uiobject == 394; ++i) {
        if (pDefaultObjectData[i].uiUniqueID == auiUniqueID)
            uiobject = i;
    }
    return static_cast<DEFAULT_OBJECT>(uiobject);
}

const DEFAULT_OBJECT_DATA &BGSDefaultObjectManager::GetDefaultObjectData(unsigned int auiObject) {
    return pDefaultObjectData[auiObject];
}
