#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/events/bgsstoryeventmember.h"

BGSRegisteredStoryEvent::BGSRegisteredStoryEvent(const char *apName, unsigned int auiUniqueID, BSTArray<BGSStoryEventMember,
    BSTArrayHeapAllocator> *apMemberArray, bool abImmediate) : uiUniqueID(auiUniqueID), pMemberArray(apMemberArray),
    bImmediate(abImmediate) {
    Name.Set(apName, 0);
}

const char *BGSRegisteredStoryEvent::QName() const {
    return Name.QString();
}

BGSStoryEventManager::BGSStoryEventManager() {
    pInstance = this;
}
