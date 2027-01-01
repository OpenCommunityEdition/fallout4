#include "bscore/bstevent.h"
#include "bsmain/bsavobjectevent.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

namespace { extern BSTEventSource<BSAVObjectEvent> AVObjectEventSource; }

namespace BSAVObjectEventSource {

void Broadcast(const NiPointer<NiAVObject> &arspObject, BSAVObjectEvent::EVENT_TYPE aeType, void *apPayload) {
    BSAVObjectEvent kAVObjectEvent(arspObject, aeType, apPayload);
    AVObjectEventSource.Notify(kAVObjectEvent);
}

BSTEventSource<BSAVObjectEvent> &QEventSource() {
    return AVObjectEventSource;
}

}  // namespace BSAVObjectEventSource
