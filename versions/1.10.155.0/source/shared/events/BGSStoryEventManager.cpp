#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/events/bgsstoryeventmember.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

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

const BGSRegisteredStoryEvent *BGSStoryEventManager::GetEventData(unsigned int auiIndex) const {
    return &RegisteredEventArray[auiIndex];
}

const BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> *BGSStoryEventManager::GetEventMemberArray(unsigned int auiIndex) const {
    return RegisteredEventArray[auiIndex].QMemberArray();
}

unsigned int BGSStoryEventManager::AddEvent(unsigned int auiIndex, const void *apEvent) {
    AutoMemContext memContext(MC_GAME_QUESTS, true, __FILE__, __LINE__);
    EventArrayLock.Lock();
    unsigned int uiAssignNextID = EventArray[EventArray.Add(auiIndex, apEvent)].AssignNextID();
    EventArrayLock.Unlock();
    return uiAssignNextID;
}
