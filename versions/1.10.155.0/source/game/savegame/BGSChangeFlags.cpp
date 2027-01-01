#include "game/savegame/bgschangeflags.h"

bool BGSChangeFlags::IsForcedChange(int aiFlags, unsigned int aiFormType, unsigned int) {
    if (static_cast<int>(aiFormType) >= 64) {
        if (static_cast<int>(aiFormType) > 73) {
            if (aiFormType == 80 && aiFlags == 0x40000000)
                return true;
            return false;
        }
        if (!aiFlags)
            return true;
        if (aiFlags == 0x10000000)
            return true;
        if (aiFlags == 0x2000000)
            return true;
        if (aiFlags == 0x8000000)
            return true;
        if (aiFormType == 65 && aiFlags == 0x40000)
            return true;
        return false;
    }
    return false;
}
