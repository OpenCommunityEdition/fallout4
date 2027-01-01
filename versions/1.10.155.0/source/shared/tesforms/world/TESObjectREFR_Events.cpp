#include "bssystem/bsstorage.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

namespace REFREventCallbacks {

IEventCallback::~IEventCallback() {}

bool IEventCallback::Load(const BSStorage &arStorage) {
    return true;
}

IEventCallbackFactory::~IEventCallbackFactory() {}

}  // namespace REFREventCallbacks
