#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "shared/events/bgsstoryevent.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/events/bgsstoryeventmember.h"
#include "shared/radiant_story/bgsstoryteller.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\Events\\BGSStoryEventManager.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

BGSRegisteredStoryEvent::BGSRegisteredStoryEvent(const char *apName, unsigned int auiUniqueID, BSTArray<BGSStoryEventMember,
    BSTArrayHeapAllocator> *apMemberArray, bool abImmediate) : uiUniqueID(auiUniqueID), pMemberArray(apMemberArray),
    bImmediate(abImmediate) {
    Name.Set(apName, 0);
}

const char *BGSRegisteredStoryEvent::QName() const {
    return Name.QString();
}

const BGSStoryEventMember *BGSRegisteredStoryEvent::GetMemberByID(unsigned int auiMemberID) const {
    BSTArray<BGSStoryEventMember> *array = pMemberArray;
    if (array) {
        unsigned int i = array->QSize();
        unsigned int index = 0;
        if (i) {
            BGSStoryEventMember *entry = &array->GetFirst();
            do {
                if (entry->QUniqueID() == auiMemberID)
                    return entry;
                ++index;
                ++entry;
            } while (index < i);
        }
    }
    return 0;
}

BGSStoryEventManager::BGSStoryEventManager() {
    pInstance = this;
}

const BGSRegisteredStoryEvent *BGSStoryEventManager::GetEventData(unsigned int auiIndex) const {
    return &RegisteredEventArray[auiIndex];
}

unsigned int BGSStoryEventManager::GetEventMemberIndex(unsigned int auiEventIndex, unsigned int auiMemberUniqueID) const {
    unsigned int uidataindex = -1;
    const BSTArray<BGSStoryEventMember> *arr = (&RegisteredEventArray.GetFirst())[auiEventIndex].QMemberArray();
    for (unsigned int i = 0; i < arr->QSize(); ++i) {
        if (uidataindex != -1)
            break;
        if ((&arr->GetFirst())[i].QUniqueID() == auiMemberUniqueID)
            uidataindex = i;
    }
    return uidataindex;
}

const BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> *BGSStoryEventManager::GetEventMemberArray(unsigned int auiIndex) const {
    return RegisteredEventArray[auiIndex].QMemberArray();
}

unsigned int BGSStoryEventManager::AddEvent(unsigned int auiIndex, const void *apEvent) {
    AutoMemContext memContext(MC_GAME_QUESTS, true, BS_FILE, 175);
    EventArrayLock.Lock();
    unsigned int uiAssignNextID = EventArray[EventArray.Add(auiIndex, apEvent)].AssignNextID();
    EventArrayLock.Unlock();
    return uiAssignNextID;
}

void BGSStoryEventManager::ProcessEvents() {
    AutoMemContext tempMemContext(MC_GAME_QUESTS, true, BS_FILE, 192);
    if (EventArray.QSize()) {
        EventArrayLock.Lock();
        for (unsigned int i = 0; i < EventArray.QSize(); ++i)
            BGSStoryTeller::QInstance().AddStoryEvent((&EventArray.GetFirst())[i]);
        EventArray.Clear(true);
        EventArrayLock.Unlock();
    }
}
