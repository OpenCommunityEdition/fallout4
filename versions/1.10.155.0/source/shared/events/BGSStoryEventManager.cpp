#include "bscore/bsspinlock.h"
#include "bscore/bsthashmap.h"
#include "shared/events/bgsstoryeventmanager.h"

const char *BGSRegisteredStoryEvent::QName() const {
    return Name.QString();
}

BGSStoryEventManager::BGSStoryEventManager() {
    pInstance = this;
}
