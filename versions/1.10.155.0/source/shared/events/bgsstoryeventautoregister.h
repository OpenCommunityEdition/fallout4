#pragma once
#include "bscore/bsassert.h"
#include "bscore/memorycontexttracker.h"
#include "shared/events/bgsstoryeventmanager.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\events\\BGSStoryEventAutoRegister.h"

// A static object of this class makes a kind of story event known when the program starts.
template <class T>
class BGSStoryEventAutoRegister {
public:
    BGSStoryEventAutoRegister(const char *apName, const char *apID, bool abImmediate) {
        AutoMemContext kcontext(MC_GAME_QUESTS, true, BS_FILE, 28);
        BSASSERT(29, T::uiIndex == -1, "Game event is being registered twice");
        T::CreateMembers();
        T::uiIndex = BGSStoryEventManager::QInstance().RegisterEvent(apName, apID, &T::MemberArray, abImmediate);
    }
};
