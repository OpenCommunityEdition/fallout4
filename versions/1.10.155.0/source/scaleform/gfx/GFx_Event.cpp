#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "scaleform/gfx/gfx_event.h"
#include "scaleform/gfx/gfx_input.h"

namespace Scaleform { namespace GFx {

void KeyboardState::KeyQueue::ResetState() {
    PutIdx = 0;
    GetIdx = 0;
    Count = 0;
    memset(this, 0, 1600);
}

void KeyboardState::SetKeyToggled(int aiValue, bool abValue) {
    switch (aiValue) {
    case 145:
        Toggled[2] = abValue;
        break;
    case 144:
        Toggled[0] = abValue;
        break;
    case 20:
        Toggled[1] = abValue;
        break;
    }
}

bool KeyboardState::GetQueueEntry(short *apValue, unsigned char *apValue2, unsigned long *apValue3, Event::EventType *apEventType,
                                  KeyModifiers *apKeyModifiers) {
    return KeyQueue.Get(apValue, apValue2, apValue3, apEventType, apKeyModifiers);
}

void KeyboardState::NotifyListeners(InteractiveObject *apInteractiveObject, const EventId &arEventId, int aiValue) const {
    if (pListener) {
        if (arEventId.Id == 64)
            pListener->OnKeyDown(apInteractiveObject, arEventId, aiValue);
        else if (arEventId.Id == 128)
            pListener->OnKeyUp(apInteractiveObject, arEventId, aiValue);
    }
}

void KeyboardState::UpdateListeners(const EventId &arEventId) {
    if (pListener)
        pListener->Update(arEventId);
}

void KeyboardState::CleanupListener() {
    pListener = 0;
}

void KeyboardState::SetListener(KeyboardState::IListener *apIListener) {
    pListener = apIListener;
}

}}  // namespace Scaleform::GFx
