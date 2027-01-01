#pragma once
#include "bscore/bscoretypes.h"
#include "shared/misc/miscstats.h"

class BGSSaveGameBuffer;
class BSFixedString;

namespace MiscStatManager {

namespace {

struct SaveStatVisitor : public MiscStatManager::IMiscStatVisitor {
private:
    SaveStatVisitor(const SaveStatVisitor &);
public:
    SaveStatVisitor(BGSSaveGameBuffer &);
    virtual BSContainer::ForEachResult Visit(const BSFixedString &, const BSFixedString &, MiscStatManager::MISC_STAT_TYPE, int, bool);
private:
    SaveStatVisitor & operator=(const SaveStatVisitor &);
    BGSSaveGameBuffer & rBuffer;  // 0x8
};

struct RevertStatVisitor : public MiscStatManager::IMiscStatVisitor {
    virtual BSContainer::ForEachResult Visit(const BSFixedString &, const BSFixedString &, MiscStatManager::MISC_STAT_TYPE, int, bool);
};

}  // namespace

}  // namespace MiscStatManager
