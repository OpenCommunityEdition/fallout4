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

const DEFAULT_OBJECT_DATA &BGSDefaultObjectManager::GetDefaultObjectData(unsigned int auiObject) {
    return pDefaultObjectData[auiObject];
}
