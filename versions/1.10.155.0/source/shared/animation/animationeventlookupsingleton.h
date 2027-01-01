#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstsmallarray.h"
#include "bssystem/bsfixedstring.h"

class IAnimationEventDataForEachFunctor;
struct ImportantEventData;

struct ImportantEventData {
    ImportantEventData(const ImportantEventData & apEventName);
    ImportantEventData(const char * apEventName);
    ImportantEventData();
    bool operator==(const ImportantEventData & arOther) const;
    BSFixedString EventName;  // 0x0
    BSTSmallArray<BSFixedString, 1> ClipGeneratorNameA;  // 0x8
    bool bMotionDriven;  // 0x20
};

class IAnimationEventDataForEachFunctor {
public:
    virtual ~IAnimationEventDataForEachFunctor();
private:
    virtual BSContainer::ForEachResult AnimationEventDataOperator(const ImportantEventData &) = 0;
    IAnimationEventDataForEachFunctor(const IAnimationEventDataForEachFunctor &);
public:
    IAnimationEventDataForEachFunctor() {}
    BSContainer::ForEachResult operator()(const ImportantEventData & arEventData) { return AnimationEventDataOperator(arEventData); }
private:
    IAnimationEventDataForEachFunctor & operator=(const IAnimationEventDataForEachFunctor &);
};
