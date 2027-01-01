#pragma once
#include "shared/tesforms/world/tesobjectrefr_events.h"

class BSFixedString;
class BSStorage;

namespace `anonymous-namespace' {

class StageItemFinishedCallback : public REFREventCallbacks::IEventCallback {
    StageItemFinishedCallback(const `anonymous-namespace'::StageItemFinishedCallback &);
public:
    StageItemFinishedCallback(unsigned int, unsigned short, unsigned char);
    StageItemFinishedCallback();
    virtual void operator()();
    virtual bool Save(BSStorage &) const;
protected:
    virtual const BSFixedString & GetType() const;
    virtual bool Load(const BSStorage &);
private:
    `anonymous-namespace'::StageItemFinishedCallback & operator=(const `anonymous-namespace'::StageItemFinishedCallback &);
public:
    static const BSFixedString sCallbackTypeC;
private:
    unsigned int uiQuestFormID;  // 0x10
    unsigned short usStageID;  // 0x14
    unsigned char ucItemID;  // 0x16
};

struct QUEST_STAGE_DATA_OLD {
    QUEST_STAGE_DATA_OLD();
    void Endian();
    unsigned char ucIndex;  // 0x0
    unsigned char ucFlags;  // 0x1
};

}  // namespace `anonymous-namespace'
