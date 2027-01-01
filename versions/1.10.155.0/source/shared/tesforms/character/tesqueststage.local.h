#pragma once
#include "shared/tesforms/world/tesobjectrefr_events.h"

class BSFixedString;
class BSStorage;

namespace {

class StageItemFinishedCallback : public REFREventCallbacks::IEventCallback {
    StageItemFinishedCallback(const StageItemFinishedCallback &);
public:
    StageItemFinishedCallback(unsigned int, unsigned short, unsigned char);
    StageItemFinishedCallback();
    virtual void operator()();
    virtual bool Save(BSStorage &) const;
protected:
    virtual const BSFixedString &GetType() const;
    virtual bool Load(const BSStorage &);
private:
    StageItemFinishedCallback &operator=(const StageItemFinishedCallback &);
public:
    static const BSFixedString sCallbackTypeC;
private:
    unsigned int uiQuestFormID;
    unsigned short usStageID;
    unsigned char ucItemID;
};

struct QUEST_STAGE_DATA_OLD {
    QUEST_STAGE_DATA_OLD();
    void Endian();
    unsigned char ucIndex;
    unsigned char ucFlags;
};

}
