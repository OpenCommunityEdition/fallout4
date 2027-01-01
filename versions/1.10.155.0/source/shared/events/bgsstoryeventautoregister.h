#pragma once
#include "bscore/memorycontexttracker.h"
#include "shared/events/bgsstoryeventmanager.h"

// A static object of this class makes a kind of story event known when the program starts.
template <class T>
class BGSStoryEventAutoRegister {
public:
    BGSStoryEventAutoRegister(const char *apName, const char *apID, bool abImmediate) {
        AutoMemContext kcontext(MC_GAME_QUESTS, false, __FILE__, __LINE__);
        T::CreateMembers();
        T::uiIndex = BGSStoryEventManager::QInstance().RegisterEvent(apName, apID, &T::MemberArray, abImmediate);
    }
};
