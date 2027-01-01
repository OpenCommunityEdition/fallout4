#pragma once
#include "bscore/bstevent.h"
#include "shared/formcomponents/tesformdef.h"

class ActorValueInfo;
template <class T> class BSTEventSource;
namespace MainStatus { struct StageEvent; }

namespace EffectArchetypes {

struct ArchetypeDef {
    const char * pcName;  // 0x0
    unsigned int iFlags;  // 0x8
    unsigned int uiOverrideEffectSettingFlags;  // 0xc
    unsigned int uiDisableEffectSettingFlags;  // 0x10
    const ActorValueInfo * pFixedActorValue;  // 0x18
    ENUM_FORM_ID eAssociatedForm;  // 0x20
};

class MainStatusHandler : public BSTEventSink<MainStatus::StageEvent> {
public:
    MainStatusHandler();
    virtual ~MainStatusHandler();
    virtual BSEventNotifyControl ProcessEvent(const MainStatus::StageEvent & arEvt, BSTEventSource<MainStatus::StageEvent> * apSrc);
};

}  // namespace EffectArchetypes
