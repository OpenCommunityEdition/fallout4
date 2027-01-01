#pragma once
#include "bscore/bscoretypes.h"

class BSFixedString;
class IForEachDynamicIdleInDir;

class IForEachDynamicIdleInDir {
protected:
    virtual BSContainer::ForEachResult ForEachOperatorImpl(const BSFixedString &) const = 0;
    IForEachDynamicIdleInDir(const IForEachDynamicIdleInDir &);
public:
    IForEachDynamicIdleInDir();
    BSContainer::ForEachResult ForEachOperator(const BSFixedString &) const;
protected:
    IForEachDynamicIdleInDir & operator=(const IForEachDynamicIdleInDir &);
};
