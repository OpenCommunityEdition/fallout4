#pragma once
#include "bscore/bscoretypes.h"
#include "bssystem/bsfixedstring.h"
#include "shared/misc/miscstats.h"

namespace MiscStatManager { struct IMiscStatVisitor; }

namespace `anonymous-namespace' {

struct MiscStat {
    BSFixedString strID;  // 0x0
    BSFixedString strDisplayName;  // 0x8
    int iValue;  // 0x10
    MiscStatManager::MISC_STAT_TYPE eType;  // 0x14
    bool bShowIfZero;  // 0x18
};

}  // namespace `anonymous-namespace'

namespace MiscStatManager {

namespace `anonymous-namespace' {

struct IMiscStatVisitorWrapper {
private:
    IMiscStatVisitorWrapper(const MiscStatManager::`anonymous-namespace'::IMiscStatVisitorWrapper &);
public:
    IMiscStatVisitorWrapper(MiscStatManager::IMiscStatVisitor &);
    BSContainer::ForEachResult operator()(const `anonymous-namespace'::MiscStat &) const;
private:
    MiscStatManager::`anonymous-namespace'::IMiscStatVisitorWrapper & operator=(const MiscStatManager::`anonymous-namespace'::IMiscStatVisitorWrapper &);
public:
    MiscStatManager::IMiscStatVisitor & rVisitor;  // 0x0
};

}  // namespace `anonymous-namespace'

}  // namespace MiscStatManager
