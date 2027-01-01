#pragma once
#include "bscore/bscoretypes.h"
#include "bssystem/bsfixedstring.h"
#include "shared/misc/miscstats.h"

namespace MiscStatManager { struct IMiscStatVisitor; }

namespace {

struct MiscStat {
    BSFixedString strID;  // 0x0
    BSFixedString strDisplayName;  // 0x8
    int iValue;  // 0x10
    MiscStatManager::MISC_STAT_TYPE eType;  // 0x14
    bool bShowIfZero;  // 0x18
};

}  // namespace

namespace MiscStatManager {

namespace {

struct IMiscStatVisitorWrapper {
private:
    IMiscStatVisitorWrapper(const IMiscStatVisitorWrapper &);
public:
    IMiscStatVisitorWrapper(MiscStatManager::IMiscStatVisitor &);
    BSContainer::ForEachResult operator()(const MiscStat &) const;
private:
    IMiscStatVisitorWrapper & operator=(const IMiscStatVisitorWrapper &);
public:
    MiscStatManager::IMiscStatVisitor & rVisitor;  // 0x0
};

}  // namespace

}  // namespace MiscStatManager
