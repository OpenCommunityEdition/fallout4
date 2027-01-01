#pragma once
#include "bscore/bscoretypes.h"
#include "bssystem/bsfixedstring.h"

class BSFixedString;

namespace MiscStatManager {

enum MISC_STAT_TYPE {
    MST_GENERAL,
    MST_QUEST,
    MST_COMBAT,
    MST_CRAFTING,
    MST_CRIME,
    MST_SANCTUARY,
    MST_LOG,
    MST_NOT_SHOWN,
    MST_COUNT = 7,
    MST_MINIGAME = 7,
};

struct IMiscStatVisitor {
    virtual BSContainer::ForEachResult Visit(const BSFixedString &, const BSFixedString &, MiscStatManager::MISC_STAT_TYPE, int, bool) = 0;
};

struct FindStatByCRC : public MiscStatManager::IMiscStatVisitor {
    FindStatByCRC(unsigned int auiTargetCRC) : uiTargetCRC(auiTargetCRC) {}
    virtual BSContainer::ForEachResult Visit(const BSFixedString &, const BSFixedString &, MiscStatManager::MISC_STAT_TYPE, int, bool);
    const BSFixedString & QResult() const { return strResult; }
private:
    BSFixedString strResult;  // 0x8
    unsigned int uiTargetCRC;  // 0x10
};
bool GetValue(const BSFixedString &astrID, int &arVal);

}  // namespace MiscStatManager
