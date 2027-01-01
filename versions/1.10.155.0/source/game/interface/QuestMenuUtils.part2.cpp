#include "f4_common.h"
#include <string.h>

// @f4 0x140c4b7f0
// QuestMenuUtils::IsValidForJournal   questmenuutils.cpp:32
namespace f4m_140c4b800 {
struct RaceData {
    uint8_t unk00[0xf7];
    uint8_t type;
};

struct ActorData {
    void* unk00;
    RaceData* race;
};

struct StateCheck {
    bool QuestMenuUtils_IsValidForJournal();

    ActorData* actor;
    uint32_t unk08;
    uint32_t state;
};

// True for the odd states the actor's race allows.
bool StateCheck::QuestMenuUtils_IsValidForJournal() {
    uint32_t current = state;
    if ((current == 1 || current == 3 || current == 5 || current == 7) && current != 7) {
        if (actor->race->type == 6 && current - 2 <= 3) {
            return false;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140c4b800
