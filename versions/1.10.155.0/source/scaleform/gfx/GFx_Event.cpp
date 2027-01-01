#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "scaleform/gfx/gfx_event.h"
#include "scaleform/gfx/gfx_input.h"
#include "scaleform/kernel/sf_keycodes.h"
#include "sdk/zlib/zlib127/inftrees.h"

namespace Scaleform { namespace GFx {

void KeyboardState::KeyQueue::ResetState() {
    PutIdx = 0;
    GetIdx = 0;
    Count = 0;
    memset(this, 0, 1600);
}

}}  // namespace Scaleform::GFx

bool Scaleform::GFx::KeyboardState::IsKeyDown(int code) const {
    if (code < 0 || code >= 229)
        return false;
    int byteIndex = code >> 3;
    int bitIndex = code - (byteIndex << 3);
    unsigned char mask = 1 << bitIndex;
    return Keymap[byteIndex] & mask ? true : false;
}

bool Scaleform::GFx::KeyboardState::IsKeyToggled(int id) const {
    switch (id) {
    case 20:
        return Toggled[1];
    case 144:
        return Toggled[0];
    case 145:
        return Toggled[2];
    default:
        return false;
    }
}

Scaleform::KeyModifiers Scaleform::GFx::KeyboardState::GetKeyModifiers() const {
    KeyModifiers mods;
    if (Keymap[2] & 4)
        mods.States |= 4;
    else
        mods.States &= ~0x4;
    if (Keymap[2] & 2)
        mods.States |= 2;
    else
        mods.States &= ~0x2;
    if (Keymap[2] & 1)
        mods.States |= 1;
    else
        mods.States &= ~0x1;
    if (Toggled[0])
        mods.States |= 0x10;
    else
        mods.States &= ~0x10;
    if (Toggled[1])
        mods.States |= 8;
    else
        mods.States &= ~0x8;
    if (Toggled[2])
        mods.States |= 0x20;
    else
        mods.States &= ~0x20;
    return mods;
}

namespace Scaleform { namespace GFx {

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

}}  // namespace Scaleform::GFx

void Scaleform::GFx::KeyboardState::SetKeyDown(int key, unsigned char character, Scaleform::KeyModifiers modifiers, bool down) {
    if (static_cast<unsigned int>(key) > 228)
        return;
    int byteIndex = key >> 3;
    Keymap[byteIndex] |= static_cast<unsigned char>(1 << key - (byteIndex << 3));
    if (down)
        KeyQueue.Put(key, character, 0, Event::KeyDown, modifiers);
}

void Scaleform::GFx::KeyboardState::SetKeyUp(int key, unsigned char charCode, Scaleform::KeyModifiers modifiers, bool queueEvent) {
    if (static_cast<unsigned int>(key) <= 228) {
        int byteIndex = key >> 3;
        unsigned char bitMask = ~(1 << key - byteIndex * 8);
        Keymap[byteIndex] &= bitMask;
        if (queueEvent)
            KeyQueue.Put(key, charCode, 0, Event::KeyUp, modifiers);
    }
}

namespace Scaleform { namespace GFx {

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
